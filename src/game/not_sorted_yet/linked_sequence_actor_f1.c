/* FILE 1 ONLY | game > not sorted yet > linked_sequence_actor_f1.c */
/* GAME.BIN: actor turns and waits, effects and shots an actor makes, room points and the release of the NPC models. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "effect_parts.h"
#include "game_enemies_cocoon_decls.h"
#include "linked_sequence_actor_f1_decls.h"

/* A linked sequence actor that follows the actor in unk24. While that one is in action 1, step 0xD7 or 0xD8, it
   waits for event flag 0x1B and then plays motion 2 (the second branch, with a wait of 0x88 frames and 0x41 in its
   halfword at 0x10); at step 0xD9 it plays motion 1, shows its parts, sets event flag 0x1C and fades. With the actor
   in any other state it ends.
   File 1 only. */
void follow_linked_sequence_actor(DrawObjFull *o) {
    DrawObjFull *parent = (DrawObjFull *)o->unk24;

    if (o->act[2] == 0) {
        if (parent->act[0] == 1) {
            switch (parent->act[1]) {
            case 0xD8:
                Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            case 0xD7:
                if (gWorldState.flagBanks[6][0] & 0x8000000) {
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->timer1 = 0x88;
                    *(s16 *)o->unk10 = 0x41;
                    start_motion_tracks_with_zero_blend(o, 2);
                }
                break;
            case 0xD9:
                start_motion_tracks_with_zero_blend(o, 1);
                Cocoon_ShowOpenedParts(o);
                EvFlag_PutAsOurs(0x1C, 1);
                request_bank2_sound_remapped(o->pos, 0x67);
                gEnemySets[o->character].posture = 1;
                o->act[2] = 1;
                break;
            default:
                o->act[0] = 3;
                break;
            }
        } else {
            o->act[0] = 3;
        }
    } else {
        Cocoon_PlayAndFade(o);
    }
}
