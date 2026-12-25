/* BOTH GAMES | game > enemies > alpha hunter > aim_joints.c */
/* The Alpha Hunter (enemy type 22; the "Hunter" of the game) turning its upper body towards what it aims at.

   Words used here: a model is built on a skeleton of "joints" (bones), each with its own turn. Joint 22 is the one this
   file turns to aim, and joint 13 is the joint it hangs from. Angles are kept as whole numbers, 65536 to a full turn.

   The two games' code is the same.

   Games: Both games.
   Versions: Japanese. */

#include "alpha_hunter.h"
#include "alpha_hunter_actions.h"

/* Turns the Hunter's upper body a little further towards where it wants to aim.

   What the player sees: the Hunter's upper body swings smoothly to face its target, over a few frames, and never turns
   further than about 67 degrees any way.
   When the game runs it: once a frame while the Hunter aims; AlphaHunter_AimBodyAtTarget calls it.
   In: t, the Hunter; v, the three angles it wants (turn about each of the three axes). v is changed on the way.
   Out: nothing; the Hunter's joint 22 is turned.

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_StepAimJoints(Thing *t, s16 *v) {
    Mat44 inv; /* joint 13's turn, undone */
    HunterJointModel *mdl; /* the Hunter's model, seen as a list of joints */
    HunterJointNode **joints; /* the joints */

    /* Keep each wanted angle between -0x2FFF and 0x2FFF (about 67 degrees either way). */
    if (v[0] >= 0x3000) {
        v[0] = 0x2FFF;
    }
    if (v[0] < -0x2FFF) {
        v[0] = -0x2FFF;
    }
    if (v[1] >= 0x3000) {
        v[1] = 0x2FFF;
    }
    if (v[1] < -0x2FFF) {
        v[1] = -0x2FFF;
    }
    if (v[2] >= 0x3000) {
        v[2] = 0x2FFF;
    }
    if (v[2] < -0x2FFF) {
        v[2] = -0x2FFF;
    }
    /* gHunterWork is the Hunter's notebook for aiming. framesLeft is how many frames the swing still has; a new swing
       takes 4. */
    if (gHunterWork->framesLeft <= 0) {
        gHunterWork->framesLeft = 4;
    }
    /* This frame's share: what is still to turn, divided by the frames left. */
    gHunterWork->stepAngles[0] = (v[0] - gHunterWork->aimAngles[0]) / gHunterWork->framesLeft;
    gHunterWork->stepAngles[1] = (v[1] - gHunterWork->aimAngles[1]) / gHunterWork->framesLeft;
    gHunterWork->stepAngles[2] = (v[2] - gHunterWork->aimAngles[2]) / gHunterWork->framesLeft;
    gHunterWork->framesLeft--; /* one frame used */
    /* Turn by that share, and use the angles reached so far from here on. */
    gHunterWork->aimAngles[0] += gHunterWork->stepAngles[0];
    gHunterWork->aimAngles[1] += gHunterWork->stepAngles[1];
    gHunterWork->aimAngles[2] += gHunterWork->stepAngles[2];
    v[0] = gHunterWork->aimAngles[0];
    v[1] = gHunterWork->aimAngles[1];
    v[2] = gHunterWork->aimAngles[2];
    mdl = (HunterJointModel *)t->model;
    joints = mdl->joints;
    /* Add the turn the animation itself gives joint 22. The model keeps it in radians; times 65536 and divided by
       kTwoPi (two pi) makes it the game's whole-number angle, and the 0.5 rounds it. Code note: the row of number
       kind changes in front, (s16)(u16)(s16)(s32), turns the result into a whole number in the same steps as the
       original, so it rebuilds exactly. */
    v[0] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * mdl->joints[22]->euler[0] / kTwoPi);
    v[1] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * mdl->joints[22]->euler[1] / kTwoPi);
    v[2] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * mdl->joints[22]->euler[2] / kTwoPi);
    Mtx_SetAngles(v[0], v[1], v[2], &mdl->joints[22]->mtx); /* build joint 22's turn from the three angles */
    /* The angles were for the room, but a joint's turn is counted from the joint it hangs from. So undo joint 13's
       turn: work out its opposite ("invert") and apply it to joint 22. */
    flmatInvert(&inv, &joints[13]->mtx);
    flmatMul33_2(&joints[22]->mtx, &inv);
}
