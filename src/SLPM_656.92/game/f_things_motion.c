// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern u8 D_00750000[][5];
extern u8 D_007501F0[][5];
extern s16 D_24B2D0;
extern s16 D_24B2F8;
// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

extern s16 D_0071A0A4[][3];
void initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(Thing *t, s16 motion, s32 blend, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Starts the motion on the actor with the given blend, or only advances it if it already plays that motion; same as func_00658760 with the tables D_0071A0A4 and D_00750000. */
void func_00701F10(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_0071A0A4[motion][0]) {
        for (D_24B2D0 = 0; D_24B2D0 < t->anims->per; D_24B2D0++) {
            t->layers[D_24B2D0].unk10[0xB] = D_00750000[set][D_24B2D0];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Same as func_00701F10 with the layer table D_007501F0. */
void func_00708360(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    if (((DrawObjFull *)t)->unk1F2 != D_0071A0A4[motion][0]) {
        for (D_24B2F8 = 0; D_24B2F8 < t->anims->per; D_24B2F8++) {
            t->layers[D_24B2F8].unk10[0xB] = D_007501F0[set][D_24B2F8];
        }
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(t, motion, blend, start);
        activate_actor_animation_track_banks(t);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}
