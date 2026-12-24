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

/* The glide to a saved place: where it ends, how far to move in each of its 20 frames, and what to go back to
   afterwards. (The offsets are File 1's.) */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    Vec3 savedPos;  /* 0xCA4 */
    f32 step[3];    /* 0xCB0 */
    s16 count;      /* 0xCBC */
    s16 savedYaw;   /* 0xCBE */
    s16 yawStep;    /* 0xCC0 */
    u8 savedAct[4]; /* 0xCC2 */
    s16 savedC;     /* 0xCC6 */
    s16 savedE;     /* 0xCC8 */
    u8 alt;         /* 0xCCA */
} SlideView;

/* Hurt, step 2: the Queen Leech staggers.

   What the player sees: it reels from a hard hit (animation 13). If the hits have built up far enough (1000), it then
   rears up.
   When the game runs it: once a frame in action 3, step 2.
   In: t, the Queen Leech. Out: nothing; at the end it chooses its next step.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_StaggerStep(Thing *t) {
    switch (t->act[2]) {
    /* Piece 0 (a hit on this machine) runs the usual reaction to a hit first. No "break": it goes on into the start. */
    case 0:
        Enemy_RunHitReaction(t, t->kind);
    case 0xFF:
        QueenLeech_StartMotion(t, 0xD, 0xA, 0, 0.0f);
        if (t->act[2] == 0xFF) {
            t->tellOthers = 0x3E; /* (online) message 0x3E */
        }
        t->act[2] = 1;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        /* Piece 1: at the stagger's mark, rear up if the build-up has reached 1000; else choose the next step. */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            if (t->knockDown >= 0x3E8) {
                t->act[2]++; /* on to the next piece */
                QueenLeech_StartMotion(t, 2, 0xA, 0, 0.0f);
                Actor_ClearTrackRestartMarks(t);
            } else {
                QueenLeech_ChooseNext(t, 0);
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        /* Piece 2: at the rearing-up's mark, choose the next step. */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            QueenLeech_ChooseNext(t, 0);
        }
        break;
    }
}

/* Action 5: the Queen Leech glides back to its saved place.

   What the player sees: over 20 frames it slides to where it was and turns to how it faced, playing animation 5 (or 6
   from further away).
   When the game runs it: once a frame in action 5.
   In: t, the Queen Leech. Out: nothing; at the end it is exactly at the saved place, and back in the action, step and
   timers it had when the place was saved.

   Games: Both games.
   Versions: Japanese. */
void QueenLeech_GlideToSavedSpotStep(Thing *t) {
    SlideView *p = (SlideView *)t;

    t->moveFlags = 5; /* walls do not stop it and nothing can hit it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: cut the whole move and turn into 20 equal parts, and start the animation. */
        p->count = 0x14;
        p->step[0] /= (f32)p->count;
        p->step[1] /= (f32)p->count;
        p->step[2] /= (f32)p->count;
        p->yawStep /= p->count;
        if (p->alt != 0) {
            QueenLeech_StartMotion(t, 6, 0xA, 0, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        } else {
            QueenLeech_StartMotion(t, 5, 0xA, 0, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        /* Piece 1: one part of the move and turn each frame; after the last, snap to the saved place and take up the
           saved action again. */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, p->step, t->pos);
        t->rot[1] += p->yawStep;
        if (--p->count <= 0) {
            *(Vec3 *)t->pos = p->savedPos;
            t->rot[1] = p->savedYaw;
            t->act[0] = p->savedAct[0];
            t->act[1] = p->savedAct[1];
            t->act[2] = p->savedAct[2];
            t->act[3] = p->savedAct[3];
            t->timer0 = p->savedC;
            t->timer1 = p->savedE;
        }
        break;
    }
}
