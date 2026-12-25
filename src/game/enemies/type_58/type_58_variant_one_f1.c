/* FILE 1 ONLY | game > enemies > type 58 > type_58_variant_one_f1.c */
/* Enemy type 58, File 1: setting the object up, and variant 1 being destroyed. The top of enemy58_f1.c explains the
   actions and variants.

   Games: File 1 only.
   Versions: Japanese. */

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

/* Action 0: sets the object up.

   When the game runs it: on the object's first frame in the room.
   In: t, the object. params[3] picks its shadow and params[2] its shape for hits. Out: nothing; it starts in action 1
   (whole) with health, or in action 3 (destroyed) without.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_Init(Thing *t) {
    /* Its place and turn, as the grid of numbers (matrix) the drawing code uses. */
    flmatInit(t->mtx);
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    flmatSetTrans(t->mtx, t->pos[0], t->pos[1], t->pos[2]);
    /* Nothing can hit it yet; its "last frame" place and turn start as the current ones. */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* Players' aim skips it (1), partners ignore it (0x200), it makes no sound (0x400); the marks 2, 4, 0x100 and
       0x1000 are not known yet. */
    t->enemyFlags |= 0x1707;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    /* No bone to look with; last action and all four timers cleared. unk551 (the byte at 0x551) is set to 0; what it is
       for is not known yet. */
    t->unk551 = 0;
    t->lookBone = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    if (t->unk4 >= 3) { /* a variant over 3 counts as 3 (does nothing) */
        t->unk4 = 3;
    }
    gEnemy58VariantInits[t->unk4](t); /* the variant's own set-up */
    /* Its shadow and hit shape, by the set's params[3] and params[2]; then whole or destroyed by its health. */
    t->shadowDef = gEnemy58Shadows[t->params[3]];
    t->hitShape = gEnemy58HitShapes[t->params[2]];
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

/* Variant 1 being destroyed: a burst, a flash of light and a sound; the room's "broken" model takes the place of the
   "whole" one.

   What the player sees: the object blows apart with a white flash, and its broken form is left.
   When the game runs it: once a frame while a variant 1 object is in action 2.
   In: t, the object. params[1] is the sound's number (0 for none). Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy58_BreakWithLight(Thing *t) {
    Vec3 pos;
    s16 half;
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        /* Piece 0: the burst (twice the usual size) and the light, at its place plus gEnemy58BurstOffsetV1. */
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        t->visible = 0; /* not drawn */
        pos = gEnemy58BurstOffsetV1;
        Vec3_Add((f32 *)&pos, (f32 *)&pos, t->pos);
        spawn_scaled_effect_by_table(2.0f, (f32 *)&pos, 1);
        Light_SpawnWhiteAt((f32 *)&pos);
        /* With a sound (params[1], the sound's number): start it, and wait as long as the sound lasts: each
           sound has a 32-byte record in the list gSoundDefsSecond, and its second byte (read here as D_006E0751)
           is its length in sixtieths of a second, halved in normal play (30 frames a second). Its body counts in
           hits and collision while it waits. */
        if (t->params[1] > 0) {
            t->contactFlags &= 0xFE; /* its body counts in hits and collision */
            Sound_StartFromBank(t, t->params[1], 1);
            t->timer1 = D_006E0751[t->params[1] << 5];
            if (gOptionsHalfRate[0] != 0) {
                half = t->timer1;
                t->timer1 = half / 2;
            }
        } else {
            t->timer1 = 0;
        }
        /* Set the object's event flag, unless it is set already, so the room's script knows it is destroyed.
           gEventFlags keeps 32 flags in each number: id / 32 picks the number, id % 32 the flag in it. */
        id = t->params[9];
        if (id != 0) {
            word = &gEventFlags[id >> 5];
            bit = 1 << (id & 0x1F);
            if (!(*word & bit)) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        /* the room's whole and broken models (0xFF: not in this room) */
        t->params[4] = resolve_resource_byte_id_table32(0);
        t->params[5] = resolve_resource_byte_id_table32(1);
        break;
    /* Piece 1: when the wait is over, go to action 3 (destroyed). */
    case 1:
        if (--t->timer1 < 0) {
            t->act[0] = TYPE_58_ACT_RUN_DESTROYED_ACTION;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            t->contactFlags |= 1; /* left out of hits and collision again */
        }
        break;
    }
    /* Every frame: the whole model is hidden and the broken one shown. */
    if (t->params[4] != 0xFF) {
        gRoomModelFlags[t->params[4]] = 0;
    }
    if (t->params[5] != 0xFF) {
        gRoomModelFlags[t->params[5]] = 1;
    }
}
