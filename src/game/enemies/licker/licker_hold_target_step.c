/* BOTH GAMES | game > enemies > licker > licker_hold_target_step.c */
/* Action 2, step 3. */

#include "licker_hold_target_step_decls.h"

/* Action 2, step 3. Holds its target: plays motion 0x1D four times at most, stretched to the height between the two,
   until the target is free. Then it lets go with motion 0x1E and rests, or falls (action 3 step 4,
   Licker_FallFromSurfaceStep) when it has no health.
   Runs every frame it is in action 2 (Licker_RunAttackAction), step 3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_HoldTargetStep(Thing *t) {
    Licker *licker = (Licker *)t;
    DrawObjFull *target = t->target;
    Vec3 off = D_006DBCD8;
    void *task;
    f32 factor;

    if (target == NULL) {
        return;
    }
#ifdef VERSION_F2
    if (t->act[2] < 3) {
        t->enemyFlags |= 0x2000;
    }
#endif
    switch (t->act[2]) {
    case 0: /* start the hold (motion 0x1D, four loops at most), placed beside the target by its facing */
        t->act[2]++; /* on to the next piece */
        VER(Licker_SetMotion, Licker_SetMotionF2)(t, 0x1D, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 4;
        flvecRotY(&off.x, kTwoPi * (f32)(Licker_GetFacingAngle(t) & 0xFFFF) / 65536.0f);
        t->pos[0] = target->pos[0] + off.x;
        t->pos[2] = target->pos[2] + off.z;
        licker->unkD32 = 1;
        break;
    case 1: /* hold until the target breaks free (grabAnswer 4), is no longer held (motionKind 0xB0), or 4 loops pass */
        if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2]++; /* on to the next piece */
            VER(Licker_SetMotion, Licker_SetMotionF2)(t, 0x1E, 0.0f);
        } else if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                t->act[2]++; /* on to the next piece */
                target->unkB1C[2] = 0x63;
                VER(Licker_SetMotion, Licker_SetMotionF2)(t, 0x1E, 0.0f);
            }
        }
        if (t->layers[0].frame == 18.0f) {
            task = create_callback_task(t, Task_CopyMatricesScaledByFrame);
            if (task != NULL) {
                licker->unkD32 = 0;
                ((u8 *)task)[3] = 0x24;
#ifdef VERSION_F2
                ((u8 *)task)[4] = t->params[0];
#endif
            }
        }
        /* Stretch one of the licker's bones (unk890 + 1) along its length to reach the target's height. */
        t->unkC40 =
            (((ModelBones *)t->model)->unk860->m[3][1] - ((ModelBones *)target->model)->unk870->m[3][1]) / 50.0f /
            t->scale[1];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, t->unkC40);
        break;
    case 2: /* let go (motion 0x1E), shrinking the stretch back; then crouch (step 13), or fall with no health */
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            if (t->hp > 0) {
                VER(Licker_ChangeAction, Licker_StartActionSavingOld)(t, 1, VER(0xD, 0xA));
                t->act[2] = 2;
            } else {
                VER(Licker_ChangeAction, Licker_StartActionSavingOld)(t, 3, 4); /* to Licker_FallFromSurfaceStep */
            }
        }
        if (10.0f == t->layers[0].frame) {
            licker->unkD32 = 1;
        }
        factor = t->unkC40 - (t->unkC40 - 1.0f) / licker->unk1E8 * t->layers[0].frame;
        factor /= t->scale[2];
        flmatScaleFactor33(((ModelBones *)t->model)->unk890 + 1, 1.0f, 1.0f, factor);
        break;
    case 12:
        t->act[2] = 0;
        break;
    }
}
