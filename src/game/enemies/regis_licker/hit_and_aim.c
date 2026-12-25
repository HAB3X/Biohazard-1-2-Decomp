/* BOTH GAMES | game > enemies > regis licker > hit_and_aim.c */
/* The Regis Licker (enemy type 20): what a hit does to it, and aiming its tongue slash up or down at the target.

   Games: Both games.
   Versions: Japanese. */

#include "regis_licker.h"
#include "crow_actions.h"
#include "enums/act_regis_licker.h"

/* Straight down (the direction a held victim hangs), and where the tongue slash starts from the licker: 50 down and 50
   forward. */
RegisVec3 D_006D64F0 = { { 0.0f, -1.0f, 0.0f } };
RegisVec3 D_006D6500 = { { 0.0f, -50.0f, 50.0f } };

/* Code note: the cry's call passes a third number, 0, as the original does, so the rebuilt code is the same (match:
   passes a zero third argument in $a2 to request_spatial_actor_sound_bank12). */

/* Answers a hit on the Regis Licker.

   What the player sees: the hit's effect and the licker's cry; it lets go of a character it holds; it flinches, shakes,
   or dies.
   When the game runs it: from the licker's update, on a frame in which it was hit.
   In: t, the licker. Out: 0 when the hit only freed a victim (or the licker is already down); 2 when it only shakes; 1
   when it starts a hurt step or starts to die. Each time its health drops past another 500 points, timer0 is set: its
   next move will be the three slashes.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 RegisLicker_TakeHit(Thing *t) {
    Thing *attacker;
    s16 oldHp;
    s8 res;

    /* Who hit it. If it had just touched someone, that touch is off and the attacker is told (answer 6). */
    attacker = Enemy_FindAttacker(t);
    t->attacker = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        attacker->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0x14); /* the effect for this kind of hit */
    request_spatial_actor_sound_bank12(t, 6, 0); /* its cry (sound 6) */
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)attacker); /* a frame counter of the attacker's back to 0 (what it
                                                                 counts is not known yet) */
    }
    /* Take the damage off; note a 500-point step; a kill is written into the room's record. */
    oldHp = t->hp;
    /* The answer: 1 dead; 2 its knock-down count (it builds with each hit) reached 1000, the limit passed here. */
    res = (s8)Enemy_ApplyHitDamage(t, attacker, 1000);
    if (t->hp > 0 && (oldHp / 500) != (t->hp / 500)) {
        t->timer0 = 1;
    }
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    /* While attacking: it stops hurting what it touches. Holding a victim (step 2): early on it lets go (returns 0);
       later it only shakes (returns 2). Otherwise: die, or the hurt step for this hit's strength. */
    if (t->act[0] == REGIS_LICKER_ACT_RUN_ATTACK_ACTION) {
        t->contactFlags |= 1;
        if (t->act[1] == 2) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            /* It only shakes: two short pushes that fade out, picked from its four pairs (D_0023A858), in its two
               knockback slots (unkCD8). */
            Knockback_StartRandomPair(D_0023A858, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = REGIS_LICKER_ACT_RUN_HURT_ACTION;
            t->act[1] = t->hitStrength;
        }
    /* Already hurt: die, or only shake. Already down: nothing. Idle: die, or the hurt step for this hit's strength. */
    } else if (t->act[0] == REGIS_LICKER_ACT_RUN_HURT_ACTION) {
        if (t->hp <= 0) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            Knockback_StartRandomPair(D_0023A858, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[0] == 4) {
        return 0;
    } else if (t->hp <= 0) {
        t->act[0] = 4;
        t->act[1] = 0;
    } else {
        t->act[0] = REGIS_LICKER_ACT_RUN_HURT_ACTION;
        t->act[1] = t->hitStrength;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

/* Aims the Regis Licker's tongue slash at its target, up or down.

   What the player sees: the licker lashes at the character with its tongue; the lash points higher or lower to suit
   where the character is, and stretches to reach.
   When the game runs it: as its tongue-slash step starts (RegisLicker_PitchedAttackStep).
   In: t, the licker. Out: nothing; the slash's animation is started, and the tongue's stretch is kept in unkC40 (1 is
   its own length). How it aims: the angle up or down from the slash's starting point to one bone of the target picks
   the animation: 3 for an angle of up to 0x2000 (45 degrees; 0x10000 is a full turn), 4 for one of 0x4000 (90
   degrees) or more, and for an angle in between a mix of animation 4 and animation 250 (its in-between slash), in
   proportion (the step then goes to piece 2, which plays the mix).
   Name: worked out from what it does.

   How the games differ: each game has its own function for starting an animation.

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_AimTongueSlash(Thing *t) {
    s16 ang[4];
    RegisVec3 from;
    RegisVec3 to;
    RegisVec3 dir;
    RegisVec3 off = D_006D6500;
    Thing *target = t->target;
    f32 dist;
    s16 i;

    /* The slash starts 50 down and 50 forward of the licker. Measure the angle and the distance from there to the
       target's bone; the stretch is the distance (plus 100) over 450, up to a limit. */
    flvecRotY(off.v, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    Vec3_Add(from.v, t->pos, off.v);
    to = *(RegisVec3 *)((RegisBones *)target->model)->aimBone->world[3];
    Geom_PitchAndHeadingTo(ang, to.v, from.v);
    dist = flvecCalcDistance(to.v, from.v);
    PointToPoint(dir.v, to.v, from.v);
    dist += 100.0f;
    if (!(dist <= 400.0f)) {
        t->unkC40 = D_00239E44; /* farther: the longest stretch (the stored constant D_00239E44) */
    } else {
        t->unkC40 = dist / 450.0f;
    }
    if (ang[0] < 0x4000 && ang[0] > 0x2000) {
        f32 w = 1.0f - (f32)(0x4000 - ang[0]) / 8192.0f;

#ifdef VERSION_F2
        Enemy_StartMotionF2(t, 4, 0.0f, 0.0f);
#else
        Enemy_StartMotion(t, 4, 0.0f, 0.0f);
#endif
        /* On each of its animation layers (unk524 of them): keep this frame's body movement (unk4E4, the actor's
           rootMove), and set the layer to mix in the second animation by w over 2 frames. */
        for (i = 0; i < (u8)t->unk524; i++) {
            RegisTrack *tr = (RegisTrack *)&t->motionTracks[i];

            ((RegisView *)t)->prevRootMove = *(RegisVec3 *)t->unk4E4;
            tr->flags |= 8;
            tr->blendFrames = 2;
            tr->blendStep = 0.0f;
            tr->blendPos = w;
        }
        Char_StartMotionOnTrack(0.0f, (DrawObjFull *)t, 250, 0, 1);
        Actor_BlendTracks((DrawObjFull *)t, 0, t->motionTracks[0].weight,
                                                                  1.0f - t->motionTracks[0].weight);
        t->act[2] = 2;
    } else {
        if (ang[0] <= 0x2000) {
#ifdef VERSION_F2
            Enemy_StartMotionF2(t, 3, 0.0f, 0.0f);
#else
            Enemy_StartMotion(t, 3, 0.0f, 0.0f);
#endif
        } else {
#ifdef VERSION_F2
            Enemy_StartMotionF2(t, 4, 0.0f, 0.0f);
#else
            Enemy_StartMotion(t, 4, 0.0f, 0.0f);
#endif
        }
        t->unkC40 = 1.0f;
    }
}
