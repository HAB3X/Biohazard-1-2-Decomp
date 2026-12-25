/* FILE 2 ONLY | game > game flow > game setup > event_messages_f2.c */
/* File 2's own copies of the message queue clear and two sound stream channel 0 helpers, two empty functions and
   File 2's item-use busy check.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "engine_starting_up_decls.h"
#include "enums/actor_type.h"

extern u8 D_00755BA0[0x80];

/* Turns the first streamed sound (channel 0: sound played straight from the disc, such as music or speech) back to
   its level and lets it play on. Only parts of the game still kept as the original machine code call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void StreamChannel0_Resume(void) {
    restore_channel_level_and_unpause(0);
}

/* Stops the first streamed sound (channel 0: sound played straight from the disc, such as music or speech). Only parts
   of the game still kept as the original machine code call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void StreamChannel0_Stop(void) {
    Stream_StopChannel(0);
}

/* Empties the event message queue, clears the message's working record (gMsgWork) and File 2's 128-byte table of
   message answers (D_00755BA0, which Msg_LoadAckFlags reads) when a game is set up (Game_ClearAllSubsystems).
   Name: worked out from what it does.
   How the games differ: File 1's copy (event_messages.c) has no D_00755BA0 to clear.
   Games: File 2 only.
   Versions: Japanese. */
void Msg_ClearQueue(void) {
    gMsgQueueWritePos = 0;
    gMsgQueueReadPos = 0;
    memset(gMsgQueue, 0, sizeof(gMsgQueue));
    memset(&gMsgWork, 0, sizeof(gMsgWork));
    memset(D_00755BA0, 0, sizeof(D_00755BA0));
}

/* Does nothing; it fills slots 10 to 14 of File 2's list of jobs Msg_Play runs each frame of a cutscene (File 1's
   copy is Msg_RunEmptySlot).
   Games: File 2 only.
   Versions: Japanese. */
void func_005C25E0(void) {
}

/* Does nothing. Only parts of the game still kept as the original machine code use it.
   Games: File 2 only.
   Versions: Japanese. */
void func_005C5670(void) {
}

/* Says whether character o is too busy to use an item now: 1 busy, 0 free. Busy when it is not in action 1 (moving
   about normally) or is in one of eleven steps of it (0x1A, 0x34, 0x4A, 0x6D, 0x74, 0x81, 0x98, 0xA3, 0xC5, 0xCD and
   0xBA; which character moves these are is not named yet). A partner run by the computer in an offline game is free
   only in steps 0 to 11. Char_ItemActionBlocked calls it when an item is used.
   The second argument (what is used) is not read.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Char_IsBusyForItem(DrawObjFull *o, u8 unused) {
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc != 0) {
        switch (o->act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
            return 0;
        default:
            return 1;
        }
    }
    switch (o->act[1]) {
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
    case 0xCD:
#ifdef VERSION_F2
    case 0xBA:
#endif
        return 1;
    }
    return 0;
}
