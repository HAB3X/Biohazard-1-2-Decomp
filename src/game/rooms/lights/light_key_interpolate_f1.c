// cc: mwcps2-3.0b52-030722 -O4 -str readonly
/* FILE 1 ONLY | game > rooms > lights > light_key_interpolate_f1.c */
/* One function of File 1: LightKey_Interpolate. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "light_key_interpolate_f1_decls.h"
#include "room_lights.h"


/* match: (his file gives no note for these settings) */
#pragma pack(0)
/* Moves a cutscene light's work on by one frame: between its key and the next one (position by a curve, colours, reach
   and falloff in even steps), or fixed to the key when it is the last.
   File 1 only. */
void LightKey_Interpolate(s8 i) {
    LightDef *v;
    RoomLight **slot;
    LightKey *key = D_0035FE60[i][0];
    f32 steps;
    f32 t;
    f32 d1;
    f32 d2;

    if (key == NULL || D_0035FE60[i][1] == NULL) {
        return;
    }
    slot = &D_007122A0[i & 0x1F];
    if (*slot == NULL) {
        return;
    }
    v = (LightDef *)(*slot)->color;
    if (key[1].time == 0xFFFF) {
        *(Vec3 *)v->pos = key->pos;
        Coll_GetFloorSubKind(v->pos, &(*slot)->group, 0xFF);
        v->reach = key->reach;
        v->color[0] = (u32)key->colorA[0] / 255.0f;
        v->color[1] = (u32)key->colorA[1] / 255.0f;
        v->color[2] = (u32)key->colorA[2] / 255.0f;
        v->colorB[0] = (u32)key->colorB[0] / 255.0f;
        v->colorB[1] = (u32)key->colorB[1] / 255.0f;
        v->colorB[2] = (u32)key->colorB[2] / 255.0f;
        v->falloff = key->falloff;
    } else {
        steps = key[1].time - key->time;
        if (steps == 0.0f) {
            t = 1.0f;
        } else {
            t = (f32)(gMsgWork.frames - key->time) / steps;
        }
        bezier_point_xyz(t, &key->pos.x, &key->bend.x, &key[1].pos.x, v->pos);
        Coll_GetFloorSubKind(v->pos, &(*slot)->group, 0xFF);
        if (gOptionsHalfRate[0] != 0) {
            steps /= 2.0f;
        }
        if (steps > 1.0f) {
            v->reach += (key[1].reach - key->reach) / steps;
            d1 = ((f32)(u32)key[1].colorA[1] - (f32)(u32)key->colorA[1]) / 255.0f / steps;
            d2 = ((f32)(u32)key[1].colorA[2] - (f32)(u32)key->colorA[2]) / 255.0f / steps;
            v->color[0] += ((f32)(u32)key[1].colorA[0] - (f32)(u32)key->colorA[0]) / 255.0f / steps;
            v->color[1] += d1;
            v->color[2] += d2;
            d1 = ((f32)(u32)key[1].colorB[1] - (f32)(u32)key->colorB[1]) / 255.0f / steps;
            d2 = ((f32)(u32)key[1].colorB[2] - (f32)(u32)key->colorB[2]) / 255.0f / steps;
            v->colorB[0] += ((f32)(u32)key[1].colorB[0] - (f32)(u32)key->colorB[0]) / 255.0f / steps;
            v->colorB[1] += d1;
            v->colorB[2] += d2;
            v->falloff += (key[1].falloff - key->falloff) / steps;
        }
    }
    if ((*slot)->kind == 2) {
        D_0023BF58->group = (*slot)->group;
        memcpy(D_0023BF58->color, v, sizeof(LightDef));
    }
    if (D_0035FE60[i][1]->lit == 0) {
        v->falloff = 0.0f;
    }
}
#pragma pack reset
