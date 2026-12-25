/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_water_lunge_f2.c */
/* The gamma hunter, File 2: lunging out of the water at its target.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamma_hunter_decls.h"
#include "gamma_hunter_water_lunge_f2_decls.h"

/* Action 2, step 1: the gamma hunter lunges out of the water.

   What the player sees: the hunter comes up at the edge nearest the character, lunges, and bites or grabs. Then it
   drops back under the water.
   When the game runs it: once a frame while the hunter is in action 2, step 1.
   In: t, the hunter. Out: nothing. Without a target, nothing happens.

   The pieces, by the number in act[2]:
     0  find the edge between it and the target: come up 50 game units out from it, 170 below the floor the target
       stands on, facing the edge; start the lunge (animation 0x11). With no edge between them, go back to action 1,
       step 3
     1  the lunge: from animation frame 16, for 2 animation frames in play (D_0023A838, 1 at 60 a second), its bite can
       hurt and its bite sound 0x4F plays. If it touched someone it can take (func_0057E600, File 2's helper that takes
       the touched player as its target; its name is still an address), it grabs (action 2, step 2) and sets enemy flag
       0x2000 while it holds them
     2  set up the drop back: over 16 60ths of a second (8 frames), 75 game units back and down to 135 below the water's
       surface (animation 0x12)
     3  drop back; then action 1, step 3
   Name: worked out from what it does.

   How the games differ: File 1's copy plays sound 0x4E and does not set enemy flag 0x2000 on a grab.

   Games: File 2 only.
   Versions: Japanese. */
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
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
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
        t->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            break;
        }
        if (!(t->layers[0].frame < 16.0f) && t->layers[0].frame < 16.0f + reach.v[gOptionsHalfRate[0]]) {
            v->bits &= ~1;
            Sound_StartFromBank((SndOwner *)t, VER(0x4E, 0x4F), 1);
            break;
        }
        if (v->canGrab == 1 && func_0057E600(t)) {
            t->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone */
            GammaHunter_StartAction(t, 2, 2);
        }
        break;
    case 2: {
        Vec3 d;

        t->act[2]++; /* on to the next piece */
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
