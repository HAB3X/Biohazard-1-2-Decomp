/* FILE 2 ONLY | game > effects > effect_sampled_update_f2.c */
/* Effects (File 2): the standard update, which waits out a delay and then places the effect's parts every frame. */

#include "common.h"
#include "effect_switches.h"
#include "rwork.h"

s32 Effect_Free();
void Effect_ReleaseParts();
s8 Effect_SamplePartPose(RenderWork *e, RenderChild *part, s16 id);

/* An effect's partIds and parts as one table. */
typedef struct EffectEffectPartTab {
    u16 ids[16];
    RenderChild *parts[16];
} EffectEffectPartTab;

/* The standard every-frame update of an effect: hidden for its delay (frames, 30 a second), then each frame it
   places its parts from their tracks. When its time (60ths of a second, 2 off each frame) runs out, its end mode
   decides: 2 holds the last pose, 1 ends the effect, anything else starts it over. The end mode is set when the
   effect is made: Effect_Spawn gives 1, and some effect starters change it. File 2's standard effects use this copy:
   the ones Effect_SpawnStandard starts (for items, characters and floors) and Effect_StartPairAtPoint's. */
void Effect_UpdateStandard(RenderWork *e) {
    EffectEffectPartTab *tab;
    s16 delay;
    s32 i;

    if (e->state == 0) {
        if (e->unk9 == 0) {
            e->unk9 = 1;
            e->visible = 0; /* not drawn */
            e->unk1F8 = (s32)e->unk1F4->data;
        }
        delay = e->timer0 - 1;
        e->timer0 = delay;
        if (delay >= 0) {
            return;
        }
        e->visible = 1; /* drawn */
        e->state = 1;
    }
    /* Held on its last pose: nothing more to do. Code note: written as a one-case choice, as the original is; a plain
       test comes out 4 steps shorter and no longer rebuilds exactly. */
    switch (e->unkA) {
    case 1:
        return;
    }
    e->timer1 -= 2;
    if (e->timer1 < 0) {
        if (e->endMode == EFFECT_END_HOLD) {
            e->unkA = 1;
        } else if (e->endMode == EFFECT_END_FREE) {
            Effect_ReleaseParts(e);
            Effect_Free(e);
        } else {
            e->state = 0;
            e->unk9 = 0;
            e->timer1 = e->duration;
            e->timer2 = 0;
        }
        return;
    }
    tab = (EffectEffectPartTab *)e->list;
    for (i = 0; i < e->count; i++) {
        e->unkF4[i] = Effect_SamplePartPose(e, tab->parts[i], tab->ids[i]);
    }
    e->timer2 += 2;
}
