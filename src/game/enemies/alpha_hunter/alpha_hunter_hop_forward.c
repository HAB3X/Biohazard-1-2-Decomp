/* BOTH GAMES | game > enemies > alpha hunter > alpha_hunter_hop_forward.c */
/* The alpha hunter, MA-124 (enemy type 22): its hop forward, step 6 of the moving action. */

#include "alpha_hunter_hop_forward_decls.h"

/* Action 1, step 6. A hop: plays the take-off (motion 4), leaves the ground on its frame 18 moving 20 game units a
   frame along its heading and 32 up, falls (3.2 game units a frame are taken off the rising speed each frame, the
   word gHunterHopGravity) until it lands, plays the landing (motion 5) and chooses what to do next. Nothing can hit it
   until it is off the ground, in File 2 until frame 30 of the take-off.
   Runs every frame it is in action 1 (AlphaHunter_RunMoveAction), step 6. */
void AlphaHunter_HopForward(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        VER(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionF2)(t, 4);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        break;
    case 1:
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++; /* on to the next piece */
            t->accel[0] = 20.0f * Angle_Sin16(t->rot[1]);
            t->accel[1] = 32.0f;
            t->accel[2] = 20.0f * Angle_Cos16(t->rot[1]);
            t->noFloor = 1; /* it is not put on the floor */
        }
        break;
    case 2:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        /* In the air: its body turn (a quaternion, four numbers for a turn) comes from the hunters' shared pose,
           with nothing left over to blend. */
        t->bodySphere = *gHunterPoseSources[0]->pose;
        t->sphereVec = t->bodySphere;
        t->prevSphereVec = t->sphereVec;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
#ifdef VERSION_F2
        if (t->layers[0].frame < 30.0f) {
            t->noHitTimer = NO_HIT_FOREVER;
        }
#endif
        Vec3_Add(t->pos, t->pos, t->accel);
        t->accel[1] += gHunterHopGravity;
        if (t->accel[1] <= 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->bodySphere = *gHunterPoseSources[0]->pose;
        t->sphereVec = t->bodySphere;
        t->prevSphereVec = t->sphereVec;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, t->accel);
        t->accel[1] += gHunterHopGravity;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floorY;
            t->noFloor = 0;
            VER(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionNoBlendF2)(t, 5);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}
