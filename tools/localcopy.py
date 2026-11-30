#!/usr/bin/env python3
"""Turn local copies of functions another file defines into declarations, in bulk.

  python tools/localcopy.py --debt out/ordinary/LINK_DEBT.json [--module M] [--files REGEX] [--skip REGEX]
                            [--out DIR] [--dry-run]

tools/linkdebt.py lists as local_copy each call a unit makes through its own copy of a function another file
defines (the build leaves the copy out of the link; a `// build: symbol` line marks it). For each such copy this
tool replaces the copy's body with a semicolon, so the definition becomes the declaration it stands for: the
signature stays as it was (so the names it declares stay in place), `static` and `inline` go from it, and the
`// build: symbol` line above it goes. Compiler-generated helpers (names starting with `??_`) are left.

Each changed unit is built (tools/build.py --files); a unit that does not compile or whose code changes is put
back, so a copy the compiler needed to inline stays. The report lists what was replaced and what was put back.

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


def opt(argv, name, default=None):
    return argv[argv.index(name) + 1] if name in argv else default


def plain_name(mangled):
    m = re.match(r"^\?([A-Za-z_]\w*)@@", mangled)
    if m:
        return m.group(1)
    m = re.match(r"^[_@]([A-Za-z_]\w*?)(?:@\d+)?$", mangled)
    return m.group(1) if m else None


def match_brace(t, i):
    d, j, n = 0, i, len(t)
    while j < n:
        c = t[j]
        if c == "/" and t.startswith("//", j):
            j = t.find("\n", j)
            if j < 0:
                return -1
            continue
        if c == "/" and t.startswith("/*", j):
            j = t.find("*/", j + 2)
            if j < 0:
                return -1
            j += 2
            continue
        if c in "\"'":
            k = j + 1
            while k < n and t[k] != c:
                k += 2 if t[k] == "\\" else 1
            j = k + 1
            continue
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
            if d == 0:
                return j
        j += 1
    return -1


def find_definition(text, name):
    """(start of the signature line, index of '{', index of the closing '}') of the file-scope definition of name."""
    for m in re.finditer(r"(?m)^[^\n;{}#/]*\b%s\s*\(" % re.escape(name), text):
        start = m.start()
        # The signature runs to the first '{' or ';' after the parameter list.
        j = m.end() - 1
        depth = 0
        while j < len(text):
            if text[j] == "(":
                depth += 1
            elif text[j] == ")":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        k = j + 1
        while k < len(text) and text[k] in " \t\r\n":
            k += 1
        tail = text[j + 1:k]
        if k < len(text) and text[k] == "{":
            line_start = text.rfind("\n", 0, start) + 1
            if text[line_start:start].strip():
                continue
            e = match_brace(text, k)
            if e < 0:
                return None
            return start, j + 1, k, e
        # also accept "throw()" or "const" between ) and {
        m2 = re.match(r"\s*(throw\(\s*\)|const)?\s*\{", text[j + 1:])
        if m2:
            k = j + 1 + m2.end() - 1
            e = match_brace(text, k)
            return (start, j + 1 + m2.start(1) if m2.group(1) else j + 1, k, e) if e > 0 else None
    return None


def convert(text, name):
    d = find_definition(text, name)
    if not d:
        return None
    start, sig_end, brace, close = d
    sig = text[start:sig_end]
    if re.search(r"\b%s\s*::" % re.escape(name), sig) or "::" in sig.split("(")[0]:
        return None
    sig2 = re.sub(r"^\s*((static|inline|__inline|__forceinline)\s+)+", "", sig)
    after = close + 1
    # Keep a trailing comment on the closing line out of the declaration.
    decl = sig2.rstrip() + ";"
    # Remove the build-symbol marker directly above, if any.
    before = text[:start]
    lines = before.split("\n")
    if len(lines) >= 2 and re.match(r"^\s*//\s*build:\s*symbol\b", lines[-2]):
        before = "\n".join(lines[:-2] + [lines[-1]])
    return before + decl + text[after:]


def build_unit(f, out):
    subprocess.run([sys.executable, os.path.join(ROOT, "tools/build.py"), "--out", out, "--compile-only",
                    "--files", f], cwd=ROOT, env=ENV, capture_output=True, text=True)
    j = os.path.join(out, "obj", f.replace("/", "_").rsplit(".", 1)[0] + ".json")
    try:
        return json.load(open(j))["status"]
    except Exception:
        return "NO_RESULT"


def main(argv):
    debt = json.load(open(opt(argv, "--debt", os.path.join(ROOT, "out/ordinary/LINK_DEBT.json"))))
    module, files, skip = opt(argv, "--module"), opt(argv, "--files"), opt(argv, "--skip")
    out = opt(argv, "--out", os.path.join(ROOT, "out"))
    byfile = collections.defaultdict(set)
    for it in debt["items"]:
        if it["category"] != "local_copy":
            continue
        u = it["unit"]
        if module and it["module"] != module:
            continue
        if files and not re.search(files, u):
            continue
        if skip and re.search(skip, u):
            continue
        if (it.get("declared") or "").startswith("??_"):
            continue
        n = plain_name(it.get("declared") or "")
        if n:
            byfile[u].add(n)
    report = []
    for u, names in sorted(byfile.items()):
        full = os.path.join(ROOT, u)
        try:
            orig = open(full, encoding="latin-1").read()
        except OSError:
            continue
        text, done = orig, []
        for n in sorted(names):
            t2 = convert(text, n)
            if t2 is None:
                report.append("no body %s %s" % (u, n))
                continue
            text = t2
            done.append(n)
        if not done:
            continue
        if "--dry-run" in argv:
            report.append("would replace %s: %s" % (u, ", ".join(done)))
            continue
        open(full, "w", encoding="latin-1").write(text)
        st = build_unit(u, out)
        if st == "EQUAL":
            report.append("replaced %s: %s" % (u, ", ".join(done)))
            continue
        # Put back, then try the copies one at a time.
        open(full, "w", encoding="latin-1").write(orig)
        text, kept = orig, []
        if len(done) > 1:
            for n in done:
                t2 = convert(text, n)
                if t2 is None:
                    continue
                open(full, "w", encoding="latin-1").write(t2)
                if build_unit(u, out) == "EQUAL":
                    text = t2
                    kept.append(n)
                else:
                    open(full, "w", encoding="latin-1").write(text)
        if kept:
            report.append("replaced %s: %s" % (u, ", ".join(kept)))
        put = [n for n in done if n not in kept]
        if put:
            report.append("put back %s (%s): %s" % (u, st, ", ".join(put)))
    rp = opt(argv, "--report")
    txt = "\n".join(report) + "\n"
    if rp:
        open(rp, "w").write(txt)
    sys.stdout.write(txt)


if __name__ == "__main__":
    main(sys.argv[1:])
