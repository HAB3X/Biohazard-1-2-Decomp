/* BOTH GAMES | game > enemies > type 58 > enemy58_break_with_light_b.c */
/* Enemy type 58: variant 2 being destroyed. The top of enemy58_f1.c explains the actions and variants. */

#include "enemy58_break_with_light_b_decls.h"

/* Variant 2 being destroyed: a burst, a flash of light and a sound; then it is gone.
   What the player sees: the object blows apart with a white flash and is not drawn again.
   When the game runs it: once a frame while a variant 2 object is in action 2.
   In: t, the object. params[1] is the sound's number (0 for none). Out: nothing.
   How it differs from Enemy58_BreakWithLight (variant 1): no room models to swap, and its own offset for the burst.
   Name: worked out from what it does.

   Games: File 1 only.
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
        /* Piece 0: the burst (twice the usual size) and the light, at its place plus gEnemy58BurstOffsetV2. */
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        t->visible = 0; /* not drawn */
        pos = gEnemy58BurstOffsetV2;
        Vec3_Add(&pos.x, &pos.x, t->pos);
        spawn_scaled_effect_by_table(2.0f, &pos.x, 1);
        Light_SpawnWhiteAt(&pos.x);
        /* With a sound (params[1], the sound's number): start it, and wait as long as the sound lasts: each
           sound has a 32-byte record in the list gSoundDefsSecond, and its second byte (read here as D_006E0751)
           is its length in sixtieths of a second, halved in normal play (30 frames a second). Its body counts in
           hits and collision while it waits. */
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
            t->contactFlags &= 0xFE; /* its body counts in hits and collision */
            Sound_StartFromBank(t, t->params[1], 1);
#endif
            t->timer1 = D_006E0751[t->params[1] << 5];
            if (gOptionsHalfRate[0] != 0) {
                t->timer1 /= 2;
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
}
