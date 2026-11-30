#!/usr/bin/env python3
"""Give each duplicated global one definition, in bulk.

  python tools/dupdata.py --debt out/ordinary/LINK_DEBT.json [--files REGEX] [--skip REGEX] [--out DIR] [--dry-run]

tools/linkdebt.py lists as duplicate_data each global a unit defines while another file defines it too (most often
two `static` copies at the same address). For each pair whose two definitions have the same type, the defining
file's definition (the one the link keeps) loses `static`, and the unit's copy becomes `extern <type> <name>;` with
its address comment. Both units are built (tools/build.py --files); a pair whose units do not compile or change is
put back. Pairs whose types differ, or whose lines are not plain one-line definitions, are listed.

Standard library only.
"""
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENV = dict(os.environ)
ENV.pop("TMPDIR", None)
ENV.setdefault("WINEDEBUG", "-all")
LINE = r"^(?P<static>static\s+)?(?P<type>(?:const\s+|unsigned\s+|signed\s+|struct\s+)*[A-Za-z_]\w*(?:\s*\*+)?)\s*(?P<name>%s)(?P<dims>(?:\[[^\]]*\])*)\s*;(?P<tail>\s*//.*)?$"


def opt(argv, name, default=None):
    return argv[argv.index(name) + 1] if name in argv else default


def build(f, out):
    subprocess.run([sys.executable, os.path.join(ROOT, "tools/build.py"), "--out", out, "--compile-only", "--files", f],
                   cwd=ROOT, env=ENV, capture_output=True, text=True)
    j = os.path.join(out, "obj", f.replace("/", "_").rsplit(".", 1)[0] + ".json")
    try:
        return json.load(open(j))["status"]
    except Exception:
        return "NO_RESULT"


def find(lines, name):
    rx = re.compile(LINE % re.escape(name))
    hits = [(i, rx.match(l)) for i, l in enumerate(lines) if rx.match(l)]
    return hits


def norm(t):
    return re.sub(r"\s+", "", t)


def main(argv):
    debt = json.load(open(opt(argv, "--debt", os.path.join(ROOT, "out/ordinary/LINK_DEBT.json"))))
    files, skip, out = opt(argv, "--files"), opt(argv, "--skip"), opt(argv, "--out", os.path.join(ROOT, "out"))
    report, seen = [], set()
    for it in debt["items"]:
        if it["category"] != "duplicate_data" or not it.get("defining_file"):
            continue
        u, d = it["unit"], it["defining_file"]
        if u == d or (files and not re.search(files, u)) or (skip and (re.search(skip, u) or re.search(skip, d))):
            continue
        name = re.sub(r"^[?_]", "", it["declared"]).split("@")[0]
        if (u, name) in seen:
            continue
        seen.add((u, name))
        U = open(os.path.join(ROOT, u), encoding="latin-1").read().split("\n")
        D = open(os.path.join(ROOT, d), encoding="latin-1").read().split("\n")
        hu, hd = find(U, name), find(D, name)
        if len(hu) != 1 or len(hd) != 1:
            report.append("left %s %s: %d/%d plain definitions" % (u, name, len(hu), len(hd)))
            continue
        (iu, mu), (idd, md) = hu[0], hd[0]
        if norm(mu.group("type") + mu.group("dims")) != norm(md.group("type") + md.group("dims")):
            report.append("left %s %s: types differ (%s / %s in %s)" % (u, name, mu.group("type") + mu.group("dims"),
                                                                       md.group("type") + md.group("dims"), d))
            continue
        if "--dry-run" in argv:
            report.append("would %s %s <- %s" % (u, name, d))
            continue
        U0, D0 = list(U), list(D)
        U[iu] = "extern %s %s%s;%s" % (mu.group("type"), name, mu.group("dims"), mu.group("tail") or "")
        if md.group("static"):
            D[idd] = D[idd].replace(md.group("static"), "", 1)
        open(os.path.join(ROOT, u), "w", encoding="latin-1").write("\n".join(U))
        open(os.path.join(ROOT, d), "w", encoding="latin-1").write("\n".join(D))
        su = build(u, out)
        sd = build(d, out) if su == "EQUAL" else "-"
        if su == "EQUAL" and sd == "EQUAL":
            report.append("one definition %s: %s (extern in %s)" % (d, name, u))
        else:
            open(os.path.join(ROOT, u), "w", encoding="latin-1").write("\n".join(U0))
            open(os.path.join(ROOT, d), "w", encoding="latin-1").write("\n".join(D0))
            report.append("put back %s %s (%s / %s)" % (u, name, su, sd))
    txt = "\n".join(report) + "\n"
    if opt(argv, "--report"):
        open(opt(argv, "--report"), "w").write(txt)
    sys.stdout.write(txt)


if __name__ == "__main__":
    main(sys.argv[1:])
