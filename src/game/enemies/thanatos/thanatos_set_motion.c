// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > thanatos > thanatos_set_motion.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_thanatos_decls.h"


void turn_yaw_quarter_in_frame_window(Thing *t, s32 motion, u8 set, f32 start,
                                                                     f32 blend);
void start_motion_on_unmarked_tracks(Thing *t, s16 motion,
                                                                                         u32 blend, f32 start);

/* NOT USED BY FILE 2: its own is in game/scripts/scripts_22_f2.c. */
/* Starts motion from frame start, blending by blend, with each layer's motion bank as variation set has it.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in scripts_22_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend) {
    turn_yaw_quarter_in_frame_window(t, motion, set, start, blend);
    for (gSharedLoopCounter = 0; gSharedLoopCounter < t->anims->per; gSharedLoopCounter++) {
        t->layers[gSharedLoopCounter].unk10[0xB] = D_00707B88[set][gSharedLoopCounter];
    }
    start_motion_on_unmarked_tracks(t, motion, blend, start);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}
