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
| address, pointer | the place in memory where something is kept; a pointer is a value that holds such a place |
| bit, byte, nibble | a bit is one on-off value; a byte is 8 bits (one small number, 0 to 255); a nibble is half a byte (4 bits) |
| 16-bit, 32-bit, 64-bit | how many bits a number takes: 16 bits hold 0 to 65,535, 32 bits about 4 thousand million |
| hexadecimal (0x..) | numbers written in base 16, as programmers do; 0x10 is 16, 0xFF is 255 |
| list node, free chain | a list node is one link of a chain of records, each pointing at the next; a free chain is the chain of unused ones |
| hash table, slot | a table that is looked up by a short number worked out from the thing sought; a slot is one place in it |
| record (handle, object, context) | a block of memory that holds everything about one thing in use, such as one open file or one sound |
| entry point | the address where a program or a function starts |
| pipe (stream joint, SJ) | CRI's holder for data on its way from one part to another: one part puts data in, the next takes it out |
| unpacker, decoder, player | in CRI's sound library: the part that turns packed sound into plain sound values, the part that feeds it, and the whole that plays one sound |
| sound value (sample), sampling rate | one measurement of the sound wave, and how many of them make a second |
| reading, clause, candidate | in the typing engine: the kana typed for a word; one unit of a sentence that is converted together; one of the kanji spellings offered for it |
| half-width, full-width | Japanese text has narrow forms of letters and kana (half-width) and square ones (full-width) |
| Shift-JIS, JIS | the two usual ways of numbering Japanese characters; Shift-JIS uses one byte for Latin letters and two for kana and kanji |
| packed item (BER, DER, ASN.1) | the standard layout certificates and keys are stored in: a tree of items, each with a kind number, a length and contents |
| scramble, unscramble (encrypt, decrypt) | turning data into a form only the key holder can read, and back |
| error code (0xFF......) | CRI's movie libraries report a fault as one number starting 0xFF, sent to the error function and shown only on the debug console. The next byte names the part: 0x00, the movie player (Sofdec, SFD_ functions); 0x02, the stream splitter (MPS); 0x03, the MPEG-2 picture decoder (M2V). The last two bytes number the check inside that part, in the order CRI wrote them. No player ever sees these |
| match: note | a note for programmers on why a line is spelled oddly: only that spelling rebuilds the game's exact machine code |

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
