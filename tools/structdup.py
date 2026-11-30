#!/usr/bin/env python3
"""Find private copies of shared structs by layout, and replace the exact ones with the shared definition.

  python tools/structdup.py [--module D2Win] [--files REGEX] [--report FILE]        report only
  python tools/structdup.py --apply [--module M] [--files REGEX] [--skip REGEX] [--out DIR]  apply, build, put back

A struct defined in a .cpp file is a private copy when a struct defined in a header (Source/Include or a module
header) has the same layout. The layout is computed the way MSVC lays a struct out: natural alignment of each
member, the struct's alignment the largest of its members', `#pragma pack` honoured where the file sets it. Every
member is reduced to its scalar leaves (arrays expanded, nested structs and unions flattened), and each leaf is
(offset, size, kind), kind being pointer, floating point or integer. Two structs match exactly when their sizes and
their leaf lists are equal.

A private struct is listed as:

  exact   the leaf lists are equal and exactly one shared struct with that layout plays the same role: half or
          more (60%) of the struct-name words, or of the named members' words (Hungarian prefixes off, three members at least), are the same
          (structs of 8 bytes or less are too common to tell apart and are left out);
  layout-only  the same layout as a shared struct of another role (listed, never replaced);
  near    same size, and every named private member (not unk/pad/unused/field_<hex>) lies on a shared leaf of the
          same offset, size and kind, while the private copy leaves part of the record as padding;
  other   the rest (no shared struct of that size and shape).

--apply replaces each exact copy whose members all map one to one (same offset, size and array length) onto
members of the shared struct: the private definition and its forward declarations go, the private name and member
names take the shared ones in that file (never inside string or character literals), and the shared header is
included where the definition was if the file does not include it yet (a header in Source/Include, or the file's
own module header; a shared struct only another module's header defines is listed, not used). Each changed unit is built with
tools/build.py --files; a unit that does not compile or whose code changes is put back. The report lists what was
replaced, what was put back and why, and the near matches to fix by hand.

Standard library only.
"""
import collections
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENV = dict(os.environ)
ENV.pop("TMPDIR", None)
ENV.setdefault("WINEDEBUG", "-all")

SCALAR = {
    "char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "BYTE": 1, "UCHAR": 1, "CHAR": 1, "BOOLEAN": 1,
    "short": 2, "unsigned short": 2, "signed short": 2, "wchar_t": 2, "WORD": 2, "USHORT": 2, "SHORT": 2,
    "WCHAR": 2, "short int": 2, "unsigned short int": 2,
    "int": 4, "unsigned int": 4, "signed int": 4, "unsigned": 4, "signed": 4, "long": 4, "unsigned long": 4,
    "signed long": 4, "long int": 4, "unsigned long int": 4, "DWORD": 4, "UINT": 4, "ULONG": 4, "LONG": 4,
    "BOOL": 4, "INT": 4, "HRESULT": 4, "size_t": 4, "LPARAM": 4, "WPARAM": 4, "LRESULT": 4, "COLORREF": 4,
    "__int32": 4, "unsigned __int32": 4, "DWORD_PTR": 4, "UINT_PTR": 4, "LONG_PTR": 4, "ULONG_PTR": 4,
    "__int64": 8, "unsigned __int64": 8, "long long": 8, "unsigned long long": 8, "LONGLONG": 8, "ULONGLONG": 8,
    "__int16": 2, "unsigned __int16": 2, "__int8": 1, "unsigned __int8": 1,
}
FLOAT = {"float": 4, "double": 8, "FLOAT": 4}
HANDLE = {"HANDLE", "HWND", "HINSTANCE", "HMODULE", "HDC", "HKEY", "HBITMAP", "HICON", "HCURSOR", "HMENU",
          "HFONT", "HGLOBAL", "LPVOID", "LPCSTR", "LPSTR", "PVOID", "LPCVOID", "FARPROC", "LPBYTE", "LPDWORD"}
