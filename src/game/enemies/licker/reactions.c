/* BOTH GAMES | game > enemies > licker > reactions.c */
/* The Licker (enemy type 0): turning to line up with a wall before climbing it, and being knocked off into the air.

   How to read it: act[0] is the enemy's action, act[1] the step of that action, act[2] how far through the step it is.
   The game calls the step's function once a frame. Angles are whole numbers, 65536 to a full turn; "yaw" is the
   direction something faces, seen from above.

   How the games differ: the step that follows the turn has a different number in each game (0x11 in File 1, 0xE in File
   2).

   Games: Both games.
   Versions: Japanese. */
// cc: mwcps2-3.0b52-030722 -O4,s -str readonly

#include "licker.h"

/* The Licker turns on the spot until it is square to a wall, then goes on to climb it.

   What the player sees: before a Licker climbs a wall it swings round to face it squarely.
   When the game runs it: once a frame while the Licker is in this step of action 1.
   In: t, the Licker. Out: nothing; the Licker itself is changed.

   The pieces, by the number in t->act[2]:
        0           work out how far to turn; start the turning animation, or go straight on if already square
        1           turn a fixed amount each frame until the count runs out, then go on to the climbing step
        0xA, 0xB    the Licker was resting on a wall or ceiling: leave that pose first

   How the games differ: the climbing step is step 0x11 (17) in File 1 and 0xE (14) in File 2.

   Name: worked out from what it does (the "// src: BEHAVIOUR" line below is the tag our naming check reads for that).
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (wall-alignment turn)
void Licker_TurnToSurface(Thing *t) {
    /* the same Licker, seen through a list of the fields these reactions use */
    LickerReactView *v = (LickerReactView *)t;
    s16 yawDiff; /* how far it has to turn; negative is one way, positive the other */

    switch (t->act[2]) {
    case 0:
        /* Piece 0: how far to turn? Two ways to find out, chosen by alignStep. */
        t->act[2]++;
        /* @bug (in the original game): if alignStep is neither 0 nor 1, yawDiff is never given a value and holds
           whatever was in memory. Whether that ever happens in play is not known. */
        /* Way 0: feel for the surfaces around it; the answer is the turn to the nearest one. */
        if (v->alignStep == 0) {
            yawDiff = Licker_ProbeSurfaces(t, NULL, NULL);
        /* Way 1: the turn from its own heading to the direction it noted earlier (refVec: the out direction of the
           surface it last bounced off or met). */
        } else if (v->alignStep == 1) {
            Vec3 origin = {0};

            yawDiff = Geom_HeadingTo(v->refVec, &origin.x) - t->rot[1];
        }
        /* A turn is needed: pick the turning animation by direction (0xC one way, 0xD the other), and the turn for each
           frame: 585 a tick (about 3 degrees), times the ticks in a frame. */
        if (yawDiff != 0) {
            if (yawDiff < 0) {
                Licker_RequestMotion(t, 0xC, 0.0f);
                t->turnStep = gFrameStep * -585;
            } else {
                Licker_RequestMotion(t, 0xD, 0.0f);
                t->turnStep = gFrameStep * 585;
            }
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
            /* How many frames the turn takes: the size of the turn divided by 512. (The field is named fallTimer after
               its other use, in the fall below.) */
            if (yawDiff < 0) {
                yawDiff *= -1;
            }
            v->fallTimer = yawDiff / 512;
        } else {
            /* Already square: go straight to the climbing step. */
            Licker_SetAction(t, 1, VER(0x11, 0xE));
        }
        break;
    case 1:
        /* Piece 1: count down. At the end, go to the climbing step. */
        if (--v->fallTimer < 0) {
            Licker_SetAction(t, 1, VER(0x11, 0xE));
        } else {
            v->rootLock = 1; /* the animation must not move it while it turns */
            t->rot[1] += t->turnStep;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* keep the animation going */
        break;
    case 0xA:
    case 0xB:
        /* Pieces 0xA and 0xB: handled by the step that takes it out of its resting pose. */
        Licker_LeaveRestingPoseStep(t);
        break;
    }
}

