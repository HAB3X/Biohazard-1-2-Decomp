// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_update_f2.c */
/* File 2's G mutant, every frame. */

#include "common.h"
#include "g_mutant_update_f2.h"
#include "enums/act_g_mutant.h"

/* A bone of a model.
   File 2 only. */
static inline BonePlace *part_of(MutantModel *m, s32 n) {
    return m->parts[n];
}

/* Lets the two parts that were hit give way to the blow and come back.
   File 2 only. */
void GMutant_SwayHitParts(MutantTips *o) {
    s8 i;
    Vec3 v;
    Mat44 m;

    for (i = 0; i < 2; i++) {
        switch (o->tips[i].state) {
        case 0:
            return;
        case 1:
            if (--o->tips[i].wait == 0) {
                o->tips[i].state++;
            }
            break;
        case 2: {
            f32 ax;
            f32 az;

            flmatInvert(&m, &o->mtx);
            flvecApplyMat33(&v, &o->hitDir, &m);
            o->tips[i].state++;
            ax = v.x;
            az = v.z;
            if (ax < 0.0f) {
                ax *= -1.0f;
            }
            if (az < 0.0f) {
                az *= -1.0f;
            }
            o->tips[i].x = D_006E0580[o->tips[i].part].x;
            o->tips[i].z = D_006E0580[o->tips[i].part].z;
            if (!(ax <= az)) {
                o->tips[i].x *= v.x;
                o->tips[i].z *= v.z;
            } else {
                o->tips[i].z *= v.x;
                o->tips[i].x *= v.z;
            }
            o->tips[i].dx = -(o->tips[i].x / D_006E0580[o->tips[i].part].frames);
            o->tips[i].dz = -(o->tips[i].z / D_006E0580[o->tips[i].part].frames);
            o->tips[i].dx /= (s16)D_0024B1D0;
            o->tips[i].dz /= (s16)D_0024B1D0;
            break;
        }
        case 3:
            o->tips[i].x += o->tips[i].dx;
            o->tips[i].z += o->tips[i].dz;
            if (o->tips[i].dx > 0) {
                if (o->tips[i].x >= 0) {
                    o->tips[i].x = 0;
                }
            } else if (o->tips[i].x <= 0) {
                o->tips[i].x = 0;
            }
            if (o->tips[i].dz > 0) {
                if (o->tips[i].z >= 0) {
                    o->tips[i].z = 0;
                }
            } else if (o->tips[i].z <= 0) {
                o->tips[i].z = 0;
            }
            if (o->tips[i].x == 0 && o->tips[i].z == 0) {
                o->tips[i].state = 0;
                return;
            }
            break;
        }
        Model_SetPartRotation(o, o->tips[i].part, &o->tips[i].x);
    }
}

/* Runs it for a frame: its target, a hit, its action, its joints, the small ones it throws, its sounds, and what it
   tells the others.
   File 2 only. */
void GMutant_Update(ActorF2 *o) {
    GMutantView *g = (GMutantView *)o;
    s16 angle[4];
    s8 behind;
    u8 which;

    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(ShortVec4 *)o->prevRot = *(ShortVec4 *)o->rot;
    o->moveFlags = 0x10;
    o->noFloor = 0;
    o->skipRootMotion = 0;
    o->noHitTimer = 0;
    o->tellOthers = 0;
    o->enemyFlags &= ~0x201;
    if ((D_0024B180 = o->target) != NULL) {
        o->targetDist = Enemy_GetPlayerDistance(o, (s8)D_0024B180->kind);
    }
    Enemy_DecayKnockDown(o);
    GMutant_NextStaggerMotion(o);
    if (o->act[0] != G_MUTANT_ACT_HURT && o->act[0] != G_MUTANT_ACT_DEAD) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0x35);
    }
    if (o->act[0] != 0 && o->act[0] != G_MUTANT_ACT_DEAD && (u8)o->hitPending != 0) {
        GMutant_TakeHit(o);
    }
    if (g->stagger != 0) {
        D_0024B178 = 1.5f;
    } else {
        D_0024B178 = 1.0f;
    }
    D_00721240[o->act[0]](o);
    g->oldCues = g->cues;
    GMutant_RunPendingCues(o);
    if (o->skipRootMotion == 0) {
        Enemy_MoveByMotion(o);
    } else {
        memset(o->velocity, 0, 12);
    }
    Enemy_AddToHittableList(o);
    GMutant_SwayHitParts((MutantTips *)o);
    if (o->hp <= 0) {
        o->enemyFlags |= 0x201;
    } else {
        o->enemyFlags &= ~0x201;
    }
    for (D_0024B188 = 0; D_0024B188 < 22; D_0024B188++) {
        GMutant_SwellJoint(o, (u8)D_0024B188);
    }
    if (GMutant_CanAct(o) && o->act[0] != G_MUTANT_ACT_HURT && o->act[0] != G_MUTANT_ACT_DEAD) {
        behind = GMutant_LookBehind(o);
        if (--g->throwWait <= 0) {
            if ((s8)GMutant_IsOneWaiting() == 0) {
                g->throwWait = g->throwEvery;
            } else {
                g->cues |= 4;
                g->throwWait = g->throwEvery;
                g->place = random_number(1) & 3;
                if (behind < 0) {
                    g->player = o->targetIndex;
                }
                o->tellOthers = 0x12;
            }
        }
    }
    which = D_0023AD08[g->place];
    D_00710106[which][0] = 1;
    D_00710107[which][0] = 0;
    Geom_PitchAndHeadingTo(angle, gPlayers[g->player].pos, o->pos);
    which = D_006E06A1[which][0];
    if (g->moveWait != 0 && --g->moveWait <= 0) {
        GMutant_MoveWaitingOne(&part_of((MutantModel *)o->model, which)->pos, angle[1], 1);
        g->sound = 5;
        g->soundWait = 20 / D_0024B1D0;
    }
    if (g->burstWait != 0 && --g->burstWait <= 0) {
        Effect_SpawnFloorBurst(o, &part_of((MutantModel *)o->model, which)->pos, 1);
    }
    if (g->touched != 0) {
        g->sound = 0xB;
        g->soundWait = 2 / D_0024B1D0;
    }
    if (g->soundWait != 0 && --g->soundWait <= 0) {
        request_spatial_actor_sound_bank12(o, g->sound, 0);
        if (g->sound == 5 || g->sound == 2) {
            request_spatial_actor_sound_bank12(o, 6, 0);
        }
        g->soundWait = 0;
    }
    if (g->stagger != 0) {
        if (--g->stagger == 0 && o->act[0] == G_MUTANT_ACT_ATTACK) {
            g->stagger = 1;
        }
    } else {
        o->enemyFlags &= ~0x20;
    }
    o->unkBCC = o->tellOthers;
    GMutant_SendAction(o);
}
