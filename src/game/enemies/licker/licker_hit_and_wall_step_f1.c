/* FILE 1 ONLY | game > enemies > licker > licker_hit_and_wall_step_f1.c */
/* The licker, File 1: what a hit does to it, and stepping from one surface onto a wall ahead.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "enemy_knock.h"
#include "licker_leap.h"
#include "licker_edge_f1.h"
#include "licker_hit_and_wall_step_f1_decls.h"
#include "enums/act_licker.h"

/* Answers a hit on a licker.

   What the player sees: the hit's effect and the licker's cry; it lets go of a character it holds; it flinches, is
   knocked off the wall or ceiling, or just shakes from the blow.
   When the game runs it: from the licker's update, on a frame in which it was hit.
   Name: worked out from what it does.
   In: t, the licker. posture is where it clings: 0 floor, 1 wall, 2 ceiling. Out: 0 when it let go of someone; 2 when
   it only shakes; 1 when it starts a hurt step.

   Which hurt step (action 3): 0 (flinch) or 1 (recoil) for a light or middling hit on the floor; "posture + 2" (2
   recoil and fall on the floor, 3 knocked off a wall, 4 falling off the ceiling) for a hard hit, or for any hit that
   hurts while it is on a wall or ceiling; 5 (recoil and fall) from steps that are already a fall.

   Games: File 1 only.
   Versions: Japanese. */
