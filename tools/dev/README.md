# tools/dev: small helpers for decompiling one function at a time

Run from the repo root. They read your `orig/` and `asm/` (never committed).

| tool | what it does |
|---|---|
| `show.py asm/.../text.s func...` | a function's instructions (`MAXL=n` lines) |
| `difftest.py f1.game --file file.c` | runs a draft and the game's function on the same made-up memory: does it behave alike? A lead, never a match |
| `declperm.py f1.game file.c func` | tries every order of the function's leading declarations; keeps the first match |
| `str.py addr...` / `ostr.py OVL addr...` | C strings at addresses in the main executable / an overlay |

`tools/draft.py f1.game func` gives the m2c first draft (m2c cloned next to the repo).
