/* FILE 2 ONLY | game > player > delayed_render_ramp_and_uv_sequence_f2.c */
/* One kind of following effect: it fades in after a delay while its picture steps through a sheet.

   Games: File 2 only.
   Versions: Japanese. */
#include "scene.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
#include "game_effects_pool_decls.h"
#include "game_player_types.h"
#include "render_ramp_and_uv_sequence_f2_decls.h"

void advance_uv_grid(void *owner, void *grid);
void Effect_InitFollowerRender(Obj250L *p, void *scratch);

/* A following effect of numbers 1 to 4 (four of the seven effects of room 0x14 in the scenario "Outbreak"): it
   waits its number times 200 frames (about 6.7 seconds each at 30 a second), then its strength (ramp) rises from 0
   to 1 over 60 frames (2 seconds), while its picture steps through a sheet of 2 by 4 pictures, one every 2 frames.
   Runs once a frame for such an effect (Effect_StepFollowing picks it by the effect's number, unk4); which scenery
   it shows in that room is not traced yet. In: p, the effect; g, its picture sheet. Out: nothing.
   Name: worked out from what it does.

   Stages (act[0]):
     0     sets up its drawing, the delay and the sheet (the sheet's own start delay from the delay table D_23A7FB, by
           number)
     1     the fade-in and the sheet; its age (timer0) stops at 1201 frames (about 40 seconds)
     2     hides it
     3     frees it

   Games: File 2 only.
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
