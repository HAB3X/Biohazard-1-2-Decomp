# English translation

The English patch for the Japanese games is by REfan988 and Silent Hell (map names by Fothsid):
[SilentHeII/Outbreak-Translation](https://github.com/SilentHeII/Outbreak-Translation), GPL-3.0. The files here are for
v2.1.

Patch your own image with DeltaPatcher, or:

```sh
xdelta3 -d -s "<original>.iso" "File 2.xdelta" "<english>.iso"
```

## What it changes

All edits are in place, so the disc layout stays the same.

| | File 1 | File 2 |
|---|---|---|
| main | 6,179 bytes of text | 9,844 bytes of text |
| demo | 6,576 bytes of text | 339 bytes of text |
| game | 553 bytes of text, 1 instruction | 1 instruction |
| netwk | 9,368 bytes of text | 9,567 bytes of text |
| other files | `IOP/MODULES/DNAS280.IMG` (DNAS skip), `NETBIO00.DAT` | `NETBIO00.DAT` |

The instruction is at 0x6A7924 in File 1 and 0x6B70F8 in File 2: `addiu a0, s2, 8` becomes `addiu a0, s2, 40`.

## Building it

Put the patched image in `orig/<ELF>/english/` and run:

```sh
python configure.py f1 f2
python -I tools/build.py f1en f2en
```

The targets are `f1en` and `f2en`, each with `main`, `demo`, `game` and `netwk`. Their hashes are in
`config/<ELF>/english.sha1`. They compile the same C with `-DENGLISH`.

The patch and its text are not in this repository. Ask Silent Hell before publishing anything that depends on them.
