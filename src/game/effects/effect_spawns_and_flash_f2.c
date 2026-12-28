// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawns_and_flash_f2.c */
/* File 2's effects that a hit, a death or a weapon starts, and the light of one. */

#include "common.h"
#include "effect_spawns_and_flash_f2.h"
#include "effect_switches.h"
#include "enums/floor_kind.h"

/* Starts the effects that go with an enemy, by its type. For type 0x20 it is the effect that makes splashes where
   five of its bones go into water, and only one runs at a time; for type 0x2E three effects at its place; for type 0x31
   a splash when there is water below it; for type 0x36 two at its middle.
   Runs when Actor_CheckSpecialFloor, Crow_LandWhenOnFloor, Enemy32_Init and 5 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnForEnemy(ActorF2 *o) {
    Vec3 at;
    u8 n;
    Obj250L *p;

    switch (o->kind) {
    case 0x20:
        /* unkD30 counts the running effect; Effect_UpdateStepSplashes takes it off again when it ends. That update
           finds the bones itself, so it does not matter that `at` is not set here. */
        if (o->unkD30_bytes[0] == 0) {
            p = Effect_Spawn(0, &at, gEffectMasks[0x92], 0x92, 0, 0x1A193, Effect_UpdateStepSplashes);
            if (p != NULL) {
                (o->unkD30_bytes[0])++;
                p->target = o;
            }
        }
        break;
    case 0x2E:
        p = Effect_Spawn(0, o->pos, gEffectMasks[0x92], 0x92, 0, 0x1A193, Effect_UpdateSimple);
        if (p != NULL) {
            p->size.x = p->size.y = p->size.z = 2.0f;
            p->placeFlags = EFFECT_PLACE_SCALED;
        }
        for (n = 0; n < 2; n++) {
            p = Effect_Spawn(0, o->pos, 0, n + 0x72, 0, 0x1A193, Effect_UpdateSimple);
            if (p != NULL) {
                p->size.x = p->size.y = p->size.z = 2.5f;
                p->placeFlags = EFFECT_PLACE_SCALED;
            }
        }
        break;
    case 0x31:
        /* match: n is the kind of floor here; with a variable of its own both move on the stack (31 differ). */
        at = *(Vec3 *)o->pos;
        at.y += 200.0f;
        at.y = Coll_GetFloorHeight(&at, &n, FLOOR_KIND_WATER);
        if (n == FLOOR_KIND_WATER) {
            Effect_SpawnSurfaceEffect(0, 1, &at);
            Effect_SpawnSurfaceEffect(0, 4, &at);
        }
        break;
    case 0x36:
        at.x = at.z = 0.0f;
        at.y = 25.0f;
        Effect_SpawnStandard(&o->mtx, &at, 1, 0xC, -1, 0x1A193);
        Vec3_Add(&at, &at, o->pos);
        spawn_scaled_effect_by_table((f32 *)&at, 2, 1.0f);
        break;
    }
}

/* Starts a fragment, picked by chance from the eight of a set, that flies up and off in any direction, turning, then
   falls and fades. Returns it, or NULL.
   Runs when Door_SpawnSplinters calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
Obj250L *Effect_SpawnRolledFragment(Vec3 *at, s32 set) {
    Mat44 turn;
    Obj250L *e;
    u32 id;
    u32 look;
    u32 kind;

    kind = D_00719F20[set].kind[random_number(1) & 7];
    id = D_00719F10[kind].id;
    look = D_00719F10[kind].look;
    if ((e = Effect_AllocForId(id)) != NULL) {
        e->active = 1;
        e->unk2 = 6;
        e->visible = 0;
        e->unk30 = look;
        e->id = id;
        e->unk1F4 = D_00363950;
        e->kind = 0x1F;
        e->update = Effect_StepFallAndFade;
        e->unk4 = kind;
        e->draw = Actor_DrawByKind;
        flmatInit(&e->mtxCopy);
        e->mtx = &e->mtxCopy;
        e->flags = 0x8193;
        e->unk5 = 0;
        *(Vec3 *)e->ofs = *at;
        e->pos = *(Vec3 *)e->ofs;
        e->speed.x = 0.0f;
        e->speed.y = 3.0f + (random_number(1) & 0xF);
        e->speed.z = 2.5f + (random_number(1) & 0x3F) / 10.0f;
        e->unk234 = random_number(1);
        e->spin[0] = random_number(1);
        e->spin[1] = random_number(1);
        e->spin[2] = random_number(1);
        flmatInit(&turn);
        Mtx_SetAngles(0, e->unk234, 0, &turn);
        flvecApplyMat33_2(&e->speed, &turn);
    }
    return e;
}

/* Flickers a light while its character does the action it was made for (action 2, step 0x12). When the character's
   second motion comes to 0x114, 0x116 or 0x118 the light fades out over a third of a second and is freed. A character
   that leaves the action ends the light at once, with no fade.
   Light_SpawnActionFlash hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_FlickerLightThenFade(FlickerThenFadeTask *t) {
    LightColour *light = t->light;
    f32 *from = t->from;
    ActorF2 *who = t->who;
    f32 k;

    if (who != NULL && (who->act[0] != 2 || who->act[1] != 0x12)) {
        t->act[0] = 3;
    }
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->flicker = 0;
        t->fadeLeft = t->fadeTime = gOptionsHalfRate[0] != 0 ? 10 : 20;
        /* no break: it flickers from this frame on */
    case 1:
        if (--t->flicker < 0) {
            t->flicker = gOptionsHalfRate[0] != 0 ? 3 : 6;
        }
        /* func_343080 gives the sine of a number of eighths of a turn. */
        k = 0.3f * func_343080((t->flicker & 3) * 2);
        light->g = light->r = 0.6f + k;
        light->b = 0.85f + k;
        /* who is not tested for NULL here; Light_SpawnActionFlash reads it untested too, so it always has one. */
        if (who->unk1F2 == 0x114 || who->unk1F2 == 0x116 || who->unk1F2 == 0x118) {
            from[0] = light->r;
            from[1] = light->g;
            from[2] = light->b;
            t->act[0]++;
        }
        break;
    case 2:
        if (--t->fadeLeft < 0) {
            t->act[0]++;
        } else {
            k = (f32)t->fadeLeft / (f32)t->fadeTime;
            light->r = from[0] * k;
            light->g = from[1] * k;
            light->b = from[2] * k;
        }
        break;
    case 3:
        Light_FreeSlot(light);
        Task_Free(t);
        break;
    }
}
