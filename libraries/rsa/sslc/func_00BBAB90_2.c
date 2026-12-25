// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBAB90_2.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   PEM_read_bio_PrivateKey: reads one PEM private key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAB90.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   PEM: a certificate or key written as plain text, between '-----BEGIN' and '-----END' lines; DER: the plain binary
   layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; BIO: SSL-C's stand-in for a file or
   a network line, so code reads and writes without caring which. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct bio_st BIO;

typedef struct x509_st X509;

extern X509 *d2i_PrivateKey(X509 **a, unsigned char **pp, long length);

extern char D_0071D298[];

/* Reads a text-armoured private key from a data channel. Out: the key, or nothing.
   Name: from SSLeay's source (the free library SSL-C grew out of).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by SSL_CTX_use_PrivateKey_file,
   sceHTTPSInit and 1 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBAB90.c func_00BBAB90
X509 *PEM_read_bio_PrivateKey(BIO *input, X509 **x, int (*cb)()) {
    return (X509 *)PEM_ASN1_read_bio((char *(*)())d2i_PrivateKey, D_0071D298 /* "PRIVATE KEY" */, input, (char **)x,
                                     cb);
}
