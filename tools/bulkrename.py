#!/usr/bin/env python3
"""Rename the references a module spells differently from their definitions, in bulk.

  python tools/bulkrename.py --module D2Win [--debt out/ordinary/LINK_DEBT.json] [--board ../coord/lanes]
                             [--files REGEX] [--lane lane12] [--active 1,2,3,4,5,6,7,8,9,11,13,14] [--skip FILE] [--dry-run] [-j 2]

It reads tools/linkdebt.py's LINK_DEBT.json (run `python tools/linkdebt.py` first) and takes the module's
different_identifier references: the reference names a declaration, the link binds it by address to a definition
with another identifier. The definition's spelling wins: the old identifier becomes the definition's in every file
of the module that uses it (code and comments; never inside a string or character literal, never after `.`, `->`
or `::`). A pair is renamed only when it is safe to do by token:

  - every declaration of the old identifier in the tree carries the same `// 0x` address, and all of them are in
    files of the module (a declaration in a shared header or another module's file is left and listed);
  - no declaration of the new identifier anywhere carries another address;
  - neither side is a class member, constructor, destructor or operator;
  - no file that would change is claimed by another lane (the first Claimed section of each active lane's board
    file, --board; a dated claim older than two hours has lapsed), or matches a line of --skip (regular expressions
    on the path).

The placeholder references (the definition's own name is still a placeholder, `sub_<VA>`, `gData_<VA>`, ...) and
the renamed_definition ones (the name agrees; the definition is static or its name is not unique) are left for the
naming lanes and listed.

Then every unit the renames touch is built (tools/build.py --files). A unit that stays equal keeps its renames. A
.cpp whose code changes is put back, with tools/namecount.py's reading of the names declared ahead of it; where a
renamed header's includer changes, the header's pairs are halved until the rest builds equal. The report
(--report, default out/ordinary/BULKRENAME_<module>.txt) lists what was renamed, what was put back and why, and
what was left.

Standard library only.
"""
import collections
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import checker  # noqa: E402

VA_TAIL = re.compile(r"//\s*(0x[0-9A-Fa-f]{8})\s*$")
SRC_EXT = (".cpp", ".c", ".h", ".hpp", ".inl")
MEMBER = re.compile(r"^\?[A-Za-z_0-9]+@[A-Za-z_0-9?$]+@@")
ENV = dict(os.environ)
ENV.pop("TMPDIR", None)
ENV.setdefault("WINEDEBUG", "-all")


def opt(argv, name, default=None):
    return argv[argv.index(name) + 1] if name in argv and argv.index(name) + 1 < len(argv) else default


def rel(p):
    return os.path.relpath(p, ROOT).replace("\\", "/")


def read(p):
    with open(os.path.join(ROOT, p), encoding="latin-1", newline="") as f:
        return f.read()


def write(p, t):
    with open(os.path.join(ROOT, p), "w", encoding="latin-1", newline="") as f:
        f.write(t)


def tree_files():
    out = []
    for d, _, fs in os.walk(os.path.join(ROOT, "Source")):
        for f in fs:
            if f.lower().endswith(SRC_EXT):
                out.append(rel(os.path.join(d, f)))
    return sorted(out)


def module_of(p):
    parts = p.split("/")
    return parts[1] if len(parts) > 2 and parts[0] == "Source" else None


def ident(decorated):
    return checker.undec(decorated)


def is_member(decorated):
    return decorated.startswith("??") or bool(MEMBER.match(decorated))


# ---- declarations: identifier -> set of (file, address) -------------------------------------------------------
DECL = re.compile(r"\b([A-Za-z_]\w*)\s*(?:\(|\[|;|=|,)")


def declarations(files):
    decl = collections.defaultdict(set)
    for f in files:
        for line in read(f).split("\n"):
            m = VA_TAIL.search(line.rstrip("\r"))
            if not m:
                continue
            code = line[:m.start()]
            if code.lstrip().startswith("//") or not code.strip():
                continue
            # the declared name: the last identifier before the first '(' (function) or the first '[', ';', '='
            head = re.split(r"\(\s*[_A-Za-z]\w*\s*\*\s*\)|\(", code, maxsplit=1)
            names = re.findall(r"[A-Za-z_]\w*", head[0])
            if not names:
                continue
            if "(" not in code:
                names = re.findall(r"[A-Za-z_]\w*", re.split(r"[\[;=,]", code, maxsplit=1)[0])
            name = names[-1] if names else None
            m2 = re.search(r"\(\s*(?:__\w+\s*)?\*\s*([A-Za-z_]\w*)\s*\)", code)  # a function-pointer variable
            if m2 and code.find(m2.group(0)) < (code.find("(") + len(m2.group(0)) + 1):
                name = m2.group(1)
            if name:
                decl[name].add((f, m.group(1).lower()))
    return decl


