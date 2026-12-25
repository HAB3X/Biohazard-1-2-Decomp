/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > ask_kana_kanji_engine_short.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): memory for the ASK kana-kanji engine.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

void *alloc_mem(void);

/* Takes one block (a small piece of memory) from the typing engine's own pool for a "character record": one
   dictionary word found that starts at one typed kana. (The typing engine, by the company ACCESS, turns typed Japanese
   kana into kanji words; the game uses it where the player types text, such as chat and names.) It runs during a
   conversion, once for each word found. Out: the block, or 0 when the pool is full.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *alloc_chmem(void) {
    void *p = alloc_mem();

    if (p != 0) {
        return p;
    }
    return 0;
}

/* Takes one block from the typing engine's own pool for a "word ending" record: one ending (a particle or a verb ending)
   that can follow a word, found while converting (see pword_list). It does the same as alloc_chmem; the engine keeps
   one function per kind of record. Out: the block, or 0 when the pool is full.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void *alloc_pwmem(void) {
    void *p = alloc_mem();

    if (p != 0) {
        return p;
    }
    return 0;
}
