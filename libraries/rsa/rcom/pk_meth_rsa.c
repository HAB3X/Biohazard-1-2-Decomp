// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_meth_rsa.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_meth_rsa.c). PK_encode_pkcs1_digest and
   PK_METH_rsa_pkcs1_SSLv23, the method table of RSA with the SSLv23 padding.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_int.h"
#include <string.h>

/* Builds, byte by byte, the small packed wrapper that goes around a fingerprint before it is signed. A fingerprint is a
   short summary of the data, made by a method such as MD5 or SHA-1. The wrapper holds the fingerprint method's
   identifier (its standard code number), then the fingerprint. RSA_sign uses it. Out: 0; 1 when the room is too small.
   @bug: it writes the length through outLen before checking that outLen was given, so a caller that passes none makes
   it write to memory address 0.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_meth_rsa.c PK_encode_pkcs1_digest
int PK_encode_pkcs1_digest(void *outBuf, int *outLen, int maxOutLen, void *algOid, void *digestData, int digestLen) {
    int oidLen;
    int totalLen;
    unsigned char *buf;

    buf = (unsigned char *)outBuf;
    oidLen = strlen(algOid);
    totalLen = (oidLen + 8) + digestLen;
    *outLen = totalLen + 2;
    if (outLen == 0) {
        return 0;
    }
    if (maxOutLen < totalLen + 2) {
        return 1;
    }
    buf[0] = 0x30;
    buf[1] = (unsigned char)totalLen;
    totalLen = totalLen - (digestLen + 4);
    buf[2] = 0x30;
    buf[3] = (unsigned char)totalLen;
    buf[4] = 0x06;
    buf[5] = (unsigned char)oidLen;
    memcpy(buf + 6, algOid, oidLen);
    buf = buf + 6 + oidLen;
    buf[0] = 0x05;
    buf[1] = 0x00;
    buf[2] = 0x04;
    buf[3] = (unsigned char)digestLen;
    memcpy(buf + 4, digestData, digestLen);
    return 0;
}
