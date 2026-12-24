/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imer_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the pool of memory cells its lists are made of.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imer.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define first_init_5 D_0023B7B0
#define free_univ D_0023C180        /* the first free cell */

#define CELL_SIZE 0x18

typedef struct BS BS;
typedef struct KH KH;
typedef struct KL KL;

struct KL {
    BS *bs;         /* 0x00 */
    u16 pri;        /* 0x04 */
    KH *kh;         /* 0x08 */
    KL *next;       /* 0x0C */
};

extern u8 mem[72000];
extern void *free_univ;
extern int first_init_5;

/* Sets up the typing engine's own memory: 3,000 equal blocks, chained together as free.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002479D0
void init_univmem(void) {
    u8 *p;

    free_univ = mem;
    for (p = mem; p < mem + sizeof(mem) - CELL_SIZE; p += CELL_SIZE) {
        *(u8 **)p = p + CELL_SIZE;
    }
    *(u8 **)p = 0;
    first_init_5 = 0;
}

/* Takes one block from the typing engine's memory. Out: the block, or 0 when none is left.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247A90
void *alloc_mem(void) {
    void *r;

    r = free_univ;
    if (r == 0) {
        return 0;
    }
    free_univ = *(void **)r;
    return r;
}

/* Gives one block back to the typing engine's memory.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247AC0
void free_mem(void *p) {
    if (p != 0) {
        *(void **)p = free_univ;
        free_univ = p;
    }
}

/* Takes a block from the engine's memory for an entry of the candidate work list. Out: the block, or 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247BA0
KL *alloc_klmem(void) {
    void *r;

    r = alloc_mem();
    if (r != 0) {
        return r;
    }
    return 0;
}

/* Frees the candidate work list itself, not the candidates it points at.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247D30
void free_klmemlist(KL *l) {
    KL *n;

    while (l != 0) {
        n = l->next;
        free_mem(l);
        l = n;
    }
}
