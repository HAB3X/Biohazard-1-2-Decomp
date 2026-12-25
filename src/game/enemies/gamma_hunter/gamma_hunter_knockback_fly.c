/* BOTH GAMES | game > enemies > gamma hunter > gamma_hunter_knockback_fly.c */
/* The gamma hunter: thrown back through the air by a hard hit.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "gamma_hunter_actions.h"
#include "gamma_hunter_knockback_fly_decls.h"
#include "enums/floor_kind.h"


/* Action 3, step 3: the gamma hunter is thrown back by a hard hit.

   What the player sees: the hunter flies backwards away from whoever hit it, in an arc, and lands on the floor or
   splashes into the water.
   When the game runs it: once a frame while the hunter is in action 3, step 3.
   In: actor, the hunter. Out: nothing. Without an attacker noted, nothing happens.

   The pieces, by the number in act[2]:
     0  face the attacker, lift 70 game units, and set a speed of 10 game units a frame straight away from them; start
       the flying animation (0x29). Its pull down (gravity) is gFrameStep: 2 game units a frame faster each frame in
       play
     1  fly: it falls faster each frame; the sideways move lasts 10 frames. When it reaches the floor (or, in water, the
       bed 135 below the surface): on land, the landing animation (0x2A, piece 2); in water, alive, it swims off: from
       15 game units below where it landed it drifts 75 game units back (D_006D6350) and up to 135 under the surface
       over 16 60ths of a second (8 frames), in the swim-off animation (0x2B, piece 3); in water, dead, the sinking
       animation (0x33, from its animation frame 142)
     2  on land: play the landing, tilted along the slope; then lie down (action 4, step 0), or lie dead (step 2)
     3  in water: play the animation; alive, back to action 1, step 0; dead, action 4, step 6
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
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
