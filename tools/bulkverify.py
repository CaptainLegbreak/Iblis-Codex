#!/usr/bin/env python3
"""Apply a tool's change to a clean worktree, keep what the full build leaves equal, and commit it.

  python tools/bulkverify.py --cmd "python tools/bulkrename.py --module D2Client --apply-only" \\
      [--base origin/main] [--branch lane12/bulk-rename-d2client] [--message TEXT] [--report FILE] [-j N]
      [--no-checkout] [--max-rounds 8]

Run it from the root of a worktree with no changes of its own (tools/setup.py done there).

1. Unless --no-checkout, the worktree is put on --base (detached), and --branch is created there.
2. --cmd runs in the worktree root (a shell command line). Whatever it changes is the candidate.
3. The full build runs (tools/build.py). Every unit that comes out NOT_ALL_EQUAL or COMPILE_ERROR is reverted:
   its own file goes back to --base if the change touched it; if it did not, the changed headers it includes
   (directly or through other headers) go back instead, since one of them is why it changed. Then the build runs
   again, until it is clean or --max-rounds is reached.
4. A clean build must also say that Game.exe matches the original and that every function was placed; then the
   tree is VERIFIED, the result is committed (--message, with the report's summary), and the report (--report,
   default out/ordinary/BULKVERIFY.txt) lists the kept files, the reverted files and, for each unit that caused a
   revert, its status and first error or unequal functions.

Exit status: 0 when VERIFIED and committed (or nothing was left to commit), 1 otherwise.
"""
import json, os, re, subprocess, sys

ROOT = os.getcwd()
ENV = dict(os.environ, WINEDEBUG="-all"); ENV.pop("TMPDIR", None)
HDR = (".h", ".hpp", ".inl", ".inc")


def opt(a, name, default=None):
    return a[a.index(name) + 1] if name in a else default


def git(*args, check=True):
    r = subprocess.run(["git"] + list(args), cwd=ROOT, capture_output=True, text=True)
    if check and r.returncode:
        sys.exit("git %s failed: %s" % (" ".join(args), r.stderr.strip()))
    return r.stdout


def changed_files():
    out = git("status", "--porcelain", "-uall", "--", "Source", "build", "tools", "docs")
    return sorted(l[3:].split(" -> ")[-1] for l in out.splitlines() if l.strip())


def record(u):
    p = os.path.join(ROOT, "out", "obj", u.replace("/", "_").rsplit(".", 1)[0] + ".json")
    try:
        return json.load(open(p))
    except (OSError, ValueError):
        return {}


def why(u):
    r = record(u); st = r.get("status", "?")
    if st == "COMPILE_ERROR":
        e = [l.strip() for l in r.get("output", "").split("\n") if ": error" in l]
        return "%s: %s" % (st, re.sub(r"^.*?\\Source\\", lambda m: "Source\\", e[0])[:200] if e else "?")
    fs = [f.get("va", "?") for f in r.get("functions", []) if isinstance(f, dict) and not f.get("equal", True)]
    return "%s: %s" % (st, " ".join(fs[:8]) + (" ..." if len(fs) > 8 else ""))


def full_build(jobs):
    r = subprocess.run([sys.executable, "tools/build.py", "-j", jobs], cwd=ROOT, env=ENV, capture_output=True,
                       text=True)
    out = r.stdout + r.stderr
    bad = sorted(set(re.findall(r"^\s+(\S+): (?:NOT_ALL_EQUAL|COMPILE_ERROR|MISSING_GEN)", out, re.M)))
    ok = (r.returncode == 0 and not bad and "matches the original" in out and " 0 not all equal" in out
          and re.search(r"placed (\d+) of \1 verified", out) is not None)
    m = re.search(r"borrowed code [0-9,]+ B in (\d+) functions", out)
    if m and int(m.group(1)) > int(os.environ.get("BORROW_MAX", "9")):
        ok = False
    return ok, bad, out


_index = None


def header_index():
    global _index
    if _index is None:
        _index = {}
        for d, _, fs in os.walk(os.path.join(ROOT, "Source")):
            for f in fs:
                if f.lower().endswith(HDR):
                    _index.setdefault(f.lower(), []).append(os.path.relpath(os.path.join(d, f), ROOT))
    return _index


_inc_memo = {}


def includes(path, seen=None):
    """Headers a file includes, directly or through other headers (by file name, as the build's /I paths do)."""
    if seen is None:
        if path not in _inc_memo:
            _inc_memo[path] = includes(path, set())
        return _inc_memo[path]
    try:
        text = open(os.path.join(ROOT, path), encoding="latin-1").read()
    except OSError:
        return seen
    for name in re.findall(r'^\s*#\s*include\s*"([^"]+)"', text, re.M):
        for h in header_index().get(os.path.basename(name).lower(), []):
            if h not in seen:
                seen.add(h); includes(h, seen)
    return seen


def revert(paths, base):
    for p in paths:
        if subprocess.run(["git", "cat-file", "-e", "%s:%s" % (base, p)], cwd=ROOT).returncode == 0:
            git("checkout", base, "--", p)
        else:
            try:
                os.remove(os.path.join(ROOT, p))
            except OSError:
                pass


def tree_hash():
    import tempfile
    tmp = os.path.join(tempfile.gettempdir(), "bulkverify-index-%d" % os.getpid())
    env = dict(os.environ, GIT_INDEX_FILE=tmp)
    try:
        subprocess.run(["git", "add", "-A"], cwd=ROOT, env=env, capture_output=True)
        return subprocess.run(["git", "write-tree"], cwd=ROOT, env=env, capture_output=True, text=True).stdout.strip()
    finally:
        try:
            os.remove(tmp)
        except OSError:
            pass


