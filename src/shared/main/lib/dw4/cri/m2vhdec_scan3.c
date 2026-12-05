// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/m2v_ob.h" /* Outbreak's layout */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"

/* Clears the header state (1304 bytes at +352) and sets its non-zero defaults. */
// src: DW4 src/cri/m2vhdec.c M2VHDEC_InitHn
void M2VHDEC_InitHn(M2vObj *hn)  {
    Mpeg2Ext *h = &hn->ext;

    memset(h, 0, 1376); /* Outbreak's sets no defaults */
    h->rsv0 = 0;
    h->rsv1[0] = 0;
    h->rsv1[1] = 0;
    h->rsv1[2] = 0;
    h->rsv1[3] = 0;
    h->header_level = 0;
    h->rsv2 = 0;
    h->field_parity = 0;
}

/* Entry n (12 bytes each from +0xEC). */
void func_00150808(void *hn, int n, int a, int b, int c) {
    int *e = (int *)((char *)hn + n * 12 + 0xEC);

    e[0] = a;
    e[1] = b;
    e[2] = c;
}

void func_00150830(void *hn, int a, int b) {
    int *e = (int *)((char *)hn + 0x11C);

    e[0] = a;
    e[1] = b;
    e[2] = 0;
}

/* Reads the two words at +0x11C and +0x124 where asked. */
void func_00150848(char *hn, int *a, int *b) {
    int *e = (int *)(hn + 0x11C);

    if (a != 0) {
        *a = e[0];
    }
    if (b != 0) {
        *b = e[2];
    }
}