PAD = re.compile(r"^(unk|pad|unused|field_|reserved|gap|_unk|nUnk|dwUnk|unknown|nUnused|dwUnused|aUnk|anUnk|"
                 r"pUnk|bUnk|nPad|aPad|abPad|_)", re.I)


def rel(p):
    return os.path.relpath(p, ROOT).replace("\\", "/")


def strip_comments(t):
    out = []
    i, n = 0, len(t)
    while i < n:
        c = t[i]
        if c == "/" and i + 1 < n and t[i + 1] == "/":
            j = t.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        elif c == "/" and i + 1 < n and t[i + 1] == "*":
            j = t.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r"[^\n]", " ", t[i:j]))
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and t[j] != c:
                j += 2 if t[j] == "\\" else 1
            out.append(c + " " * (j - i - 1) + (c if j < n else ""))
            i = j + 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


def match_brace(t, i):
    d = 0
    for j in range(i, len(t)):
        if t[j] == "{":
            d += 1
        elif t[j] == "}":
            d -= 1
            if d == 0:
                return j
    return -1


STRUCT_HEAD = re.compile(r"(?m)^(?:typedef\s+)?(struct|union)\s+(\w+)\s*(?::\s*(?:public\s+)?(\w+)\s*)?\{")


class Struct:
    def __init__(self, name, kind, body, base, path, start, end, pack):
        self.name, self.kind, self.body, self.base = name, kind, body, base
        self.path, self.start, self.end, self.pack = path, start, end, pack
        self.members = None  # [(name, offset, size, count, leaves)]
        self.size = self.align = None
        self.leaves = None
        self.virtual = "virtual" in body


def packs_at(text):
    """Position -> pack value, from the file's #pragma pack lines (in text order)."""
    events = []
    stack, cur = [], 8
    for m in re.finditer(r"#pragma\s+pack\s*\(([^)]*)\)", text):
        a = [x.strip() for x in m.group(1).split(",") if x.strip()]
        if not a:
            cur = 8
        elif a[0] == "push":
            stack.append(cur)
            if len(a) > 1 and a[-1].isdigit():
                cur = int(a[-1])
        elif a[0] == "pop":
            cur = stack.pop() if stack else 8
        elif a[0].isdigit():
            cur = int(a[0])
        events.append((m.start(), cur))
    return events


def pack_for(events, pos):
    cur = 8
    for p, v in events:
        if p < pos:
            cur = v
    return cur


def collect(path):
    try:
        raw = open(path, encoding="latin-1").read()
    except OSError:
        return []
    t = strip_comments(raw)
    ev = packs_at(t)
    out = []
    for m in STRUCT_HEAD.finditer(t):
        b = m.end() - 1
        e = match_brace(t, b)
        if e < 0:
            continue
        tail = t[e:e + 40]
        if not re.match(r"\}\s*\w*\s*;", tail):
            continue
        end = e + t[e:].index(";") + 1
        out.append(Struct(m.group(2), m.group(1), t[b + 1:e], m.group(3), rel(path), m.start(), end,
                          pack_for(ev, m.start())))
    return out


def split_members(body):
    """Top-level statements of a struct body; nested braces kept whole."""
    parts, cur, d = [], [], 0
    for c in body:
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
        if c == ";" and d == 0:
            parts.append("".join(cur).strip())
            cur = []
        else:
            cur.append(c)
    return [p for p in parts if p]


DECL = re.compile(r"^(?P<type>(?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+|union\s+|enum\s+)*"
                  r"[A-Za-z_]\w*(?:\s+(?:int|long|short|char|__int64|__int32|__int16|__int8))*(?:\s*\*+\s*(?:const\s*)?)*)"
                  r"\s*(?P<rest>.+)$", re.S)


