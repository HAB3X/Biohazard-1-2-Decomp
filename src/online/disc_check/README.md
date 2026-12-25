# Disc check

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **disc check**

**This folder:** Sony's online disc check: the steps that run and set it up. The rest of it is in libraries/.

## How it works

- Sony's DNAS check: proves the game disc is a real one before the game may go online or install to the hard disk.
- It runs one step a frame and keeps the last error code (0 when there was none).
- The same library unpacks protected data that only a real disc can use, such as the online update patch.
- The library itself is in libraries/sony/dnas. Many of its functions are not named yet.

Built into NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [dnas_connect_f1.c](dnas_connect_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_007437E0` | One step of the DNAS check (Sony's online check that the game disc is a real one, run before the game may go online or install to the hard disk; the player ... |

### [inetdnas_f2.c](inetdnas_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_006AF080` | Answers the last answer of Sony's DNAS library (the disc-check library, which also unpacks the protected online update) that the steps below kept in ... |
| `func_006AF090` | Unpacks one block of protected data (data locked by Sony's DNAS library so only a real disc can use it, such as the online update), one step per call: arg2 and ... |
| `func_006AF1D0` | The same steps as func_006AF090 with two other calls into Sony's DNAS library (func_006C97E8 reads the data, func_006CA128 hands it on; their real names are ... |

### [inetdnas2_f2.c](inetdnas2_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `InetDNAS2ConnectGetError` | Answers the last error code of the DNAS check (Sony's online check that the disc is real), 0 when there was none, 127 (0x7F) when the disc or the server took ... |
| `InetDNAS2ConnectNetStart` | One step of the DNAS check (Sony's online check that the disc is real) before going online: the DNAS step function (func_006AF0B0) with install 0 |
| `InetDNAS2ConnectInstall` | One step of the DNAS check (Sony's online check that the disc is real) before an install to the hard disk: the DNAS step function (func_006AF0B0) with install 1 |
| `func_006AF0B0` | One step of the DNAS check (Sony's online check that the game disc is a real one, run before the game may go online or install to the hard disk; the player ... |

### [installer_steps_f1.c](installer_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `func_00743E10` | Unpacks one block of protected data (data locked by Sony's DNAS library, the disc-check library, so only a real disc can use it), one step per call; the same ... |

Drafts that do not match the game yet: `func_00743F50`.

Made by `tools/signs.py`.
