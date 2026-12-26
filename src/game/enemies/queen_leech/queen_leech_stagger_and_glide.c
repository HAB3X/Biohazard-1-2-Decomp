/* BOTH GAMES | game > enemies > queen leech > queen_leech_stagger_and_glide.c */
/* The Queen Leech (enemy type 19): staggering from a hard hit, and gliding back to its saved place.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "ver.h"
#include "gamma_hunter_f1.h"
#include "thanatos.h"
#include "game_enemies_types.h"
#include "hit_shapes_decls.h"

void QueenLeech_StartMotion(Thing *t, s32 motion, s32 set, s32 c, f32 d);
void QueenLeech_ChooseNext(Thing *t, s32 mode);
void Enemy_RunHitReaction(Thing *t, s32 a);

extern Speed12 gEnemySpeeds[];

/* Hurt, step 2: the Queen Leech staggers.

   What the player sees: it reels from a hard hit (animation 13). If the hits have built up far enough (1000), it then
   rears up.
   When the game runs it: once a frame in action 3, step 2.
   In: t, the Queen Leech. Out: nothing; at the end it chooses its next step.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_StaggerStep(Thing *t) {
    switch (t->act[2]) {
    /* Piece 0: the hit landed on this machine (QueenLeech_AnswerHit set the step here): run the usual reaction to a hit
       (its effect and sound), then go straight on into piece 0xFF. Piece 0xFF: the step was started some other way,
       such as by another player's machine. Both start the animation, fading in over 10 frames. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        QueenLeech_StartMotion(t, 0xD, 0xA, 0, 0.0f);
        if (t->act[2] == 0xFF) {
            /* (online) tell the others its place, health and the hit that struck it (message 0x3E) */
            t->tellOthers = 0x3E;
        }
        t->act[2] = 1;
        break;
    case 1:
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        /* Piece 1: at the stagger's mark (a frame the animation's maker flagged: bit 0x40 of its event byte), rear up
           if its count of hits towards a knock-down has reached 1000; else choose the next step. */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->knockDown >= 1000) {
                t->act[2]++; /* on to the next piece */
                QueenLeech_StartMotion(t, 2, 0xA, 0, 0.0f);
                Actor_ClearTrackRestartMarks(t);
            } else {
                QueenLeech_ChooseNext(t, 0);
            }
        }
        break;
    case 2:
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        /* Piece 2: at the rearing-up's mark (the same flag), choose the next step. */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}

/* Action 5: the Queen Leech glides back to its saved place.

   What the player sees: online, over 20 frames (two thirds of a second at 30 a second) it slides to where another
   player's machine has it and turns to how it
   faces there, playing row 5 of its animations (or row 6 when slideRun says the place is over 200 units away).
   When the game runs it: once a frame in action 5.
   In: t, the Queen Leech. Out: nothing; at the end it is exactly at the saved place, and back in the action, step and
   timers it had when the place was saved.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_GlideToSavedSpotStep(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it and nothing can hit it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: cut the whole move and turn into 20 equal parts, and start the animation (fading in over 10
           frames). */
        t->slideTime = 20;
        t->slideStep[0] /= (f32)t->slideTime;
        t->slideStep[1] /= (f32)t->slideTime;
        t->slideStep[2] /= (f32)t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->slideRun != 0) {
            QueenLeech_StartMotion(t, 6, 0xA, 0, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            QueenLeech_StartMotion(t, 5, 0xA, 0, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        /* Piece 1: one part of the move and turn each frame; after the last, snap to the saved place and take up the
           saved action and its first two timers (timer0, timer1) again. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->slideTimer0;
            t->timer1 = t->slideTimer1;
        }
        break;
    }
}