class Layout:
    def __init__(self, table):
        self.table = table  # name -> Struct (preferred definition)
        self.busy = set()

    def type_info(self, tname):
        """(size, align, leaves) of a non-pointer type name, or None."""
        tname = re.sub(r"\b(const|volatile|struct|union|enum)\b", "", tname).strip()
        tname = re.sub(r"\s+", " ", tname)
        if tname in SCALAR:
            s = SCALAR[tname]
            return s, s, [(0, s, "i")]
        if tname in FLOAT:
            s = FLOAT[tname]
            return s, s, [(0, s, "f")]
        if tname in HANDLE:
            return 4, 4, [(0, 4, "p")]
        st = self.table.get(tname)
        if st is None:
            return None
        if not self.lay(st):
            return None
        return st.size, st.align, st.leaves

    def lay(self, st):
        if st.size is not None:
            return st.size > 0
        if st.name in self.busy or st.virtual:
            st.size = 0
            return False
        self.busy.add(st.name)
        try:
            return self._lay(st)
        finally:
            self.busy.discard(st.name)

    def _lay(self, st):
        pack = st.pack
        off, align, leaves, members = 0, 1, [], []
        if st.base:
            bi = self.type_info(st.base)
            if bi is None:
                st.size = 0
                return False
            off, align, leaves = bi[0], min(bi[1], pack), list(bi[2])
        for stmt in split_members(st.body):
            s = stmt.strip()
            if not s or s.startswith(("static ", "typedef ", "friend ", "using ", "template", "#", "enum ")):
                continue
            if re.match(r"^(public|private|protected)\s*:", s):
                s = re.sub(r"^(public|private|protected)\s*:\s*", "", s)
                if not s:
                    continue
            if "(" in s and not re.search(r"\(\s*(__\w+\s+)?\*", s):
                continue  # a method (or a constructor)
            if "{" in s:  # nested anonymous struct/union
                m = re.match(r"^(struct|union)\s*(\w*)\s*\{(.*)\}\s*(\w*)\s*(\[[^\]]*\])?\s*$", s, re.S)
                if not m or m.group(2):
                    st.size = 0
                    return False
                sub = Struct("<anon>", m.group(1), m.group(3), None, st.path, 0, 0, pack)
                if not self.lay(sub):
                    st.size = 0
                    return False
                a = min(sub.align, pack)
                off = (off + a - 1) // a * a
                leaves += [(off + o, z, k) for o, z, k in sub.leaves]
                if sub.members:
                    members += [(n, off + o, z, c, lv) for n, o, z, c, lv in sub.members]
                off += sub.size
                align = max(align, a)
                continue
            if ":" in s and not "::" in s:
                st.size = 0  # bit fields
                return False
            fp = re.match(r"^.*\(\s*(?:__\w+\s+)?\*+\s*(\w+)\s*\)\s*\(.*\)\s*(\[[^\]]*\])?\s*$", s, re.S)
            if fp:
                decls = [(fp.group(1), 0, fp.group(2))]
                info = (4, 4, [(0, 4, "p")])
            else:
                m = DECL.match(s)
                if not m:
                    st.size = 0
                    return False
                tname, rest = m.group("type"), m.group("rest")
                base_ptr = tname.count("*")
                tname = tname.replace("*", " ").strip()
                decls = []
                for d in rest.split(","):
                    d = d.strip()
                    dm = re.match(r"^(\**)\s*(?:const\s+)?(\w+)\s*((?:\[[^\]]*\])*)\s*$", d)
                    if not dm:
                        st.size = 0
                        return False
                    decls.append((dm.group(2), base_ptr + len(dm.group(1)), dm.group(3)))
                info = None
            for name, nptr, dims in decls:
                if fp:
                    sz, al, lv = info
                elif nptr:
                    sz, al, lv = 4, 4, [(0, 4, "p")]
                else:
                    ti = self.type_info(tname)
                    if ti is None:
                        st.size = 0
                        return False
                    sz, al, lv = ti
                count = 1
                for dim in re.findall(r"\[([^\]]*)\]", dims or ""):
                    v = eval_int(dim)
                    if v is None:
                        st.size = 0
                        return False
                    count *= v
                a = min(al, pack)
                off = (off + a - 1) // a * a
                if count <= 4096:
                    for k in range(count):
                        leaves += [(off + k * sz + o, z, kind) for o, z, kind in lv]
                else:
                    st.size = 0
                    return False
                members.append((name, off, sz, count, lv))
                off += sz * count
                align = max(align, a)
        size = (off + align - 1) // align * align
        if st.kind == "union":
            st.size = 0  # unions are compared through their parents only
            return False
        st.size, st.align, st.leaves, st.members = size, align, leaves, members
        return size > 0


