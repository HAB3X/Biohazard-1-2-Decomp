/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_drafts_f1.c */
/* GAME.BIN (File 1): guarded drafts of large functions that behave like the original but are not byte-matched. Each
   sits
   under NON_MATCHING with one line on what differs; the original assembly still builds. */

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
/* Lets go of the room object the actor pushes: back to the first action with the stop motion. */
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

/* Keeps hold of the room object: waits in action 1, step 0xAF. */
#define HOLD_GRID_SLOT(o) \
    do {                    \
        o->act[0] = 1;      \
        o->act[1] = 0xAF;   \
        o->act[2] = 0;      \
        o->act[3] = 0;      \
        Char_SaveStart(o);  \
    } while (0)

/* Decides, from the server's answer (online) or the number of other actors sharing the room object, whether the actor
   keeps pushing it or lets go. Returns 1 when the actor changed action, else 0.
   File 1 only. */
s32 route_grid_slot_request_by_answer(DrawObjFull *o) {
    s32 limit;

    if (o->unkCB0 == 0) {
        RELEASE_GRID_SLOT(o);
        return 1;
    }
    if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
        o->serverAnswer = 0;
    }
    switch (o->serverAnswer) {
    case 1:
        o->serverAnswer = 0;
        limit = Grid_GetParameter4(o->unkCB0, 1);
        if (limit < (u8)count_other_actors_in_motion_8(o) + 1) {
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        }
        limit = Grid_GetRequestThreshold(o->unkCB0);
        if ((u8)count_other_actors_in_motion_8(o) + 1 < limit) {
            o->pushFrames = 0;
            RELEASE_GRID_SLOT(o);
            return 1;
        }
        HOLD_GRID_SLOT(o);
        return 1;
    case 2:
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
    default:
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
