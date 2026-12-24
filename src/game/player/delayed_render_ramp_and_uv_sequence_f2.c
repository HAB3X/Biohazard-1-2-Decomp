/* FILE 2 ONLY | game > player > delayed_render_ramp_and_uv_sequence_f2.c */
/* File 2 game overlay: drawing queued effect resources. File 1's functions, at File 2's offsets and ids. */
#include "scene.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
#include "game_effects_pool_decls.h"
#include "game_player_types.h"
#include "render_ramp_and_uv_sequence_f2_decls.h"

/* Returns the first nonzero entry of an actor's motion variant list, or the entry read last. */

/* The scalar this update ramps, and the texture sheet it steps. */


void advance_uv_grid(void *owner, void *grid);
void Effect_InitFollowerRender(Obj250L *p, void *scratch);

/* Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4
   texture sheet steps. Stage 2 ends the effect.
   File 2 only. */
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
