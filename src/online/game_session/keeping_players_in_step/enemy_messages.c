// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | online > game session > keeping players in step > enemy_messages.c */
/* Enemies in an online game: finding the enemy a message from another console is about, whether this console runs an
   enemy (in an online game each room's enemies are run by one console, the room's owner, and the others copy them), and
   packing numbers into a message bit by bit, so a message stays small.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "thing.h"
#include "enemy_update.h"
#include "giant_spider_f1_decls.h"
#include "keeping_players_in_step_decls.h"


/* Finds the enemy of an enemy set (one enemy's entry in the scenario's list of enemies) that a message is about. When
   the enemy is in the room this console's player is in and has started acting (action not 0), it marks the enemy as
   touched by a message (unkC98) and answers it. When the enemy is in another room, it only takes the set's position.
   Answers NULL in any other case (gOptions.unk10[2] is 1, the set has no object, no enemy in the 50-place enemy pool
   has the set). The enemy message code runs it for each message about an enemy.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Thing *Enemy_FindActiveOfSet(EnemySet *set) {
    Thing *found;
    s8 i;
    Thing *t;

    /* No enemy to find: setting unk10[2] is 1, or the set has no object. */
    if (gOptions.unk10[2] == 1) {
        return NULL;
    }
    if (set->obj == 0xFF) {
        return NULL;
    }
    found = NULL;
    /* The enemy in the pool that belongs to the set. */
    for (i = 0; i < 50; i++) {
        t = &gEnemyPool[i];
        if (t->active != 0 && set->index == t->set) {
            found = t;
            break;
        }
    }
    if (found == NULL) {
        return NULL;
    }
    /* In another room: only move it to the set's place. */
    if (gOptions.room != set->room) {
        found->pos[0] = set->pos[0];
        found->pos[1] = set->pos[1];
        found->pos[2] = set->pos[2];
        return NULL;
    }
    if (found->act[0] == 0) {
        return NULL;
    }
    found->unkC98 = 1;
    return found;
}

/* Does nothing. The scenario's loading (Scenario_LoadAllResources) calls it.
   Games: File 1 only.
   Versions: Japanese. */
void func_0060DE80(void) {
}

/* Does nothing. File 1's enemy update (Enemy_UpdateAll) calls it each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_UnusedFrameHookOne(void) {
}

/* Does nothing. File 1's enemy update (Enemy_UpdateAll) calls it each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_UnusedFrameHookTwo(void) {
}

/* Writes the low n bits (1 to 32) of number v into a message, starting at bit `bit` (0 to 7) of byte p. Puts the bit it
   ends at in *end and answers the byte it ends in. Any other n or bit writes nothing. The enemy message code uses it to
   pack values into as few bits as they need.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 *append_low_order_integer_bits(s32 v, u8 *p, s8 bit, s8 n, s8 *end) {
    s8 done;
    s8 pos;
    s8 k;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    pos = bit;
    if (pos < 0 || pos >= 8) {
        return p;
    }
    /* Fill the rest of each byte, then go on to the next byte. */
    for (done = 0; done < n; done += k, v >>= k) {
        k = 8 - pos;
        if (k >= n - done) {
            k = n - done;
        }
        *p &= (1 << pos) - 1;
        *p |= (v & ((1 << k) - 1)) << pos;
        pos += k;
        if (pos >= 8) {
            p++;
            pos = 0;
        }
    }
    *end = pos;
    return p;
}

/* Reads n bits (1 to 32) from a message into *out, starting at bit `bit` (0 to 7) of byte p: the other half of
   append_low_order_integer_bits. Puts the bit it ends at in *end and answers the byte it ends in.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 *read_low_order_integer_bits(s32 *out, u8 *p, s8 bit, s8 n, s8 *end) {
    s8 pos;
    s8 done;
    s8 k;
    s32 v;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    pos = bit;
    if (pos < 0 || pos >= 8) {
        return p;
    }
    v = 0;
    /* Take the rest of each byte, then go on to the next byte. */
    for (done = 0; done < n; done += k) {
        k = 8 - pos;
        if (k >= n - done) {
            k = n - done;
        }
        v &= (1 << done) - 1;
        v |= (((u32)*p >> pos) & ((1 << k) - 1)) << done;
        pos += k;
        if (pos >= 8) {
            p++;
            pos = 0;
        }
    }
    *out = v;
    *end = pos;
    return p;
}

/* Answers 1 when this console runs the enemy: always in a game played alone; online, only when this console's player
   owns the enemy's room. Else 0. The enemies' own code asks it before deciding what to do.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_IsRunByThisMachine(Thing *t) {
    s32 p;

    if (is_session_submode_1_or_2() == 1) {
        p = get_first_room_owner(t->room);
        if (gGame.playerNo != p) {
            return 0;
        }
    }
    return 1;
}

/* Writes a position's three coordinates into a message as 18-bit whole numbers (game units, from -131,072 to 131,071;
   the parts after the point are dropped), starting at bit `bit` of p. Puts the bit it ends at in *end and answers the
   byte it ends in.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end) {
    s8 b = bit;

    p = append_low_order_integer_bits(v[0], p, bit, 18, &b);
    p = append_low_order_integer_bits(v[1], p, b, 18, &b);
    p = append_low_order_integer_bits(v[2], p, b, 18, &b);
    *end = b;
    return p;
}

/* Reads three 18-bit signed whole numbers from a message into out: the other half of encode_float_xyz. Puts the bit it
   ends at in *end and answers the byte it ends in.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *decode_int_xyz(s32 *out, u8 *p, s8 bit, s8 *end) {
    s8 b = bit;
    s32 v;
    u16 i;

    for (i = 0; i < 3; i++) {
        p = read_low_order_integer_bits(&v, p, b, 18, &b);
        /* The top bit set: a number below 0, so fill the rest of its bits with 1s. */
        if (v & 0x20000) {
            v = (v & 0x3FFFF) | 0xFFFC0000;
        }
        *out++ = v;
    }
    *end = b;
    return p;
}

/* Answers 1 when flag 0x8 of the enemy's flags is clear, else 0; what the flag is for is not known yet. The talk
   conditions (TalkCond_ActorWithin) ask it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 test_actor_c94_bit8_clear(Thing *t) {
    return !((t->enemyFlags & 8) != 0);
}
