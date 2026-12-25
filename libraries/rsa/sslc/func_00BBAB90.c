// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBAB90.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   PEM_read_bio_X509: reads one PEM certificate.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAB90.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   PEM: a certificate or key written as plain text, between '-----BEGIN' and '-----END' lines; DER: the plain binary
   layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; BIO: SSL-C's stand-in for a file or
   a network line, so code reads and writes without caring which. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct bio_st BIO;

typedef struct x509_st X509;

extern X509 *d2i_X509(X509 **a, unsigned char **pp, long length);

extern char D_0071D278[];

/* Reads a text-armoured certificate ("-----BEGIN CERTIFICATE-----") from a data channel. Out: the certificate, or
   nothing.
   Name: from SSLeay's source (the free library SSL-C grew out of).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_load_cert_file, sceHTTPSInit
   and 1 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBAB90.c func_00BBAB90
X509 *PEM_read_bio_X509(BIO *input, X509 **x, int (*cb)()) {
    return (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_X509, D_0071D278 /* "CERTIFICATE" */, input, (char **)x, cb);
}
