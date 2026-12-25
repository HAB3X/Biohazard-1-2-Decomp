/* FILE 2 ONLY | game > effects > effect_update_with_sound_f2.c */
/* Effects (File 2): the update of an effect that makes one sound after a delay while it places its parts.
   Games: File 2 only.
   Versions: Japanese. */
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

/* File 2's copy of the every-frame update of an effect that makes one sound: hidden for its delay (frames, 30 a
   second), it shows, and after its sound delay plays its sound once (variant 1: at the character it follows, 2: a
   sound from sound bank 12 at the effect, 3: a sound from bank 13 for the character, 0: none; a bank is one of the
   game's numbered sets of sounds). Each frame it places its parts from their tracks; it ends when its time (60ths of a
   second, 2 off each frame) runs out. Effect_FollowParentAndPlaySound runs it every frame.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* Place part i from its track. Code note: the part's track number is reached from the id list's place in
           memory, as the original does, so it rebuilds exactly. */
        e->unkF4[i] = Effect_SamplePartPose(e, *(s32 *)((u8 *)ids + i * 4 + 0x20), ids[i]);
    }
    /* Time left goes down, and time run so far goes up, by 2 sixtieths of a second (one frame at 30 a second). */
    e->unkE -= 2;
    e->unk10 += 2;
}
