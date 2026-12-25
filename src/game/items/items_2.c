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
#ifdef NON_MATCHING
/* Moves the moving parts of a carried weapon for one frame.
   When the game runs it: once a frame, as the update of items whose kind has moving parts (File 1's item update
   table); it runs the normal item update first (ItemActor_Update).
   In: o, the item object. Out: nothing. Nothing more happens unless the item is shown in a hand (model flag 0x20000).
   While the player holding it has status mark 0x200 (a state not named yet), or nobody owns it, every part sits in
   its rest place. While its animation runs (anim 1), each of up to six parts is placed from its six curves (three for
   position, three for turn); the animation frame goes up by 2 a call (in normal play, 30 calls a second, it counts
   60ths of a second), and the animation ends when all six parts have run out of curve.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Item_StepWeaponParts(ItemObj *o) {
    s32 b;
    s32 c;
    s32 *ch;
    s8 *d;
    s32 bit;
    u16 w;
    f32 *v4;
    f32 *v5;
    s32 n;
    f32 pos[3];
    Mat44 m;
    f32 v[6];

    ItemActor_Update(o);
    if (!(o->flags & 0x20000)) {
        return;
    }
    w = gRoomItems[o->index].owner;
    if (w != 0 && (w & 0xFFFF) < 5) {
        if (gPlayers[w - 1].status & 0x200) {
            for (b = 0; b < D_0039A3D0.count[o->model]; b++) {
                o->partOn[b] = 1;
                o->parts[b] = D_0039A3D0.world[o->model][b];
            }
        }
    } else {
        o->anim = 0;
    }
    switch (o->anim) {
    case 0:
        o->frame = 0;
        o->done[0] = 0;
        o->done[1] = 0;
        o->done[2] = 0;
        o->done[3] = 0;
        o->done[4] = 0;
        o->done[5] = 0;
        o->unk3E[0] = 0;
        w = gRoomItems[o->index].owner;
        if (w != 0) {
            return;
        }
        if ((w & 0xFFFF) < 5) {
            return;
        }
        for (b = 0; b < D_0039A3D0.count[o->model]; b++) {
            o->partOn[b] = 1;
            o->parts[b] = D_0039A3D0.world[o->model][b];
        }
        return;
    case 1:
        v5 = &v[5];
        v4 = &v[4];
        for (b = 0; b < 6; b++) {
            d = &o->done[b];
            if (*d == 0x3F) {
                continue;
            }
            if (o->animTbl[b] == 0) {
                *d = 0x3F;
                continue;
            }
            ch = (s32 *)(o->animData + o->animTbl[b]);
            for (c = 0; c < 6; c++) {
                bit = 1 << c;
                v[c] = 0.0f;
                if (*d & bit) {
                    continue;
                }
                if (ch[c * 2] == 0) {
                    *d |= (s8)bit;
                    continue;
                }
                n = 0;
                v[c] = interpolate_key_pairs_and_mark_end((KeyPair *)(o->animData
                        + ch[c * 2]), o->frame, ch[c * 2 + 1], &n);
                if (n != 0) {
                    *d |= (s8)bit;
                }
            }
            flmatSetXYZ33((f32 *)&o->parts[b], v[3], *v4, *v5);
            m = D_0039A3D0.world[o->model][b];
            flmatGetTrans(pos, (f32 *)&m);
            flmatSetTrans((f32 *)&o->parts[b], v[0], v[1], v[2]);
        }
        o->frame += 2;
        n = 0;
        for (b = 0; b < 6; b++) {
            if (o->done[b] == 0x3F) {
                n++;
            }
        }
        if (n == 6) {
            o->anim = 0;
        }
        break;
    }
}
#endif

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
