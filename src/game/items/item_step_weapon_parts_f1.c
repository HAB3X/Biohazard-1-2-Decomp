// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > items > item_step_weapon_parts_f1.c */
/* Moves the moving parts of a carried weapon for one frame. */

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
#include "item_step_weapon_parts_f1_decls.h"


/* Moves the moving parts of a carried weapon for one frame.
   When the game runs it: once a frame, as the update of items whose kind has moving parts (File 1's item update
   table); it runs the normal item update first (ItemActor_Update).
   In: o, the item object. Out: nothing. Nothing more happens unless the item is shown in a hand (model flag 0x20000).
   While the player holding it has status mark 0x200 (a state not named yet), every part sits in its rest place.
   @bug: the loop that rests the parts of an item nobody owns never runs: owner 0 is below 5, so case 0 returns first.
   While its animation runs (anim 1), each of up to six parts is placed from its six curves (three for position, three
   for turn); the animation frame goes up by 2 a call (in normal play, 30 calls a second, it counts 60ths of a second),
   and the animation ends when all six parts have run out of curve. */
void Item_StepWeaponParts(ItemObj *o) {
    DrawObjFull *pl;
    s32 off;
    s32 c;
    s32 b;
    s32 *ch;
    s8 *d;
    s32 bit;
    u16 w;
    s32 n;
    f32 pos[3];
    Mat44 m;
    f32 v[2][3];

    ItemActor_Update(o);
    if (!(o->flags & 0x20000)) {
        return;
    }
    w = gRoomItems[o->index].owner;
    if (w != 0 && (u16)w < 5) {
        pl = &gPlayers[(u16)w - 1];
        if (pl->status & 0x200) {
            for (c = 0; c < D_0039A3D0.count[o->model]; c++) {
                o->partOn[c] = 1;
                o->parts[c] = D_0039A3D0.world[o->model][c];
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
        for (c = 0; c < D_0039A3D0.count[o->model]; c++) {
            o->partOn[c] = 1;
            o->parts[c] = D_0039A3D0.world[o->model][c];
        }
        return;
    case 1:
        for (b = 0; b < 6; b++) {
            d = &o->done[b];
            if (*d == 0x3F) {
                continue;
            }
            off = o->animTbl[b];
            if (off == 0) {
                *d = 0x3F;
                continue;
            }
            ch = (s32 *)(o->animData + off);
            for (c = 0; c < 6; c++) {
                v[0][c] = 0.0f;
                bit = 1 << c;
                if (*d & bit) {
                    continue;
                }
                if (ch[c * 2] == 0) {
                    *d |= (s8)bit;
                    continue;
                }
                n = 0;
                v[0][c] = interpolate_key_pairs_and_mark_end(o->animData + ch[c * 2], o->frame, ch[c * 2 + 1], &n);
                if (n != 0) {
                    *d |= (s8)bit;
                }
            }
            flmatSetXYZ33((f32 *)&o->parts[b], v[1][0], v[1][1], v[1][2]);
            m = D_0039A3D0.world[o->model][b];
            flmatGetTrans(pos, (f32 *)&m);
            flmatSetTrans((f32 *)&o->parts[b], v[0][0], v[0][1], v[0][2]);
        }
        o->frame += 2;
        n = 0;
        for (c = 0; c < 6; c++) {
            if (o->done[c] == 0x3F) {
                n++;
            }
        }
        if (n == 6) {
            o->anim = 0;
        }
        break;
    }
}
