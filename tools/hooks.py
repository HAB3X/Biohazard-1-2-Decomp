#!/usr/bin/env python3
"""The repository's local git hooks and merge rule. Nothing here leaves this machine: git keeps hooks and its config in
.git/, which is never pushed.

    python3 -I tools/hooks.py --install     # once per clone (every worktree shares it)

It installs:
- pre-merge-commit: a merge commit into hab3x in the main checkout runs tools/checks.py on the merged tree first.
- reference-transaction: a fast-forward of hab3x in the main checkout (tools/land.py lands that way) runs
  tools/checks.py on the new commit, in a throwaway worktree, before git touches the checkout. A fast-forward makes no
  merge commit, so pre-merge-commit never sees it; this hook acts while git writes ORIG_HEAD, the first thing a merge
  does.
- the `generated` merge driver: .gitattributes gives it to the pages the tools write (docs/UNFINISHED.md, ...). When both
  sides changed such a page, the merge keeps the current side's copy instead of stopping on a conflict; the tools then
  write the page again (tools/land.py does it on every landing).
docs/CHECKS.md ("Local hooks") says more. To get past the hooks once: `git -c core.hooksPath=/dev/null merge ...`.
"""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TARGET = "hab3x"
LINKED = (".venv", "orig", "tools/compilers")              # linked into the throwaway worktree, as for an agent's
PASSING = "OUTBREAK_HOOK_RUNNING"                            # set while a hook runs git itself: the inner hooks stand by
SHELL = """#!/bin/sh
# Written by tools/hooks.py --install; docs/CHECKS.md, "Local hooks".
{guard}[ -z "${passing}" ] || exit 0
[ -f tools/hooks.py ] || exit 0
py=python3; [ -x .venv/bin/python ] && py=.venv/bin/python
exec "$py" -I tools/hooks.py {name} "$@"
"""
GUARDS = {
    "pre-merge-commit": "",
    # every ref git writes runs this hook: hand on only a merge's first step
    "reference-transaction": '[ "$1" = prepared ] || exit 0\n'
                             'case "$GIT_REFLOG_ACTION" in merge\\ *) ;; *) exit 0 ;; esac\n',
}
DRIVER = {"merge.generated.name": "keep the current side's copy of a page the tools write (tools/hooks.py)",
          "merge.generated.driver": "true"}


def git(*args, where=ROOT, env=None):
    return subprocess.run(["git", *args], cwd=where, capture_output=True, text=True, env=env)


def on_target(where=ROOT):
    """Whether this checkout has hab3x checked out (only the main checkout can)."""
    return git("symbolic-ref", "-q", "HEAD", where=where).stdout.strip() == f"refs/heads/{TARGET}"


def checks(where):
    """tools/checks.py's exit status and what it said, run in `where` with this Python."""
    r = subprocess.run([sys.executable, "-I", "tools/checks.py"], cwd=where, capture_output=True, text=True)
    return r.returncode, (r.stdout + r.stderr).strip()


def refuse(what, said):
    sys.stderr.write(f"{said[-3000:]}\nhooks: {what} refused: tools/checks.py fails (docs/CHECKS.md, \"Local hooks\")\n")
    return 1


def pre_merge_commit():
    """The merged tree is in the checkout: check it there."""
    if not on_target():
        return 0
    code, said = checks(ROOT)
    return refuse(f"the merge into {TARGET}", said) if code else 0


def merge_target():
    """The commit a `git merge` in progress will fast-forward hab3x to; None when it is no fast-forward (a merge commit
    comes, and pre-merge-commit checks it) or does not move hab3x."""
    words = os.environ.get("GIT_REFLOG_ACTION", "").split()[1:]
    commits = [git("rev-parse", "--verify", "-q", f"{w}^{{commit}}").stdout.strip() for w in words]
    if len(commits) != 1 or not commits[0]:
        return None if len(commits) > 1 else ""
    head = git("rev-parse", "HEAD").stdout.strip()
    if commits[0] == head or git("merge-base", "--is-ancestor", head, commits[0]).returncode:
        return None
    return commits[0]


def reference_transaction(state):
    """At the merge's first step (ORIG_HEAD written, the checkout not yet touched), check the commit a fast-forward of
    hab3x brings, in a throwaway worktree."""
    refs = [line.split()[-1] for line in sys.stdin.read().splitlines() if line.split()]
    if state != "prepared" or "ORIG_HEAD" not in refs or not on_target():
        return 0
    commit = merge_target()
    if commit is None:
        return 0
    if not commit:
        sys.stderr.write(f"hooks: cannot tell which commit this merge brings into {TARGET} "
                         f"({os.environ.get('GIT_REFLOG_ACTION', '')!r}); merge one commit by name\n")
        return 1
    env = {**os.environ, PASSING: "1"}
    with tempfile.TemporaryDirectory(prefix="hooks-check-") as tmp:
        where = Path(tmp) / "tree"
        added = git("worktree", "add", "--detach", "-q", str(where), commit, env=env)
        if added.returncode:
            sys.stderr.write(f"hooks: could not check out {commit[:9]} to check it: {added.stderr.strip()}\n")
            return 1
        try:
            for linked in LINKED:                            # what the checks use that git does not hold
                if (ROOT / linked).exists():
                    (where / linked).symlink_to(ROOT / linked)
            code, said = checks(where)
        finally:
            git("worktree", "remove", "--force", str(where), env=env)
    return refuse(f"the fast-forward of {TARGET} to {commit[:9]}", said) if code else 0


def install():
    hooks = ROOT / git("rev-parse", "--git-path", "hooks").stdout.strip()     # a worktree's are the main checkout's
    hooks.mkdir(exist_ok=True)
    for name, guard in GUARDS.items():
        path = hooks / name
        path.write_text(SHELL.format(guard=guard, passing=PASSING, name=name))
        path.chmod(0o755)
        print(f"hooks: installed {path}")
    for key, value in DRIVER.items():
        if git("config", "--local", key, value).returncode:
            sys.exit(f"hooks: git config {key} failed")
    print("hooks: the `generated` merge driver is set in .git/config")


def main():
    args = sys.argv[1:]
    if args == ["--install"]:
        install()
    elif args == ["pre-merge-commit"]:
        sys.exit(pre_merge_commit())
    elif args[:1] == ["reference-transaction"] and len(args) == 2:
        sys.exit(reference_transaction(args[1]))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
