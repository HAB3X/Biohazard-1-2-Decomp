/* BOTH GAMES | game > items > items_2.c */
/* Items: the moving parts of a carried weapon (a draft), and loading a weapon's motion file.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "thing.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "collection_f2.h"
#include "caterpillar_init_f1.h"
#include "game_items_types.h"
#include "effect_parts.h"
#include "game_items_room_items_decls.h"
#include "game_items_decls.h"


f32 interpolate_key_pairs_and_mark_end(KeyPair *k, s32 t, s32 n, s32 *end);
void Item_StepWeaponParts(ItemObj *o);
/* Not finished: this C plays the same but does not rebuild the original byte for byte yet, so the build uses the
   original's machine code. The original reads three of the six curve values through a saved place in memory, and
   works out the holder's place in the player list in a different order. */

/* Loads the motion file of weapon w (data/rom/motion/weapon/wpNN.wmd, the file name the program builds from its own
   text) for player kind, into that player's own 2,048-byte store for it (D_00713FC0 holds one per player). A player
   with nothing in its hand gets an empty store.
   Runs when a player's weapon changes (load_actor_weapon_sound_bank_sync and queue_actor_weapon_sound_bank in
   scenario.c). Those two callers were named for the weapon's sound bank; what this function loads is the weapon's
   motions.

   Games: Both games.
   Versions: Japanese. */
void func_00682750(s32 kind, s32 w) {
    char name[256];
    u8 *buf = D_00713FC0[kind];

    memset(buf, 0, 0x800);
    if (gPlayers[kind].handItem != 0) {
        sprintf(name, D_0070BEE0, w);
        gfx_decode_image_dispatch(name, buf, 1, 0);
    }
}