s32 Licker_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    /* Who hit it. If it had just touched someone, that touch is off and the attacker is told (answer 6). */
    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0); /* the effect for this kind of hit */
    request_spatial_actor_sound_bank12(t, 6, 0); /* its cry (sound 6) */
    /* A hit that hurts sets a frame counter of the attacking player back to 0 (what it counts is not known yet). */
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)hit);
    }
    /* Take the damage off. The answer: 1 dead; 2 its knock-down count (it builds with each hit) reached 1000, the
       limit passed here; 0 neither. Its enemy set's record (the room's note of this enemy) keeps 1 or 2. */
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    act0 = t->act[0];
    /* While attacking: it stops hurting what it touches. In the holding step (3): early on it lets go (returns 0);
       later it only shakes (returns 2). */
    if (act0 == LICKER_ACT_RUN_ATTACK_ACTION) {
        t->contactFlags |= 1;
        if (t->act[1] == 3) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            /* It only shakes: two short pushes that fade out, picked at random from the licker's four pairs
               (D_0023AC30), kept in its two knockback slots (unkCD8). */
            Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->posture != 0 && res != 0) {
            t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else {
            t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            switch (t->hitStrength) {
            case 0:
                t->act[1] = 0;
                break;
            case 1:
                t->act[1] = 1;
                break;
            case 2:
                t->act[1] = t->posture + 2;
                break;
            }
        }
    /* Already hurt: knocked off a wall or ceiling from the flinch steps (0 and 1); falling off the ceiling (step 4)
       goes on to recoil and fall (step 5); otherwise it only shakes. */
    } else if (act0 == LICKER_ACT_RUN_HURT_ACTION) {
        if (t->posture != 0 && (t->act[1] == 0 || t->act[1] == 1) && res != 0) {
            t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else if (t->act[1] == 4) {
            t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            t->act[1] = 5;
        } else {
            Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
            return 2;
        }
    /* Down on the ground: a killing hit in steps 1 or 5 starts the fall step; otherwise it only shakes. */
    } else if (act0 == LICKER_ACT_RUN_DOWN_ACTION) {
        if (res == 1 && (t->act[1] == 1 || t->act[1] == 5)) {
            t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else {
            Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
            return 2;
        }
    /* Any other action (moving about): while changing surface (step 15) it only shakes; while jumping down (step 14)
       it recoils and falls (hurt step 5); else as for attacking. */
    } else if (t->act[1] == 0xF) {
        Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
        return 2;
    } else if (t->posture != 0 && res != 0) {
        t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
        t->act[1] = t->posture + 2;
    } else if (t->act[1] == 0xE) {
        t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
        t->act[1] = 5;
    } else {
        t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 0;
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            t->act[1] = t->posture + 2;
            break;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}

/* Lets a moving licker step onto a wall it runs into.

   What the player sees: a licker crawling on the floor, a wall or the ceiling meets another wall and crawls onto it
   without stopping.
   When the game runs it: each frame the licker moves.
   Name: worked out from what it does.
   In: t, the licker. Out: nothing; when there is a wall it can climb within reach, the licker is put against it, turned
   to it, and sent to step 15 (changing surface); the step it came from is kept in act[3].

   Games: File 1 only.
   Versions: Japanese. */
void Licker_StepOntoWallAhead(LickerLeapView *t) {
    s32 kind;
    Vec3 hit;
    Vec3 nrm;
    Vec3 end;
    Vec3 step;
    Vec3 zero = { 0 };
    s32 flip;
    f32 len;
    f32 d;

    /* Look ahead along the way it is moving: 60 game units when it crawls sideways (motions 10 and 11),
       100 otherwise. */
    len = flvecCalcLength(t->e.vel);
    if (len <= 0.0f) {
        return;
    }
    if (t->e.motion == 0xA || t->e.motion == 0xB) {
        Vec3_Scale(&step.x, t->e.vel, 60.0f / len);
    } else {
        Vec3_Scale(&step.x, t->e.vel, 100.0f / len);
    }
    Vec3_Add(&end.x, &step.x, t->e.pos);
    if (Grid_ShortenSegment(t->e.pos, &end.x, &hit.x, &nrm.x, -1, 0, &kind) == 0) {
        return;
    }
    /* The surface it met answers a set of yes/no marks in one number (kind). Only one marked as solid (mark 1) and
       as climbable (mark 0x100000) counts. */
    if (!(kind & 1)) {
        return;
    }
    if (!(kind & 0x100000)) {
        return;
    }
    t->e.prevAct[0] = t->e.act[0];
    t->e.prevAct[1] = t->e.act[1];
    t->savedMotion = t->e.motion;
    t->e.act[3] = t->e.act[1];
    t->e.act[1] = 0xF;
    flip = 0;
    /* Piece 2 of the surface change from the floor, piece 3 from a wall or ceiling. */
    if (t->e.posture == 0) {
        t->e.act[2] = 2;
    } else {
        t->e.act[2] = 3;
    }
    /* Its new heading: square to the wall (a quarter turn off when it moves sideways). From the ceiling it may need to
       come onto the wall facing the other way ("flip"). */
    if (t->e.posture == 2) {
        if (flvecInnerProduct(t->normal, &nrm.x) == 0.0f) {
            if (t->e.motion == 0xA) {
                t->e.rot[1] = (s16)Geom_HeadingTo(&nrm.x, &zero.x) + 0x4000;
            } else if (t->e.motion == 0xB) {
                t->e.rot[1] = (s16)Geom_HeadingTo(&nrm.x, &zero.x) - 0x4000;
            } else {
                t->e.rot[1] = Geom_HeadingTo(&nrm.x, &zero.x);
            }
            flip = 1;
        } else {
            if (t->e.motion == 0xA) {
                t->e.rot[1] = (s16)Geom_HeadingTo(&zero.x, &nrm.x) + 0x4000;
            } else if (t->e.motion == 0xB) {
                t->e.rot[1] = (s16)Geom_HeadingTo(&zero.x, &nrm.x) - 0x4000;
            } else {
                t->e.rot[1] = Geom_HeadingTo(&zero.x, &nrm.x);
            }
        }
    } else {
        if (t->e.motion == 0xA) {
            t->e.rot[1] = (s16)Geom_HeadingTo(&nrm.x, &zero.x) + 0x4000;
        } else if (t->e.motion == 0xB) {
            t->e.rot[1] = (s16)Geom_HeadingTo(&nrm.x, &zero.x) - 0x4000;
        } else {
            t->e.rot[1] = Geom_HeadingTo(&nrm.x, &zero.x);
        }
    }
    /* Put it 51 or 101 units out from the wall, on the wall's side, and build its new place and turn. */
    if (t->e.motion == 0xA || t->e.motion == 0xB) {
        d = 51.0f;
    } else {
        d = 101.0f;
    }
    t->e.moveFlags |= 1;
    t->e.pos[0] = hit.x + nrm.x * d;
    t->e.pos[1] = hit.y + nrm.y * d;
    t->e.pos[2] = hit.z + nrm.z * d;
    Licker_BuildMatrixAndMove((Thing *)t);
    /* Coming from the ceiling the other way round: a half turn (0x8000; 0x10000 is a full turn). */
    if (flip != 0) {
        t->e.rot[1] += -0x8000;
    }
    t->e.tellOthers = 7; /* online: message 7 sends its actions, timers, place and the wall it is on */
    t->wallHit = hit;
    *(Vec3 *)t->normal = nrm;
}
