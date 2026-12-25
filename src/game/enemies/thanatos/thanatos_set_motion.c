// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > thanatos > thanatos_set_motion.c */
/* Thanatos Tyrant (enemy type 43): starting one of its motions. Its actions are listed at the top of thanatos.c.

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
/* Starts one of Thanatos's motions (animations) at frame `start`, blending from the last one over `blend` frames.
   Before that, turn_yaw_quarter_in_frame_window may turn it a quarter turn (when the old motion was its long one).
   Thanatos plays several animation layers at once (t->anims->per of them); for each, `set` picks which bank of
   motions the layer reads (D_00707B88: set 0, bank 0 for all; set 1, bank 1 for the first layer; set 2, bank 1 for
   the others), kept in the layer's byte 0x1B (unk10[0xB]).
   Called by most of Thanatos's steps as they begin; you see it change what it is doing.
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