/* The Licker is knocked off a wall or ceiling: it is pushed away from whoever hit it and drops to the floor.

   What the player sees: you hit a Licker that is up on a wall or ceiling; it flies back from you and falls to the
   ground.
   When the game runs it: once a frame while the Licker is in this step of its "hurt" action (action 3). Nothing happens
   if nobody is noted as having hit it.
   In: t, the Licker. Out: nothing; the Licker itself is changed. It ends in action 4, step 0 (down).

   The pieces, by the number in t->act[2]:
        0  work out the push and the drop, start the fall and the falling animation (0x28)
        1  move it each frame; when the fall is over, put it on the floor and go to action 4

   Where it sits: action 3 (hurt), step 5; Licker_TakeHit sends it here when a licker falling off the ceiling or
   jumping down is hit.
   Name: worked out from what it does (the "// src: BEHAVIOUR" line below is the tag our naming check reads for that).
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 3 recoil and fall)
void Licker_RecoilAndFall(Thing *t) {
    /* the same Licker, seen through a list of the fields these reactions use */
    LickerReactView *v = (LickerReactView *)t;
    Thing *src; /* whoever hit it */
    Vec3 delta; /* the push: the way from the attacker to the Licker */
    f32 height; /* how far it has to drop */
    f32 len; /* the length of the push before it is scaled */

    src = v->hitBy;
    if (src == NULL) {
        return;
    }
    v->airborne = 1; /* it is in the air */
    switch (t->act[2]) {
    case 0:
        /* Piece 0. The push: the flat direction from the attacker to the Licker (up-down left out), made 10 units long;
           no push if the two are on the same spot. */
        t->act[2]++;
        PointToPoint(&delta.x, t->pos, src->pos);
        delta.y = 0.0f;
        len = flvecCalcLength(&delta.x);
        if (len != 0.0f) {
            Vec3_Scale(&delta.x, &delta.x, 10.0f / len);
        } else {
            delta.z = 0.0f;
            delta.x = 0.0f;
        }
        *(Vec3 *)v->recoilVel = delta;
        v->recoilTimer = 10; /* the sideways push count: it moves sideways while the count, cut first, stays above 0 */
        /* The drop: its height above the floor it will land on (surfaceOfs), less a small fixed amount (the constant
           D_00239E80, a number stored in the game). If that comes to exactly 0, a tiny fixed height (the constant
           D_00239E14) is used instead, so the fall's sum never divides by 0. */
        height = t->pos[1] - (D_00239E80 + v->surfaceOfs);
        v->dropHeight = height;
        if (height == 0.0f) {
            v->dropHeight = D_00239E14;
        }
        Licker_StartFall(t, v->dropHeight, 0.0f); /* start the fall from that height */
        Licker_RequestMotion(t, 0x28, 0.0f); /* the falling animation */
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        break;
    case 1:
        /* Piece 1: gravity pulls the push downwards a little more each frame. For the first 9 frames (the count of 10
           is cut before it is tested) the Licker moves sideways, 10 game units a frame, and down; after that only
           down. */
        v->recoilVel[1] -= v->gravity;
        if (--v->recoilTimer > 0) {
            Vec3_Add(t->pos, t->pos, v->recoilVel);
        } else {
            t->pos[1] += v->recoilVel[1];
        }
        /* When the fall's count runs out: it has landed. Next time it lines up with a wall it will feel for surfaces
           (alignStep 0); its heading is turned as if bounced off the wall, it is set on the floor, and it goes to
           action 4, step 0 (down). */
        if (--v->fallTimer < 0) {
            v->alignStep = 0;
            Char_BounceHeadingOffWall(&t->actor, v->refVec);
            t->pos[1] = v->surfaceOfs;
            Licker_SetAction(t, 4, 0);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* keep the animation going */
        break;
    }
}

/* The Licker's head turns a little further towards where it wants to look.

   What the player sees: the Licker's head swings smoothly, never further than about 34 degrees up, down or to the side.
   When the game runs it: once a frame while the Licker looks about (Licker_StepRandomHeadTrack below calls it).
   In: t, the Licker; angles, the three angles wanted for the head. angles is changed on the way.
   Out: nothing; the head bone (bone 15 of its model) is turned, and bone 21 (a bone that hangs from the head) is
   worked out again from it, so it follows the head.

   Name: worked out from what it does (the "// src: BEHAVIOUR" line below is the tag our naming check reads for that).
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (head-track bone step)
void Licker_StepHeadTrack(Actor *t, s16 *angles) {
    LickerTrackView *v = (LickerTrackView *)t; /* the same Licker, seen through a list of the head-turning fields */
    Slot1468 *mdl; /* the Licker's model */
    FlBone **bones; /* the model's bones */

    /* Keep the two wanted angles between -0x17FF and 0x17FF (about 34 degrees either way). */
    if (angles[2] >= 0x1800) {
        angles[2] = 0x17FF;
    }
    if (angles[2] < -0x17FF) {
        angles[2] = -0x17FF;
    }
    if (angles[0] >= 0x1800) {
        angles[0] = 0x17FF;
    }
    if (angles[0] < -0x17FF) {
        angles[0] = -0x17FF;
    }
    /* trackTimer is how many frames the swing still has (at least 1). This frame's share is what is left to turn,
       divided by the frames left; then one frame is used up and the head turns by that share. */
    if (v->trackTimer == 0) {
        v->trackTimer = 1;
    }
    v->stepX = (angles[0] - v->curX) / v->trackTimer;
    v->stepZ = (angles[2] - v->curZ) / v->trackTimer;
    v->trackTimer--;
    v->curX += v->stepX;
    v->curZ += v->stepZ;
    /* From here on, use the angles reached so far. */
    angles[0] = v->curX;
    angles[2] = v->curZ;
    mdl = (Slot1468 *)t->model;
    bones = (FlBone **)mdl->blockTable;
    /* Add the turn the animation itself gives the head bone. The model keeps it in radians (a measure of angle: two
       pi, about 6.28, is a full turn); times 65536 and divided by kTwoPi (two pi) makes the game's whole-number angle,
       and the 0.5 rounds it. Code note: the row of number-type changes in front (match: the row of casts in front is
       needed for the compiler to build the original code) keeps the rebuilt code the same. */
    angles[0] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * ((FlBone **)mdl->blockTable)[15]->cur[1][0] / kTwoPi);
    angles[1] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * ((FlBone **)mdl->blockTable)[15]->cur[1][1] / kTwoPi);
    angles[2] += (s16)(u16)(s16)(s32)(0.5f + 65536.0f * ((FlBone **)mdl->blockTable)[15]->cur[1][2] / kTwoPi);
    /* build the head bone's turn from the three angles */
    Mtx_SetAngles(angles[0], angles[1], angles[2], (Mat44 *)((FlBone **)mdl->blockTable)[15]->local);
    /* work out bone 21 again from bones 4 and 20, so it follows the head */
    flCalcTransSISub(bones[21], (f32 *)bones[4], bones[20]->cur[0][0], bones[20]->cur[0][1], bones[20]->cur[0][2]);
}

