# Third-party code and notices

## The HTTPS libraries (`NETHTTP.BIN`)

The game's HTTPS overlay links RSA SSL-C 2.1.0 (with RCOM 1.1.0) and Sony's libhttp. SSL-C is derived from SSLeay and
OpenSSL, so parts of `src/shared/nethttp/` and `include/pes6/https/`, `include/openbn/sslc-2.1.0/` are the original
authors' code or follow it closely. Their copyright notices stay in the files.

This product includes cryptographic software written by Eric Young (eay@cryptsoft.com).
This product includes software developed by the OpenSSL Project for use in the OpenSSL Toolkit
(http://www.openssl.org/).

The licence texts:

- [SSLeay](LICENSES/SSLeay.txt)
- [OpenSSL and SSLeay](LICENSES/OpenSSL-SSLeay.txt)
- [OpenSSL 0.9.2b and 0.9.3a](LICENSES/OpenSSL-0.9.3a.txt)
- [OpenSSL 0.9.5a](LICENSES/OpenSSL-0.9.5a.txt)

Folders that came with their own licence file keep it beside their code (`LICENSE` in a `lib/<name>/` or
`include/<name>/` folder).

## C library headers

`include/newlib/` holds headers of newlib 1.10.0, under their original authors' notices.

## The MD5 in Sony's libhttp

`src/shared/nethttp/lib/openbn/http/httpmd5.c` follows the reference code of RFC 1321 and is derived from the RSA Data
Security, Inc. MD5 Message-Digest Algorithm.
