/* FILE 1 ONLY | game > enemies > licker > licker_hit_and_wall_step_f1.c */
/* The licker taking a hit, and stepping onto the wall ahead of it. File 1's copies. */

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

/* Takes a hit, as Dog_TakeHit: frees a player it holds, applies the damage and marks its set dead, then picks the
   reaction. While holding a target (action 2, step 3) it lets go early on or is knocked back; on a wall or ceiling it
   is knocked off (action 3, step posture + 2) when the hit hurts; otherwise it flinches by the hit's strength or is
   knocked back. Returns 0 when it let go, 2 for a knockback, else 1.
   File 1 only. */
s32 Licker_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Enemy_FindAttacker(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    gHitEffects[t->hitKind](t, 0);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)hit);
    }
    res = Enemy_ApplyHitDamage(t, hit, 1000);
    if (res == 1) {
        gEnemySets[t->set].dead = 1;
    } else if (res == 2) {
        gEnemySets[t->set].dead = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    act0 = t->act[0];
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
    } else if (act0 == LICKER_ACT_RUN_DOWN_ACTION) {
        if (res == 1 && (t->act[1] == 1 || t->act[1] == 5)) {
            t->act[0] = LICKER_ACT_RUN_HURT_ACTION;
            t->act[1] = t->posture + 2;
        } else {
            Knockback_StartRandomPair(D_0023AC30, (Knock *)t->unkCD8);
            return 2;
        }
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

/* Probes ahead along the licker's velocity vector; when a climbable wall blocks the segment, aligns its heading and
   position to the wall normal and enters surface-change step 0xF.
   File 1 only. */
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
    if (t->e.posture == 0) {
        t->e.act[2] = 2;
    } else {
        t->e.act[2] = 3;
    }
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
    if (flip != 0) {
        t->e.rot[1] += -0x8000;
    }
    t->e.tellOthers = 7;
    t->wallHit = hit;
    *(Vec3 *)t->normal = nrm;
}
