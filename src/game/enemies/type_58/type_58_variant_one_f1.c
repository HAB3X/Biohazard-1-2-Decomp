/* FILE 1 ONLY | game > enemies > type 58 > type_58_variant_one_f1.c */
/* Enemy type 58, not identified. Its actions and variants are explained at the top of enemy58_f1.c. */

#include "common.h"
#include "thing.h"
#include "vu0.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "game_enemies_type_58_decls.h"
#include "scissortail.h"
#include "room_model_turn.h"
#include "actord.h"
#include "enums/act_type_58.h"



void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 a);
void Sound_StartFromBank(Thing *t, u8 sound, s32 a);

/* Action 0, setting up: its matrix, flags and timers, then its variant's own part, its shadow and collision sphere by
   two bytes of its set; it starts destroyed (action 3) without health and whole (action 1) with it.
   File 1 only. */
void Enemy58_Init(Thing *t) {
    flmatInit(t->mtx);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    flmatSetTrans(t->mtx, t->pos[0], t->pos[1], t->pos[2]);
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x1707;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk551 = 0;
    t->lookBone = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (t->unk4 >= 3) {
        t->unk4 = 3;
    }
    D_006FE380[t->unk4](t);
    t->shadowDef = D_0023B1A0[t->params[3]];
    t->hitShape = D_006FE498[t->params[2]];
    if (t->hp <= 0) {
        t->act[0] = TYPE_58_ACT_RUN_DESTROYED_ACTION;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    } else {
        t->act[0] = TYPE_58_ACT_RUN_INTACT_ACTION;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
    }
}

/* Variant 1, being destroyed: an effect, a light, the sound of byte 0xBAD and its event flag, then action 3 once the
   sound's time is over (half as many frames when gOptionsHalfRate is set). All the while it keeps the room's object
   model 0
   at 0 and model 1 at 1 in D_00470930.
   File 1 only. */
void Enemy58_BreakWithLight(Thing *t) {
    Vec3 pos;
    s16 half;
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        t->visible = 0; /* not drawn */
        pos = D_006FE4B8;
        Vec3_Add((f32 *)&pos, (f32 *)&pos, t->pos);
        spawn_scaled_effect_by_table(2.0f, (f32 *)&pos, 1);
        Light_SpawnWhiteAt((f32 *)&pos);
        if (t->params[1] > 0) {
            t->parts[33] &= 0xFE;
            Sound_StartFromBank(t, t->params[1], 1);
            t->timer1 = D_006E0751[t->params[1] << 5];
            if (gOptionsHalfRate[0] != 0) {
                half = t->timer1;
                t->timer1 = half / 2;
            }
        } else {
            t->timer1 = 0;
        }
        id = t->params[9];
        if (id != 0) {
            word = &gEventFlags[id >> 5];
            bit = 1 << (id & 0x1F);
            if (!(*word & bit)) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        t->params[4] = resolve_resource_byte_id_table32(0);
        t->params[5] = resolve_resource_byte_id_table32(1);
        break;
    case 1:
        if (--t->timer1 < 0) {
            t->act[0] = TYPE_58_ACT_RUN_DESTROYED_ACTION;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->parts[33] |= 1;
        }
        break;
    }
    if (t->params[4] != 0xFF) {
        D_00470930[t->params[4]] = 0;
    }
    if (t->params[5] != 0xFF) {
        D_00470930[t->params[5]] = 1;
    }
}
