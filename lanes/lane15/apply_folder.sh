#!/bin/bash
# apply_folder.sh <unit-regex> <workdir> : reset Source to HEAD, apply genheaders (other modules) + ownheaders (D2Client) with <workdir>/exclude.extra
set -e
cd ${REPO:-/home/claude/Iblis-Codex}
RE="$1"; W="$2"; mkdir -p $W; touch $W/exclude.extra
git checkout -q -- Source
python3 - "$RE" "$W/exclude.txt" "$W/exclude.extra" <<'PY'
import sys,re,glob
rx=re.compile(sys.argv[1])
srcs=sorted(set(p for e in ('cpp','c','CPP','C') for p in glob.glob('Source/**/*.'+e,recursive=True)))
with open(sys.argv[2],'w') as f:
    for s in srcs:
        if not rx.search(s): f.write(s+'\n')
    f.write(open(sys.argv[3]).read())
    import subprocess
    f.write(subprocess.run(['python3','/home/claude/scripts/above_includes.py'],capture_output=True,text=True).stdout)
PY
: > $W/units.all
for M in $(ls Source | grep -v Include | grep -v '^D2Client$'); do
  python3 tools/genheaders.py --module $M --exclude $W/exclude.txt --plan $W/$M.plan.json > $W/$M.dry.log 2>&1 || { echo "ERR dry $M"; continue; }
  ONLY=$(python3 -c "import json;print(','.join(s['va'] for s in json.load(open('$W/$M.plan.json')) if s['units']))")
  [ -z "$ONLY" ] && continue
  python3 tools/genheaders.py --module $M --exclude $W/exclude.txt --only $ONLY --apply --plan $W/$M.plan.json --units-out $W/$M.units > $W/$M.apply.log 2>&1 || echo "ERR apply $M"
  echo "$M: $(tail -3 $W/$M.apply.log | head -1)"
  cat $W/$M.units | tr ',' '\n' >> $W/units.all
done
# headers of other modules than D2Client/Include are not ours: put them back
git diff --name-only -- Source | grep -v -E '^Source/(D2Client|Include)/' | xargs -r git checkout -q --
python3 /home/claude/scripts/ownheaders.py --units-re "$RE" --exclude $W/exclude.txt --apply --plan $W/own.plan.json --units-out $W/own.units > $W/own.apply.log 2>&1
tail -3 $W/own.apply.log
tr ',' '\n' < $W/own.units >> $W/units.all
sort -u $W/units.all | grep . | paste -sd, > $W/units.csv
echo "units to build: $(tr ',' '\n' < $W/units.csv | wc -l)"
git diff --stat | tail -1
