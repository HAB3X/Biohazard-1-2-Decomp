/* BOTH GAMES | game > game flow > game setup > event_message_scene.c */
/* The characters of a message (cutscene) played in a room, and the bone lookup for its things and entities.
   Games: Both games.
   Versions: Japanese. */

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
#include "player_room_start_decls.h"
#include "event_message_scene_decls.h"

extern DrawObjFull *D_00360100[];
extern DrawObjFull *gNpcList;

extern u8 D_0036010C[];         /* the staged entities (0x8C bytes each) */

/* Links the face and restarts the frame step of each of the 8 pool players and each NPC in use, so the characters of
   a message (cutscene) played in a room follow it. GamePhase_PlayMessage calls it; the argument is not read.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void MsgPlay_UpdateActors(u8 unused) {
    s32 i;
    DrawObjFull *p;

    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0) {
                Char_LinkFace(&p->person);
                reset_player_frame_and_step(p);
            }
        }
    }
    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->active != 0) {
            Char_LinkFace(&p->person);
            reset_player_frame_and_step(p);
        }
    }
}

/* Gives bone node of a message's entity, for an effect that sits on it (Msg_RunEffects): with flag set, from the
   model of thing idx (0x11A0 bytes each, gMsgWork.things); otherwise from the model of entry idx of D_0036010C (0x8C
   bytes each).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void *MsgPlay_GetModelNode(s32 idx, s32 node, s32 flag) {
    if (flag) {
        idx = idx * 0x11A0;
        return *(void **)(*(s32 *)(((s32 *)D_00360104)[0] + idx + 0x70) + node * 4);
    }
    return *(void **)(*(s32 *)(*(s32 *)(D_0036010C + idx * 140) + 0x34) + node * 4 + 0x820);
}

