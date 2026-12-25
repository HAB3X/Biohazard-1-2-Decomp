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

extern u8 D_0036010C[];         /* the message's character sets (gMsgWork.sets, 0x8C bytes each) */

/* Each frame of a message (cutscene) played in a room, gets the characters ready to follow it: for each of the 8
   characters of the message's own list (D_00360100) and each partner (NPC) in use, it ties the face's animation to
   the body (Char_LinkFace) and restarts the character's per-frame update (reset_player_frame_and_step).
   GamePhase_PlayMessage calls it; the argument is not read. You see the characters act out the cutscene.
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

/* Gives bone node (one joint of a model's skeleton) of a character or object in a message, for an effect that sits on
   it (Msg_RunEffects), so you see the effect move with that body part. With flag set it reads the model of object idx
   of the message's 16 objects (gMsgWork.things; the code reads that place by its address name D_00360104); otherwise
   the model of character set idx (gMsgWork.sets, D_0036010C).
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

