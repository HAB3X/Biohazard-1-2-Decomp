/* FILE 1 ONLY | game > enemies > regis licker > regis_licker_pull_held_victim_f1.c */
/* The Regis Licker (enemy type 20), File 1: catching a victim with its tongue and pulling them in.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "item.h"
#include "job.h"
#include "options.h"
#include "vu0.h"
#include "regis_licker.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_licker_decls.h"
#include "game_enemies_regis_licker_decls.h"




/* Action 2, step 1: the Regis Licker shoots its tongue at its target.

   What the player sees: the licker's head turns to the character and its tongue shoots out and back. A character it
   touches is caught.
   When the game runs it: once a frame while the licker is in action 2, step 1.
   In: t, the licker. Out: nothing. Without a target, nothing happens.

   The pieces, by the number in act[2]:
        0  start the tongue animation (5); aim at one bone of the target; work out how long the tongue must stretch
           (up to 300 game units); its tongue can catch now (its tongue sound, 0x3F of its bank, plays)
        1  play it. Caught someone it can take: step 2 (the pull). The animation ended first: choose the next
           action. Each frame the head bone is turned at the aim point and the tongue bone is stretched: out until
           frame 36, then back
   Name: worked out from what it does.

   How the games differ: File 2's copy is RegisLicker_TongueSnareF2.

   Games: File 1 only.
   Versions: Japanese. */
void RegisLicker_TongueSnare(Thing *t) {
    RegisVec3 baseAxis = D_006D64F0;
    f32 dir[3];
    RegisVec3 headPos;
    Mat44 m;
    f32 q[4];
    Thing *target = t->target;
    f32 dist;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 5, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        *(RegisVec3 *)t->goalPos = *(RegisVec3 *)((RegisBones *)target->model)->targetBone->world[3];
        /* After frame 40 the aim point drifts back toward the licker at this speed: the whole way in 38 60ths of a
           second (about two thirds of a second), times gFrameStep for each frame. */
        t->vel[0] = (t->pos[0] - t->goalPos[0]) / 38.0f * gFrameStep;
        t->vel[1] = 0.0f;
        t->vel[2] = (t->pos[2] - t->goalPos[2]) / 38.0f * gFrameStep;
        headPos = *(RegisVec3 *)((RegisBones *)t->model)->headBone->world[3];
        dist = flvecCalcDistance(headPos.v, t->goalPos);
        if (!(dist <= 300.0f)) {
            dist = 300.0f;
        }
        t->unkC40 = dist / (headPos.v[1] - t->goalPos[1]); /* the tongue's stretch (1 is its own length) */
        t->grabAnswer = 0;
        t->contactFlags &= ~1;
        Sound_StartFromBank(t, 0x3F, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            RegisLicker_ChooseNextAction(t);
        } else if (t->grabAnswer == 1 && Enemy_TakeTouchedAsTarget(t) != 0) {
            RegisLicker_SetAction(t, 2, 2);
        }
        /* Turn the head bone to point at the aim point. */
        headPos = *(RegisVec3 *)((RegisBones *)t->model)->headBone->world[3];
        PointToPoint(dir, t->goalPos, headPos.v);
        if (dir[0] != 0.0f || dir[1] != 0.0f || dir[2] != 0.0f) {
            flvecRotY(dir, kTwoPi * (f32)(s32)(u16)(-t->rot[1]) / 65536.0f);
            flvecNormalize(dir);
            Quat_FromDirections(baseAxis.v, dir, q);
            flQuatCnv(q, &m);
            flmatMul33_2(((RegisBones *)t->model)->headBone->local, &m);
        }
        if (!(t->motionTracks[0].frame < 40.0f)) {
            Vec3_Add(t->goalPos, t->goalPos, t->vel);
        }
        /* Stretch the tongue bone along its length. */
        if (t->unkC40 != 1.0f) {
            f32 s;
            f32 f = t->motionTracks[0].frame;

            if (f <= 36.0f) {
                s = 1.0f + (t->unkC40 - 1.0f) / 36.0f * f;
            } else {
                s = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (f - 36.0f);
            }
            s /= t->scale[2];
            flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, s);
        }
        break;
    }
}

/* Action 2, step 2: the Regis Licker holds a caught victim and pulls them in.

   What the player sees: the licker holds the character on its tongue; when the character breaks free or the hold runs
   out, the tongue lets go and snaps back.
   When the game runs it: once a frame while the licker is in action 2, step 2.
   In: t, the licker. Out: nothing.

   The pieces, by the number in act[2]:
        0  start the holding animation (6), to be played 4 times
        1  hold. The victim broke free (answer 4) or is no longer in its "being held" state: let go (animation 7).
           The 4 plays are used up: let go and tell the victim (answer 0x63). The tongue is kept as long as the gap
           between the licker's head and the victim. At frame 10 a small task starts that keeps the victim on the
           tongue's end
        2  the tongue shrinks back as the letting-go animation plays; then choose the next action, or die if it has
           no health left

   In Hellfire (scenario 2), room 0x23, the licker also turns toward heading 0 while it holds.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void RegisLicker_PullHeldVictim(Thing *t) {
    Thing *target = t->target;
    s16 diff;
    s32 absDiff;
    s16 step;
    RegisTask *task;
    f32 s;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(t, 6, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 4;
        ((RegisView *)t)->unkD32 = 1; /* its "let go" byte: Task_CopyTargetAnchor stops while it is set */
        break;
    case 1:
        if (gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23) {
            diff = -t->rot[1];
            absDiff = diff < 0 ? -diff : diff;
            step = absDiff / 2;
            if (step != 0) {
                t->rot[1] += S16_ClampAbs(diff, step);
            }
        }
        if (t->grabAnswer == 4 || ((RegisView *)target)->grabMotion != 0xB0) {
            t->act[2]++; /* on to the next piece */
            RegisLicker_StartMotion(t, 7, 0.0f);
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            target->grabAnswer = 0x63;
            RegisLicker_StartMotion(t, 7, 0.0f);
        }
        if (t->motionTracks[0].frame == 10.0f) {
            task = create_callback_task(t, Task_CopyTargetAnchor);
            if (task != NULL) {
                ((RegisView *)t)->unkD32 = 0; /* holding: the job may run */
                task->kind = 0x23; /* the job moves bone 35 (0x23) of the licker's model, a bone of its tongue */
            }
        }
        t->unkC40 = (((RegisBones *)t->model)->headBone->world[3][1] -
                     ((RegisBones *)target->model)->targetBone->world[3][1]) /
                    50.0f / t->scale[1];
        flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, t->unkC40);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                RegisLicker_ChooseNextAction(t);
            } else {
                RegisLicker_SetAction(t, 4, 0);
            }
        }
        if (t->motionTracks[0].frame == 34.0f) {
            ((RegisView *)t)->unkD32 = 1; /* let go: the job ends */
        }
        s = t->unkC40 - t->motionTracks[0].frame * ((t->unkC40 - 1.0f) / t->motionTracks[0].endFrame);
        s /= t->scale[2];
        flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, s);
        break;
    }
}

