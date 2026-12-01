#!/bin/bash
# dis.sh file.c func [f1|f2]: my NON_MATCHING compile of func next to the original (aligned, full listing).
# Wraps the drafts toolkit's fx.py, which compiles to its own temp object (try.py no longer writes build/try.o).
ROOT=$(cd "$(dirname "$0")/../.." && pwd); cd "$ROOT"
FULL=1 DRAFTS_ROOT="$ROOT" exec .venv/bin/python -I ~/Developer/outbreak-decomp/tools/drafts/fx.py "$1" "$2" "${3:-f1}"
