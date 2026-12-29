// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > lookup_first_nonzero_motion_entry_f1.c */
/* How File 1 finds which animation of a motion set a character plays for an animation number. */

#include "common.h"
#include "enums/actor_type.h"
#include "lookup_first_nonzero_motion_entry_f1_decls.h"


/* Picks the variant of animation `id` from a motion set's table: the first of its `count` variants that is not 0
   (or the last one read). For characters of type 0 and 1 (players and computer characters) with more than one
   variant and base 0, it looks from the animation's own start (set->cell[2000 + id]); otherwise the entry is worked out
   from the number: (id / 100) * 200 + (id % 100) * count, less the table's base for players and computer characters.
   Runs when a character looks up an animation (Char_LookUpMotionVariant, Char_LookUpMotionVariantEntry). In: o, the
   actor; set, the motion set's table; id, the animation's number. Out: the variant's entry.

   How the games differ: File 2 has its own copy. */
u16 MotionSet_FindMotion(ActorTypeView *o, MotionCells *set, u16 id) {
    u8 i;
    u16 v;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (set->count != 1 && set->first == 0) {
            for (i = 0; i < set->count; i++) {
                v = set->cell[i + set->cell[(id & 0x7FFF) + 2000]];
                if (v != 0) {
                    break;
                }
            }
        } else {
            v = set->cell[id / 100 * 200 + id % 100 * set->count - set->first];
        }
        break;
    default:
        for (i = 0; i < set->count; i++) {
            v = set->cell[i - set->first + (id / 100 * 200 + id % 100 * set->count)];
            if (v != 0) {
                break;
            }
        }
        break;
    }
    return v;
}