# ---- token rename outside literals ------------------------------------------------------------------------------
LIT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')


def rename_text(text, pairs):
    """pairs: {old: new}; returns (new text, number of tokens changed)."""
    if not pairs:
        return text, 0
    rx = re.compile(r"(?<![\w.$])(?<!->)(?<!::)\b(%s)\b" % "|".join(re.escape(o) for o in sorted(pairs, key=len, reverse=True)))
    out = []; n = 0; pos = 0
    for m in LIT.finditer(text):
        seg = text[pos:m.start()]
        seg, k = rx.subn(lambda mm: pairs[mm.group(1)], seg)
        out.append(seg); out.append(m.group(0)); n += k; pos = m.end()
    seg, k = rx.subn(lambda mm: pairs[mm.group(1)], text[pos:])
    out.append(seg); n += k
    return "".join(out), n


# ---- claims ---------------------------------------------------------------------------------------------------
PATHISH = re.compile(r"(Source/[\w./*?-]+|[\w?-]+\.(?:cpp|CPP|c|h))")


DATED = re.compile(r"(Mon|Tue|Wed|Thu|Fri|Sat|Sun) (\w{3}) +(\d+) (\d+):(\d+) (PST|PDT|UTC) (\d{4})")


def lapsed(m, hours=2):
    import datetime
    try:
        when = datetime.datetime.strptime("%s %s %s %s:%s" % (m.group(7), m.group(2), m.group(3), m.group(4), m.group(5)),
                                          "%Y %b %d %H:%M")
    except ValueError:
        return False
    off = {"PST": -8, "PDT": -7, "UTC": 0}[m.group(6)]
    now = datetime.datetime.utcnow() + datetime.timedelta(hours=off)
    return now - when > datetime.timedelta(hours=hours)


def claimed_patterns(board, lane, active=None):
    """The files named in the first Claimed section of each other lane's board file (the current claims; older
    sections further down are a lane's record)."""
    pats = []
    if not board or not os.path.isdir(board):
        return pats
    for f in sorted(os.listdir(board)):
        if not re.match(r"lane\d+\.md$", f) or f == lane + ".md":
            continue
        if active and f[:-3] not in active:
            continue
        sec = None; body = []
        for line in open(os.path.join(board, f), encoding="utf-8", errors="replace"):
            if line.startswith("#"):
                if sec is True:
                    break
                if "claimed" in line.lower():
                    sec = True
                continue
            if sec:
                body.append(line)
        # a claim lapses two hours after it was posted (the coordinator's rule, 13:55 PT): a dated bullet older than
        # that is skipped with its sub-bullets
        cur = []; keep_b = True
        for l in body:
            if re.match(r"- ", l):
                m = DATED.search(l[:60])
                keep_b = not (m and lapsed(m))
            if keep_b:
                cur.append(l)
        body = cur
        # a Claimed section kept as a running log: only its lines that say what is claimed
        said = [l for l in body if re.search(r"\bclaim", l, re.I)] if len(body) > 12 else []
        for line in (said or body):
            if True:
                for p in PATHISH.findall(line):
                    p = p.rstrip(".,;:)")
                    if p.startswith("Source/"):
                        rx = "^" + re.escape(p).replace(r"\*\*", ".*").replace(r"\*", "[^/]*").replace(r"\?", ".")
                        if not p.endswith((".cpp", ".CPP", ".c", ".h", "*")):
                            rx += "(/|$)"
                    else:
                        rx = "(^|/)" + re.escape(p).replace(r"\?", ".") + "$"
                    pats.append((rx, f))
    return pats


# ---- build ----------------------------------------------------------------------------------------------------
def build(units, jobs):
    if not units:
        return set()
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build.py"), "-j", jobs, "--files", ",".join(units)],
                       env=ENV, capture_output=True, text=True, cwd=ROOT)
    bad = set(re.findall(r"^\s+(\S+): (?:NOT_ALL_EQUAL|COMPILE_ERROR)", r.stdout, re.M))
    if r.returncode and not bad and "not all equal" not in r.stdout:
        sys.exit("build.py failed:\n" + r.stdout[-2000:] + r.stderr[-2000:])
    return bad


