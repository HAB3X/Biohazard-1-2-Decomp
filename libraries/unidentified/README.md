# Unidentified

**You are in:** [start](../README.md) > [libraries](..) > **unidentified**

**This folder:** Library functions whose maker is not known.

## How it works

- Library functions whose maker is not known yet, filed by the program they are built into (copy_in_netdnas, copy_in_insdnas).
- Each moves to its company's folder once someone finds where it comes from.

Built into the main executable, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [copy_in_insdnas/](copy_in_insdnas) | The copy of this library that is built into the disc check installer (File 2) | 1 |
| [copy_in_netdnas/](copy_in_netdnas) | The copy of this library that is built into NETDNAS.BIN | 4 |

## Files here

| File | Game | Functions |
|---|---|---|
| [003b66c0.c](003b66c0.c) | Both games | `_SetTLBEntry` |
| [func_00BCF860.c](func_00BCF860.c) | Both games | `func_001A8BA0` |
| [func_00CEFEB0.c](func_00CEFEB0.c) | Both games | `func_001A83F0` |
| [func_002B6A00_f2.c](func_002B6A00_f2.c) | File 2 only | `func_001828C0` |
| [func_002B6318_f2.c](func_002B6318_f2.c) | File 2 only | `func_001821A8` |
| [func_002B6448_f2.c](func_002B6448_f2.c) | File 2 only | `func_001822D0` |
| [func_002BB188_f1.c](func_002BB188_f1.c) | File 1 only | `read_libmc2_cluster_from_bulk_cache_or_scaled_backend` |
| [func_002BB188_f2.c](func_002BB188_f2.c) | File 2 only | `func_00187250` |
| [func_002BB358_f2.c](func_002BB358_f2.c) | File 2 only | `func_00187418` |
| [func_002BB520_f1.c](func_002BB520_f1.c) | File 1 only | `SyncDma` |
| [func_0017E600.c](func_0017E600.c) | Both games | `release_models_and_motion_caches` |
| [func_0017E600_1_f1.c](func_0017E600_1_f1.c) | File 1 only | `release_global_character_additional_and_scene_motion_stores_candidate` |
| [nh9_a_f2.c](nh9_a_f2.c) | File 2 only | `SdrGetStateSend` |
| [scriptBase_4.c](scriptBase_4.c) | Both games | `merge_flush_func_003D7590`, `merge_flush_func_003D75C0`, `merge_flush_func_003D75E0`, `ScriptAlloc`, `merge_flush_func_003D76D0` and 31 more |

Made by `tools/signs.py`.
