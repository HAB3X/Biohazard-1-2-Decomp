/* BOTH GAMES | game > game flow > game setup > transition_players.c */
/* Posing the message's own 8 characters, and finishing their faces and the partners', while a message (cutscene) plays
   in a room. */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"
#include "player_25_f1_decls.h"
#include "game_game_flow_game_setup_decls.h"

extern DrawObjFull *gMsgCharacters[];
extern DrawObjFull *gNpcList;

/* Poses the skeleton (the set of joints, or bones, that moves a model) of each of the message's 8 characters in use,
   so they are drawn in this frame's pose: once a frame while a message (cutscene) plays in a room
   (GamePhase_PlayMessage). */
void Msg_PoseCharacters(void) {
    s32 i;
    DrawObjFull *p;

    p = gMsgCharacters[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0) {
                Character_PoseSkeleton(p);
            }
        }
    }
}

/* Finishes the head turn and the face of every visible cutscene character (the message's 8) and partner (NPC), once a
   frame while a message (cutscene) plays (GamePhase_PlayMessage); the player sees them look and change expression. */
void Msg_FinishFaces(void) {
    s32 i;
    DrawObjFull *p;

    p = gMsgCharacters[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p++) {
            if (p->active != 0 && p->visible != 0) {
                Char_UpdateHeadAim(p);
                Char_UpdateFace(p);
            }
        }
    }
    p = gNpcList;
    while (p != NULL) {
        if (p->active == 0 || p->visible == 0) {
            p = p->next;
        } else {
            Char_UpdateHeadAim(p);
            Char_UpdateFace(p);
            p = p->next;
        }
    }
}
