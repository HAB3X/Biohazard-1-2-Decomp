// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > items > reset_pool_of_64_records.c */
/* Items: emptying the pool of item things.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
/* One item thing, here only as 0x250 bytes. */
typedef struct {
    u8 unk0[0x250];
} Actor250;
extern Actor250 D_003C51B0[0x40];
extern Actor250 *D_00386950[0x40];
extern s32 D_0023BDB4;
extern s32 gLastItemObj;

/* Empties the pool of 64 item things (the objects drawn for items on the ground): clears them all, marks all 64 free,
   and empties the list of those in use.

   When the game runs it: when a room is set up.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemActor_ResetPool(void) {
    s32 i;

    memset(D_003C51B0, 0, sizeof(D_003C51B0));
    D_0023BDB4 = 0;
    D_0023BDB0 = 0x40;
    gLastItemObj = 0;
    for (i = 63; i >= 0; i--) {
        D_00386950[i] = &D_003C51B0[i];
    }
}
