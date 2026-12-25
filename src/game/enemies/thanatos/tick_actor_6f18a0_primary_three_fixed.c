/* BOTH GAMES | game > enemies > thanatos > tick_actor_6f18a0_primary_three_fixed.c */
/* GAME.BIN: the start of an enemy set's route through the rooms, and steps of several enemies.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"
#include "actor_steps_f2.h"
#include "game_enemies_thanatos_decls.h"

void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);

/* Plays motion 0x10 (turning the actor around when one motion had passed frame 40), then moves it on at the motion's
   event bit 0x40.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_FlinchMotion10(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
    case 0xFF:
        if (D_00707EBE[0] == (u16)t->layers[0].motion) {
            if (!(t->layers[0].frame < 40.0f)) {
                t->rot[1] = t->rot[1] - 0x8000;
                flmatInit33((f32 *)(FIELD(t->model, u8 *, 0x824) + 0x40));
            }
        }
        Thanatos_SetMotion(t, 0x10, 0, 0.0f, 10.0f);
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            Thanatos_ChooseNext(t);
        }
        break;
    }
}
