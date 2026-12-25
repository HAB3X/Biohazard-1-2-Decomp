// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > common update > enemy_apply_packed_state_f2.c */
/* How File 2 takes over the state of an enemy from another machine. */

#include "common.h"
#include "enemy_apply_packed_state_f2.h"

/* Unpacks a message with all that matters about an enemy into its set, and into the enemy when it is there: place,
   heading, health, action, and who hit it. Returns the enemy, or NULL.
   File 2 only. */
ActorF2 *Enemy_ApplySetMessage(SetState *set, SetStateMsg *msg) {
    s8 bit = 0;
    s32 at[3];
    s32 v[16];
    ActorF2 *o;
    u8 was;
    u16 i;
    u8 *p;

    p = msg->bits;
    p = decode_int_xyz(at, p, 0, &bit);
    p = read_low_order_integer_bits(&v[0], p, bit, 4, &bit);
    p = read_low_order_integer_bits(&v[1], p, bit, 5, &bit);
    p = read_low_order_integer_bits(&v[2], p, bit, 5, &bit);
    p = read_low_order_integer_bits(&v[3], p, bit, 3, &bit);
    p = read_low_order_integer_bits(&v[4], p, bit, 5, &bit);
    p = read_low_order_integer_bits(&v[5], p, bit, 1, &bit);
    read_low_order_integer_bits(&v[6], p, bit, 10, &bit);
    if (v[1] & 0x10) {
        v[1] |= ~0xF;
    }
    if (v[2] & 0x10) {
        v[2] |= ~0xF;
    }
    set->x = at[0];
    set->y = at[1];
    set->z = at[2];
    set->heading = msg->heading;
    set->hp = msg->hp;
    was = set->flags;
    set->flags = msg->flags;
    if ((o = (ActorF2 *)Enemy_FindActiveOfSet(set)) == NULL) {
        return NULL;
    }
    o->pos[0] = at[0];
    o->pos[1] = at[1];
    o->pos[2] = at[2];
    o->unkBBB = v[0];
    for (i = 0; i < 4; i++) {
        o->act[i] = msg->act[i];
    }
    for (i = 0; i < 2; i++) {
        ((StateActor *)o)->timer[i] = msg->timer[i];
    }
    o->rot[1] = msg->heading;
    o->hp = msg->hp;
    o->hitterOwnerIndex = msg->ownerIndex;
    o->hitterIndex = msg->hitterIndex;
    o->unkB36 = msg->unk19;
    o->hitterType = v[1];
    o->hitterOwnerType = v[2];
    o->hitStrength = v[3];
    o->hitKind = v[4];
    o->unkB37 = v[5];
    o->unkC4C = v[6];
    o->unk11C = (s32)Enemy_FindAttacker(o);
    o->contactFlags |= 1;
    if (set->flags & 8) {
        if (!(was & 8)) {
            create_three_model_works(o, 3);
        }
    }
    Enemy_FollowPendingTargetF2(o);
    return o;
}
