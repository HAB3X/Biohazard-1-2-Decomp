/* BOTH GAMES | game > scripts > motion_step_floor_effects.c */
/* One attack of the Thanatos that a room's script drives, the one that raises dust and shakes the camera: step 2 of his
   action 2 (attack). The steps of that action run from the list D_00709250 (Enemy_RunActionWithTimer).
   Games: Both games.
   Versions: Japanese. */

#include "motion_step_floor_effects_decls.h"

/* His motions this step uses, as rows of his motion table (D_00709500). */
#define MOTION_FIRST 4      /* when this one is playing, MOTION_LEAD_IN comes before the attack */
#define MOTION_LEAD_IN 5
#define MOTION_ATTACK 23

/* Raises dust on the floor under one bone of his model.
   Games: Both games.
   Versions: Japanese. */
static inline void RaiseDustUnderBone(Thing *t, Mat44 *m, s32 n) {
    FlBone *bone = ((FlBone **)t->model->blockTable)[n];

    bone->world[3][1] = t->floorY;
    Effect_SpawnWithCounter(0x81, m, bone->world[3], 0);
}

/* The scripted Thanatos's third attack: partway through its motion dust rises under two of his bones and the camera
   shakes. Runs every frame while he is in this step of his attack.
   Pieces (act[2]):
     255 (0xFF)  start, and tell the other players (message 0x3C)
     0           start, telling no one
     1           the lead-in motion, which only follows his motion 4; then the attack (motion 23)
     2           the attack, up to its frame 110: there the dust rises and the camera's three jolts start
     3           the rest of it; then Enemy_RecoverFromHit, unless switch 0x27 of the game's feature switches holds him
   Beside that, act[3] watches the attack's frames: at frame 104 his shadow changes and his collision sphere starts to
   grow, by 80 game units a frame up to 450 (Thanatos_StepRampValue moves it; unkC80 and unkC81 switch it on, unkC68 is
   the step and postureQuat.v[2] the limit); at frame 284 he gets his own shadow back.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scr_MotionStepSpawningFloorEffects(Thing *t) {
    Mat44 m;

    switch (t->act[2]) {
    case 0xFF:
        if (D_00709500[MOTION_FIRST].motion != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, MOTION_ATTACK, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, MOTION_LEAD_IN, 0, 0.0f, 5.0f);
            t->contactFlags |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        if (D_00709500[MOTION_FIRST].motion != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, MOTION_ATTACK, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, MOTION_LEAD_IN, 0, 0.0f, 5.0f);
            t->contactFlags |= 1;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            Enemy_StartMotionForSet(t, MOTION_ATTACK, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (t->layers[0].frame >= 110.0f) {
            t->act[2]++;
            ((LeapsView *)t)->cameraShake = 1;
            flmatInit(&m);
            RaiseDustUnderBone(t, &m, 41);
            RaiseDustUnderBone(t, &m, 44);
        }
        break;
    case 3:
        if (!disabled_feature_query_zero(0x27) && Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            Enemy_RecoverFromHit(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_00709500[MOTION_ATTACK].motion == (u16)t->layers[0].motion && t->layers[0].frame >= 104.0f) {
            t->act[3] = 1;
            t->shadowDef = D_00707D74[1];
            t->unkC80 = 1;
            t->unkC81 = 1;
            t->postureQuat.v[2] = D_00709280[0].limit;
            t->unkC68 = D_00709280[0].step;
        }
        break;
    case 1:
        if (D_00709500[MOTION_ATTACK].motion == (u16)t->layers[0].motion && t->layers[0].frame >= 284.0f) {
            t->act[3]++;
            t->shadowDef = D_00707D74[0];
        }
        break;
    }
}
