#!/usr/bin/env python3
"""Lane 15 helper: D2Client's own symbols declared privately in D2Client units.

genheaders.py (lane 12's) handles a module's symbols declared in *other* modules' units and only writes
Source/Include headers; it does not see D2Client/D2ClientFuncs.h, the module's own prototype header. This does
the same three steps for D2Client's own symbols, reusing genheaders' parsers:

  - a private copy whose address a header the unit includes already declares: the copy goes; if the header line
    differs from the definition, the header line takes the definition's text;
  - a private copy with no header line: the definition's text is appended to D2ClientFuncs.h, the copy goes
    (only in units that include D2ClientFuncs.h);
  - left out with a reason: static/inline/member definitions, duplicates, types the header can't see, another name.

  python ownheaders.py --units-re REGEX [--exclude FILE] [--apply] [--units-out FILE]
"""
import argparse, collections, os, re, sys
sys.path.insert(0, os.path.join(os.getcwd(), 'tools'))
import genheaders as G

ap = argparse.ArgumentParser()
ap.add_argument('--units-re', required=True)
ap.add_argument('--exclude')
ap.add_argument('--apply', action='store_true')
ap.add_argument('--units-out')
ap.add_argument('--plan')
ap.add_argument('--no-header-fix', action='store_true', help='leave a copy whose header line disagrees')
a = ap.parse_args()

M = 'D2Client'
FUNCS = 'Source/D2Client/D2ClientFuncs.h'
CLIENTH = 'Source/D2Client/D2Client.h'
rx = re.compile(a.units_re)
srcs = G.sources(); hdrs = G.headers()
types = G.Types(hdrs, srcs)
ex_va, ex_unit, ex_pair = set(), set(), set()
if a.exclude and os.path.exists(a.exclude):
    for l in open(a.exclude):
        l = l.split('#')[0].split()
        if len(l) == 1:
            (ex_va if l[0].lower().startswith('0x') else ex_unit).add(l[0].lower() if l[0].lower().startswith('0x') else l[0])
        elif len(l) >= 2:
            ex_pair.add((l[0], l[1].lower()))

defs = collections.defaultdict(list)
for f in srcs:
    if G.module_of(f) != M:
        continue
    for va, name, sig, c, why in G.function_defs(f):
        defs[va.lower()].append((f, name, sig, c, why, 'func'))
    for va, name, decl, c, why in G.data_defs(f):
        defs[va.lower()].append((f, name, decl, c, why, 'data'))

texts = {}
def cur(f):
    if f not in texts:
        texts[f] = G.read(f)
    return texts[f]

inc_re = re.compile(r'^\s*#include\s+"([^"]+)"', re.M)
hdr_by_base = {}
for h in hdrs:
    hdr_by_base.setdefault(os.path.basename(h).lower(), h)

def includes_closure(unit):
    seen, order, stack = set(), [], [unit]
    while stack:
        f = stack.pop(0)
        for b in inc_re.findall(G.read(f)):
            # same directory first, then the module dir, then Source/Include
            cand = [os.path.normpath(os.path.join(os.path.dirname(f), b)).replace(os.sep, '/'),
                    'Source/%s/%s' % (G.module_of(unit), b), 'Source/Include/' + b]
            h = next((c for c in cand if os.path.exists(c)), None) or hdr_by_base.get(os.path.basename(b).lower())
            if h and h not in seen:
                seen.add(h); order.append(h); stack.append(h)
    return order

# header lines by address (any header)
hlines = collections.defaultdict(list)    # va -> [(header, line)]
for h in hdrs:
    for i, l in enumerate(G.read(h).split('\n')):
        m = G.VA_TAIL.search(l.rstrip('\r'))
        if not m:
            continue
        code = l.rstrip('\r')[:m.start()].rstrip()
        if code.endswith(';') and code and not code[0].isspace():
            hlines[m.group(1).lower()].append((h, l.rstrip('\r')))

