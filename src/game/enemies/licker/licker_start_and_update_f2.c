// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_start_and_update_f2.c */
/* File 2's licker: how it starts, what it does every frame, how it takes a hit, and the surfaces it walks on. */

#include "common.h"
#include "licker_start_and_update_f2.h"
#include "enums/act_licker.h"
#include "enums/scenario.h"

/* Sets it up: the surface it hangs on, its health, and its first action by its set.
   File 2 only. */
void Licker_InitF2(ActorF2 *o) {
    LickerBody *l = (LickerBody *)o;
    LickerStart *v = (LickerStart *)o;
    u8 floor;

    Mtx_SetAngles(o->rot[0], o->rot[1], o->rot[2], (Mat44 *)o->mtx);
    o->visible = 1;
    v->unk54F = 1;
    v->unkF0 = 1.0f;
    v->unkC9C = 0;
    o->motion = -1;
    v->unk1A8 = D_00249CC4[0];
    v->unk1D8 = D_00249CC8[0];
    v->unkC8C = *D_00249CCC[0];
    v->unk1AC = v->unkC8C;
    v->unk1BC = v->unk1AC;
    o->enemyFlags |= 0xC4;
    o->enemyFlags |= 0x201;
    v->mask = 0x20FFFF;
    v->unk194 = 0;
    v->unk54D = 3;
    v->unk54E = 0x10;
    v->unkD00 = 0;
    v->unkD14 = 0;
    v->unkC56 = 0;
    if (gOptions.scenario == SCENARIO_DESPERATE_TIMES && gOptions.room == 9) {
        l->ceiling = 270.0f;
        D_0047092C[0] = 270.0f;
    }
    if (gOptions.scenario == SCENARIO_ELIMINATION_1 && gOptions.room == 0xD) {
        v->unkC56 |= 1;
        l->surface = 0;
    }
    if (l->surface != 0) {
        if (Licker_ProbeSurfaces(o, &l->normal, &l->contact)) {
            Quat_AlignToAxis(l->quat, (f32 *)&l->normal, l->surface);
            if (l->surface == 1) {
                Vec3_Add(o->pos, (f32 *)&l->contact, (f32 *)&l->normal);
            }
        } else {
            l->surface = 0;
        }
    } else {
        l->normal.x = 0.0f;
        l->normal.y = 1.0f;
        l->normal.z = 0.0f;
    }
    Licker_ClearLookHistory(o);
    v->unkBC4 = 3 - (v->unkBD2 & 1);
    v->partOn[v->unkBC4] = 0;
    memset(&o->unkBFC, 0, 4);
    memset(&o->timer0, 0, 8);
    v->unkBF6 = 0xB6;
    v->unkBF8 = 0x16C;
    l->floor = Coll_GetFloorHeight(o->pos, &floor, 0xFF);
    if (v->unkC48 != 0) {
        o->act[0] = LICKER_ACT_RUN_HIDDEN_ACTION;
        o->act[1] = v->unkC48 - 1;
        o->act[2] = 0;
        o->act[3] = 0;
        o->visible = 0;
        o->noFloor = 1;
    } else if (gEnemySetsDead[o->set].v & 2) {
        D_00760650[o->set].v = 0;
        l->surface = 0;
        o->act[0] = LICKER_ACT_RUN_DOWN_ACTION;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        if (o->act[1] != 3 && o->act[1] != 7) {
            o->act[1] = 7;
        }
        Licker_SetStepTimers(o);
        o->tellOthers = 7;
    } else if (gEnemySetsDead[o->set].v & 1) {
        D_00760650[o->set].v = 0;
        l->surface = 0;
        o->act[0] = LICKER_ACT_RUN_DOWN_ACTION;
        o->act[1] = o->deathStep;
        o->act[2] = 5;
        o->act[3] = 0;
        if (o->act[1] != 2 && o->act[1] != 6) {
            o->act[1] = 6;
        }
    } else {
        o->act[0] = LICKER_ACT_RUN_MOVING_ACTION;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        if (o->hp <= 0) {
            o->hp = o->maxHp;
        }
        Licker_SetStepTimers(o);
        o->tellOthers = 7;
    }
    Licker_StartFirstMotion(o);
}

