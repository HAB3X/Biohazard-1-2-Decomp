// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB3090_f1.c */
/* netdnas (File 1): decodes one block of base64 text, skipping leading white space and trailing line ends. Returns the
   number of bytes written (three for every four characters, padding included), or -1 for bad input. RCOM 1.1.0, the
   crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3090.c.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese; the USA release also has it. */
#include "ssl/netdnas_sslc.h"

/* What each character 0 to 127 is, as in func_006E3330: 0xE0 a space; (value | 0x13) == 0xF3 a mark that is not
   data. */
extern unsigned char D_00756058[128];

/* Turns a block of base-64 text back into bytes, four characters to three bytes, skipping spaces in front and line ends
   behind. Out: the number of bytes, or -1 on bad text.
   @bug: it reads the first character even when the text's length is 0 or less. SSL-C's EVP_DecodeBlock: the disc
   check's list of names it shares with the secure web program (netdnas.lib.txt) gives EVP_DecodeBlock this address.
   That list already holds the name, so the C keeps the address name.
   Runs during the DNAS check.
   Games: File 1 only.
   Versions: Japanese; the USA release also has it. */
// src: PES6 src/overlays/https/func_00BB3090.c func_00BB3090
int func_006E3558(unsigned char *t, unsigned char *f, int n) {
    int i;
    int ret = 0;
    int a;
    int b;
    int c;
    int d;
    unsigned long l;
    while ((D_00756058[(*f) & 0x7f] == 0xE0) && (n > 0)) {
        f++;
        n--;
    }

    while ((n > 3) && ((D_00756058[f[n - 1] & 0x7f] | 0x13) == 0xF3)) {
        n--;
    }

    if ((n % 4) != 0) {
        return -1;
    }
    for (i = 0; i < n; i += 4) {
        a = D_00756058[(*(f++)) & 0x7f];
        b = D_00756058[(*(f++)) & 0x7f];
        c = D_00756058[(*(f++)) & 0x7f];
        d = D_00756058[(*(f++)) & 0x7f];
        if ((((a & 0x80) || (b & 0x80)) || (c & 0x80)) || (d & 0x80)) {
            return -1;
        }
        l = (((((unsigned long)a) << 18L) | (((unsigned long)b) << 12L)) | (((unsigned long)c) << 6L)) |
            ((unsigned long)d);
        *(t++) = ((unsigned char)(l >> 16L)) & 0xff;
        *(t++) = ((unsigned char)(l >> 8L)) & 0xff;
        *(t++) = ((unsigned char)l) & 0xff;
        ret += 3;
    }

    return ret;
}