units = [u for u in srcs if G.module_of(u) == M and rx.search(u) and u not in ex_unit]
plan_drop = []          # (unit, line, va)
plan_fix = {}           # (header, oldline) -> newline
plan_add = {}           # va -> text
report = []
for u in units:
    t = cur(u)
    clos = includes_closure(u)
    has_funcs = FUNCS in clos
    for i, l in enumerate(t.split('\n')):
        l = l.rstrip('\r')
        m = G.VA_TAIL.search(l)
        if not m:
            continue
        code = l[:m.start()].rstrip()
        if not code.endswith(';') or not code or code[0].isspace():
            continue
        va = m.group(1).lower()
        if va not in defs or va in ex_va or (u, va) in ex_pair:
            continue
        ds = defs[va]
        if u in [d[0] for d in ds]:
            continue          # the definition's own unit (forward prototype)
        dn, kind = G.declared_name(code)
        if kind == 'def':
            continue
        name = ds[0][1]
        if dn != name:
            report.append((u, va, dn, 'named otherwise (definition %s)' % name)); continue
        if len({d[0] for d in ds}) > 1:
            report.append((u, va, dn, 'defined in %d files' % len({d[0] for d in ds}))); continue
        f, name, decl, c, why, k = ds[0]
        if why:
            report.append((u, va, dn, why)); continue
        if code.startswith('static') or ' static ' in code:
            report.append((u, va, dn, 'static copy')); continue
        text = ('extern "C" ' if c else '') + ('extern ' if k == 'data' else '') + decl + ';'
        new = text + ' // ' + G.va_fmt(va)
        seen_h = [(h, hl) for h, hl in hlines.get(va, []) if h in clos]
        if seen_h:
            h, hl = seen_h[-1]
            hn = G.declared_name(hl[:G.VA_TAIL.search(hl).start()])[0]
            if hn != name:
                report.append((u, va, dn, 'header %s names it %s' % (os.path.basename(h), hn))); continue
            if hl.strip() != new.strip():
                if a.no_header_fix:
                    report.append((u, va, dn, 'header %s disagrees (left)' % h)); continue
                if h.startswith('Source/') and G.module_of(h) not in (M, 'Include'):
                    report.append((u, va, dn, 'header %s of another module disagrees' % h)); continue
                fwd, inc, prob = G.needs(decl, name, types)
                if prob or inc:
                    report.append((u, va, dn, 'header fix needs %s' % (prob or inc))); continue
                plan_fix[(h, hl)] = (new, fwd)
            plan_drop.append((u, l, va))
            report.append((u, va, dn, 'drop (in %s%s)' % (os.path.basename(h), '' if hl.strip() == new.strip() else ', header line corrected')))
            continue
        if not has_funcs:
            report.append((u, va, dn, 'unit does not include D2ClientFuncs.h')); continue
        fwd, inc, prob = G.needs(decl, name, types)
        if prob:
            # a type defined in D2Client.h is visible to D2ClientFuncs.h
            words = [w for w in G.type_words(decl, name) if types.kind.get(w) and CLIENTH not in types.where[w]
                     and not types.shared_header(w)]
            if 'defined only in' in prob and not words:
                prob = None
        if prob:
            report.append((u, va, dn, prob)); continue
        if inc:
            inc = {i for i in inc if i not in ('D2Client.h',)}
            if inc:
                report.append((u, va, dn, 'needs %s' % ', '.join(sorted(inc)))); continue
        plan_add[va] = (new, fwd)
        plan_drop.append((u, l, va))
        report.append((u, va, dn, 'drop, added to D2ClientFuncs.h'))

for r in report:
    print('%-44s %s %-44s %s' % r)
c = collections.Counter(r[3].split(' (')[0].split(',')[0] for r in report)
print(dict(c))
print('drop %d copies in %d units; fix %d header lines; add %d lines to D2ClientFuncs.h' %
      (len(plan_drop), len({u for u, _, _ in plan_drop}), len(plan_fix), len(plan_add)))
if a.plan:
    import json
    json.dump({'drop': [[u, va, G.declared_name(l[:G.VA_TAIL.search(l).start()])[0]] for u, l, va in plan_drop],
               'add': sorted(plan_add), 'fix': [[h, o, n] for (h, o), (n, _) in plan_fix.items()]}, open(a.plan, 'w'), indent=0)
if not a.apply:
    sys.exit(0)

changed = set()
for (h, hl), (new, fwd) in plan_fix.items():
    t = cur(h)
    known = set(re.findall(r'^\s*(?:typedef\s+)?(?:struct|union|class)\s+(\w+)\s*[;{:]', t[:t.find(hl)], re.M))
    if h != FUNCS:
        known |= set(re.findall(r'^\s*(?:typedef\s+)?(?:struct|union|class)\s+(\w+)\s*[;{:]', cur(CLIENTH), re.M))
    nl = '\r\n' if '\r\n' in t else '\n'
    pre = ''.join('%s %s;%s' % (k, w, nl) for k, w in sorted(fwd, key=lambda x: x[1]) if w not in known)
    texts[h] = t.replace(hl, pre + new, 1); changed.add(h)
if plan_add:
    t = cur(FUNCS)
    nl = '\r\n' if '\r\n' in t else '\n'
    known = set(re.findall(r'^\s*(?:typedef\s+)?(?:struct|union|class)\s+(\w+)\s*[;{:]', t + cur(CLIENTH), re.M))
    fwds = sorted({fw for _, (n, ff) in plan_add.items() for fw in ff if fw[1] not in known}, key=lambda x: x[1])
    body = ''.join('%s%s' % (n, nl) for va, (n, _) in sorted(plan_add.items(), key=lambda r: int(r[0], 16)))
    if not t.endswith(nl):
        t += nl
    t += ''.join('%s %s;%s' % (k, w, nl) for k, w in fwds) + body
    texts[FUNCS] = t; changed.add(FUNCS)
for u, l, va in plan_drop:
    t = cur(u)
    nl = '\r\n' if l + '\r\n' in t else '\n'
    i = t.find(l + nl)
    if i < 0:
        continue
    t = t[:i] + t[i + len(l + nl):]
    if t[:i].endswith(nl + nl) and t.startswith(nl, i):
        t = t[:i] + t[i + len(nl):]
    texts[u] = t; changed.add(u)
for f in sorted(changed):
    G.write(f, texts[f])
print('wrote %d files' % len(changed))
if a.units_out:
    hb = {h for h in changed if h.endswith('.h')}
    out = {f for f in changed if not f.endswith('.h')}
    if hb:
        for f in srcs:
            if set(includes_closure(f)) & hb:
                out.add(f)
    open(a.units_out, 'w').write(','.join(sorted(out)) + '\n')
    print('%d units to rebuild' % len(out))
