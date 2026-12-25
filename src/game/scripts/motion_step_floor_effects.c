/* BOTH GAMES | game > scripts > motion_step_floor_effects.c */
/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x17 by the motion now playing, and at frame 110 of 0x17
   puts effect 0x81 on the floor under two bones of its model; then hands over to Enemy_RecoverFromHit unless
   feature 0x27 is off. */

#include "motion_step_floor_effects_decls.h"

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x17 by the motion now playing, and at frame 110 of 0x17 puts
   effect 0x81 on the floor under two bones of its model; then hands over to Enemy_RecoverFromHit unless feature 0x27 is
   off. Alongside (act[3]), motion D_0070958E swaps its shadow from frame 104 to frame 284. Runs every frame while the
   enemy is in this action; you see dust rise under its feet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scr_MotionStepSpawningFloorEffects(Thing *t) {
    Mat44 m;
    f32 *bone;

    switch (t->act[2]) {
    case 0xFF:
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, 0x17, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, 0x17, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            Enemy_StartMotionForSet(t, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 110.0f)) {
            t->act[2]++; /* on to the next piece */
            VER(t->unkD6D[0], ((LeapsView *)t)->landed) = 1;
            flmatInit(&m);
            bone = FIELD(t->model, f32 *, 0x8C4);
            bone[13] = t->floorY;
            Effect_SpawnWithCounter(0x81, &m, &bone[12], 0);
            bone = FIELD(t->model, f32 *, 0x8D0);
            bone[13] = t->floorY;
            Effect_SpawnWithCounter(0x81, &m, &bone[12], 0);
        }
        break;
    case 3:
        if (!disabled_feature_query_zero(0x27) && Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070958E[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 104.0f)) {
            t->act[3] = 1;
            t->shadowDef = D_00707D74[1];
            t->unkC80 = 1;
            t->unkC81 = 1;
            t->postureQuat.v[2] = (f32)(u32)((u16 *)D_00709280)[0];
            t->unkC68 = (f32)(u32)((u16 *)D_00709280)[1];
        }
        break;
    case 1:
        if (D_0070958E[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 284.0f)) {
            t->act[3]++;
            t->shadowDef = D_00707D74[0];
        }
        break;
    }
}
