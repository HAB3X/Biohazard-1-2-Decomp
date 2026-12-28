// cc: mwcps2-3.0b38-030307 -O3,s -str readonly
/* FILE 1 ONLY | game > game flow > messages > msg_reserve_characters_f1.c */
/* Which characters a message (cutscene) of File 1 uses. File 2's copy is msg_reserve_characters_f2.c. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "message.h"
#include "message_cue.h"
#include "gamedecl.h"
#include "message_characters_decls.h"
#include "game_game_flow_messages_f1_decls.h"
void configure_scene_actor(DrawObjFull *actor, MsgSet *set, s32 flag);

/* Empties both character lists (filling them with 0x88), then copies n ids into the second.
   Games: File 1 only.
   Versions: Japanese. */
static void Msg_SetCharacterLists(void *src, s8 n) {
    memset(gMsgNamedCharacters, 0x88, 0x20);
    memset(gMsgTakenCharacters, 0x88, 0x20);
    gMsgNamedCount = 0;
    gMsgTakenCount = 0;
    memcpy(gMsgNamedCharacters, src, n);
    gMsgNamedCount = n;
}

/* Returns 1 for 0xFF or an id that is in either of the two character lists.
   Games: File 1 only.
   Versions: Japanese. */
static s32 Msg_IsCharacterReserved(s32 v) {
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

/* Adds a character id to the list gMsgTakenCharacters, without checking its size.
   Games: File 1 only.
   Versions: Japanese. */
static void Msg_AddReservedCharacter(s8 v) {
    gMsgTakenCharacters[gMsgTakenCount] = v;
    gMsgTakenCount++;
}

/* Gives set i the first of the players' characters that nobody has taken. Written out where it is used, as in the
   original. */
#define RESERVE_FREE_CHARACTER(e, i, placed, used)                        \
    for (k = 0; k < gMsgWork.n; k++) {                                    \
        if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {              \
            actor = Players_FindFreeSlot();                               \
            actor->character = gMsgWork.chr[k];                           \
            Msg_AddReservedCharacter(actor->character);           \
            configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1); \
            placed = 1;                                                   \
            used++;                                                       \
            break;                                                        \
        }                                                                 \
    }

/* When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and records which ids are taken.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_ReserveCharacters(void) {
    s8 ids[32];
    s32 i = 0;
    s32 k;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    DrawObjFull *actor;

    for (; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                kinds |= 1;
                break;
            case 3:
                kinds |= 2;
                break;
            }
        }
    }
    if (kinds == 0) {
        return;
    }
    placed = 1;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    Msg_SetCharacterLists(ids, nIds);
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = Players_FindFreeSlot();
            actor->character = e->param;
            configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
            Msg_AddReservedCharacter(actor->character);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (gMsgWork.owner == 0) {
                    RESERVE_FREE_CHARACTER(e, i, placed, used)
                } else if (Msg_IsCharacterReserved(gMsgWork.chr[gMsgWork.owner - 1]) == 0) {
                    actor = Players_FindFreeSlot();
                    actor->character = gMsgWork.chr[gMsgWork.owner - 1];
                    Msg_AddReservedCharacter(actor->character);
                    configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
                    placed = 1;
                    used++;
                } else {
                    RESERVE_FREE_CHARACTER(e, i, placed, used)
                }
            } else if (gMsgWork.n - (used + 1) >= 0 && placed != 0) {
                RESERVE_FREE_CHARACTER(e, i, placed, used)
            }
            break;
        }
    }
}
