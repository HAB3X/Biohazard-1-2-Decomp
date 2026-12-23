/* FILE 2 ONLY | game > game flow > game setup > event_messages_f2.c */
/* File 2's versions of the message queue clear, the two sound stream channel 0 helpers and two empty functions. */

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

/* Restores the level of sound stream channel 0 and resumes it.
   File 2 only. */
void StreamChannel0_Resume(void) {
    restore_channel_level_and_unpause(0);
}

/* Stops sound stream channel 0.
   File 2 only. */
void StreamChannel0_Stop(void) {
    Stream_StopChannel(0);
}

/* Empties the message queue, clears the message work and the players' acknowledgement bits.
   File 2 only. */
void Msg_ClearQueue(void) {
    gMsgQueueWritePos = 0;
    gMsgQueueReadPos = 0;
    memset(D_003839B0, 0, sizeof(D_003839B0));
    memset(&gMsgWork, 0, sizeof(gMsgWork));
    memset(D_00755BA0, 0, sizeof(D_00755BA0));
}

/* Empty function.
   File 2 only. */
void func_005C25E0(void) {
}

/* Empty function.
   File 2 only. */
void func_005C5670(void) {
}

/* Tells whether a character is too busy to use an item: not in action 1, or in one of ten steps; a partner in an
   offline game is free in steps 0 to 11.
   File 2 also counts step 0xBA as busy. Its callers also pass what is being used, which it does not read.
   File 2 only. */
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
