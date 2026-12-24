/* BOTH GAMES | game > enemies > queen leech > queen_leech_flinch.c */
/* The Queen Leech (enemy type 19): flinching from a hit.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "caterpillar.h"

extern f32 gEnemySpeeds[][3];

s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void QueenLeech_StartMotion(Thing *t, s32 a, s32 b, s32 c, f32 d);
void QueenLeech_ChooseNext(Thing *t, s32 a);

/* Hurt, every step but 2: the Queen Leech flinches.

   What the player sees: it recoils from the hit (animation 12), then carries on.
   When the game runs it: once a frame in action 3, steps 0, 1 and 3 to 6.
   In: t, the Queen Leech. Out: nothing; when the animation ends it chooses its next step.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_Flinch(Thing *t) {
    switch (t->act[2]) {
    /* Piece 0 (a hit on this machine) runs the usual reaction to a hit first. No "break": it goes on into the start. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        QueenLeech_StartMotion(t, 0xC, 0xA, 0, 0.0f);
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E; /* (online) message 0x3E */
        }
        t->act[2] = 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow][0]) != 0) {
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}
