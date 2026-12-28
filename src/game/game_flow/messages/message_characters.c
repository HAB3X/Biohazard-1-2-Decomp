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
   Msg_ReserveCharacters uses it as a message (cutscene) is set up.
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

#ifdef VERSION_F2
/* Starts a message's character lists afresh: fills both with 0x88 (the empty mark) and copies the n character ids
   (n numbers) the message names into the first. Msg_ReserveCharacters calls it as a message (cutscene) is set up.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Msg_SetCharacterLists(void *src, s8 n) {
    memset(gMsgNamedCharacters, 0x88, 0x20);
    memset(gMsgTakenCharacters, 0x88, 0x20);
    gMsgNamedCount = 0;
    gMsgTakenCount = 0;
    memcpy(gMsgNamedCharacters, src, n);
    gMsgNamedCount = n;
}
#endif

/* Says whether we have answered ("acknowledged") the message now playing (1 yes, 0 no): the first mark of our
   "answered" byte in the game record (gGame.unk3D[1]), which Msg_LoadAckFlags fills. Item_SendAck checks it when an
   item is handed over online.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Msg_TestLocalAck(void) {
    return (gGame.unk3D[1] & 1) != 0;
}