def main():
    a = sys.argv[1:]
    if "-h" in a or "--help" in a or "--cmd" not in a:
        print(__doc__); return 0
    cmd = opt(a, "--cmd"); base = opt(a, "--base", "origin/main"); branch = opt(a, "--branch")
    jobs = opt(a, "-j", str(os.cpu_count() or 2)); rounds = int(opt(a, "--max-rounds", "8"))
    report = opt(a, "--report", os.path.join("out", "ordinary", "BULKVERIFY.txt"))
    base = git("rev-parse", "--verify", base + "^{commit}").strip()
    if changed_files():
        sys.exit("the worktree has changes of its own; start from a clean one")
    if "--no-checkout" not in a:
        git("checkout", "-q", "--detach", base)
        if branch:
            git("checkout", "-q", "-b", branch)
    print("applying: %s" % cmd, flush=True)
    r = subprocess.run(cmd, shell=True, cwd=ROOT, env=ENV)
    if r.returncode:
        sys.exit("the command failed (exit %d)" % r.returncode)
    applied = changed_files()
    print("changed %d files" % len(applied), flush=True)
    if not applied:
        print("nothing to verify"); return 0
    reverted = {}                                   # file -> the unit and reason that sent it back
    ok = False

    def send_back(bad):
        now = set(changed_files())
        # a changed header that an unchanged unit flips with goes back first, alone: the changed units that include
        # it may only have flipped with it, and get their own chance in the next round
        hdr = {}
        for u in bad:
            if u not in now:
                for h in sorted(h for h in includes(u) if h in now):
                    hdr.setdefault(h, []).append("%s %s" % (u, why(u)))
        if hdr:
            for h, ws in hdr.items():
                reverted.setdefault(h, []).extend(ws[:3] + (["... %d more units" % (len(ws) - 3)] if len(ws) > 3 else []))
            revert(sorted(hdr), base)
            return
        for u in bad:
            w = why(u)
            targets = [u] if u in now else sorted(h for h in includes(u) if h in now)
            if not targets:
                sys.exit("%s is unequal but nothing it includes was changed (%s); main itself is not clean?" % (u, w))
            for t in targets:
                reverted.setdefault(t, []).append("%s %s" % (u, w))
            revert(targets, base)

    # quick rounds first: only the changed units and the units that include a changed header
    units = [u["file"] for u in json.load(open(os.path.join(ROOT, "build", "units.json")))["units"]]
    for n in range(1, rounds + 1):
        now = set(changed_files())
        hs = set(f for f in now if f.lower().endswith(HDR))
        todo = sorted(u for u in units if u in now or (hs and includes(u) & hs))
        if not todo:
            break
        r = subprocess.run([sys.executable, "tools/build.py", "-j", jobs, "--files", ",".join(todo)], cwd=ROOT,
                           env=ENV, capture_output=True, text=True)
        bad = sorted(set(re.findall(r"^\s+(\S+): (?:NOT_ALL_EQUAL|COMPILE_ERROR|MISSING_GEN)", r.stdout, re.M)))
        print("quick round %d: %d units built, %d unequal" % (n, len(todo), len(bad)), flush=True)
        if not bad:
            break
        send_back(bad)
    for n in range(1, rounds + 1):
        if not changed_files():
            break
        ok, bad, out = full_build(jobs)
        print("round %d: %s, %d units unequal" % (n, "clean" if ok else "not clean", len(bad)), flush=True)
        if ok:
            break
        if not bad:
            sys.exit("the build failed without naming a unit:\n" + out[-3000:])
        send_back(bad)
        if not changed_files():
            print("everything reverted"); break
    kept = changed_files()
    if not kept:
        ok = True                                   # everything went back: nothing to commit, the tree is base's
    tree = tree_hash() if ok else ""
    os.makedirs(os.path.dirname(os.path.join(ROOT, report)), exist_ok=True)
    with open(os.path.join(ROOT, report), "w") as w:
        w.write("bulkverify on %s: %s\ncommand: %s\n" % (base[:9], "VERIFIED tree " + tree if ok else "NOT VERIFIED", cmd))
        w.write("kept %d of %d changed files; reverted %d\n\nkept:\n" % (len(kept), len(applied), len(reverted)))
        for f in kept:
            w.write("  %s\n" % f)
        w.write("\nreverted (file: the unit that changed, and how):\n")
        for f in sorted(reverted):
            for why_ in reverted[f]:
                w.write("  %s: %s\n" % (f, why_))
    print("report %s" % report)
    if not ok:
        print("NOT VERIFIED after %d rounds" % rounds); return 1
    print("VERIFIED tree %s" % tree)
    if kept:
        git("add", "-A", "--", *kept)
        msg = opt(a, "--message", "bulkverify: %s" % cmd)
        msg += "\n\nbulkverify: kept %d of %d changed files, reverted %d (%s); VERIFIED tree %s" % (
            len(kept), len(applied), len(reverted), report, tree)
        tail = opt(a, "--trailer")
        if tail:
            msg += "\n\n" + tail.replace("\\n", "\n")
        git("commit", "-q", "-m", msg)
        print("committed %s" % git("rev-parse", "--short", "HEAD").strip())
    return 0


if __name__ == "__main__":
    sys.exit(main())
