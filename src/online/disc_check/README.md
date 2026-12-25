# Disc check

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **disc check**

**This folder:** Sony's online disc check: the steps that run and set it up. The rest of it is in libraries/.

Built into NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [dnas_connect_f1.c](dnas_connect_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_007437E0` | One step of the DNAS check: answers 1 when it passed, -1 once it has failed and cleaned up, 0 while it goes on |

### [inetdnas_f2.c](inetdnas_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006AF080` | The last result of the steps below |
| `func_006AF090` | One step per call: sets up with func_006C97A0, gets the data with func_006CF888 into arg3 and arg2 (refused when longer than `limit`), hands it to ... |
| `func_006AF1D0` | The same steps with func_006C97E8 and func_006CA128 |

### [inetdnas2_f2.c](inetdnas2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `InetDNAS2ConnectGetError` | Answers the last error code of the check, 0 when there was none (0x7F when the disc or the server took too long) |
| `InetDNAS2ConnectNetStart` | One step of the check before going online (func_006AF0B0 with install 0) |
| `InetDNAS2ConnectInstall` | One step of the check before an install to the hard disk (func_006AF0B0 with install 1) |
| `func_006AF0B0` | One step of the DNAS check: answers 1 when it passed, -1 once it has failed and cleaned up, 0 while it goes on |

### [installer_steps_f1.c](installer_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00743E10` | One step per call: sets up with func_00734650, gets the data with func_0073A738 into arg3 and arg2 (refused when longer than `limit`), hands it to ... |

Drafts that do not match the game yet: `func_00743F50`.

Made by `tools/signs.py`.
