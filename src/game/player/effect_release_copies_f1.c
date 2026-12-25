/* FILE 1 ONLY | game > player > effect_release_copies_f1.c */
/* Two File 1 helpers: picking an animation's variant from a motion set's table, and one kind of following effect that
   fades in after a delay while its picture steps through a sheet. (The file name is older than its contents.)

   Games: File 1 only.
   Versions: Japanese. */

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

/* A motion set's variant table: the first entry's number (base), how many variants each animation has (count), the
   entries, and where each animation's variants start. */
typedef struct {
    u8 base;                /* 0x00 */
    u8 count;               /* 0x01 */
    u8 pad2[2];
    u16 entry[0x7D0];       /* 0x04 */
    u16 start[0x8000];      /* 0xFA4 */
} MotionVariantTable;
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

   How the games differ: File 2 uses its own copy, func_0055F9D0 (assembly, not yet in C).

   Games: File 1 only.
   Versions: Japanese. */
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

extern u8 D_23A7FB[4];
void advance_uv_grid(void *owner, void *grid);
void Effect_InitFollowerRender(Obj250L *p, void *scratch);

/* A following effect of numbers 1 to 4 (four of the seven effects of room 0x14 in the scenario "Outbreak"): it
   waits its number times 200 frames (about 6.7 seconds each at 30 a second), then its strength (ramp) rises from 0
   to 1 over 60 frames (2 seconds), while its picture steps through a sheet of 2 by 4 pictures, one every 2 frames.
   Runs once a frame for such an effect (Effect_StepFollowing picks it by the effect's number, unk4); which scenery
   it shows in that room is not traced yet. In: p, the effect; g, its picture sheet. Out: nothing.
   Name: worked out from what it does.

   Stages (act[0]): 0 sets up its drawing, the delay and the sheet (the sheet's own start delay from the delay table
   D_23A7FB, by number), runs on into 1; 1 the fade-in and the sheet (its age, timer0, stops at 1201 frames, about 40
   seconds); 2 hides it; 3 frees it.

   How the games differ: File 2's copy is in delayed_render_ramp_and_uv_sequence_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Effect_RampAndStepSheet(Obj250L *p, SheetGrid *g) {
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        Effect_InitFollowerRender(p, g);
        p->flags |= 0x240; /* drawing flags 0x40 and 0x200: what they do is not known yet */
        p->timer1 = p->unk4 * 200;
        g->cols = 2;
        g->rows = 4;
        g->interval = 2;
        g->delay = D_23A7FB[p->unk4];
        /* runs on into stage 1 */
    case 1:
        life = p->timer1;
        age = p->timer0;
        /* 0 until the delay has passed, then rising evenly to 1 over 60 frames. */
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
