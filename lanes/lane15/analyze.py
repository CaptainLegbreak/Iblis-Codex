#!/usr/bin/env python3
"""analyze.py <workdir> <buildlog>: map failing units of a build to the symbols lane 15 moved; append exclusions."""
import json, glob, os, re, sys, collections
W, LOG = sys.argv[1], sys.argv[2]
os.chdir(os.environ.get('REPO','/home/claude/Iblis-Codex'))
names = collections.defaultdict(set)      # name -> vas
edited = set()
for p in glob.glob(W + '/*.plan.json'):
    if p.endswith('own.plan.json'):
        d = json.load(open(p))
        for u, va, n in d['drop']:
            names[n].add(va.lower()); edited.add(u)
        continue
    for s in json.load(open(p)):
        if s['units']:
            names[s['name']].add(s['va'].lower()); edited.update(s['units'])
# names added to D2ClientFuncs.h appear in own.plan's drops too
status = {}
for l in open(LOG):
    m = re.match(r'\s+(Source/\S+): (\w+)', l)
    if m:
        status[m.group(1)] = m.group(2)
res = {}
for u in status:
    base = re.sub(r'[^A-Za-z0-9_.-]', '_', os.path.splitext(u)[0])
    p = 'out/obj/' + base + '.json'
    if os.path.exists(p):
        res[u] = json.load(open(p))
new_ex, unresolved = set(), []
for u, st in sorted(status.items()):
    out = res.get(u, {}).get('output', '')
    hit = set()
    if st == 'COMPILE_ERROR':
        for l in out.split('\n'):
            if 'error' not in l:
                continue
            for w in re.findall(r"[A-Za-z_]\w*", l):
                if w in names:
                    hit |= names[w]
        if hit:
            new_ex |= hit
            print('%-50s %s -> exclude %s' % (u, st, ' '.join(sorted(hit))))
            continue
    if u in edited:
        gh = [s['va'].lower() for p in glob.glob(W + '/*.plan.json') if not p.endswith('own.plan.json')
              for s in json.load(open(p)) if u in s['units']]
        if gh:
            for va in gh:
                new_ex.add('%s %s' % (u, va))
            print('%-50s %s -> exclude its %d other-module copies' % (u, st, len(gh)))
        else:
            new_ex.add(u)
            print('%-50s %s -> exclude unit' % (u, st))
    else:
        unresolved.append((u, st, [l.strip()[:200] for l in out.split('\n') if 'error' in l][:3]))
for u, st, e in unresolved:
    print('UNRESOLVED %s %s %s' % (u, st, e))
with open(W + '/exclude.extra', 'a') as f:
    for x in sorted(new_ex):
        f.write(x + '\n')
print('%d new exclusions, %d unresolved' % (len(new_ex), len(unresolved)))
