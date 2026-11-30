#!/usr/bin/env python3
"""Give build/data_plan.json's placeholder function externs their definitions' prototypes.

A file's generated data include declares each function its records point at. Where the plan has no prototype for
one, it writes `extern "C" void __cdecl X(); // 0xVA`. When X is defined in C++, that declaration names another
symbol than the definition (linkdebt: type_disagreement). This tool reads LINK_DEBT.json, and for each such
extern whose definition has a C++ decorated name it can read, writes the definition's prototype instead
(parameters unnamed, so the include adds no names).

It skips a name the unit's own source declares (a second signature would overload it); with --drop-declared it
drops that extern instead, so the include uses the unit's declaration. It only touches a file whose `#include "gen/data/..."` line comes after its last function: then the include's
names stand after every function of the unit and no declaration count moves. Others are listed as skipped.

    python tools/planexterns.py --debt out/ordinary/LINK_DEBT.json [--module M] [--files REGEX] [--apply]

Without --apply it only reports. Build and verify after applying (tools/bulkverify.py, or tools/build.py).
"""
import argparse
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PLAN = os.path.join(ROOT, "build", "data_plan.json")

PRIM = {"X": "void", "H": "int", "I": "unsigned int", "E": "unsigned char", "D": "char", "C": "signed char",
        "F": "short", "G": "unsigned short", "M": "float", "N": "double", "J": "long", "K": "unsigned long",
        "_N": "bool", "_J": "__int64", "_K": "unsigned __int64"}
CALL = {"A": "__cdecl", "G": "__stdcall", "I": "__fastcall"}
EXTERN = re.compile(r'extern "C" void __cdecl (\w+)\(\); (// 0x[0-9A-F]{8})$')


class Unreadable(Exception):
    pass


def prototype(decorated):
    """(name, prototype text) for a free function's MSVC decorated name, or raise Unreadable."""
    m = re.match(r"\?(\w+)@@Y([AGI])(.*)$", decorated)
    if not m:
        raise Unreadable("not a free function")
    name, cc, rest = m.groups()
    pos = [0]
    names = [name]   # name back-references
    types = []       # argument back-references

    def take(n):
        s = rest[pos[0]:pos[0] + n]
        pos[0] += n
        return s

    def peek(n=1):
        return rest[pos[0]:pos[0] + n]

    def struct():
        s = rest[pos[0]:]
        if s[:1].isdigit():
            if s[1:2] != "@":
                raise Unreadable("struct back-reference")
            pos[0] += 2
            return names[int(s[0])]
        mm = re.match(r"(\w+)@@", s)
        if not mm:
            raise Unreadable("qualified or template name")
        pos[0] += len(mm.group(0))
        names.append(mm.group(1))
        return mm.group(1)

    def base():
        c = peek()
        if c in ("U", "V"):
            take(1)
            return struct()
        if c == "W":
            raise Unreadable("enum")
        if peek(2) in PRIM:
            return PRIM[take(2)]
        if c in PRIM:
            return PRIM[take(1)]
        if c in ("P", "Q"):
            return pointer()
        raise Unreadable("type %r" % rest[pos[0]:pos[0] + 4])

    def pointer():
        take(1)
        q = take(1)
        if q == "6":
            raise Unreadable("function pointer")
        if q not in ("A", "B"):
            raise Unreadable("pointer qualifier %r" % q)
        return ("const " if q == "B" else "") + base() + "*"

    def arg():
        c = peek()
        if c.isdigit():
            take(1)
            return types[int(c)]
        if c == "X":
            take(1)
            return "void"
        if c in ("P", "Q"):
            t = pointer()
        elif c in ("U", "V"):
            take(1)
            t = struct()
        else:
            return base()
        types.append(t)
        return t

    ret = arg() if peek() != "X" else (take(1) and "void")
    params = []
    if rest[pos[0]:] == "XZ":
        params = ["void"]
    else:
        while rest[pos[0]:] not in ("@Z", "Z"):
            if pos[0] >= len(rest):
                raise Unreadable("unterminated")
            params.append(arg())
    return name, "%s %s %s(%s);" % (ret, CALL[cc], name, ", ".join(params))


