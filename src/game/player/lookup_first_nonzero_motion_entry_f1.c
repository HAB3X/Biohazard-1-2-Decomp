// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > lookup_first_nonzero_motion_entry_f1.c */
/* One function of File 1: lookup_first_nonzero_motion_entry. */

#include "common.h"
#include "lookup_first_nonzero_motion_entry_f1_decls.h"


/* Picks the variant of animation `id` from a motion set's table: the first of its `count` variants that is not 0
   (or the last one read). For characters of type 0 and 1 (players and computer characters) with more than one
   variant and base 0, it looks from the animation's own start (t->start); otherwise the entry is worked out from the
   number: (id / 100) * 200 + (id % 100) * count, less the table's base for players and computer characters.
   Runs when a character looks up an animation (Char_LookUpMotionVariant, Char_LookUpMotionVariantEntry). In: actor
   (the actor; its type, player or computer character or other, is its third byte); t, the motion set's table; id,
   the animation's number. Out: the variant's entry.
   Name: worked out from what it does.
   Code note: a draft (NON_MATCHING): it does the same work, but 3 of the original's machine words come out in
   another order, so it does not rebuild the original yet.

   How the games differ: File 2 uses its own version, MotionSet_FindMotion.

   Games: File 1 only.
   Versions: Japanese. */
u16 lookup_first_nonzero_motion_entry(ActorTypeView *o, MotionCells *set, u16 id) {
    u8 i;
    u16 v;

    switch (o->type) {
    case 0:
    case 1:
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
