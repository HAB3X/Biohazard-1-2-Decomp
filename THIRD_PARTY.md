# Third-party code and notices

## The HTTPS libraries (`NETHTTP.BIN`)

The game's HTTPS overlay links RSA SSL-C 2.1.0 (with RCOM 1.1.0) and Sony's libhttp. SSL-C is derived from SSLeay and
OpenSSL, so parts of `libraries/rsa/`, `include/http/`, `include/nethttp/` and
`include/ssl/` are the original
authors' code or follow it closely. Their copyright notices stay in the files.

Much of this C comes from open-bn's decompilation (MatteoTurri/open-bn, MIT: `LICENSES/borrowed-openbn.txt`). RSA
never released RCOM or SSL-C as source, so open-bn's `ref/rcom-1.1.0` and `ref/sslc-2.1.0` trees are rebuilt from a
binary, not upstream code; only their SSLeay and OpenSSL parts have a public original.

This product includes cryptographic software written by Eric Young (eay@cryptsoft.com).
This product includes software developed by the OpenSSL Project for use in the OpenSSL Toolkit
(http://www.openssl.org/).

The licence texts:

- [SSLeay](LICENSES/SSLeay.txt)
- [OpenSSL and SSLeay](LICENSES/OpenSSL-SSLeay.txt)
- [OpenSSL 0.9.2b and 0.9.3a](LICENSES/OpenSSL-0.9.3a.txt)
- [OpenSSL 0.9.5a](LICENSES/OpenSSL-0.9.5a.txt)

Code that came with its own licence file has it there too, as `LICENSES/borrowed-<where it came from>.txt`.

## zlib

The lobby's PNG pictures are unpacked with zlib 1.1.4's inflate: `libraries/open_source/zlib/` and `include/capcom/zlib.h`.
Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. These are altered versions, rebuilt to match the game, not the
original zlib; the notices stay in the files.

## C library headers

`include/newlib/` holds headers of newlib 1.10.0, under their original authors' notices.

## The MD5 in Sony's libhttp

`libraries/sony/libhttp/httpmd5.c` follows the reference code of RFC 1321 and is derived from the RSA Data
Security, Inc. MD5 Message-Digest Algorithm.

## Notes on File 2's data formats

caprado (the REOF2 project) shared notes on File 2's data formats on 10 December 2026
(https://github.com/caprado/REOF2/issues/9). They are the source of the File 2 enemy type and script opcode leads and
of the difficulty order in `config/enums/` (enemy_type.tsv, script_op.tsv, difficulty.tsv); each family or row that
uses them says "caprado", and each was checked against the disc or our own code before it was used. No text of
the notes is copied here.

## Code from other game decompilations

Functions ported or adapted from other PS2 decompilations keep a `// src:` line naming the donor and its file.
Those under a licence with a notice keep it in `LICENSES/borrowed-<donor>.txt`, among them:

- God Hand's decomp (god-hand-decomp, MIT): `libraries/sony/libkernl/_sceFs_Rcv_Intr.c`
  ([licence](LICENSES/borrowed-godhand.txt)).
- Resident Evil Code: Veronica X's decomp (recvx-decomp, MIT): the sound driver's request macros and SdrSeReq /
  SdrSeChg in `src/engine/sound/sdr.c` ([licence](LICENSES/borrowed-recvx.txt)).
