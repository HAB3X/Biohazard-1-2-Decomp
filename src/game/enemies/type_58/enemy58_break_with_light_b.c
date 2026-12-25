/* BOTH GAMES | game > enemies > type 58 > enemy58_break_with_light_b.c */
/* Variant two of the 0x6D75D0 actor: on entry spawns its death effect and light, arms the timer of its contact
   descriptor and sets the event flag; then counts down and returns to state 3. */

#include "enemy58_break_with_light_b_decls.h"

/* Variant two of the 0x6D75D0 actor: on entry spawns its death effect and light, arms the timer of its contact
   descriptor and sets the event flag; then counts down and returns to state 3.
   Games: Both games.
   Versions: Japanese. */
void Enemy58_BreakWithLightAndVanish(Thing *t) {
    Vec3 pos;
#ifdef VERSION_F2
    void *by;
    struct Shot *shot;
#endif
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 0;
        pos = D_006FE4C8;
        Vec3_Add(&pos.x, &pos.x, t->pos);
        spawn_scaled_effect_by_table(2.0f, &pos.x, 1);
        Light_SpawnWhiteAt(&pos.x);
        if (t->params[1] > 0) {
#ifdef VERSION_F2
            by = Enemy_FindAttacker(t);
            t->parts[33] &= 0xFE;
            shot = Shot_CreateAt(by, (Mat44 *)t->mtx, (Vec3 *)t->pos, 10);
            if (shot != NULL) {
                shot->delay = 5;
            } else {
                Sound_StartFromBank(t, t->params[1], 1);
            }
            shot = Shot_CreateAt(by, (Mat44 *)t->mtx, (Vec3 *)t->pos, 11);
            if (shot != NULL) {
                shot->delay = 5;
            }
#else
            t->parts[33] &= 0xFE;
            Sound_StartFromBank(t, t->params[1], 1);
#endif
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
