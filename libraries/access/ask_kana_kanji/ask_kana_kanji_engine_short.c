/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > ask_kana_kanji_engine_short.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): memory for the ASK kana-kanji engine.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   Games: File 1 JP/US + File 2 only. Versions: Japanese. */
#include "capcom/types_4.h"

void *alloc_mem(void);

/* Takes a block from the typing engine's own memory. (The typing engine, by the company ACCESS, turns typed Japanese
   kana into kanji words; the game uses it where the player types text, such as chat and names.) Out: the block, or 0
   when none is free.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void *alloc_base_from_comp_pool(void) {
    void *p = alloc_mem();

    if (p != 0) {
        return p;
    }
    return 0;
}

/* Takes a block from the typing engine's own memory, exactly as alloc_base_from_comp_pool does. Out: the block, or 0
   when none is free.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
void *alloc_temp_suffix_path(void) {
    void *p = alloc_mem();

    if (p != 0) {
        return p;
    }
    return 0;
}
