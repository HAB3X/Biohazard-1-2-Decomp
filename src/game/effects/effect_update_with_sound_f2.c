/* FILE 2 ONLY | game > effects > effect_update_with_sound_f2.c */
/* Effects (File 2): the update of an effect that plays one sound after a delay while it samples its parts. */
#include "common.h"
#include "actorm.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "engine_sound_decls.h"
#include "game_effects_types.h"

/* The part of a followed actor the child effect reads: its kind byte and position. */
s32 Effect_Free();
void Effect_ReleaseParts();
void play_bank_12_sound_when_tagged(EffectFollowed *t, s32 id, f32 *pos);
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se);
s32 Effect_SamplePartPose();

/* Child effect update: counts its delay down (hidden until it ends), then after the sound delay plays the variant's
   sound once, ends when its life counter drops below zero, and otherwise samples each part's transform into the matrix
   work and ages its counters.
   File 2 only. */
void Effect_UpdateWithSound(EffectChild *e) {
    EffectFollowed *target;
    s16 *ids;
    s32 i;

    if (e->started == 0) {
        if (--e->delay >= 0) {
            e->visible = 0; /* not drawn */
            return;
        }
        e->visible = 1; /* drawn */
        e->started = 1;
        e->sounded = 0;
    }
    if (e->sounded == 0) {
        if (--e->soundDelay < 0) {
            switch (e->variant) {
            case 1:
                target = e->target;
                attenuate_spatial_sound_and_request(target->kind + 8, e->soundId, target->kind, target->pos, 1, 0, 0);
                break;
            case 2:
                play_bank_12_sound_when_tagged(
                    e->target, e->soundId, e->pos);
                break;
            case 3:
                request_class1_actor_sound_bank13(e->target, e->soundId);
                break;
            case 0:
                break;
            }
            e->sounded = 1;
        }
    }
    if (e->unkE < 0) {
        Effect_ReleaseParts(e);
        Effect_Free(e);
        return;
    }
    ids = e->unk114;
    for (i = 0; i < e->count; i++) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the part table is
           read relative to the id table */
        e->unkF4[i] = Effect_SamplePartPose(e, *(s32 *)((u8 *)ids + i * 4 + 0x20), ids[i]);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}
