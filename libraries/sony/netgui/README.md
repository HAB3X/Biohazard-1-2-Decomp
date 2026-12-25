# Netgui

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **netgui**

**This folder:** Sony's network settings screens and network configuration library (netcnfif).

## How it works

- Sony's network settings screens, and the network configuration library (netcnfif) under them: setting up the network adapter and connection.

Built into the main executable, NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_main/](copy_in_main) | The copy of this library that is built into the main executable | 5 |

## Files here

| File | Game | Functions |
|---|---|---|
| [func_002D9D28.c](func_002D9D28.c) | Both games | `sceNetcnfifInit` |
| [func_002D9D68.c](func_002D9D68.c) | Both games | `sceNetcnfifCreateCallbackThread` |
| [func_002D9E30.c](func_002D9E30.c) | Both games | `sceNetcnfifDeleteCallbackThread` |
| [func_002DA6B0.c](func_002DA6B0.c) | Both games | `sceNetcnfifSetLatestEntry` |
| [func_002DA8F8.c](func_002DA8F8.c) | Both games | `sceNetcnfifAllocWorkarea` |
| [func_002DA9C0.c](func_002DA9C0.c) | Both games | `sceNetcnfifTerm` |
| [func_002DA508_f1.c](func_002DA508_f1.c) | File 1 only | `sceNetcnfifAddEntry` |
| [func_002DA590.c](func_002DA590.c) | Both games | `sceNetcnfifEditEntry` |
| [func_002DA630.c](func_002DA630.c) | Both games | `sceNetcnfifDeleteEntry` |
| [func_002DA838_f1.c](func_002DA838_f1.c) | File 1 only | `sceNetcnfifCheckSpecialProvider` |
| [func_002DA938.c](func_002DA938.c) | Both games | `sceNetcnfifFreeWorkarea` |
| [func_002DAAE8.c](func_002DAAE8.c) | Both games | `sce_callback_function` |
| [func_002DAC08.c](func_002DAC08.c) | Both games | `sce_delete_callback_thread` |
| [func_002DAC60.c](func_002DAC60.c) | Both games | `sceNetcnfifDataInit` |
| [func_002DACD8.c](func_002DACD8.c) | Both games | `sceNetcnfifDataDump` |
| [func_002DAFD0.c](func_002DAFD0.c) | Both games | `sce_delete_sema` |
| [func_002DB028.c](func_002DB028.c) | Both games | `sce_call_rpc` |

Made by `tools/signs.py`.
