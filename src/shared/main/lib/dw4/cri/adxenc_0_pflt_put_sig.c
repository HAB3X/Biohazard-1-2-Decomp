// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

typedef struct IirFilt {
    signed char used;   /* 0x00 */
    char rsv1;          /* 0x01 */
    short rsv2;         /* 0x02 */
    short k0;           /* 0x04 */
    short k1;           /* 0x06 */
    short d0;           /* 0x08 */
    short d1;           /* 0x0a */
} IirFilt;

typedef struct PredictFilt {
    char used;                  /* 0x00 */
    char rsv1;                  /* 0x01 */
    short rsv2;                 /* 0x02 */
    short k0;                   /* 0x04 */
    short k1;                   /* 0x06 */
    short d0;                   /* 0x08 */
    short d1;                   /* 0x0a */
    short d0_0;                 /* 0x0c */
    short d1_0;                 /* 0x0e */
    short d0_1;                 /* 0x10 */
    short d1_1;                 /* 0x12 */
    int nsmpl;                  /* 0x14 */
    short rsig[32];             /* 0x18 */
    signed char rsig_q[32];     /* 0x58 */
    int max;                    /* 0x78 */
    short gain;                 /* 0x7c */
    char pad126[2];
    double dgain;               /* 0x80 */
    IirFilt *iflt;              /* 0x88 */
    char pad140[4];
} PredictFilt;

int abs(int value);

// src: DW4 src/cri/adxenc.c pflt_put_sig
void pflt_put_sig(PredictFilt *f, int i, short input)  {
    int j;
    int value;
    short output;
    int level;
    unsigned short prev;

    if (i == 0) {
        for (j = 0; j < f->nsmpl; j++) {
            f->rsig[j] = 0;
        }
        f->max = 0;
    }
    if (f != 0) {
        value = input - ((f->k0 * f->d0) >> 12) - ((f->k1 * f->d1) >> 12);
        f->rsig[i] = output = value > 32767 ? 32767 : (value < -32768 ? -32768 : value);
        level = abs(output);
        if (f->max < level) {
            f->max = level;
        }
        prev = f->d0;
        f->d0 = input;
        f->d1 = prev;
    }
}
