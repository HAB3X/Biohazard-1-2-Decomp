// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5160.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   i2a_ASN1_INTEGER: prints an integer's bytes as hex, with a backslash line break every 35 bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5160.c.
   Words: BIO: SSL-C's stand-in for a file or a network line, so code reads and writes without caring which. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern const char *D_00716A00;

typedef struct bio_st BIO;

extern int BIO_write(BIO *b, char *data, int len);

typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

const char D_0071C1F8[] = "00";

const char D_0071C200[] = "\\\n";

/* Writes a whole number to a data channel as hexadecimal text, 35 bytes to a line with a backslash at each line
   break. Out: the number of characters, or -1 on a failed write.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5160.c func_00BB5160
int i2a_ASN1_INTEGER(BIO *bp, ASN1_STRING *a) {
    unsigned int i;
    int n = 0;
    char buf[2];
    if (a == 0) {
        return 0;
    }
    /* Zero is written as "00". */
    if (a->length == 0) {
        if (BIO_write(bp, D_0071C1F8 /* "00" */, 2) != 2) {
            goto err;
        }
        n = 2;
    } else {
        /* Write each byte as two hexadecimal digits (D_00716A00 is the table of the 16 hexadecimal digits); after every
           35 bytes, a backslash and a line end. */
        for (i = 0; i < a->length; i++) {
            if ((i != 0) && ((i % 35) == 0)) {
                if (BIO_write(bp, D_0071C200 /* "\\\n" */, 2) != 2) {
                    goto err;
                }
                n += 2;
            }
            buf[0] = D_00716A00[(((unsigned char)a->data[i]) >> 4) & 0x0f];
            buf[1] = D_00716A00[((unsigned char)a->data[i]) & 0x0f];
            if (BIO_write(bp, buf, 2) != 2) {
                goto err;
            }
            n += 2;
        }
    }
    return n;
err:
    return -1;
}
