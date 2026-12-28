// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > contact_effects_and_flicker_f2.c */
/* File 2's effects of a contact, some effects made at a spot, and a light that flickers and goes out. */

#include "common.h"
#include "effect_switches.h"
#include "enums/actor_type.h"
#include "contact_effects_and_flicker_f2.h"

/* Sets how big an effect is, and how it is drawn in room 7 of scenario 40.
   File 2 only. */
static inline void Effect_SetBlastSize(BlastEffect *e, f32 size) {
    if (size != 1.0f) {
        e->scaleX = e->scaleY = e->scaleZ = size;
        e->flags = 4;
        if (gOptionsScenario[0] == 0x28 && gOptionsRoom[0] == 7) {
            e->flags |= 0x100;
            e->unkA8 = 0.5f;
        }
    }
}

/* Makes the effect of a contact of kind `kind` (1 to 14) at a spot; none for two weapons when rule bit 1 is set and we
   play together.
   Runs when Effect_HitOnRandomBodyPart, Effect_StartContactEffect0, Enemy_ShowHitEffect and 1 more call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnContactByKind(ActorF2 *o, Mat44 *m, f32 *pos, s32 kind) {
    Vec3 p;
    s32 n;
    Obj250L *e;

    if (o != NULL && (D_491366[0] & 1) && get_session_mode_byte() == 1) {
        if (o->hitWeapon == 0xB || o->hitWeapon == 0xF) {
            return;
        }
    }
    switch (kind) {
    case 0:
        break;
    case 1:
        Effect_SpawnStandard(m, pos, 0, 0, -1, EFFECT_FLAGS_STANDARD);
        break;
    case 2:
        if ((e = Effect_Spawn(m, pos, 0, 0x66, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple)) != NULL) {
            e->placeFlags = EFFECT_PLACE_TO_CAMERA;
            e->toCamera = 15.0f;
        }
        break;
    case 3:
        create_delayed_sample_effect(m, pos, 0);
        break;
    case 4:
        Effect_SpawnStandard(m, pos, 0, 0x84, 0, EFFECT_FLAGS_STANDARD);
        break;
    case 5:
    case 14:
        e = Effect_Spawn(m, pos, 0, (u16)(kind == 5 ? 0x78 : 0x79), 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
        if (e != NULL) {
            e->size.x = e->size.y = e->size.z = D_00249198 + (f32)(random_number(1) & 3) / 10.0f;
            e->placeFlags = EFFECT_PLACE_SCALED;
        }
        break;
    case 6:
        if (o != NULL) {
            Effect_SpawnWeaponHit(o, m, pos, o->hitWeapon);
        }
        break;
    case 7:
        Effect_SpawnBurst72To75(o);
        break;
    case 8:
        e = Effect_Spawn(m, pos, 0, 0x73, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateSimple);
        if (e != NULL) {
            e->size.x = e->size.y = e->size.z = (f32)(random_number(1) % 6 + 10) / 10.0f;
            e->placeFlags = EFFECT_PLACE_TO_CAMERA | EFFECT_PLACE_SCALED;
            e->toCamera = 15.0f;
        }
        break;
    case 13:
        Effect_Spawn(m, pos, D_0071F585[0], 0x45, 0, EFFECT_FLAGS_STANDARD, Effect_UpdateWithRandomPartAngle);
        break;
    case 10:
        Effect_SpawnShockSparks(o, pos);
        break;
    case 12:
        n = 3;
        if (o->kind == 0x21 && o->type == ACTOR_TYPE_ENEMY) {
            n = 2;
        }
        do {
            p.x = (pos[0] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            p.y = (pos[1] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            p.z = (pos[2] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            Effect_SpawnStandard(m, &p, 0, 0, -1, EFFECT_FLAGS_STANDARD);
        } while (--n != 0);
        break;
    case 11:
        Effect_SpawnStandard(m, pos, 0, 0x2A, -1, EFFECT_FLAGS_STANDARD);
        break;
    }
}

/* Makes two effects at a spot and one that fades out on the floor before it, all as big as `size` says, with a sound.
   Runs when Task_StartTableEffect, Effect_SpawnWithFloorMarkFullSize and Job_MakeFiveSplashes call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnWithFloorMark(f32 *pos, s32 turn, f32 size, s32 sound) {
    Vec3 at = D_00719D20;
    Mat44 m;
    u8 kind;
    BlastEffect *e;

    flmatInit(&m);
    Mtx_SetAngles(0, (s16)turn, 0, &m);
    e = (BlastEffect *)Effect_Spawn(&m, pos, -1, 0x3C, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        Effect_SetBlastSize(e, size);
    }
    e = (BlastEffect *)Effect_Spawn(&m, pos, -1, 0x3D, 0, 0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        Effect_SetBlastSize(e, size);
    }
    at.z *= size;
    flvecApplyMat33_2(&at, &m);
    at.x += pos[0];
    at.y = pos[1];
    at.z += pos[2];
    at.y = Coll_GetFloorHeight(&at, &kind, 0xFF) + 1.0f;
    e = (BlastEffect *)Effect_Spawn(&m, &at, -1, 0x3E, 0, 0x1A193, Effect_UpdateThenFadeOut);
    if (e != NULL) {
        e->timer0 = 10;
        e->timer3 = 900;
        e->fade = D_0024918C;
        if (size != 1.0f) {
            e->scaleX = e->scaleY = e->scaleZ = size;
            e->flags = 4;
        }
        if (gOptionsScenario[0] == 0x28 && gOptionsRoom[0] == 7) {
            e->flags |= 0x100;
            e->unkA8 = 0.5f;
        }
    }
    if (sound != -1) {
        request_bank2_sound_remapped(pos, sound);
    }
}

/* Scatters the crow's feathers around it. When it is hit (FEATHERS_HIT) two to four fly out along its heading and slow
   down; in flight and when it pecks (the other kinds) one or two, or none, only fall. Each starts at a random place
   about 51 units to either side of its middle.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Crow_SpawnFeathers(SpinSource *o, s32 kind) {
    Vec3 at;
    s32 n;
    CrowFeather *e;
    f32 sinYaw;
    f32 cosYaw;
    f32 speed;

    ClearBytes(&at, sizeof(at));
    sinYaw = Angle_Sin16(o->glideYaw);
    cosYaw = Angle_Cos16(o->glideYaw);
    switch (kind) {
    case FEATHERS_HIT:
        n = random_number(1) % 3 + 2;
        break;
    case FEATHERS_NONE_OR_ONE:
        n = random_number(1) & 1;
        break;
    case FEATHERS_ONE_OR_TWO:
        n = (random_number(1) & 1) + 1;
        break;
    default:
        return;
    }
    while (n != 0) {
        at.x = (random_number(1) & 0x3FF) / 10.0f - 51.4f;
        at.y = (random_number(1) & 0x3FF) / 10.0f - 51.2f;
        at.z = (random_number(1) & 0x3FF) / 10.0f - 51.2f;
        e = (CrowFeather *)Effect_Spawn(&o->mtx, &at, 0xFFFF, EFFECT_CROW_FEATHER, 0, EFFECT_FLAGS_STANDARD,
            Effect_UpdateFallingSpinner);
        if (e != NULL) {
            e->kind = kind;
            e->left = n;
            if (kind == FEATHERS_HIT) {
                speed = 1.0f + (random_number(1) & 3);
                e->speed.x = speed * sinYaw;
                e->speed.y = speed / 2.0f;
                e->speed.z = speed * cosYaw;
                e->drag.x = -e->speed.x / 15.0f;
                e->drag.y = -e->speed.y / 10.0f;
                e->drag.z = -e->speed.z / 15.0f;
                e->flyTime = 15;
            } else {
                e->speed.x = e->speed.y = e->speed.z = 0.0f;
                e->drag.x = e->drag.y = e->drag.z = 0.0f;
                e->flyTime = 1;
            }
        }
        n--;
    }
}

/* Makes a light flicker, fades it out and frees it.
   Runs when func_005A7D30 and func_005A90B0 call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_FlickerThenFadeLight(FlickerFadeTask *task) {
    FlickerLightReach *l = task->light;
    f32 *from = task->from;
    f32 left;

    switch (task->state) {
    case 0:
        task->state++;
        task->flickerTime = gOptions.halfRate ? 0x16 : 0x2C;
        task->phase = gOptions.halfRate ? 0xF : 0x1E;
        task->fadeLeft = gOptions.halfRate ? 0xA : 0x14;
        task->fadeTime = task->fadeLeft;
    case 1:
        if (--task->phase < 0) {
            task->phase = gOptions.halfRate ? 0xF : 0x1E;
        }
        l->color[0] = D_0024915C + D_00249154 * func_343080(task->phase & 7);
        l->color[1] = D_00249160 + D_00249154 * func_343080(task->phase & 7);
        if (--task->flickerTime < 0) {
            from[0] = l->color[0];
            from[1] = l->color[1];
            task->state++;
        }
        break;
    case 2:
        if (--task->fadeLeft < 0) {
            task->state++;
            break;
        }
        left = (f32)task->fadeLeft / (f32)task->fadeTime;
        l->color[0] = from[0] * left;
        l->color[1] = from[1] * left;
        break;
    case 3:
        Light_FreeSlot(l);
        Task_Free(task);
        break;
    }
}
