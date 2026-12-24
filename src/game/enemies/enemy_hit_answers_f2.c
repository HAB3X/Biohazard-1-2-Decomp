// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_hit_answers_f2.c */
/* What File 2's enemies of types 13, 18 and 35 do when they are hit. */

#include "common.h"
#include "enemy_hit_answers_f2.h"

/* Takes the hit of an enemy of type 13. Returns 1 when it starts another action, 2 when it only jerks.
   File 2 only. */
s32 Enemy13_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s8 r;

    o->unk11C = (s32)by;
    gHitEffects[o->hitKind](o, 0xD);
    request_spatial_actor_sound_bank12(o, 2, 0);
    if (o->damage > 0) {
        Player_ClearFrameCounterD2C(by);
    }
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    } else if (r == 2) {
        gEnemySetsDead[o->set].v = 2;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
    } else if (o->act[0] == 3) {
        if (r == 0) {
            Knockback_StartRandomPair(D_249728, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 4) {
        if (r != 1) {
            Knockback_StartRandomPair(D_249728, &o->unkCF0);
            return 2;
        }
    }
    if (r == 1) {
        o->act[0] = 4;
        o->act[1] = 2;
    } else if (r == 2) {
        o->act[0] = 4;
        o->act[1] = 0;
    } else {
        o->act[0] = 3;
        o->act[1] = o->hitStrength;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Takes the hit of an enemy of type 35, which lets go of who it holds. Returns 1 when it dies of it, 2 when it only
   jerks.
   File 2 only. */
s32 Enemy35_TakeHit(ActorF2 *o) {
    ActorF2 *by = Enemy_FindAttacker(o);
    s8 r;

    o->unk11C = (s32)by;
    if (o->unkB36 == 1) {
        o->unkB36 = 0;
        by->unkB36 = 6;
    }
    gHitEffects[o->hitKind](o, 0x23);
    request_spatial_actor_sound_bank12(o, 6, 0);
    if (o->damage > 0) {
        Player_ClearFrameCounterD2C(by);
    }
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    } else if (r == 2) {
        gEnemySetsDead[o->set].v = 2;
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        if (o->act[1] == 1) {
            if (o->held != NULL) {
                ((ActorF2 *)o->held)->unkB36 = 6;
            }
            Net_ReportHit(o);
            return 2;
        }
        o->contactFlags |= 1;
    }
    if (r == 1) {
        o->act[0] = 4;
        o->act[1] = 2;
    } else if (r == 2) {
        o->act[0] = 4;
        o->act[1] = 0;
    } else {
        Knockback_StartRandomPair(D_249760, &o->unkCF0);
        return 2;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Takes the hit of an enemy of type 18, doubled. Returns 1 when it starts action 3, 2 when it only jerks.
   File 2 only. */
s32 Enemy18_TakeHit(ActorF2 *o, ActorF2 *by) {
    s8 r;

    request_spatial_actor_sound_bank12(o, 6, 0);
    o->damage *= 2;
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    if (r == 1) {
        Enemy_StartReactionTimerAtStep(o, 0);
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
        if (o->motion == 6 || o->motion == 7) {
            o->act[0] = 3;
            o->act[1] = 1;
        } else if (o->act[1] == 1) {
            if (r == 1) {
                o->act[0] = 3;
                o->act[1] = 1;
            } else {
                Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
                return 2;
            }
        } else if (r == 1) {
            o->act[0] = 3;
            o->act[1] = 0;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 3) {
        Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
        return 2;
    } else if (o->act[0] == 4) {
        if (r == 1 && o->act[1] == 1) {
            o->act[0] = 3;
            o->act[1] = 0;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->motion == 6 || o->motion == 7) {
        o->act[0] = 3;
        o->act[1] = 1;
    } else {
        o->act[0] = 3;
        o->act[1] = 0;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}

/* Enemy18_TakeHit for its second variant, which is thrown further by a deadly hit.
   File 2 only. */
s32 Enemy18_TakeHitVariantB(ActorF2 *o, ActorF2 *by) {
    s8 r;

    request_spatial_actor_sound_bank12(o, 0x16, 0);
    r = Enemy_ApplyHitDamage(o, by, 1000);
    if (r == 1) {
        gEnemySetsDead[o->set].v = 1;
    }
    if (r != 0) {
        o->hitStrength = 2;
    }
    if (r == 1) {
        o->hitStrength = 2;
    }
    if (r == 1) {
        Enemy_StartReactionTimerAtStep(o, 0);
    }
    o->unkBFC = o->act[0];
    o->unkBFD = o->act[1];
    if (o->act[0] == 2) {
        o->contactFlags |= 1;
        o->act[0] = 3;
        o->act[1] = o->hitStrength % 3 + 2;
    } else if (o->act[0] == 3) {
        if (r == 1 && o->act[1] != 4) {
            o->act[0] = 3;
            o->act[1] = 4;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->act[0] == 4) {
        if (r == 1 && o->act[1] == 1) {
            o->act[0] = 3;
            o->act[1] = 4;
        } else {
            Knockback_StartRandomPair(D_249CF0, &o->unkCF0);
            return 2;
        }
    } else if (o->motion == 6 || o->motion == 7) {
        o->act[0] = 3;
        o->act[1] = 5;
    } else {
        o->act[0] = 3;
        o->act[1] = o->hitStrength % 3 + 2;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    return 1;
}
