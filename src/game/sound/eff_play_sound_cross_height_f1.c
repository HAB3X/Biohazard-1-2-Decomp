/* FILE 1 ONLY | game > sound > eff_play_sound_cross_height_f1.c */
/* Room sound tasks that follow a room model and play a sound by its height, File 1.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "game_sound_decls.h"

extern Obj250L *gRoomModelList;

/* A room task (a small job the game runs every frame) of the scenario "Outbreak" (its table D_006DA3A0): follows one
   of the room's moving models and, while that model is lower than -199 game units, plays sound 0x2E or 0x2F (even
   odds; which sounds these are has not been checked) at it every 30 frames (one second: the count drops by 1 a
   frame, 30 a second). You hear it from where the model is. The model is the one with id D_23AAE8[e->unk4] (0x16,
   0x17 or 0x1D: the task's own byte picks one of the list). With no such model in the room the task ends.

   When the game runs it: once a frame while the task lives. In: e, the task. Out: nothing.
   Pieces (act[0]): 0 find the model, running on into 1; 1 follow and play; 2 end.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void emit_random_sound_below_height(Obj250L *e) {
    Obj250L *target;
    f32 at[3];

    switch (e->act[0]) {
    case 0:
        for (target = gRoomModelList; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == D_23AAE8[e->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            e->act[0] = 2;
            break;
        }
        e->target = target;
        e->timer0 = 0;
        e->act[0]++;
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        target = e->target;
        flmatGetTrans(at, (f32 *)target->mtx);
        at[0] += target->pos.x;
        at[1] += target->pos.y;
        at[2] += target->pos.z;
        if (e->timer0 == 0) {
            if (at[1] < -199.0f) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(at, 0x2E);
                } else {
                    request_bank2_sound_remapped(at, 0x2F);
                }
                e->timer0 = 30;
            }
        } else {
            e->timer0--;
        }
        break;
    case 2:
        Task_Free(e);
        break;
    }
}

/* Each of the three groups: the height that sets off the sound, and the list of room model ids to follow (lists in
   the main program). */
f32 D_007081F8[3] = { -300.0f, -290.0f, -300.0f };
u16 *D_00708208[3] = { D_0023B340, D_0023B348, D_0023B350 };

/* A room task of the scenario "Decisions, Decisions" (its table D_00707F30): follows one of the room's moving models
   (number idx of its group's list of model ids) and plays sound 0x2E or 0x2F (even odds; which sounds these are has
   not been checked) at it each time it drops past its group's height (the table D_007081F8: -300, -290 or -300 game
   units). You hear it as the model goes down past that point. With no such model in the room the task ends.

   When the game runs it: once a frame while the task lives. In: fxIn, the task. Out: nothing.
   Pieces (step): 0 find the model, running on into 1; 1 follow and play; 2 end.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Eff_PlaySoundCrossHeight(Obj250L *fxIn) {
    HeightCrossFx *e = (HeightCrossFx *)fxIn;
    Obj250L *target;
    u16 *ids;
    f32 at[3];

    switch (e->step) {
    case 0:
        ids = D_00708208[e->group];
        for (target = gRoomModelList; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == ids[e->idx]) {
                break;
            }
        }
        if (target == NULL) {
            e->step = 2;
            break;
        }
        e->target = target;
        e->prevY = target->pos.y;
        e->step++;
        e->threshY = D_007081F8[e->group];
        /* fall through: piece 0 runs on into piece 1 in the same frame */
    case 1:
        target = e->target;
        flmatGetTrans(at, (f32 *)target->mtx);
        at[0] += target->pos.x;
        at[1] += target->pos.y;
        at[2] += target->pos.z;
        if (target->pos.y <= e->threshY && !(e->prevY <= e->threshY)) {
            if (random_number(1) & 1) {
                request_bank2_sound_remapped(at, 0x2E);
            } else {
                request_bank2_sound_remapped(at, 0x2F);
            }
        }
        e->prevY = target->pos.y;
        break;
    case 2:
        Task_Free(fxIn);
        break;
    }
}
