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
| `func_006AF080` | Gives the last library answer the steps below kept (D_0024B50C; below 0 is an error) |
| `func_006AF090` | Unpacks one block of protected data, one step per call: arg2 and arg3 are the library's two buffers (for the update: the patch work and the data received), ... |
| `func_006AF1D0` | The same steps as func_006AF090 with two other library calls (func_006C97E8, func_006CA128) |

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
| `func_00743E10` | Handles one block of protected data, one step per call: arg2 and arg3 are the library's two buffers, limit the most bytes allowed |

Drafts that do not match the game yet: `func_00743F50`.

Made by `tools/signs.py`.
