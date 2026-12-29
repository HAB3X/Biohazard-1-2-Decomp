// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxenc_3_f2.c */
/* CRI ADX encoder: its filter entries and the key text.
   Words used here: a scrambled sound needs its key text to unpack, a guard against copying.
   The words these comments use are explained in libraries/README.md. */
#include "cri/string_2.h"
#include "cri/adxenc.h"

extern IirFilt adxsje_iirflt_obj[16];

int ADXKEY_GenerateKey(const char *str, int len, unsigned short *k0, unsigned short *k1, unsigned short *k2);

/* Clears all 16 rebuild workers.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c iirflt_init
void iirflt_init(void) {
    memset(adxsje_iirflt_obj, 0, sizeof(adxsje_iirflt_obj));
}

/* Frees a rebuild worker by clearing it.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c iirflt_destroy
void iirflt_destroy(IirFilt *entry) {
    if (entry != 0) {
        entry->used = 0;
        memset(entry, 0, sizeof(IirFilt));
    }
}

/* Sets the key a packer scrambles its sound with, made from a text.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/adxenc.c ADXSJE_SetExtString
void ADXSJE_SetExtString(AdxEnc *e, const char *text) {
    unsigned short a, b, c;

    ADXKEY_GenerateKey(text, strlen(text), &a, &b, &c);
    e->key = a;
    e->km = b;
    e->ka = c;
}
