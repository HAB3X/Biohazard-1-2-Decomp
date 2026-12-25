// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8978_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_REVOKED_cmp: orders revoked certificates by serial number.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/sn_cmp.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   revocation list (CRL): a signed list of certificates withdrawn before they ran out. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    const char *serialNumber, *revocationDate;
} X509_REVOKED;

extern int ASN1_STRING_cmp(const char *, const char *);

/* Compares two withdrawn-certificate entries by serial number, for sorting.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BE1A28.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/sn_cmp.c sn_cmp
int X509_REVOKED_cmp(X509_REVOKED **ap, X509_REVOKED **bp) {
    return ASN1_STRING_cmp((*ap)->serialNumber, (*bp)->serialNumber);
}
