/* FILE 1 ONLY | game > enemies > type 58 > type_58_variant_two_f1.c */
/* GAME.BIN (File 1 only): actor state steps and script helpers from 0x656F60 to 0x6C4DB0. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "game_enemies_type_58_decls.h"
#include "enums/act_type_58.h"

void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 a);
void Sound_StartFromBank(Thing *t, u8 sound, s32 a);


/* Variant two of the 0x6D75D0 actor: on entry spawns its death effect and light, arms the timer of its contact
   descriptor and sets the event flag; then counts down and returns to state 3.
   File 1 only. */
void Enemy58_BreakWithLightB(Thing *t) {
    Vec3 pos;
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        t->visible = 0; /* not drawn */
        pos = D_006FE4C8;
        Vec3_Add(&pos.x, &pos.x, t->pos);
        spawn_scaled_effect_by_table(2.0f, &pos.x, 1);
        Light_SpawnWhiteAt(&pos.x);
        if (t->params[1] > 0) {
            t->parts[33] &= 0xFE;
            Sound_StartFromBank(t, t->params[1], 1);
            t->timer1 = D_006E0751[t->params[1] << 5];
            if (gOptionsHalfRate[0] != 0) {
                t->timer1 /= 2;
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
}