def include_after_last_function(path):
    """True when the unit's generated data include comes after its last function body."""
    try:
        text = open(os.path.join(ROOT, path), encoding="latin-1").read()
    except OSError:
        return False
    inc = [m.start() for m in re.finditer(r'^#include "gen/data/', text, re.M)]
    if not inc:
        return False
    last_body = [m.start() for m in re.finditer(r"^\}", text, re.M)]
    return not last_body or min(inc) > max(last_body)


def declared_in_source(path, name):
    """True when the unit's own source declares `name` as a function at file scope (another signature there would
    make the plan's prototype an overload, and `&name` in the include ambiguous)."""
    try:
        text = open(os.path.join(ROOT, path), encoding="latin-1").read()
    except OSError:
        return True
    return re.search(r"^[A-Za-z_][^\n;{}]*\b%s\s*\([^\n]*\)\s*;" % re.escape(name), text, re.M) is not None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--debt", required=True, help="LINK_DEBT.json from tools/linkdebt.py")
    ap.add_argument("--module", help="only units of this module")
    ap.add_argument("--files", help="only units whose path matches this regular expression")
    ap.add_argument("--drop-declared", action="store_true",
                    help="drop the extern where the unit declares the function itself, so the include uses that")
    ap.add_argument("--apply", action="store_true", help="write build/data_plan.json")
    a = ap.parse_args()

    items = json.load(open(a.debt))["items"]
    want = {}
    for x in items:
        if x["category"] != "type_disagreement" or not x["declared"].startswith("_"):
            continue
        if not (x.get("definition") or "").startswith("?"):
            continue
        if a.module and x["module"] != a.module:
            continue
        if a.files and not re.search(a.files, x["unit"]):
            continue
        want.setdefault(x["unit"], {})[x["declared"][1:]] = (x["definition"], x["refs"])

    raw = open(PLAN, encoding="utf-8").read()
    plan = json.loads(raw)
    changed = skipped = refs = 0
    drop = []
    for unit, names in sorted(want.items()):
        ent = plan["files"].get(unit)
        if not ent:
            continue
        hits = [(i, EXTERN.match(l)) for i, l in enumerate(ent.get("externs") or [])]
        hits = [(i, m) for i, m in hits if m and m.group(1) in names]
        if not hits:
            continue
        if not include_after_last_function(unit):
            print("skip %s: its data include is not after its last function (%d externs)" % (unit, len(hits)))
            skipped += len(hits)
            continue
        for i, m in hits:
            nm, va = m.group(1), m.group(2)
            decorated, n = names[nm]
            try:
                pname, proto = prototype(decorated)
            except Unreadable as e:
                print("skip %s %s: %s (%s)" % (unit, nm, decorated, e))
                skipped += 1
                continue
            if pname != nm:
                skipped += 1
                continue
            if declared_in_source(unit, nm):
                if a.drop_declared:
                    drop.append((unit, i))
                    print("%s: %s dropped (the unit declares it)" % (unit, nm))
                    changed += 1
                    refs += n
                else:
                    print("skip %s %s: the unit declares it itself" % (unit, nm))
                    skipped += 1
                continue
            ent["externs"][i] = "%s %s" % (proto, va)
            print("%s: %s" % (unit, ent["externs"][i]))
            changed += 1
            refs += n
    print("%d externs (%d refs) %s, %d skipped" % (changed, refs, "rewritten" if a.apply else "to rewrite", skipped))
    for unit, i in sorted(drop, reverse=True):
        del plan["files"][unit]["externs"][i]
    if a.apply and changed:
        with open(PLAN, "w", encoding="utf-8") as f:
            f.write(json.dumps(plan, indent=1, ensure_ascii=False) + ("\n" if raw.endswith("\n") else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
