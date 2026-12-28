/* BOTH GAMES | game > enemies > licker > licker_pounce.c */
/* PounceLicker (type 0): action 2, step 2, the pounce on its target (Licker_PounceStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "game.h"
#include "options.h"
#include "vu0.h"
#include "enemy_update.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_licker_decls.h"

#ifdef VERSION_F2
/* File 2's own versions of these. */
#define Licker_ChangeAction \
    Licker_StartActionSavingOld
#define Licker_SetMotion \
    Licker_SetMotionF2
#define Enemy_TakeTouchedAsTarget Enemy_TakeCachedTarget
#endif

/* The licker's flags, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x115];
    u8 unk115;               /* 0x115: the actor's contactFlags; mark 1 leaves it out of hits and touching */
} PounceLicker;

/* The bones of a model that object.h and model.h do not name yet. */
typedef struct {
    u8 unk0[0x870];
    Mat44 *unk870;
    u8 unk874[0x890 - 0x874];
    Mat44 *unk890;
} PounceModelBones;

void Licker_SetMotion(Thing *t, s32 motion,
                                                                                     f32 start);
void Licker_LeaveRestingPoseStep(Thing *t);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);

/* Code note: the original was built with other compiler settings here (match: built as -O4,s, like its neighbours in
   File 1's licker_steps_f1.c); the pragma lines below switch to them so the rebuilt code is the same. */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on
/* Action 2 (attacking), step 2: the licker leaps at its target. It runs every frame of the leap; you hear its cry
   and see it spring at you, its body stretching or shrinking so it lands at your height. When it gets hold of a
   player or partner it goes to step 3 (holding); when the leap ends without a catch it crouches and waits (action 1,
   step 13; step 10 in File 2). File 2 also sets enemy flag 0x2000 (the mark it keeps while a grab lasts).
   Pieces: 0 start the leap; 1 the leap; 12 and 13 first crouch (Licker_LeaveRestingPoseStep).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_PounceStep(Thing *t) {
    PounceLicker *licker = (PounceLicker *)t;
    DrawObjFull *target = t->target;
    f32 factor;
    f32 height;
    Mat44 *bone;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Licker_SetMotion(t, 0x1C, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* How much to stretch its body at the top of the leap (unkC40, 1 is its own size): the leap's motion
           (0x1C) covers 95 game units; this answers how the height between the licker and a bone of the target's
           model (its height in the target's model list at 0x870) compares, after a 69-unit and a 50-unit
           allowance. */
        t->unkC40 = (50.0f + (t->pos[1] - 69.0f - ((PounceModelBones *)target->model)->unk870->m[3][1])) / 95.0f;
        licker->unk115 &= 0xFE; /* its leap may touch someone now */
        Sound_StartFromBank(t, 7, 1); /* its leaping cry (sound 7 of its bank) */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            licker->unk115 |= 1; /* the leap is over: it touches nothing more */
            Licker_ChangeAction(t, 1, VER(0xD, 0xA));
            t->act[2] = 2;
        } else if (t->grabAnswer == 1 && Enemy_TakeTouchedAsTarget(t) != 0) { /* grabAnswer 1: it caught someone */
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000;
#endif
            Licker_ChangeAction(t, 2, 3);
        }
        /* Stretch one bone of its body (the second in its model's list at 0x890) from its own size to unkC40 over
           the first 36 frames of the animation, and back over the rest. */
        if (t->unkC40 != 1.0f) {
            bone = ((PounceModelBones *)t->model)->unk890;
            height = t->layers[0].frame;
            if (height <= 36.0f) {
                factor = 1.0f + (t->unkC40 - 1.0f) / 36.0f * height;
            } else {
                factor = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (height - 36.0f);
            }
            flmatScaleFactor33(bone + 1, 1.0f, 1.0f, factor);
        }
        break;
    case 12:
    case 13:
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}
#pragma pop
