# Libraries: other companies' code

The games were built with this code, but nobody at Capcom wrote it for them. You can ignore it to work on the games:
their own code is in [src/](../src).

Folders go by company, then by library.

| Folder | What it is |
|---|---|
| [sony/](sony) | Sony: the PlayStation 2 libraries, its web pages library (libhttp), the disc check (DNAS), Medius, the network settings screens and configuration library |
| [rsa/](rsa) | RSA Security: SSL-C (secure connections, derived from SSLeay and OpenSSL) and RCOM (encryption and certificates) |
| [cri/](cri) | CRI: sound and video playback |
| [access/](access) | ACCESS: turning typed kana into kanji |
| [open_source/](open_source) | Free software: the C library (newlib), the compiler's helpers (libgcc), zlib |
| [unidentified/](unidentified) | Library functions whose maker is not known |

A file is filed by what it holds: its function names, then its opening comment and what it includes. A folder called
`not_identified/` holds a company's code whose library nobody has worked out. A name like `func_002B5F98` says nothing yet.

## Words used in these comments

The comments in this folder try to use everyday words. These are the ones that could not be avoided. The console's
parts (IOP, DMA, VU0, VU1, GS and so on) are in [docs/GLOSSARY.md](../docs/GLOSSARY.md).

| Word | What it is |
|---|---|
| second processor (IOP) | the console's smaller chip that looks after the disc drive, sound, controllers, memory cards and network. The game's main chip has to ask it for all of those |
| request (RPC) | a message from the main chip asking the second processor to do something, and the answer that comes back |
| driver, module | a small program that runs on the second processor and looks after one device, such as the disc drive |
| interrupt | a signal from a piece of hardware ("I have finished", "time is up") that breaks in on whatever the game is doing, for a moment |
| handler, callback | a function that is set to run when something happens: when an interrupt arrives, or when a job is finished |
| switching interrupts off | holding those signals back for a few steps that must not be broken into; they are switched back on straight after |
| thread | one of several jobs the program runs side by side, taking turns |
| lock (semaphore) | a marker only one thread can hold at a time. A thread that wants it waits until the holder lets go, so two jobs never use the same thing at once |
| counter | a stopwatch the program can start, stop and read |
| alarm | a stopwatch that runs a function once when its time is up |
| tick, bus clock | the console's basic beat, 147,456,000 a second. Times inside the libraries are counted in these |
| cache | the processor's private fast copy of some memory. It has to be written out, or thrown away, when hardware reads or writes that memory directly |
| data base register ($gp) | a value each part of the program needs in place to find its own data. Code that calls from one part into another swaps it and puts it back |
| heap | the pool of memory the program hands out piece by piece and takes back |
| buffer | a block of memory used to hold data on its way somewhere |
| socket, connection | an open line to a device or to another computer |
| debug console, debugging link | a developer's screen and cable. Text sent there is never seen by a player |
| kernel, system call | the console's own built-in program, and a request made to it |
| memory map (TLB) | the processor's table of which addresses lead to real memory |
| header | the short labelled part at the start of a file, a picture or a web message that describes what follows |
| certificate | a signed file that proves a web server is who it says it is |
| big number | a whole number too large for the processor, kept as a row of smaller numbers. Encryption uses them |
| hash, checksum, fingerprint | a short number worked out from a lot of data, used to check the data or to look it up quickly |

## Copies in several programs

Several programs carry their own copy of a library, from a different version of it. The usual program's files are in the
library's folder. A copy built into another program is in a folder named `copy_in_` and that program's name on the disc:
`copy_in_main/` (the main executable), `copy_in_netwk/`, `copy_in_nethttp/`, `copy_in_netdnas/` or `copy_in_insdnas/`. So
`rsa/rcom/copy_in_netdnas/` is the disc check's own copy of RCOM.

`rsa/rcom/lent_to_disc_check/` is neither: RCOM files listed with the secure web program, from which the disc check
also builds.

A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.
The files in a `copy_in_insdnas/` folder have no suffix, but only File 2 has that program.

The authors' notices are in the files and in [THIRD_PARTY.md](../THIRD_PARTY.md).

The other pages here are made by `python -I tools/signs.py`.
