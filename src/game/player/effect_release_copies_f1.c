/* FILE 1 ONLY | game > player > effect_release_copies_f1.c */
/* GAME.BIN: File 1's seven copies of one function: each runs Effect_ReleaseParts
   (effects.c)
   and then Effect_Free (pools.c) on the object given, the shape of a matched decomp.me scratch
   (decomp.me/scratch/27Fn0). */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
#include "effect.h"
#include "game_effects_pool_decls.h"

#include "game.h"
#include "item.h"
#include "game_player_types.h"

/* A motion variant table: a base index, a variant count, the entries, and a per-id start index. */
typedef struct {
    u8 base;                /* 0x00 */
    u8 count;               /* 0x01 */
    u8 pad2[2];
    u16 entry[0x7D0];       /* 0x04 */
    u16 start[0x8000];      /* 0xFA4 */
} MotionVariantTable;
/* Returns the first nonzero entry of an actor's motion variant list, or the entry read last.
   File 1 only. */
#ifdef NON_MATCHING   /* 3 words: one mult runs on the other pipeline and one add has its operands swapped */
u16 lookup_first_nonzero_motion_entry(u8 *actor, MotionVariantTable *t, u16 id) {
    u8 i;
    u8 n;
    s32 k;
    u16 v;
    u16 *start;

    switch (actor[2]) {
    case 0:
    case 1:
        n = t->count;
        if (n != 1 && t->base == 0) {
            start = &t->start[id & 0x7FFF];
            for (i = 0; i < n; i++) {
                v = t->entry[i + *start];
                if (v != 0) {
                    break;
                }
            }
        } else {
            v = t->entry[(id / 100) * 200 + (id % 100) * n - t->base];
        }
        break;
    default:
        n = t->count;
        k = id % 100;
        k = (id / 100) * 200 + k * n;
        for (i = 0; i < n; i++) {
            v = t->entry[(i - t->base) + k];
            if (v != 0) {
                break;
            }
        }
        break;
    }
    return v;
}
#endif

/* The scalar this update ramps, and the texture sheet it steps. */


extern u8 D_23A7FB[4];
void advance_uv_grid(void *owner, void *grid);
void Effect_InitFollowerRender(Obj250L *p, void *scratch);

/* Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4
   texture sheet steps. Stage 2 ends the effect.
   File 1 only. */
void Effect_RampAndStepSheet(Obj250L *p, SheetGrid *g) {
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        Effect_InitFollowerRender(p, g);
        p->flags |= 0x240;
        p->timer1 = p->unk4 * 200;
        g->cols = 2;
        g->rows = 4;
        g->interval = 2;
        g->delay = D_23A7FB[p->unk4];
    case 1:
        life = p->timer1;
        age = p->timer0;
        if (age <= life - 1) {
            ((RampFx *)p)->ramp = 0.0f;
        } else if (age <= life + 0x3C) {
            ((RampFx *)p)->ramp = 256.0f * (f32)(age - life) / 60.0f / 256.0f;
        } else {
            ((RampFx *)p)->ramp = 1.0f;
        }
        if (p->timer0 < 0x4B1) {
            p->timer0++;
        }
        advance_uv_grid(p, g);
        break;
    case 2:
        p->act[0]++;
        p->visible = 0; /* not drawn */
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}
