# Libraries

Code by other companies that the games link. The games' own code is in [src/](../src).

| Folder | Contents |
|---|---|
| [sony/](sony) | PS2 SDK, HTTP library, DNAS, Medius, network settings screens |
| [rsa/](rsa) | SSL-C (from SSLeay and OpenSSL) and RCOM (encryption and certificates) |
| [cri/](cri) | sound and video playback |
| [access/](access) | kana-to-kanji conversion |
| [open_source/](open_source) | newlib, libgcc, zlib |
| [unidentified/](unidentified) | maker unknown |

`not_identified/` holds a company's code without a known library. Notices are in the files and in
[THIRD_PARTY.md](../THIRD_PARTY.md).

## Copies

Several programs link their own copy of a library, in different versions. A copy built into another program than usual
is in `copy_in_main/`, `copy_in_netwk/`, `copy_in_nethttp/`, `copy_in_netdnas/` or `copy_in_insdnas/`.
`rsa/rcom/lent_to_disc_check/` is listed with `NETHTTP.BIN`, and `NETDNAS.BIN` builds from it too.

Files ending in `_f1` or `_f2` are for one game. Files in `copy_in_insdnas/` have no ending but are File 2's.

The other READMEs here are written by `python3 -I tools/signs.py`.

## Words in the comments

General terms are in [docs/GLOSSARY.md](../docs/GLOSSARY.md).

### System

| Word | What it is |
|---|---|
| second processor (IOP) | handles the disc drive, sound, controllers, memory cards and network |
| request (RPC) | a call from the main processor to a driver on the IOP |
| handler, callback | a function that runs on an interrupt or when a job ends |
| lock (semaphore) | lets one thread at a time use something |
| tick, bus clock | 147,456,000 a second; the libraries count time in it |
| data base register (`$gp`) | base address of a program's small data; calls between programs swap it |
| memory map (TLB) | the processor's address translation table |
| debug console | text output on a developer's machine |

### CRI and ACCESS

| Word | What it is |
|---|---|
| pipe (stream joint, SJ) | buffer between two parts: one writes, the next reads |
| unpacker, decoder, player | ADX: decompresses sound, feeds the unpacker, plays one sound |
| error code 0xFF...... | movie errors, shown only on the debug console. Second byte: 0x00 Sofdec player, 0x02 stream splitter (MPS), 0x03 MPEG-2 decoder (M2V). The last two number the check |
| reading, clause, candidate | the typed kana, a unit converted together, a spelling offered for it |
| half-width, full-width | narrow and square forms of Japanese characters |

### SSL and encryption

| Word | What it is |
|---|---|
| handshake, record, alert | the opening exchange; a block of data (5-byte head: kind, version, length); a warning or error |
| cipher choice (cipher suite) | the key exchange, cipher and hash that both sides use |
| scramble, fingerprint | encrypt, hash |
| packed item (BER, DER, ASN.1) | the encoding of certificates and keys |
| d2i, i2d | SSL-C: DER to record, record to DER. Both move the caller's pointer past the item |
| table of functions (method) | one function list per SSL version or cipher |
| SSLerr, X509err, ERR_put_error | add a function and reason number to the error list. The games never read it |
| DES, triple DES, RC2, RC4, RC6 | ciphers. DES and RC2 use 8-byte blocks, RC4 single bytes |
| MD2, MD5, SHA-1 | hashes of 16, 16 and 20 bytes |
| RSA, DSA, Diffie-Hellman | encrypts and signs; only signs; agrees on a shared key |
| chaining rule (CBC, ECB), starting value (IV) | whether each block is mixed with the one before; what the first is mixed with |
| round, round keys | one pass of a block cipher and its part of the key |
| power sum (modular power) | power with the remainder after division by the modulus |
| Montgomery form | number form that makes modular multiplication cheap |
| window | reading the exponent several bits at a time, with a table of small powers |
| joining the answers (CRT) | private-key sum done per prime, then combined |
| piece (CMP word) | one word of a big number, lowest first. 64 bits in `INSDNAS`. Some functions in `rsa/rcom/copy_in_insdnas` are open-bn's 32-bit versions, which the game does not build; each says so |

### RCOM records and errors

| Word | What it is |
|---|---|
| algorithm record, key record | one cipher in use; one key |
| descriptor (info type) | names an algorithm or key layout and has the functions that set and get it |
| BE_ codes, 0x200 to 0x223 | errors, listed in `include/rcom/bsafe.h`. 0 is success |
| 0x100 to 0x10C | errors of the big-number code; 0x100 is out of memory |
| small numbers from the inner steps | `ConvertAlgaeError` in alga.c turns them into BE_ codes: 1 cancelled, 2 bad data, 6 wrong input length, 7 wrong modulus length, 9 not supported, 10 output too small, 11 not set up, 12 wrong key length, 13 wrong key, 16 out of memory, 17 exponent is 1 |
