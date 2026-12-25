/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > ask_kana_kanji_engine_small.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary of the ASK kana-kanji engine.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

#include "access/ime_types.h"
/* what the engine still has to read of the dictionary */

extern s32 gAskRomDictionaryAddress; /* where the loaded dictionary sits in memory */
extern s32 gAskRomDictionarySize;    /* its size in bytes */
extern ASKROM gAskRom;

/* Gives the width of the word-choice window: always 72 (0x48) half-width characters (narrow letters; a kanji takes
   two). The window is the strip under the typed text that lists the kanji words to pick from. It runs each time the
   player asks for word choices: init_kouho stores the answer in kwin_len and fills the strip up to it. In: `offset`,
   `pos`: not used (init_kouho passes the clause's place). Out: 72.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 kwin_length(s32 offset, s32 pos) {
    return 0x48;
}

/* Remembers where the typing engine's dictionary sits in memory and how big it is. The online front end, the web
   browser and the personal-data screen call it after they load the dictionary file from the disc, and with 0 and 0
   when it did not load. FAskRom_Open reads from here later.
   In: `adrs`, where in memory the dictionary starts; `size`, its size in bytes. Out: always 1 (done).
   Name: worked out from what it does (the engine's dictionary reader is FAskRom_..., ACCESS's names).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 AskRom_SetDictionary(s32 adrs, s32 size) {
    gAskRomDictionaryAddress = adrs;
    gAskRomDictionarySize = size;
    return 1;
}

/* "Opens" the typing engine's dictionary, which is already in memory: sets the read position (the next byte the
   engine reads) to its start and the bytes left to its size. The engine runs it when the typing screen opens the
   dictionary. In: `name`, `mode`: not used, as the dictionary is already in memory (d_open passes them on). Out:
   always 1 (opened).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 FAskRom_Open(u8 *name, s32 mode) {
    gAskRom.rest = gAskRomDictionarySize;
    gAskRom.cur = (u8 *)gAskRomDictionaryAddress;
    return 1;
}
