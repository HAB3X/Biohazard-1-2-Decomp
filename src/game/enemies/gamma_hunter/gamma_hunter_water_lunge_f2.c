/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_water_lunge_f2.c */
/* Action 2, step 1: lunges out of the water at its target. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamma_hunter_decls.h"
#include "gamma_hunter_water_lunge_f2_decls.h"

/* Action 2, step 1: lunges out of the water at its target. When something lies between them it comes up 50 units
   off that surface, 170 below the floor above the target, facing that surface, and lunges (motion 0x11), hitting with
   bank 0x4E from frame 16 for a few frames more (D_0023A838, by gOptionsHalfRate) and grabbing a target it can take
   (action 2, step 2). Then it springs back down under the water over 16 game frames (motion 0x12) and goes back to
   action 1, step 3; with nothing in the way it goes straight back.
   File 2 hits with bank 0x4F and also sets status bit 0x2000 when it grabs.
   File 2 only. */
void GammaHunter_LungeFromWaterStepF2(Thing *t) {
    GammaAmbushView *v = (GammaAmbushView *)t;
    GammaReach reach = D_0023A838;
    Thing *target;
    s32 type;
    u8 kind;
    Vec3 hit;
    Vec3 normal;

    target = t->target;
    if (target == NULL) {
        return;
    }
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (Grid_ShortenSegment(
                t->pos, target->pos, &hit.x, &normal.x, -1, 0, &type)) {
            Vec3 zero = {0};
            Vec3 at;
            f32 h;

            at = *(Vec3 *)target->pos;
            at.y += 200.0f;
            h = Coll_GetFloorHeight(&at.x, &kind, 0xFF);
            t->pos[0] = hit.x + 50.0f * normal.x;
            t->pos[2] = hit.z + 50.0f * normal.z;
            t->pos[1] = h - 170.0f;
            t->rot[1] = Geom_HeadingTo(&normal.x, &zero.x);
        } else {
            GammaHunter_StartAction(t, 1, 3);
        }
        v->canGrab = 0;
        GammaHunter_PlayMotion(t, 0x11, 0.0f);
        break;
    case 1:
        t->moveFlags |= 5;
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            break;
        }
        if (!(t->layers[0].frame < 16.0f) && t->layers[0].frame < 16.0f + reach.v[gOptionsHalfRate[0]]) {
            v->bits &= ~1;
            Sound_StartFromBank((SndOwner *)t, VER(0x4E, 0x4F), 1);
            break;
        }
        if (v->canGrab == 1 && func_0057E600(t)) {
            t->enemyFlags |= 0x2000; /* File 2 also sets status bit 0x2000 */
            GammaHunter_StartAction(t, 2, 2);
        }
        break;
    case 2: {
        Vec3 d;

        t->act[2]++;
        t->timer1 = 16 / gFrameStep;
        d = D_006D6310;
        flvecRotY(&d, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        v->step[0] = d.x / t->timer1;
        v->step[2] = d.z / t->timer1;
        v->step[1] = (t->waterY - 135.0f - t->pos[1]) / t->timer1;
        GammaHunter_PlayMotion(t, 0x12, 0.0f);
        break;
    }
    case 3:
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 1, 3);
        }
        if (--t->timer1 > 0) {
            Vec3_Add(t->pos, t->pos, v->step);
        }
        break;
    }
}
