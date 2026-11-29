#!/usr/bin/env python3
"""ldcmp.py base.log new.log: per-module and per-category deltas of tools/linkdebt.py tables."""
import sys, re
def parse(p):
    t = open(p).read().split('\n'); mods = {}; hdr = None; total = None
    for l in t:
        if l.startswith('module'):
            hdr = l.split()[1:]; continue
        if hdr and re.match(r'^[A-Za-z0-9]+\s+\d', l) and not l.startswith('top'):
            parts = l.split(); name = parts[0]; nums = parts[1:]
            mods[name] = int(nums[0])
        elif hdr and not l.strip():
            if mods: break
    for l in t:
        m = re.match(r'^(\w[\w ]*?)\s{2,}(\d[\d,]*)\s*$', l)
    return mods
a, b = parse(sys.argv[1]), parse(sys.argv[2])
tot_a, tot_b = sum(a.values()), sum(b.values())
rise = [(m, a.get(m, 0), b.get(m, 0)) for m in sorted(set(a) | set(b)) if b.get(m, 0) > a.get(m, 0)]
fall = [(m, a.get(m, 0), b.get(m, 0)) for m in sorted(set(a) | set(b)) if b.get(m, 0) < a.get(m, 0)]
print('total %d -> %d' % (tot_a, tot_b))
print('fell: ' + ', '.join('%s %d -> %d' % x for x in fall))
print('rose: ' + (', '.join('%s %d -> %d' % x for x in rise) or 'none'))