def eval_int(e):
    e = e.strip()
    if not e:
        return None
    if not re.fullmatch(r"[0-9xXa-fA-F+\-*/() uUlL]+", e):
        return None
    try:
        v = eval(re.sub(r"(?<=[0-9a-fA-F])[uUlL]+", "", e), {"__builtins__": {}})
        return int(v) if v > 0 else None
    except Exception:
        return None


SKIP = None
KEEP = {"Unicode": "the private copies have no zeroing constructor (lane 9's note: needs a ruling)"}
STORM = re.compile(r"Storm|TSList|TSLink|TSHash|GrowArray|SlotArray|SlotList")
STOP = {"d2", "strc", "struct", "txt", "data", "rec", "record", "info", "the", "unk", "obj", "object", "view"}


def name_tokens(n):
    n = re.sub(r"[0-9A-F]{6,}", " ", n)
    n = re.sub(r"Strc$", "", n)
    parts = re.findall(r"[A-Z]+(?![a-z])|[A-Z]?[a-z]+|[0-9]+", n)
    return {x.lower() for x in parts if x.lower() not in STOP and len(x) > 1}


def member_tokens(st):
    out = set()
    for n, o, z, c, lv in st.members or []:
        if PAD.match(n):
            continue
        m = re.sub(r"^(p+|n|dw|w|b|sz|wsz|a|ab|an|ap|t|f|h|pfn|g|e|u|i|c|ws)(?=[A-Z])", "", n)
        out.add(m.lower())
    return out


def role_score(priv, sh):
    a, b = name_tokens(priv.name), name_tokens(sh.name)
    nt = len(a & b) / max(1, len(a | b))
    ma, mb = member_tokens(priv), member_tokens(sh)
    mt = len(ma & mb) / max(1, len(ma | mb)) if len(ma & mb) >= 3 else 0.0
    return max(nt, mt)


def sources(module=None, files=None):
    hdr, cpp = [], []
    for d, _, fs in os.walk(os.path.join(ROOT, "Source")):
        for f in fs:
            p = os.path.join(d, f)
            r = rel(p)
            if "/gen/" in r:
                continue
            if f.endswith((".h", ".hpp", ".inl")):
                hdr.append(p)
            elif f.endswith((".cpp", ".c")):
                if module and not r.startswith("Source/%s/" % module):
                    continue
                if files and not re.search(files, r):
                    continue
                cpp.append(p)
    return sorted(hdr), sorted(cpp)


