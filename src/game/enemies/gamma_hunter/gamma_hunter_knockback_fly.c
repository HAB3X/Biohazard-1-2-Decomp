/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_knockback_fly.c */
/* Action 3, step 3: launches the gamma hunter backward from its attacker along a ballistic arc until it reaches the
   floor or water bed, then plays its landing motion and enters action 4 (or action 1 in water when alive). */

#include "gamma_hunter_actions.h"
#include "gamma_hunter_knockback_fly_decls.h"
#include "enums/floor_kind.h"


/* Action 3, step 3: launches the gamma hunter backward from its attacker along a ballistic arc until it reaches the
   floor or water bed, then plays its landing motion and enters action 4 (or action 1 in water when alive).
   Both games. */
void GammaHunter_KnockbackFlyStep(Thing *actor) {
    GammaBallisticView *t = (GammaBallisticView *)actor;
    Vec3 dir;
    Vec3 drift;
    Thing *src = t->e.attacker;
    f32 len;
    f32 floorY;
    u8 floorKind;

    if (src == NULL) {
        return;
    }
    t->e.noFloor = 1;
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->e.rot[1] = Enemy_GetBearingToPlayer((Thing *)t, src->kind);
        t->e.pos[1] += 70.0f;
        PointToPoint(&dir.x, t->e.pos, src->pos);
        dir.y = 0.0f;
        len = flvecCalcLength(&dir.x);
        if (len != 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, 10.0f / len);
        } else {
            dir.z = 0.0f;
            dir.x = 0.0f;
        }
        *(Vec3 *)t->pullVel = dir;
        t->grav = gFrameStep;
        t->e.timer3 = 10;
        GammaHunter_PlayMotion((Thing *)t, 0x29, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        floorKind = t->e.floorKind;
        floorY = t->e.floorY;
        if (t->e.inWater != 0) {
            f32 waterFloor = t->e.waterY - 135.0f;

            if (floorKind == FLOOR_KIND_NONE) {
                floorY = waterFloor;
            } else {
                floorY = (floorY < waterFloor) ? waterFloor : floorY;
            }
        }
        t->pullVel[1] -= t->grav;
        if (--t->e.timer3 > 0) {
            Vec3_Add(t->e.pos, t->e.pos, t->pullVel);
        } else {
            t->e.pos[1] += t->pullVel[1];
        }
        if (floorY < t->e.pos[1] + t->e.rootMove[1]) {
            break;
        }
        if (t->e.inWater != 0) {
            t->e.act[2] = 3;
            if (t->e.hp > 0) {
                drift = D_006D6350;
                t->e.pos[1] = floorY - 15.0f;
                t->e.timer1 = 16 / gFrameStep;
                flvecRotY(&drift.x, kTwoPi * (f32)(s32)(u16)t->e.rot[1] / 65536.0f);
                t->pullVel[0] = drift.x / (f32)t->e.timer1;
                t->pullVel[2] = drift.z / (f32)t->e.timer1;
                t->pullVel[1] = ((t->e.waterY - 135.0f) - t->e.pos[1]) / (f32)t->e.timer1;
                GammaHunter_PlayMotion((Thing *)t, 0x2B, 0.0f);
            } else {
                t->e.pos[1] = floorY;
                GammaHunter_PlayMotion((Thing *)t, 0x33, 142.0f);
            }
        } else {
            t->e.act[2] = 2;
            t->e.pos[1] = floorY;
            GammaHunter_PlayMotion((Thing *)t, 0x2A, 0.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->e.hp > 0) {
                GammaHunter_StartAction((Thing *)t, 4, 0);
            } else {
                GammaHunter_StartAction((Thing *)t, 4, 2);
            }
        }
        GammaHunter_AlignToFloor((Thing *)t, 1);
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->e.hp > 0) {
                GammaHunter_StartAction((Thing *)t, 1, 0);
            } else {
                GammaHunter_StartAction((Thing *)t, 4, 6);
            }
        }
        if (t->e.hp > 0 && --t->e.timer1 > 0) {
            Vec3_Add(t->e.pos, t->e.pos, t->pullVel);
        }
        break;
    }
}
