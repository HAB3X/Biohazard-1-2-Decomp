// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effects_of_hits_and_sprays_f2.c */
/* File 2's effects of a hit, of what an enemy drops, of splashes and of a held spray. */

#include "common.h"
#include "effect_switches.h"
#include "effect.h"
#include "enums/actor_type.h"
#include "effects_of_hits_and_sprays_f2.h"

/* Splashes at five bones of an enemy whenever one goes into the water, or moves fast in it, but at each bone not more
   often than about once a second.
   Effect_SpawnForEnemy hands it on to be run. */
void Effect_UpdateStepSplashes(Obj250L *e) {
    Vec3 at;
    ActorF2 *o = e->target;
    SplashingBone *row;
    SplashMarks *marks = (SplashMarks *)e->partIds;
    f32 low;
    Obj250L *n;
    s32 i;
    s32 hit;
    f32 far;
    f32 dx;
    f32 dz;

    if (o == NULL || o->active == 0 || gOptionsRoom[0] != gEnemySets[o->set].room) {
        ((u8 *)o)[0xD30]--;
        Effect_Free(e);
        return;
    }
    if (o->visible == 0) {
        return;
    }
    if (e->act[0] == 0) {
        for (i = 0; i < 5; i++) {
            marks->wait[i] = 1;
        }
        e->act[0] = 1;
    }
    for (i = 0, row = gStepSplashBones; i < 5; i++, row++) {
        at = *(Vec3 *)((BonesOfModel *)o->model)->bones[row->bone]->m[3];
        hit = 0;
        low = row->y;
        if (marks->wait[i] >= 0) {
            marks->wait[i]--;
        } else if (at.y < low) {
            if (!(marks->at[i].y < low)) {
                hit = 1;
            }
            far = at.y - marks->at[i].y;
            dx = at.x - marks->at[i].x;
            dz = at.z - marks->at[i].z;
            far = Math_SafeSqrt(dx * dx + dz * dz + far * far);
            if (!(far <= 10.0f)) {
                far = 10.0f;
            }
            if (!(far < 8.0f) && at.y <= marks->at[i].y) {
                hit = 1;
            }
        }
        marks->at[i] = at;
        if (hit != 0) {
            at.y = 3.0f;
            n = Effect_Spawn(NULL, &at, gEffectMasks[0x92], 0x92, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
            if (n != NULL) {
                n->size = row->size;
                n->fadeLevel = far / 20.0f;
                n->placeFlags = EFFECT_PLACE_FADE | EFFECT_PLACE_SCALED;
                marks->wait[i] = 30;
            }
        }
    }
}

/* Keeps a spray at the muzzle of what a character holds, in four turns, and ends when the character stops.
   Effect_SpawnHeldSpray hands it on to be run. */
void Effect_UpdateHeldSpray(Obj250L *e) {
    DrawObjFull *who = (DrawObjFull *)e->target;
    PartIds *ids;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1;
        e->unk1F8 = ((SprayItem *)e->unk1F4)->unk18;
        e->timer3 = 5;
        e->unk174[0x6C] = 0;
        /* fall through */
    case 1:
        if (e->unk174[0x6C] == 0) {
            if (who->act[0] != 2 || (who->act[1] != 50 && who->act[1] != 2) ||
                (who->act[1] == 50 && who->act[2] < 20)) {
                e->unk174[0x6C] = 1;
            }
        }
        switch (e->act[1]) {
        case 0:
            e->visible = 1;
            e->act[1]++;
            *(Vec3 *)&e->pos = *(Vec3 *)e->ofs;
            /* fall through */
        case 1:
            if (e->unk5 == 0) {
                if (e->visible != 0 && --e->timer1 < 0) {
                    e->visible = 0;
                }
                if (e->unk174[0x6C] != 0) {
                    Effect_ReleaseParts(e);
                    Effect_Free(e);
                    return;
                }
                if (--e->timer3 <= 0) {
                    e->timer3 = 5;
                    e->timer0++;
                    if (e->timer0 >= 4) {
                        e->timer0 = 0;
                    }
                    if (Effect_PlaceAtHeldMuzzle((ActorF2 *)e) == 0) {
                        Effect_ReleaseParts(e);
                        Effect_Free(e);
                        return;
                    }
                    Effect_SpawnHeldSpray(who, e->mtx, e->ofs, e->unk4, e->timer0 | 0x80000000);
                }
            } else if (--e->timer1 < 0) {
                e->act[0]++;
                e->act[1] = 0;
                e->visible = 0;
                return;
            }
            ids = (PartIds *)e->partIds;
            for (i = 0; i < e->nparts; i++) {
                e->unkF4[i] = Effect_SamplePartPose((Obj250L *)e, ids->part[i], ids->id[i]);
            }
            e->timer2 += 2;
            break;
        }
        break;
    case 2:
        Effect_ReleaseParts(e);
        Effect_Free(e);
        break;
    }
}
