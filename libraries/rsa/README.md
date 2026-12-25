# Rsa

**You are in:** [start](../README.md) > [libraries](..) > **rsa**

**This folder:** RSA Security: encryption, certificates and secure connections.

## How it works

- RSA Security's code for secure connections: SSL-C (the secure web, derived from SSLeay and OpenSSL) and RCOM (encryption and certificates).
- The game uses it for the HTTPS login and account pages and the DNAS disc check (docs/NETWORK.md).
- Built into NETHTTP, the secure web program.

Built into NETHTTP.BIN, NETDNAS.BIN, the disc check installer (File 2). A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [rcom/](rcom) | RSA's certificates and encryption | 1,277 |
| [sslc/](sslc) | RSA SSL-C: secure connections, derived from SSLeay and OpenSSL | 920 |

Made by `tools/signs.py`.
