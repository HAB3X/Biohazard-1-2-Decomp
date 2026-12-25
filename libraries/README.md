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
| SSL, TLS, HTTPS | SSL and TLS (its newer name) are the rules for a secure web link: the two sides greet each other, the server shows its certificate, they agree on keys, then every block of data (a record) is scrambled and fingerprinted. HTTPS is web pages sent over such a link. The games use it online, and Sony's DNAS check (the online check that the disc is genuine) uses it too. The library that does it here is RSA's SSL-C |
| handshake, record, alert | the handshake is the opening exchange of an SSL link; a record is one block of data on the link (a 5-byte head with its kind, version and length, then the contents); an alert is a short warning or error message one side sends the other |
| cipher, cipher choice | a way of scrambling data. A cipher choice (cipher suite) is one set of ways the two sides agree on: how to swap keys, how to scramble and how to fingerprint |
| RSA, DSA, Diffie-Hellman | three ways of working with key pairs (a public key anyone may have, a private key only its owner has). RSA can scramble and sign; DSA (the Digital Signature Algorithm) can only sign; Diffie-Hellman lets two sides agree on a shared key in the open |
| DES, triple DES, RC2, RC4 | ways of scrambling data with one shared key. DES works on 8-byte blocks with a 56-bit key; triple DES runs DES three times with up to three keys; RC2 is another 8-byte-block cipher whose key length can be set (40, 64 or 128 bits); RC4 scrambles a byte at a time |
| chaining (CBC) | a way of using a block cipher where each block is mixed with the scrambled block before it, so equal blocks do not look equal |
| MD2, MD5, SHA-1 | ways of working out a fingerprint (hash): MD2 and MD5 give 16 bytes, SHA-1 gives 20 |
| d2i, i2d | SSL-C's names for reading packed items into records ("DER to internal") and writing records back out as packed items ("internal to DER"). They move a read or write position (a pointer to the next byte) past what they handle |
| table of functions (method) | a list of function addresses the library looks up at run time, one list per SSL version or per cipher, so the same code can call the right step for the link in use |
| SSLerr(where, why) | SSL-C's error note: a function number (which step failed) and a reason number, put on the library's error list (X509err and ERR_put_error do the same). The games never read that list, so a player never sees these numbers; this build also leaves out the file name and line |
| DNAS check | Sony's disc and network check: before File 2 goes online, Sony's server checks that the disc is a real one. INSDNAS.BIN (the DNAS installer) carries RSA's crypto library (rsa/rcom/copy_in_insdnas) for it. The player sees only the check's progress |
| algorithm record, key record | in RSA's crypto library: the record for one scrambler in use (its settings, its working memory, its error details), and the record that holds one key |
| descriptor (info type) | in RSA's crypto library: a small fixed record that names one algorithm or one key layout, with the functions that store its settings and give them back. A caller picks a scrambler by handing a descriptor and its settings to an algorithm record |
| block scrambler, block, round, round keys | a block scrambler (DES, triple DES, RC2, RC6) works on fixed-size blocks of bytes (8 bytes for DES). It mixes each block many times over; each pass is a round. Round keys are the numbers worked out from the key before any data, one set per round |
| chaining rule, starting value (feedback mode, IV) | a chaining rule says how one block's result is mixed into the next block (CBC), or that each block stands alone (ECB). The starting value is what the first block is mixed with |
| RSA, public key, private key | RSA scrambles a message (as one big number) by raising it to a power and keeping the remainder after dividing by a huge number, the modulus. The public key is the modulus and one power (the public exponent); the private key holds the other power and the secret prime numbers the modulus was made from. Signatures are checked with the public key |
| power sum (modular power) | the RSA sum: a number raised to a power, keeping only the remainder after dividing by the modulus |
| Montgomery form | a way of storing numbers for a long run of multiplications with remainders: each is kept multiplied by a fixed power of two, so that taking the remainder needs only shifts and additions, not slow division. Numbers go into this form before a power sum and come back out after it |
| window | in a power sum, the power is read a few bits at a time (a window) instead of one bit at a time, with a table of small powers of the number worked out first. That needs fewer multiplications |
| joining the answers (CRT) | with the private key, the power sum is done once for each secret prime, which is faster, and the answers are then joined into one (the Chinese remainder theorem) |
| piece (CMP word) | one of the smaller numbers a big number is kept as, lowest first. In the game's INSDNAS each piece is 64 bits (8 bytes). Some functions in rsa/rcom/copy_in_insdnas are open-bn's copies, written for 32-bit pieces (top bit 31, halves of 16 bits); the game does not build those (each says so) and has its own 64-bit versions |
| error code (BE_, 0x2..) | the crypto library's answers: 0 is success; 0x200 to 0x223 (512 to 547) name a fault, such as BE_ALLOC (0x206, out of memory) or BE_ALGORITHM_NOT_SET (0x203); the CMP big-number code uses 0x100 to 0x10C (256 to 268), such as 0x100 out of memory. include/rcom/bsafe.h lists them all. The inner scrambling steps answer small numbers, which alga.c's ConvertAlgaeError turns into those: 1 cancelled, 2 bad data, 6 wrong input length, 7 wrong modulus length, 9 not supported, 10 output room too small, 11 not set up yet, 12 wrong key length, 13 wrong key, 16 out of memory, 17 the power is 1 |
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
