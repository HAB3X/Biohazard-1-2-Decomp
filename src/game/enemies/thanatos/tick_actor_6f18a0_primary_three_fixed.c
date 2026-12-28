/* BOTH GAMES | game > enemies > thanatos > tick_actor_6f18a0_primary_three_fixed.c */
/* Thanatos Tyrant (enemy type 43): one of its hurt steps.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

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

/* Hurt step 3: Thanatos is knocked back. Thanatos_TakeHit starts this step when its knock-down count reaches 1000.
   It plays motion 0x10 (the knock-back) and nothing can hit it meanwhile; at the motion's 0x40 event mark (where it
   may end) it chooses what to do next.
   Runs every frame it is in hurt step 3 (from Thanatos_Hurt); you see it knocked back.
   Pieces: 0 and 0xFF start the motion. Hit while it played the motion in D_00707EBE (one of its turning motions; which
   one has not been checked) past frame 40, it is first turned half round (0x8000 is a half turn) and the turn kept in
   its bone 1 (the bone at 0x824 of its model) is reset, as in Thanatos_Flinch. Started at 0xFF it tells the other
   machines (event 0x3E). Piece 1 plays it; with the 0x20 enemy mark on (it has turned on someone who hit it) it also
   tells them event 0x58 at the end.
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->enemyFlags & 0x20) {
                t->tellOthers = 0x58;
            }
            Thanatos_ChooseNext(t);
        }
        break;
    }
}