def analyse(module=None, files=None):
    hdr, cpp = sources(module, files)
    shared = {}
    for p in hdr:
        for st in collect(p):
            shared.setdefault(st.name, st)
    lay = Layout(shared)
    by_shape = collections.defaultdict(list)
    for st in shared.values():
        if lay.lay(st):
            by_shape[(st.size, tuple(st.leaves))].append(st)
    by_size = collections.defaultdict(list)
    for st in shared.values():
        if st.size:
            by_size[st.size].append(st)
    rows = []
    for p in cpp:
        privs = collect(p)
        local = dict(shared)
        for st in privs:
            local[st.name] = st
        llay = Layout(local)
        for st in privs:
            if not llay.lay(st):
                rows.append(("other", st, None, "layout not computed"))
                continue
            if st.name in KEEP:
                rows.append(("other", st, None, KEEP[st.name]))
                continue
            if st.name in shared:
                sh = shared[st.name]
                if lay.lay(sh) and sh.size == st.size and sh.leaves == st.leaves:
                    rows.append(("exact", st, sh, "same name"))
                else:
                    rows.append(("clash", st, None, "same name as a shared struct, other layout"))
                continue
            if STORM.search(st.name):
                rows.append(("other", st, None, "Storm template instance (one stpl.h)"))
                continue
            if not llay.lay(st):
                rows.append(("other", st, None, "layout not computed"))
                continue
            if st.size <= 8:
                rows.append(("other", st, None, "8 bytes or less"))
                continue
            cands = by_shape.get((st.size, tuple(st.leaves)), [])
            scored = sorted(((role_score(st, c), c) for c in cands), key=lambda x: -x[0])
            good = [c for sc, c in scored if sc >= 0.6]
            if len(good) == 1:
                rows.append(("exact", st, good[0], "role %.2f" % scored[0][0]))
                continue
            if len(good) > 1:
                rows.append(("ambiguous", st, None, ", ".join(c.name for c in good[:6])))
                continue
            if cands:
                rows.append(("layout-only", st, None, "same layout, other role: " + ", ".join(c.name for c in cands[:4])))
                continue
            near = []
            named = [(n, o, z, c) for n, o, z, c, lv in st.members if not PAD.match(n)]
            for sh in by_size.get(st.size, []):
                sl = {(o, z, k) for o, z, k in sh.leaves}
                okall = True
                for n, o, z, c, lv in st.members:
                    if PAD.match(n):
                        continue
                    for k in range(c):
                        for lo, lz, lk in lv:
                            if (o + k * z + lo, lz, lk) not in sl:
                                okall = False
                                break
                        if not okall:
                            break
                    if not okall:
                        break
                if okall and named and role_score(st, sh) >= 0.6:
                    near.append(sh.name)
            if near:
                rows.append(("near", st, None, ", ".join(near[:6])))
            else:
                rows.append(("other", st, None, ""))
    return rows, shared


def member_map(priv, sh):
    """Private member name -> shared member name, when every member maps one to one; else None."""
    shm = {(o, z, c): n for n, o, z, c, lv in sh.members}
    out = {}
    for n, o, z, c, lv in priv.members:
        if (o, z, c) not in shm:
            return None
        out[n] = shm[(o, z, c)]
    if len(set(out.values())) != len(out):
        return None
    return out


def replace_tokens(text, mapping, members):
    """Replace identifiers outside string/char literals. mapping: plain tokens; members: after . or ->."""
    out, i, n = [], 0, len(text)
    tok = re.compile(r"[A-Za-z_]\w*")
    while i < n:
        c = text[i]
        if c == "/" and text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            out.append(text[i:j])
            i = j
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            out.append(text[i:j + 1])
            i = j + 1
            continue
        m = tok.match(text, i)
        if m:
            w = m.group(0)
            prev = "".join(out)[-3:].rstrip()
            if members and w in members and (prev.endswith(".") or prev.endswith("->")):
                out.append(members[w])
            elif w in mapping and not (prev.endswith(".") or prev.endswith("->") or prev.endswith("::")):
                out.append(mapping[w])
            else:
                out.append(w)
            i = m.end()
            continue
        out.append(c)
        i += 1
    return "".join(out)


def header_include(path, user):
    """The #include spelling for the shared header, if the using file can include it."""
    r = rel(path)
    if r.startswith("Source/Include/"):
        return os.path.basename(r)
    mod = r.split("/")[1]
    if user.split("/")[1] == mod and r.count("/") == 2:
        return os.path.basename(r)  # the module's own top-level header
    return None


def build_unit(f, out):
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools/build.py"), "--out", out, "--compile-only",
                        "--files", f], cwd=ROOT, env=ENV, capture_output=True, text=True)
    j = os.path.join(out, "obj", f.replace("/", "_").rsplit(".", 1)[0] + ".json")
    try:
        return json.load(open(j))["status"]
    except Exception:
        return "NO_RESULT"


