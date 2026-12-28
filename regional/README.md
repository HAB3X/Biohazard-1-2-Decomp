# regional: code that only the US and PAL discs have

The US and PAL discs hold code with no Japanese counterpart: another lobby client, other network libraries, a later
memory card library and extra screens. The Japanese builds do not use this folder.

- A name ending in `_us`, `_pal` or `_west` (both), with `_f1` or `_f2`, says which discs a file is for.
- `config/regional/<disc>.csv` lists each function, table and label with its place on that disc and its source.
- `tools/region_only.py` compiles a source as that disc's build does, links it at the listed places and compares it with
  the disc. A function counts only when every byte is the disc's (docs/BYTEMATCH.md).

Where it comes from: zm2283145's fork, with this project's names for the functions, data and releases. Checked against
the owner's discs on 29 Dec 2026: 494 functions on US File 1 v1.01, 519 on v2.00, 165 on PAL File 1, 609 on US File 2 and
698 on PAL File 2 give the disc's bytes. `python -I tools/region_only.py` names the listed ones that do not; read those as
from zm2283145 and not confirmed here.