/* The Licker looks about at random.

   What the player sees: now and then the Licker's head darts to one side and up, swings back a little, and holds.
   When the game runs it: once a frame, by the Licker's steps that let it look about.
   In: t, the Licker; cmd, what the caller asks for: 1 start a new look, 2 bring the head back to the middle, 0 just
   carry on.
   Out: nothing; the head is turned.

   The pieces, by the number in trackStep:
        0  idle: start a look (cmd 1), return to the middle (cmd 2), or hold
        1  swing to the chosen angles; when there, pick a small swing back
        2  swing back; when done, idle again

   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Licker_StepRandomHeadTrack(Person *t, s32 cmd) {
    /* the same Licker, seen through a list of the head-look fields */
    LickerHeadCycleView *v = (LickerHeadCycleView *)t;
    s16 angles[3]; /* the angles handed to Licker_StepHeadTrack */
    s16 delta; /* a random sideways angle */

    /* "Back to the middle" always starts from the idle piece. */
    if ((s8)cmd == 2) {
        v->trackStep = 0;
    }
    /* A new command while a look is under way is ignored. */
    if (cmd != 0 && v->trackStep != 0) {
        return;
    }
    switch (v->trackStep) {
    case 0:
        /* Start a look: a random upward angle (0xFFF to 0x1FFE: about 22 to 45 degrees), and a random sideways angle
           on the opposite side from where the head is now (0 to 0x3FFE, up to about 90 degrees; from the middle,
           about 45 degrees either side). Licker_StepHeadTrack holds both to about 34 degrees. The swing takes 4
           frames. */
        if ((s8)cmd == 1) {
            v->trackStep++;
            v->goalX = (s16)(random_number(1) & 0xFFF) + 0xFFF;
            if (v->curZ != 0) {
                delta = ((s16)(random_number(1) & 0x1FFF)) << 1;
                v->goalZ = (v->curZ > 0) ? -delta : delta;
            } else {
                v->goalZ = ((s16)((random_number(1) & 0x1FFF) - 0xFFF)) << 1;
            }
            v->trackTimer = 4;
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(&t->actor, angles);
        /* Back to the middle: both angles to 0, over 10 frames. */
        } else if ((s8)cmd == 2) {
            v->goalX = 0;
            v->goalZ = 0;
            v->trackTimer = 10;
            angles[2] = 0;
            angles[1] = 0;
            angles[0] = 0;
            Licker_StepHeadTrack(&t->actor, angles);
        /* No command: hold the head where the last look left it. */
        } else {
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(&t->actor, angles);
        }
        break;
    case 1:
        /* Piece 1. The swing has arrived: aim a little short of where it is now (0x111, about 1.5 degrees, back the way
           it came) and take 2 frames over it. */
        if (v->trackTimer == 0) {
            v->trackStep++;
            if (v->stepX > 0) {
                v->goalX = -(v->curX - 0x111);
            } else if (v->stepX < 0) {
                v->goalX = -(v->curX + 0x111);
            }
            if (v->stepZ > 0) {
                v->goalZ = v->curZ - 0x111;
            } else if (v->stepZ < 0) {
                v->goalZ = v->curZ + 0x111;
            }
            v->trackTimer = 2;
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(&t->actor, angles);
        } else {
            /* Still swinging. */
            angles[0] = -v->goalX;
            angles[1] = 0;
            angles[2] = v->goalZ;
            Licker_StepHeadTrack(&t->actor, angles);
        }
        break;
    case 2:
        /* Piece 2: swing back; when the frames run out, idle again. */
        angles[0] = -v->goalX;
        angles[1] = 0;
        angles[2] = v->goalZ;
        Licker_StepHeadTrack(&t->actor, angles);
        if (v->trackTimer == 0) {
            v->trackStep = 0;
        }
        break;
    }
}