/* Runs the licker for one frame, in this order: its target's distance and direction; a hit it took; the step it is in;
   its movement, unless the step placed it itself (skipRootMotion); the pitch of the slope under it; shaking from
   blows; and moving over to another surface when it walks into one (on the floor or ceiling) or past the edge of its
   wall. Then it is kept under the ceiling and, on a wall, 50 units off the floor and the ceiling, its matrix is built,
   and the other players are told what changed.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_UpdateF2(Thing *t) {
    SurfaceWalker *w = (SurfaceWalker *)t;
    DrawObjFull *target;
    u8 hit;

    w->floorY = t->floorY;
    if (t->prevAct[0] == 0 && t->act[0] != 0) {
        w->ceiling = D_0047092C[0];
        if (t->posture == SURFACE_CEILING) {
            t->pos[1] = w->ceiling;
        }
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ShortVec4 *)t->prevRot = *(ShortVec4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x2100;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Licker_GetHeadingToPoint(t, target->pos) - t->rot[1];
    }
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        hit = Licker_TakeHitF2(t);
        if (hit != 0) {
            if (hit == 1) {
                Licker_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    gLickerActions[t->act[0]](t);
    Licker_HideInFlaggedRooms(t);
    if (t->skipRootMotion == 0) {
        Licker_ApplyMotionMovement((DrawObjFull *)t);
    } else {
        memset(t->vel, 0, sizeof(t->vel));
    }
    Licker_PitchToSlopeF2(t);
    if (t->posture == SURFACE_WALL) {
        t->moveFlags |= 4; /* for this frame: nothing can hit it */
    }
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, D_0071D938, ENEMY_KNOCKS(t));
    if (t->posture != SURFACE_FLOOR) {
        t->noFloor = 1;
    }
    if (t->act[0] == LICKER_ACT_RUN_MOVING_ACTION) {
        /* The steps it can change surface in.
           match: listed as in the original, though 6 and under takes in most; without the extra ones the code is 6
           instructions shorter. */
        if (t->act[1] == 1 || t->act[1] == 14 || t->act[1] == 5 || t->act[1] <= 6 || t->act[1] == 7 ||
            t->act[1] == 9) {
            if (t->act[2] != 0) {
                /* Just after a change of surface, the sideways crawls (motions 10 and 11) do not count while
                   they carry it back. */
                if (!(t->prevAct[1] == LICKER_STEP_CHANGE_SURFACE &&
                        ((t->motion == 10 && !(t->rootMove[0] < 0.0f)) ||
                            (t->motion == 11 && t->rootMove[0] <= 0.0f)))) {
                    switch (t->posture) {
                    case SURFACE_FLOOR:
                        Licker_TurnOntoSurface(t);
                        break;
                    case SURFACE_WALL:
                        Licker_FollowSurfaceEdge(t);
                        break;
                    case SURFACE_CEILING:
                        Licker_TurnOntoSurface(t);
                        break;
                    }
                }
            }
        }
    }
    if (t->posture == SURFACE_CEILING && t->pos[1] > w->ceiling) {
        t->pos[1] = w->ceiling;
    }
    if (t->act[1] != LICKER_STEP_CHANGE_SURFACE) {
        if (t->posture == SURFACE_WALL) {
            if (t->pos[1] < 50.0f + w->floorY) {
                t->pos[1] = 50.0f + w->floorY;
            } else if (t->pos[1] > w->ceiling - 50.0f) {
                t->pos[1] = w->ceiling - 50.0f;
            }
        }
        Licker_BuildMatrixAndMove(t);
    }
    Enemy_SendChangedMessage(t, (s8)t->tellOthers);
}
