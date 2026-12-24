/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > ask_kana_kanji_engine_small.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary of the ASK kana-kanji engine.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

/* what the engine still has to read of the dictionary */
typedef struct ASKROM {
    s64 rest;       /* 0x0: bytes left */
    u8 *cur;        /* 0x8 */
} ASKROM;

extern s32 D_0023C110;      /* the dictionary's address */
extern s32 D_0023C10C;      /* and its size */
extern ASKROM gAskRom;

/* Gives a fixed size, 72 (0x48). From its name, likely: the size of the typing engine's window record.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 kwin_length(void) {
    return 0x48;
}

/* Remembers where the typing engine's dictionary sits in memory and how big it is, for FAskRom_Open. Both are 0 when
   the dictionary did not load. In: `adrs`, `size`. Out: 1.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 AskRom_SetDictionary(s32 adrs, s32 size) {
    D_0023C110 = adrs;
    D_0023C10C = size;
    return 1;
}

/* "Opens" the typing engine's dictionary, which is already in memory: sets the read position to its start and the
   amount left to its size. Out: 1.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 FAskRom_Open(void) {
    gAskRom.rest = D_0023C10C;
    gAskRom.cur = (u8 *)D_0023C110;
    return 1;
}
