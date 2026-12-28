/* BOTH GAMES | game > game flow > game setup > event_message_scene_end.c */
/* File 1's staging of a message's characters, the players' acknowledgement of a message and the end of a played
   message. */

#include "common.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"
#include "ver.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "vu0.h"
#include "room.h"
#include "message.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "collection_f2.h"
#include "room_change_decls.h"
#include "game_game_flow_decls.h"
#include "game_setup.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "event_message_scene_end_decls.h"
#include "world_state.h"

extern s8 D_0048C02A[];
extern u32 D_00360004[];

/* Ends a played message: releases the models of its characters, gives the room and our player back to the scenario
   and clears the staging, the text queue and the vibration. When our player has no saved room, File 2 also
   copies the room it takes to gOptionsScenario[4].
   Both games. */
void MsgPlay_End(void) {
    s32 i;
    u32 n;

    D_0048BF88[0] = 0;
    D_0048C02A[0] = 0;
    gMsgPlayerAcks[0] = 0;
    Msg_ReleaseRoomAndListChars();
    Letterbox_Start(1, 1);
    for (i = 0; i < 16; i++) {
        if (gMsgWork.sets[i].type == 0 && gMsgWork.sets[i].loaded != 0) {
            void *o = (void *)gMsgWork.sets[i].id;
            CharModel_ClearSlot(((u8 *)o)[3], o);
        }
    }
    release_motion_family0();
    gOptionsScenario[0] = gMsgWork.room[0];
    gOptionsScenario[2] = gMsgWork.room[2];
    if (gWorldState.players[gGamePlayerNo[0]].placed != 0) {
        gOptionsScenario[1] = gMsgWork.room[1];
    } else {
        gOptionsScenario[1] = gWorldState.players[gGamePlayerNo[0]].room;
#ifdef VERSION_F2
        gOptionsScenario[4] = gOptionsScenario[1];
#endif
    }
    for (n = 0; n < gCharacterCount; n++) {
        gPlayers[n].flags |= 0x80;
    }
    gMsgWork.objs = 0;
    gMsgWork.things = 0;
    clear_text_queue_and_unregister();
    flCompact();
    stop_pad0_vibration();
    Backdrop_Init(0);
}


#ifdef VERSION_F1
/* Marks a player's acknowledgement of the message that is up: our own player sets bit 0, any other the first free
   bit, but only when the record is the one being shown; offline it only raises bit 0.
   File 1 only. */
void Msg_MarkPlayerAcknowledged(u8 slot, u16 *ack) {
    u32 i;

    if (is_session_offline() == 1) {
        gMsgPlayerAcks[0] = 1;
        return;
    }
    if (D_0035FFFF[0] == ack[0] && D_00360000[0] == ack[1] && D_00360001[0] == ack[2] && D_00360004[0] == ack[4]) {
        if (slot == gGame.playerNo) {
            gMsgPlayerAcks[0] |= 1;
            return;
        }
        for (i = 1; i < gCharacterCount; i++) {
            if (!(gMsgPlayerAcks[0] & (1 << i))) {
                gMsgPlayerAcks[0] |= (1 << i);
                return;
            }
        }
    }
}
#endif
