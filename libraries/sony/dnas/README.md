# Dnas

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **dnas**

**This folder:** Sony's online disc check (DNAS).

## How it works

- DNAS, Sony's online disc check: proves the disc is real before the game goes online or installs to the hard disk, and unpacks the protected online update.
- Built into NETDNAS. The game's side is in src/online/disc_check.

Built into NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_insdnas/](copy_in_insdnas) | The copy of this library that is built into the disc check installer (File 2) | 2 |

## Files here

| File | Game | Functions |
|---|---|---|
| [dnas2.c](dnas2.c) | Both games | `DnasErrSub`, `dnas2_EndRequest`, `dnas2_EndCancelledRequest`, `_sce_dnas2_symbol15`, `_sce_dnas2_symbol20` and 12 more |
| [dnas2_api.c](dnas2_api.c) | Both games | `sceDNAS2AuthInstall`, `sceDNAS2AuthDataDownload`, `sceDNAS2AuthDataDownload2`, `func_006C1F38`, `sceDNAS2Shutdown` and 7 more |
| [dnas_extra_tables_f1.c](dnas_extra_tables_f1.c) | File 1 only |  |
| [dnas_extra_tables_f2.c](dnas_extra_tables_f2.c) | File 2 only |  |
| [dnas_glue.c](dnas_glue.c) | Both games | `func_006CD690`, `func_006C9900`, `func_006CB818`, `func_006CB5F8`, `func_00732FA8` and 1 more |
| [dnas_rsa_tables_f1.c](dnas_rsa_tables_f1.c) | File 1 only |  |
| [dnas_rsa_tables_f2.c](dnas_rsa_tables_f2.c) | File 2 only |  |
| [dnasmsg.c](dnasmsg.c) | Both games | `func_006C5388`, `func_006C54D8`, `func_006C5530`, `func_006C55C0` |
| [dnasmsg_parse.c](dnasmsg_parse.c) | Both games | `func_006C6D80`, `func_006C6E50`, `func_006C53E8` |
| [dnasnet.c](dnasnet.c) | Both games | `dnasnet_TimeoutAlarm`, `dnasnet_StartTimeout`, `dnasnet_StopTimeout`, `dnasnet_CreateSema`, `dnasnet_RecvAllSsl` and 4 more |
| [donor_netdnas_f2.c](donor_netdnas_f2.c) | File 2 only | `func_006B4CB8`, `func_006B4CD8` |

Made by `tools/signs.py`.
