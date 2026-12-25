/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_drafts_f1.c */
/* File 1's control check for step 0xAE of action 1, the lean against a heavy object before a push (Char_HoldAtGrid in
   push_and_scripted.c). The file's name is old: the function here rebuilds the original exactly; it is not a draft.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "game_player_push_and_scripted_decls.h"
#include "game_rooms_objects_f1_decls.h"
#include "push_and_scripted_drafts_f1_decls.h"

s8 Grid_GetParameter4(u8 type, s32 a);
s32 Grid_ClassifyPush(s32 id, Actor *o);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: macros, not functions: the
   original writes both endings out at each use */
/* Lets go of the object: back to action 1, standing (animation 0x2050, blended in over 10 frames). */
#define RELEASE_GRID_SLOT(o)                    \
    do {                                          \
        o->motionKind = 0;                            \
        o->actionFlags &= ~1;                          \
        o->act[0] = 1;                            \
        o->act[1] = 0;                            \
        o->act[2] = 1;                            \
        o->act[3] = 0;                            \
        Char_SaveStart(o);                        \
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); \
        Actor_SetTrackRestartMarks(o);  \
    } while (0)

/* Gets ready to push: action 1, step 0xAF (at the object). */
#define HOLD_GRID_SLOT(o) \
    do {                    \
        o->act[0] = 1;      \
        o->act[1] = 0xAF;   \
        o->act[2] = 0;      \
        o->act[3] = 0;      \
        Char_SaveStart(o);  \
    } while (0)

/* File 1's control check for step 0xAE of action 1 (leaning against a heavy object). When the character leans in, the
   game asks (message 3, from Char_CheckZonesAndIdle) whether it may push; this check waits for the answer and decides.

   When the game runs it: once a frame beside step 0xAE (File 1's control-check table D_006DDB30).
   In: o, the character (unkCB0, the object's slot in gRoomObjects). Out: 1 when it started a new step, else 0.
   What the player sees:
   - answer "yes" (1): with a number of pushers the object allows, the character gets ready to push (step 0xAF); with
     too many (more than the object type's byte 4) or too few (fewer than its byte 2, Grid_GetRequestThreshold) it lets
     go and stands;
   - answer "no" (2): when the object cannot move (Grid_ClassifyPush answers 1) the character still goes to step 0xAF;
     otherwise it lets go;
   - no answer: it waits timer0 frames, then lets go. The number of pushers counts this character and every other
     player pushing the same object (motion kind 8). An answer to an older request (serverAnswerTo is not requestId) is
     thrown away. Letting go also clears pushFrames.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 route_grid_slot_request_by_answer(DrawObjFull *o) {
    s32 limit;

    /* the object is gone: let go */
    if (o->unkCB0 == 0) {
        RELEASE_GRID_SLOT(o);
        return 1;
    }
    /* (online) throw away an answer to an older request */
    if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
        o->serverAnswer = 0;
    }
    switch (o->serverAnswer) {
    case 1: /* "yes": check the number of pushers, this character included */
        o->serverAnswer = 0;
        limit = Grid_GetParameter4(o->unkCB0, 1); /* the most the object's type allows (its byte 4) */
        if (limit < (u8)count_other_actors_in_motion_8(o) + 1) {
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        }
        limit = Grid_GetRequestThreshold(o->unkCB0); /* the fewest (its byte 2) */
        if ((u8)count_other_actors_in_motion_8(o) + 1 < limit) {
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        }
        HOLD_GRID_SLOT(o);
        return 1;
    case 2: /* "no": only an object that cannot move (answer 1) keeps the character there */
        o->serverAnswer = 0;
        switch ((s8)Grid_ClassifyPush(o->unkCB0, &o->actor)) {
        case 0:
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        case 1:
            HOLD_GRID_SLOT(o);
            return 1;
        case 2:
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        case 3:
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        case 4:
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        }
        break;
    default: /* no answer yet: wait timer0 frames, then let go */
        if (o->timer0 != 0) {
            o->timer0--;
            break;
        }
        o->pushFrames = 0;
        RELEASE_GRID_SLOT(o);
        return 1;
    }
    return 0;
}
