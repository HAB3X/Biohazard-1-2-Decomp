// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_6.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_6.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define D_004F5818 D_00322818

typedef struct { int n; int b; unsigned char data[1]; } KB223478;

extern unsigned char RDATA[];

/* Where the game asked for the answer: the word 0x98 bytes into the library's record USBKB (0x00322780), the one
   usbkb_10_f2.c calls USBKB.out. */
extern KB223478* D_004F5818;

/* Copies the driver's answer to "which keyboards are plugged in" to where the game asked for it: how many can be, how
   many are, and a state byte for each. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_GetInfo
int SetResult_GetInfo(void)  {
    int i;
    KB223478* p = D_004F5818;
    unsigned char* s = RDATA;
    p->n = s[0];
    p->b = s[1];
    /* The answer's bytes 0 and 1 are the two counts; the state bytes follow from byte 2. */
    for (i = 0; i < p->n; i++) {
        p->data[i] = s[i + 2];
    }
    return 0;
}

extern int clear_repbuf(int i);

#if 0 /* merge_units */

extern unsigned char* D_004F5818;

#endif /* merge_units */
#define D_004F5818 (*(unsigned char **)&D_004F5818) /* merge_units */
#undef D_004F5818 /* merge_units */
#include "libgcc/types_7.h"

/* Byte 1 of the request last sent to the keyboard driver (SDATA[1]; SDATA starts at 0x00322880). */
extern char D_00322881[];

/* Byte 1 of the driver's answer (RDATA[1]; RDATA starts at 0x003228C0). */
extern char D_003228C1[];

/* Checks the driver's answer to a "set the lights" request. Out: 0 when the driver echoed the request back unchanged,
   -1 when not.
   Games: Both games; File 2 also has its own copy in usbkb_9_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_SetLEDStatus
int SetResult_SetLEDStatus(void)  {
    /* match: only this spelling rebuilds the original. It is written step by step as the processor runs it: a0, v0
       and v1 are named after the processor's slots, and the goto (a jump) leads straight to the end. File 2's copy
       in usbkb_9_f2.c says the same in one line: RDATA[1] == SDATA[1] ? 0 : -1. */
    int a0, v0, v1;

    /* Read byte 1 of the answer and of the request. */
    v1 = *(unsigned char*)(char*)D_003228C1;
    a0 = *(unsigned char*)(char*)D_00322881;
    /* The answer is -1 (not echoed) unless the two bytes are the same: x ^ y (exclusive or) is 0 only when x = y. */
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}

/* Checks the driver's answer to a "who works the lights" request. Out: 0 when the driver echoed the request back
   unchanged, -1 when not.
   Games: Both games; File 2 also has its own copy in usbkb_9_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c SetResult_SetLEDMode
int SetResult_SetLEDMode(void)  {
    /* match: only this spelling rebuilds the original. It is written step by step as the processor runs it: a0, v0
       and v1 are named after the processor's slots, and the goto (a jump) leads straight to the end. File 2's copy
       in usbkb_9_f2.c says the same in one line: RDATA[1] == SDATA[1] ? 0 : -1. */
    int a0, v0, v1;

    /* Read byte 1 of the answer and of the request. */
    v1 = *(unsigned char*)(char*)D_003228C1;
    a0 = *(unsigned char*)(char*)D_00322881;
    /* The answer is -1 (not echoed) unless the two bytes are the same: x ^ y (exclusive or) is 0 only when x = y. */
    v0 = 0 + -1;
    v1 = v1 ^ a0;
    if (v1 == 0) v0 = 0;
    goto ret;
ret:
    return v0;
}

#if 0 /* merge_units */
#endif /* merge_units */
#undef D_004F5780 /* merge_units */

typedef struct { int f0; int f4; char pad[0x14]; int f1c; int f20; int f24; } Q223B60;

typedef struct { char pad[0x10]; Q223B60 q; } E223B60;

/* The list of keyboards: the word 4 bytes into USBKB (0x00322780), which usbkb_10_f2.c calls USBKB.ents. In each
   keyboard's entry, the key-repeat record starts 0x10 bytes in; in that record f4 is the repeat timer (cnt), and
   f1c, f20 and f24 are the queue's write place, read place and count (wr, rd, count in usbkb_10_f2.c's KbRep). */
extern E223B60* D_00322784;

/* Empties one keyboard's line of keys waiting to be reported again, and sets its repeat timer back to 0. In: `i`,
   which keyboard. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_6.c clear_repbuf
int clear_repbuf(int i)  {
    Q223B60* q = &D_00322784[i].q;
    q->f24 = 0;
    q->f1c = 0;
    q->f20 = 0;
    q->f4 = 0;
    return 0;
}
