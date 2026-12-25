/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imer_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the pool of memory cells its lists are made of.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imer.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define CELL_SIZE 0x18

#include "access/ime_types.h"

extern u8 mem[72000];
extern void *free_univ; /* the first free cell */
extern int first_init_5;

/* Sets up the typing engine's own memory pool: 3,000 equal blocks (CELL_SIZE, 24 bytes each) of mem. Each free block
   holds the place of the next free one, so the free blocks form one chain that alloc_mem takes from. It also clears
   first_init_5 (MH1's name; nothing here reads it, so its use is not known yet). It runs when the engine starts.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Takes one block (24 bytes of memory) off the chain of free blocks in the typing engine's pool. Every record the
   engine makes (words, clauses, candidates) is one block. Out: the block, or 0 when none is left.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Gives one block (24 bytes of memory) back to the typing engine's pool, at the front of the chain of free blocks.
   In: `p`, the block; 0 is ignored.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247AC0
void free_mem(void *p) {
    if (p != 0) {
        *(void **)p = free_univ;
        free_univ = p;
    }
}

/* Takes a block (24 bytes of memory) from the engine's pool for one entry of a list of candidate lists (KL), which
   all_kouho uses while it collects every candidate of a clause. Out: the block, or 0 when the pool is full.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

/* Gives the memory of a list of candidate lists (KL) back to the pool. Only the list's own entries go back; the
   candidates they lead to stay.
   Name: ACCESS's, from Monster Hunter's symbol list.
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
