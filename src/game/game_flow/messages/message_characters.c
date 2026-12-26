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

/* Finds a free place for a message's (cutscene's) character: the first of the message's 8 character places that is
   not in use, with its kind set to its place number. Returns nothing (NULL) when all 8 are in use.
   Msg_ReserveCharacters and ReserveListedCharacter (message_actors_f1.c and message_actors_f2.c) use it as a message
   (cutscene) is set up.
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

#ifndef VERSION_F2
/* Adds character id v to the list of characters a message has taken (gMsgTakenCharacters, 32 places); it does not
   check for room, so a 33rd would be written past the list's end. Msg_ReserveCharacters and ReserveListedCharacter
   (message_actors_f1.c and message_actors_f2.c) use it as a message (cutscene) is set up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_AddReservedCharacter(u8 v) {
    gMsgTakenCharacters[gMsgTakenCount] = v;
    gMsgTakenCount++;
}

/* Says whether character id v is taken: 1 for 0xFF (no character) or an id in either list (the ones the message names,
   gMsgNamedCharacters, then the ones it added, gMsgTakenCharacters), else 0. Msg_ReserveCharacters and
   ReserveListedCharacter (message_actors_f1.c and message_actors_f2.c) use it as a message (cutscene) is set up.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Msg_IsCharacterReserved(s32 v) {
    s32 i;

    if (v == 0xFF) {
        return 1;
    }
    for (i = 0; i < gMsgNamedCount; i++) {
        if (gMsgNamedCharacters[i] == v) {
            return 1;
        }
    }
    for (i = 0; i < gMsgTakenCount; i++) {
        if (gMsgTakenCharacters[i] == v) {
            return 1;
        }
    }
    return 0;
}
#endif

/* Starts a message's character lists afresh: fills both with 0x88 (the empty mark) and copies the n character ids
   (n numbers) the message names into the first. Msg_ReserveCharacters calls it as a message (cutscene) is set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_SetCharacterLists(void *src, s8 n) {
    memset(gMsgNamedCharacters, 0x88, 0x20);
    memset(gMsgTakenCharacters, 0x88, 0x20);
    gMsgNamedCount = 0;
    gMsgTakenCount = 0;
    memcpy(gMsgNamedCharacters, src, n);
    gMsgNamedCount = n;
}

/* Says whether we have answered ("acknowledged") the message now playing (1 yes, 0 no): the first mark of our
   "answered" byte in the game record (gGame.unk3D[1]), which Msg_LoadAckFlags fills. Item_SendAck checks it when an
   item is handed over online.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Msg_TestLocalAck(void) {
    return (gGame.unk3D[1] & 1) != 0;
}
