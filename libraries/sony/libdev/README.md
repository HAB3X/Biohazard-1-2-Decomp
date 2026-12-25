# Libdev

**You are in:** [start](../../README.md) > [libraries](../..) > [sony](..) > **libdev**

**This folder:** The vector units' debug access.

## How it works

- The vector units' debug access: stopping, starting and checking VU0, VU1 and their feeders (VIF), mostly for developers.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

| File | Game | Functions |
|---|---|---|
| [Dk271AF8.c](Dk271AF8.c) | Both games | `sceDevVu0PutDBit`, `sceDevVu0PutTBit`, `classify_VU0_status`, `sceVuCheckBusy`, `sceDevVu1Sync` and 13 more |
| [Dk271AF8_f2.c](Dk271AF8_f2.c) | File 2 only | `sceDevVu0PutDBit`, `sceDevVu0PutTBit`, `sceDevVif0Pause`, `sceDevVif0Continue`, `sceDevVif0PutFifo` and 3 more |
| [sceDevVif0Continue_f1.c](sceDevVif0Continue_f1.c) | File 1 only | `sceDevVif0Continue` |
| [sceDevVif0Continue_f2.c](sceDevVif0Continue_f2.c) | File 2 only | `sceDevVif0Continue` |
| [sceDevVif0Pause_f1.c](sceDevVif0Pause_f1.c) | File 1 only | `sceDevVif0Pause` |
| [sceDevVif0Pause_f2.c](sceDevVif0Pause_f2.c) | File 2 only | `sceDevVif0Pause` |
| [sceDevVif0PutFifo_f1.c](sceDevVif0PutFifo_f1.c) | File 1 only | `sceDevVif0PutFifo` |
| [sceDevVif0PutFifo_f2.c](sceDevVif0PutFifo_f2.c) | File 2 only | `sceDevVif0PutFifo` |
| [sceDevVif1Continue_f1.c](sceDevVif1Continue_f1.c) | File 1 only | `sceDevVif1Continue` |
| [sceDevVif1Continue_f2.c](sceDevVif1Continue_f2.c) | File 2 only | `sceDevVif1Continue` |
| [sceDevVif1GetFifo.c](sceDevVif1GetFifo.c) | Both games | `sceDevVif1GetFifo` |
| [sceDevVif1Pause_f1.c](sceDevVif1Pause_f1.c) | File 1 only | `sceDevVif1Pause` |
| [sceDevVif1Pause_f2.c](sceDevVif1Pause_f2.c) | File 2 only | `sceDevVif1Pause` |
| [sceDevVif1PutFifo_f1.c](sceDevVif1PutFifo_f1.c) | File 1 only | `sceDevVif1PutFifo` |
| [sceDevVif1PutFifo_f2.c](sceDevVif1PutFifo_f2.c) | File 2 only | `sceDevVif1PutFifo` |
| [sceDevVu0ChkIdle.c](sceDevVu0ChkIdle.c) | Both games | `sceDevVu0ChkIdle` |
| [sceDevVu0Pause.c](sceDevVu0Pause.c) | Both games | `sceDevVu0Pause` |
| [sceDevVu0PutDBit_f1.c](sceDevVu0PutDBit_f1.c) | File 1 only | `sceDevVu0PutDBit` |
| [sceDevVu0PutDBit_f2.c](sceDevVu0PutDBit_f2.c) | File 2 only | `sceDevVu0PutDBit` |
| [sceDevVu0PutTBit_f1.c](sceDevVu0PutTBit_f1.c) | File 1 only | `sceDevVu0PutTBit` |
| [sceDevVu0PutTBit_f2.c](sceDevVu0PutTBit_f2.c) | File 2 only | `sceDevVu0PutTBit` |
| [sceDevVu1GetCnd.c](sceDevVu1GetCnd.c) | Both games | `sceDevVu1GetCnd` |
| [sceDevVu1GetCnd_scan.c](sceDevVu1GetCnd_scan.c) | Both games | `sceDevVu1GetCnd` |
| [sceDevVu1Pause.c](sceDevVu1Pause.c) | Both games | `sceDevVu1Pause` |
| [sceDevVu1PutCnd.c](sceDevVu1PutCnd.c) | Both games | `sceDevVu1PutCnd` |
| [sceDevVu1PutCnd_scan.c](sceDevVu1PutCnd_scan.c) | Both games | `sceDevVu1PutCnd` |

Made by `tools/signs.py`.
