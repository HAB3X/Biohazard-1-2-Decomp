/* FILE 1 ONLY | game > enemies > regis licker > regis_licker_update_f1.c */
/* Regis Licker (type 20), File 1: its frame update (RegisLicker_Update) and its two ways of dying in action 4. */

#include "common.h"
#include "gamedecl.h"
#include "thing.h"
#include "regis_licker.h"

/* An actor's three angles and the halfword after them, copied as one. */
typedef struct {
    s16 x, y, z, w;
} Angles4;



/* match: the AND through a helper loads the table word and the bit in the original's order.
   File 1 only. */
static inline u32 MaskedBits(u32 set, u32 mask) {
    return set & mask;
}
