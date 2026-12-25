/* FILE 2 ONLY | game > game flow > game setup > event_message_scene_f2.c */
/* File 2's setting up of a message's (cutscene's) characters, and the online table of who has answered.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "enemy.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "room_change_decls.h"
#include "game_game_flow_decls.h"
#include "game_game_flow_game_setup_f2_decls.h"

extern s8 D_00755BA0[];
s32 Msg_FindDemoStreamIndex(s32 unused, char *key);

#ifdef NON_MATCHING
typedef struct Rec24 {
    u8 unk0[2];
    u16 id;
    u8 unk4[2];
    s16 unk6;
    s32 unk8;
    u8 unkC[0x24 - 0xC];
} Rec24;

typedef struct Slot8C {
    u8 pad[0x140];
    s32 count;
    s32 a[16];
    s32 b[16];
} Slot8C;

extern u8 D_00360E8C[];
extern s32 D_00360110[];

/* Copies up to 15 moves of character n's list into the character set of the same slot in the message and counts
   them, as a message (cutscene) is set up: each move is two numbers (unk6 and unk8 of its record, not known yet). A
   list ends early at id 0xFFFF. Only parts of the game still kept as the original machine code call it.
   Code note: an unfinished draft that does not yet rebuild the original exactly, so the game uses the original's
   code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MsgSet_LoadMoves(s32 n) {
    Rec24 *rec = *(Rec24 **)(D_00360E8C + n * 0x20);
    Slot8C *slot = (Slot8C *)((u8 *)&gMsgWork + n * 0x8C);
    s32 *count = &slot->count;
    s32 i;

    D_00360110[n * 35] = 0;
    if (rec->id != 0xFFFF) {
        for (i = 0; i < 15; ) {
            if (rec->id == 0xFFFF) {
                break;
            }
            *count += 1;
            slot->a[i] = rec->unk6;
            slot->b[i] = rec->unk8;
            i++;
            rec++;
        }
    }
}
#endif

#ifdef NON_MATCHING

/* A scene slot record (File 2 layout): what is placed in it and by which actor. */
typedef struct SceneSlot {
    s8 unk0; /* 0x00 */
    s8 index; /* 0x01: the table entry copied, or -1 */
    s8 unk2; /* 0x02 */
    s8 unk3; /* 0x03 */
    ActorScene *actor; /* 0x04 */
} SceneSlot;
extern u8 D_3618D0[];

/* Gets a character ready to act in a message (cutscene): copies the player whose character matches (or marks the
   character set new when none does), hands the character to the cutscene (its action 6, hidden until it is placed)
   and ties the set to it. When the set is of kind 1 (the cutscene's own copy) and a player was copied, that player's
   model is freed from memory. Msg_ReserveCharacters and ReserveListedCharacter call it, so the cutscene shows the
   right characters.
   The name is an early guess, in lower case; a house-style name is still to be chosen.
   Code note: an unfinished draft that does not yet rebuild the original exactly, so the game uses the original's
   code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void configure_scene_actor(ActorScene *actor, SceneSlot *slot, s8 kind) {
    u8 wanted = actor->unkBB0;
    s8 found = -1;
    u8 keepKind;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gMsgWork.chr[i] == wanted) {
            slot->unk2 = 0;
            keepKind = actor->kind;
            memcpy(actor, &gPlayers[i], 0x1100);
            actor->kind = keepKind;
            found = i;
            break;
        }
    }
    if (i >= 8) {
        slot->unk2 = 1;
    }
    actor->active = 1;
    actor->visible = 0; /* not drawn */
    actor->act[0] = 6;
    actor->act[3] = 0;
    actor->act[2] = 0;
    actor->act[1] = 0;
    actor->unkB50 = 0;
    actor->unkBC8 = 0;
    actor->unkBB0 = wanted;
    actor->unk1E2 = *(u16 *)0x3137BC;
    memset(actor->unkB54, 0, 0x50);
    slot->unk0 = 0;
    slot->actor = actor;
    slot->unk3 = kind;
    actor->unk549 = kind;
    slot->index = found;
    if (found != -1 && slot->unk3 == 1) {
        slot->unk2 = 1;
        CharModel_ClearSlot(found, &gPlayers[found]);
        D_3618D0[found] = 0xFF;
    }
}
#endif

/* Marks that a player has answered ("acknowledged") a message, when an item is handed over. Online it marks it in File
   2's table of answers by message slot (D_00755BA0): the slot is found by a name of two numbers made from rec (the
   "AA_BB" text pattern), and the player's mark is set in it: value 1 (the first mark) for our own player, any other
   player the first free mark after it. Offline it only sets our "answered" byte in the game record (gGame.unk3D[1];
   the code writes its File 2 address, 0x4912DE), which Msg_TestLocalAck reads. Item_SendAck and Item_ApplyReceivedAck
   call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Msg_MarkPlayerAcknowledged(s32 player, u16 *rec) {
    char name[128];
    s32 slot;
    s32 bit;

    if (is_session_offline() == 1) {
        *(s8 *)0x4912DE = 1;
        return;
    }
    sprintf(name, D_00751F90, rec[1], rec[2]);
    slot = Msg_FindDemoStreamIndex(rec[0], name);
    if (slot >= 0) {
        if ((player & 0xFF) == gGamePlayerNo[0]) {
            D_00755BA0[slot] |= 1;
            return;
        }
        for (bit = 1; bit < (s32)gCharacterCount; bit++) {
            if (!(D_00755BA0[slot] & (1 << bit))) {
                D_00755BA0[slot] |= 1 << bit;
                return;
            }
        }
    }
}
