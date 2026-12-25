/* BOTH GAMES | game > enemies > regis licker > regis_licker_pull_held_victim.c */
/* Action 2, step 2: holds the snared victim in motion 6 while scaling its tongue, then finishes the pull in motion
   7. */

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

/* Action 2, step 2: holds the snared victim in motion 6 while scaling its tongue, then finishes the pull in
   motion 7.
   Both games. */
void RegisLicker_PullHeldVictimF2(Thing *t) {
    Thing *target = t->target;
    s16 diff;
    s32 absDiff;
    s16 step;
    RegisTask *task;
    f32 s;

    if (target == NULL) {
        return;
    }
#ifdef VERSION_F2
    t->enemyFlags |= 0x2000;
#endif
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, 6, 0.0f);
        Actor_SetTrackRestartMarks(t);
        t->timer1 = 4;
        ((RegisView *)t)->unkD32 = 1;
        break;
    case 1:
        if (VER(gOptionsScenario[0] == 2 && gOptionsScenario[1] == 0x23,
                gOptionsScenario[0] >= 0x15 && gOptionsScenario[0] < 0x18)) {
            diff = -t->rot[1];
            absDiff = diff < 0 ? -diff : diff;
            step = absDiff / 2;
            if (step != 0) {
                t->rot[1] += S16_ClampAbs(diff, step);
            }
        }
        if (t->grabAnswer == 4 || ((RegisView *)target)->grabMotion != 0xB0) {
            t->act[2]++;
            RegisLicker_StartMotion(t, 7, 0.0f);
        } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            target->grabAnswer = 0x63;
            RegisLicker_StartMotion(t, 7, 0.0f);
        }
        if (t->motionTracks[0].frame == 10.0f) {
            task = create_callback_task(t, Task_CopyTargetAnchor);
            if (task != NULL) {
                ((RegisView *)t)->unkD32 = 0;
                task->kind = 0x23;
            }
        }
        t->unkC40 = (((RegisBones *)t->model)->headBone->world[3][1] -
                     ((RegisBones *)target->model)->targetBone->world[3][1]) /
                    50.0f / t->scale[1];
        flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, t->unkC40);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                RegisLicker_ChooseNextAction(t);
            } else {
                RegisLicker_SetAction(t, 4, 0);
            }
        }
        if (t->motionTracks[0].frame == 34.0f) {
            ((RegisView *)t)->unkD32 = 1;
        }
        s = t->unkC40 - t->motionTracks[0].frame * ((t->unkC40 - 1.0f) / t->motionTracks[0].endFrame);
        s /= t->scale[2];
        flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, s);
        break;
    }
}
