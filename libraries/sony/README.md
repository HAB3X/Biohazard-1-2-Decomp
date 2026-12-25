# Sony

**You are in:** [start](../README.md) > [libraries](..) > **sony**

**This folder:** Sony: the PlayStation 2 libraries and online services.

## How it works

- Sony's PlayStation 2 libraries: the kernel, the disc drive, controllers, memory cards, graphics, DMA, the vector units, USB keyboards, and the online parts (web pages, DNAS, network settings, Medius).
- Most ask the second processor (IOP) to do the work, by a request (RPC) to a driver running there.
- The game's side of each is in src/engine and src/online. The words are in the word list in libraries/README.md.

Built into the main executable, NETWK.BIN, NETHTTP.BIN, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [dnas/](dnas) | Sony's online disc check (DNAS) | 55 |
| [libcdvd/](libcdvd) | The disc drive | 35 |
| [libdbc/](libdbc) | Controller ports | 26 |
| [libdev/](libdev) | The vector units' debug access | 50 |
| [libdma/](libdma) | Moving data by DMA | 32 |
| [libgraph/](libgraph) | The graphics synthesiser | 23 |
| [libhttp/](libhttp) | Sony's web pages library (HTTP) | 181 |
| [libipu/](libipu) | The image processing unit | 7 |
| [libkernl/](libkernl) | The PlayStation 2 kernel: threads, interrupts, modules, files | 297 |
| [libmc/](libmc) | Memory cards | 9 |
| [libmc2/](libmc2) | Memory cards, the second library, with its file system | 163 |
| [libmpeg/](libmpeg) | Sony's MPEG video | 115 |
| [libnetcnfif/](libnetcnfif) |  | 38 |
| [libpad2/](libpad2) | Controllers, the second library | 12 |
| [libscf/](libscf) | The console's own settings: language, clock | 15 |
| [libusbkb/](libusbkb) | USB keyboards | 31 |
| [libvib/](libvib) | Controller vibration | 1 |
| [libvu0/](libvu0) | Vector maths on the vector unit | 68 |
| [loadfile/](loadfile) | Loading modules | 2 |
| [medius/](medius) | Sony's online game library | 1 |
| [netgui/](netgui) | Sony's network settings screens and network configuration library (netcnfif) | 22 |
| [not_identified/](not_identified) | Sony code whose library nobody has worked out | 78 |

## Files here

| File | Game | Functions |
|---|---|---|
| [sdk_runtime_tables_f1.c](sdk_runtime_tables_f1.c) | File 1 only |  |
| [sdk_runtime_tables_f2.c](sdk_runtime_tables_f2.c) | File 2 only |  |

Made by `tools/signs.py`.
