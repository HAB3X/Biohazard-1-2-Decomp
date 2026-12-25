// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > messages > message_characters.c */
/* The characters a message (cutscene) uses: a free player slot for each, and the two lists of characters already
   taken.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "message_characters_decls.h"

extern DrawObjFull *D_00360100[];       /* the players' pool */

/* Finds a free character slot for a message's (cutscene's) character: the first of the 8 pool players that is not in
   use, with its kind set to its slot number. Returns NULL when all 8 are in use. Msg_ReserveCharacters and
   ReserveListedCharacter (message_actors_f1.c and message_actors_f2.c) use it as a message (cutscene) is set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
DrawObjFull *Players_FindFreeSlot(void) {
    DrawObjFull *p = D_00360100[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 8; i++, p++) {
        if (p->active == 0) {
            p->kind = i;
            return p;
        }
    }
    return NULL;
}

/* Adds character id v to the list of characters a message has taken (D_0070E4F0, 32 bytes); it does not check for
   room. Msg_ReserveCharacters and ReserveListedCharacter (message_actors_f1.c and message_actors_f2.c) use it as a
   message (cutscene) is set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_AddReservedCharacter(u8 v) {
    D_0070E4F0[D_0023BE80] = v;
    D_0023BE80++;
}

/* Says whether character id v is taken: 1 for 0xFF (no character) or an id in either list (the ones the message
   names, then the ones it added), else 0. Msg_ReserveCharacters and ReserveListedCharacter (message_actors_f1.c and
   message_actors_f2.c) use it as a message (cutscene) is set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Msg_IsCharacterReserved(s32 v) {
    s32 i;

    if (v == 0xFF) {
        return 1;
    }
    for (i = 0; i < D_0023BE84; i++) {
        if (D_0070E510[i] == v) {
            return 1;
        }
    }
    for (i = 0; i < D_0023BE80; i++) {
        if (D_0070E4F0[i] == v) {
            return 1;
        }
    }
    return 0;
}

/* Starts a message's character lists afresh: fills both with 0x88 (empty) and copies the n ids the message names
   into the first. Msg_ReserveCharacters calls it as a message (cutscene) is set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_SetCharacterLists(void *src, s8 n) {
    memset(D_0070E510, 0x88, 0x20);
    memset(D_0070E4F0, 0x88, 0x20);
    D_0023BE84 = 0;
    D_0023BE80 = 0;
    memcpy(D_0070E510, src, n);
    D_0023BE84 = n;
}

/* Says whether the lowest bit of gGame.unk3D[1] is set (1 yes, 0 no): the flag Msg_LoadAckFlags keeps for this
   message. Item_SendAck checks it when an item is handed over online.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Msg_TestLocalAck(void) {
    return (gGame.unk3D[1] & 1) != 0;
}