def units_list():
    return [u["file"] for u in json.load(open(os.path.join(ROOT, "build", "units.json")))["units"]]


def includes_of(text):
    return set(os.path.basename(h) for h in re.findall(r'^\s*#\s*include\s+"([^"]+)"', text, re.M))


def why_bad(u):
    p = os.path.join(ROOT, "out", "obj", u.replace("/", "_").rsplit(".", 1)[0] + ".json")
    try:
        r = json.load(open(p))
    except (OSError, ValueError):
        return ""
    if r.get("status") == "COMPILE_ERROR":
        e = [l.strip() for l in r.get("output", "").split("\n") if ": error" in l]
        return "compile error: " + (e[0][:160] if e else "?")
    return "code changes"


def namecount_reading(units):
    if not units:
        return {}
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "namecount.py"), "--diff", "HEAD"],
                       capture_output=True, text=True, cwd=ROOT)
    out = {}
    for line in r.stdout.splitlines():
        for u in units:
            if os.path.basename(u) in line:
                out.setdefault(u, line.strip())
    return out


def main():
    a = sys.argv[1:]
    if "-h" in a or "--help" in a or "--module" not in a:
        print(__doc__); return 2
    mod = opt(a, "--module"); jobs = opt(a, "-j", "2")
    debt = opt(a, "--debt", os.path.join(ROOT, "out", "ordinary", "LINK_DEBT.json"))
    report = opt(a, "--report", os.path.join(ROOT, "out", "ordinary", "BULKRENAME_%s.txt" % mod))
    lane = opt(a, "--lane", "lane12")
    skip = [l.strip() for l in open(opt(a, "--skip"))] if opt(a, "--skip") else []
    skip = [(s, "--skip") for s in skip if s and not s.startswith("#")]
    active = set("lane" + x for x in opt(a, "--active", "1,2,3,4,5,6,7,8,9,11,13,14").split(","))
    claims = claimed_patterns(opt(a, "--board"), lane, active) + skip
    dry = "--dry-run" in a

    d = json.load(open(debt))
    only = opt(a, "--files")                    # a regular expression: only references from, and edits in, these files
    items = [x for x in d["items"] if x["module"] == mod and (not only or re.search(only, x["unit"]))]
    files = tree_files()
    mfiles = [f for f in files if module_of(f) == mod]
    decl = declarations(files)
    texts = {f: read(f) for f in files}

    def claimed(f):
        for rx, who in claims:
            if re.search(rx, f):
                return who
        return None

    left = collections.defaultdict(list)    # reason -> [(refs, unit, old, new)]
    pairs = {}                               # old -> (new, address, refs)
    statics = set()                          # old names whose definition is a static member: declarations go
    refs_of = collections.Counter()
    refs_u = collections.Counter()
    for x in items:
        cat = x["category"]
        if cat not in ("different_identifier", "placeholder", "renamed_definition"):
            continue
        old, new = ident(x["declared"]), ident(x["definition"] or "")
        row = (x["refs"], x["unit"], old, new)
        if cat == "placeholder":
            left["the definition's name is a placeholder (lane 11)"].append(row); continue
        if cat == "renamed_definition":
            left["the names agree; the definition is static or its name is not unique"].append(row); continue
        if not new or old == new:
            left["no identifier to take"].append(row); continue
        sm = re.match(r"^\?([A-Za-z_]\w*)@([A-Za-z_]\w*)@@S", x["definition"] or "")
        if sm and not is_member(x["declared"]):
            new = sm.group(2) + "::" + sm.group(1)       # a static member: callers write Class::name
            statics.add(old)
        elif is_member(x["declared"]) or is_member(x["definition"]):
            left["a class member on one side"].append(row); continue
        va = x["address"].lower()
        od = decl.get(old, set())
        if not od:
            left["the old name has no marked declaration in the sources (build/data_plan.json's externs, lane 11/13)"].append(row); continue
        if any(v != va for _, v in od):
            left["the old name is declared at other addresses too"].append(row); continue
        if any(v != va for _, v in decl.get(new.split("::")[-1] if old in statics else new, set())) and old not in statics:
            left["the new name is declared at another address"].append(row); continue
        if old in pairs and pairs[old][0] != new:
            left["two definitions' names for one old name"].append(row); continue
        pairs[old] = (new, va, x["defining_file"], x["definition"]); refs_of[old] += x["refs"]
        refs_u[(old, x["unit"])] += x["refs"]

    # which files each pair touches
    tok = {o: re.compile(r"\b%s\b" % re.escape(o)) for o in pairs}
    touch = collections.defaultdict(set)
    for f, t in texts.items():
        for o, rx in tok.items():
            if rx.search(t):
                touch[o].add(f)
    in_header = {o for o in pairs if any(f.lower().endswith((".h", ".hpp", ".inl")) for f, _ in decl.get(o, ()))}
    if only:
        for o in list(pairs):
            out = sorted(f for f in touch[o] if not re.search(only, f))
            if o in in_header and out:
                left["declared in a header used outside --files"].append((refs_of[o], "", o, pairs[o][0]))
                del pairs[o]; continue
            touch[o] -= set(out)
            if not touch[o]:
                del pairs[o]
    for o in list(pairs):
        cf = sorted(f for f in touch[o] if claimed(f))
        if not cf:
            continue
        cl = ", ".join(sorted(set(claimed(f) for f in cf)))
        if o in in_header:
            # a header's name: every file that uses it goes with it, so one claimed file holds the pair
            left["declared in a header, a file using it is claimed (%s)" % cl].append((refs_of[o], "", o, pairs[o][0]))
            del pairs[o]
            continue
        # declared in .cpp files only: each file is renamed on its own; the claimed ones are left
        touch[o] -= set(cf)
        left["in files other lanes claim (%s): %s" % (cl, ", ".join(os.path.basename(f) for f in cf[:4]))].append(
            (0, "", o, pairs[o][0]))
        if not touch[o]:
            del pairs[o]

    print("%s: %d pairs to rename (%d refs); left: %d refs" % (mod, len(pairs), sum(refs_of[o] for o in pairs),
                                                              sum(r[0] for v in left.values() for r in v)), flush=True)
    if dry:
        write_report(report, mod, pairs, refs_of, {}, left, {})
        return 0

    units = set(units_list())
    hdr_pairs = {o for o in pairs if any(f.lower().endswith((".h", ".hpp", ".inl")) for f in touch[o])}
    cpp_pairs = set(pairs) - hdr_pairs
    orig = dict(texts)
    put_back = {}

    defdecl = {}

    def declaration_of(o):
        """The definition's own declaration text (prototype or extern), or None."""
        if o in defdecl:
            return defdecl[o]
        new, va, df, dec = pairs[o]
        r = None
        if df and os.path.exists(os.path.join(ROOT, df)):
            dt = read(df).replace("\r\n", "\n")
            c = not dec.startswith("?")
            m = re.search(r"(?m)^//\s*%s\s*\n((?://[^\n]*\n)*)([^\n{;#]*\b%s\s*\([^{;]*?)\s*\{" % (re.escape(va), re.escape(new)), dt, re.I)
            if m and not re.match(r"\s*(static|inline|__inline)\b", m.group(2)):
                r = ('extern "C" ' if c and not m.group(2).startswith("extern") else "") + " ".join(m.group(2).split()) + ";"
            else:
                for line in dt.split("\n"):
                    mm = VA_TAIL.search(line)
                    if mm and mm.group(1).lower() == va and re.search(r"\b%s\b" % re.escape(new), line) and \
                            not line.startswith(("extern", "static", "//", " ", "\t")) and "(" not in line[:mm.start()]:
                        code = re.split(r"\s*=", line[:mm.start()].rstrip().rstrip(";"), maxsplit=1)[0]
                        r = ('extern "C" ' if c else "extern ") + code.strip() + ";"
                        break
        defdecl[o] = r
        return r

    def retype(src, olds):
        """Each declaration of an old name (a file-scope line with its marker) becomes the definition's own."""
        if not olds:
            return src
        lines = src.split("\n")
        for i, line in enumerate(lines):
            m = VA_TAIL.search(line.rstrip("\r"))
            if not m or line[:1].isspace() or line.lstrip().startswith("//"):
                continue
            for o in olds:
                if m.group(1).lower() == pairs[o][1] and re.search(r"\b%s\b" % re.escape(o), line[:m.start()]):
                    d = declaration_of(o)
                    if d and not line.lstrip().startswith(("static", "typedef")):
                        lines[i] = d + " // " + m.group(1) + ("\r" if line.endswith("\r") else "")
                    break
        return "\n".join(lines)

    # work items: a name declared only in .cpp files is renamed file by file, (old, file); a header's name goes
    # with every file that uses it, (old, None)
    work = []
    for o in pairs:
        if o in in_header:
            work.append((o, None))
        else:
            work.extend((o, f) for f in sorted(touch[o]))

    def files_of(it):
        return touch[it[0]] if it[1] is None else {it[1]}

    def apply(selected):
        by_file = collections.defaultdict(dict)
        for it in selected:
            for f in files_of(it):
                by_file[f][it[0]] = pairs[it[0]][0]
        changed = []
        for f in files:
            if f in by_file:
                src = orig[f]
                gone = [o for o in by_file[f] if o in statics]
                if gone:
                    keep_l = []
                    for line in src.split("\n"):
                        m = VA_TAIL.search(line.rstrip("\r"))
                        if m and not line[:1].isspace() and any(re.search(r"\b%s\s*\(" % re.escape(o), line) and
                                                               m.group(1).lower() == pairs[o][1] for o in gone):
                            continue
                        keep_l.append(line)
                    src = "\n".join(keep_l)
                src = retype(src, [o for o in by_file[f] if o not in statics])
                t, n = rename_text(src, by_file[f])
                if n:
                    write(f, t); changed.append(f)
                    continue
            if read(f) != orig[f]:
                write(f, orig[f])
        return changed

    if "--apply-only" in a:
        print("applied to", ", ".join(apply(set(work)))); return 0

    def includers(hs):
        b = {os.path.basename(h) for h in hs}
        return sorted(u for u in units if includes_of(orig[u] if u in orig else read(u)) & b)

    # One build with every item applied finds the units that change. Items that touch none of them are kept
    # outright; the rest are halved, each set built only over the changed units it touches, so one bad item
    # costs only itself. A last build over everything kept confirms the result. Progress goes to a journal
    # (--journal, default the report's name + .json), so a run that is stopped resumes with --resume.
    journal = opt(a, "--journal", report + ".json")
    key = lambda it: [it[0], it[1]]
    unkey = lambda k: (k[0], k[1])

    def units_of(it):
        fs = files_of(it)
        hs = [f for f in fs if f.lower().endswith((".h", ".hpp", ".inl"))]
        return (set(f for f in fs if f in units)) | set(includers(hs))

    def trial(sel, over=None):
        apply(sel)
        us = set()
        for it in sel:
            us |= units_of(it)
        if over is not None:
            us &= over
        return build(sorted(us), jobs) if us else []

    def save(state):
        with open(journal + ".tmp", "w") as w:
            json.dump(state, w)
        os.replace(journal + ".tmp", journal)

    order = sorted(work, key=lambda it: (sorted(files_of(it))[:1], it[0]))
    if "--resume" in a and os.path.exists(journal):
        st = json.load(open(journal))
        bad = set(st["bad"]); keep = set(unkey(k) for k in st["keep"])
        stack = [[unkey(k) for k in s] for s in st["stack"]]
        put_back.update(st["put_back"])
        print("resumed: %d kept, %d sets to try" % (len(keep), len(stack)), flush=True)
    else:
        print("first build: %d items" % len(order), flush=True)
        bad = set(trial(set(order)))
        keep = set(it for it in order if not (units_of(it) & bad))
        stack = [[it for it in order if it not in keep]]
        print("first build: %d units change; %d items kept, %d to halve" % (len(bad), len(keep), len(stack[0])), flush=True)
    state = lambda: {"bad": sorted(bad), "keep": [key(i) for i in keep], "stack": [[key(i) for i in s] for s in stack],
                     "put_back": put_back}
    strict = "--strict-errors" in a              # match a compile error to an item by its new name only

    def retriage():
        # every item still to try, built with what is kept, over the units known to change: the items that touch
        # none of the units still changing are kept, and the halving starts again on the rest
        nonlocal bad, stack
        rest = [it for s in stack for it in s]
        if not rest:
            return
        while True:
            b = set(trial(keep | set(rest), over=bad))
            # a compile error that names an item's new name, or a type only its new declaration uses, puts that
            # item back at once, without halving down to it
            named = set()
            for u in b:
                pth = os.path.join(ROOT, "out", "obj", u.replace("/", "_").rsplit(".", 1)[0] + ".json")
                try:
                    r = json.load(open(pth))
                except (OSError, ValueError):
                    continue
                if r.get("status") != "COMPILE_ERROR":
                    continue
                for l in r.get("output", "").split("\n"):
                    if ": error" in l:
                        named |= set(re.findall(r"'([A-Za-z_]\w*)'", l))
            hit = []
            for it in rest:
                o = it[0]; d = declaration_of(o) or ""
                if pairs[o][0] in named or not strict and any(re.search(r"\b%s\b" % re.escape(n), d) for n in named
                                               if n not in ("int", "void", "char", "return", "strcpy")):
                    hit.append(it)
            if not hit:
                break
            for it in hit:
                rest.remove(it)
                for u in units_of(it) & b:
                    put_back.setdefault(u, []).append("%s: %s" % (it[0], why_bad(u)))
            print("retriage: %d units change; %d items named by their compile errors, put back" % (len(b), len(hit)), flush=True)
        bad = b
        keep.update(it for it in rest if not (units_of(it) & b))
        stack = [[it for it in rest if it not in keep]]
        print("retriage: %d units change; %d kept, %d to halve" % (len(b), len(keep), len(stack[0])), flush=True)

    if "--resume" in a:
        retriage()
    save(state())
    while stack:
        if stack and len(stack[-1]) == 0:
            stack.pop(); continue
        s = stack.pop()
        if not s:
            save(state()); continue
        b = trial(keep | set(s), over=set().union(*[units_of(i) for i in s]) & bad)
        if not b:
            keep |= set(s)
        elif len(s) == 1:
            nc = namecount_reading(sorted(b))
            for u in b:
                put_back.setdefault(u, []).append("%s: %s%s" % (s[0][0], why_bad(u), ("; " + nc[u]) if nc.get(u) else ""))
            save(state())
            retriage()
        else:
            k = len(s) // 2
            stack.append(s[k:]); stack.append(s[:k])
        save(state())
        print("  %d kept, %d sets left" % (len(keep), len(stack)), flush=True)
    while True:                                 # the confirming build over everything kept
        b = set(trial(keep))
        if not b:
            break
        drop = [it for it in keep if units_of(it) & b]
        print("confirming build: %d units change; %d items put back" % (len(b), len(drop)), flush=True)
        for it in drop:
            keep.discard(it)
            for u in units_of(it) & b:
                put_back.setdefault(u, []).append("%s: changes with the other renames" % it[0])
        save(state())
    apply(keep)
    done = collections.Counter()
    for o, f in keep:
        done[o] += sum(r for (oo, u), r in refs_u.items() if oo == o and (f is None or u == f))
    for o in pairs:
        if not any(it[0] == o for it in keep):
            left["put back: every unit it touches changes"].append((refs_of[o], "", o, pairs[o][0]))
    kept_pairs = {o: pairs[o] for o in done}
    write_report(report, mod, kept_pairs, done, put_back, left, touch)
    print("%s: renamed %d names in %d files (%d refs); %d units kept an old name; report %s" % (
        mod, len(kept_pairs), len(set(f for it in keep for f in files_of(it))), sum(done.values()), len(put_back), rel(report)))
    return 0


def write_report(path, mod, pairs, refs_of, put_back, left, touch):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as w:
        w.write("bulkrename %s: %d pairs renamed, %d refs\n\n" % (mod, len(pairs), sum(refs_of[o] for o in pairs)))
        for o in sorted(pairs, key=lambda o: -refs_of[o]):
            w.write("  %5d  %s -> %s  (%s)\n" % (refs_of[o], o, pairs[o][0], pairs[o][1]))
        if put_back:
            w.write("\nunits put back (their code changes), with tools/namecount.py's reading:\n")
            for u, rs in sorted(put_back.items()):
                for r in (rs if isinstance(rs, list) else [rs]):
                    w.write("  %s  %s\n" % (u, r))
        w.write("\nleft:\n")
        for why, rows in sorted(left.items(), key=lambda kv: -sum(r[0] for r in kv[1])):
            w.write("  %s: %d refs\n" % (why, sum(r[0] for r in rows)))
            agg = collections.Counter()
            for r_, u, o, n in rows:
                agg[(o, n)] += r_
            for (o, n), r_ in agg.most_common():
                w.write("    %5d  %s -> %s\n" % (r_, o, n))


if __name__ == "__main__":
    sys.exit(main())