def apply(rows, out, report):
    byfile = collections.defaultdict(list)
    skip = re.compile(SKIP) if SKIP else None
    for kind, st, sh, why in rows:
        if kind == "exact" and skip and skip.search(st.path):
            report.append("skip %s %s: claimed or held (--skip)" % (st.path, st.name))
        elif kind == "exact":
            mm = member_map(st, sh)
            inc = header_include(os.path.join(ROOT, sh.path), st.path)
            if mm is None:
                report.append("skip %s %s -> %s: members do not map one to one" % (st.path, st.name, sh.name))
            elif inc is None:
                report.append("skip %s %s -> %s: %s is another module's header" % (st.path, st.name, sh.name, sh.path))
            else:
                byfile[st.path].append((st, sh, mm, inc))
    for path, items in sorted(byfile.items()):
        full = os.path.join(ROOT, path)
        orig = open(full, encoding="latin-1").read()
        text = orig
        # Remove definitions, last first (positions refer to the original text).
        incs = []
        for st, sh, mm, inc in sorted(items, key=lambda x: -x[0].start):
            end = st.end
            while end < len(text) and text[end] in " \t":
                end += 1
            if end < len(text) and text[end] == "\n":
                end += 1
            if not re.search(r'#include\s+"%s"' % re.escape(inc), text):
                repl = '#include "%s"\n' % inc if inc not in incs else ""
                incs.append(inc)
            else:
                repl = ""
            text = text[:st.start] + repl + text[end:]
        names = {st.name: sh.name for st, sh, mm, inc in items}
        for st, sh, mm, inc in items:
            text = re.sub(r"(?m)^struct\s+%s\s*;\s*\n" % re.escape(st.name), "", text)
        members = {}
        clash = False
        for st, sh, mm, inc in items:
            for a, b in mm.items():
                if a != b:
                    if a in members and members[a] != b:
                        clash = True
                    members[a] = b
        if clash:
            report.append("skip %s: two copies rename one member name two ways" % path)
            continue
        text = replace_tokens(text, names, {a: b for a, b in members.items() if a != b})
        open(full, "w", encoding="latin-1").write(text)
        st_ = build_unit(path, out)
        what = ", ".join("%s -> %s" % (st.name, sh.name) for st, sh, mm, inc in items)
        if st_ == "EQUAL":
            report.append("replaced %s: %s" % (path, what))
        else:
            open(full, "w", encoding="latin-1").write(orig)
            report.append("put back %s (%s): %s" % (path, st_, what))


def main(argv):
    def opt(name, default=None):
        return argv[argv.index(name) + 1] if name in argv else default
    global SKIP
    module, files = opt("--module"), opt("--files")
    SKIP = opt("--skip")
    out = opt("--out", os.path.join(ROOT, "out"))
    rows, shared = analyse(module, files)
    lines = []
    cnt = collections.Counter(k for k, *_ in rows)
    lines.append("private structs: %d (%s)" % (len(rows), ", ".join("%s %d" % kv for kv in sorted(cnt.items()))))
    for kind in ("exact", "near", "ambiguous", "layout-only", "clash"):
        lines.append("")
        lines.append("[%s]" % kind)
        for k, st, sh, why in rows:
            if k == kind:
                lines.append("  %s  %s (0x%X)  %s%s" % (st.path, st.name, st.size or 0,
                                                      (sh.name + " " + sh.path) if sh else "", ("  " + why) if why else ""))
    if "--apply" in argv:
        rep = []
        apply(rows, out, rep)
        lines.append("")
        lines.append("[apply]")
        lines += ["  " + x for x in rep]
    text = "\n".join(lines) + "\n"
    rp = opt("--report")
    if rp:
        open(rp, "w").write(text)
    sys.stdout.write(text)


if __name__ == "__main__":
    main(sys.argv[1:])
