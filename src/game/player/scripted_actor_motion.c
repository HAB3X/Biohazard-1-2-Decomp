/* BOTH GAMES | game > player > scripted_actor_motion.c */
/* A character's scripted animation in a cutscene (action 1, step 0x23).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "game_player_decls.h"
#include "scripted_actor_motion_decls.h"

s32 Actor_StartMotionTrack(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* A scripted actor as its motion step sees it. */
typedef struct {
    u8 pad0[0xA];
    u8 step;            /* 0xA */
#ifdef VERSION_F2 /* File 2's actors have 0x18 more bytes before these */
    u8 pad0B[CHR(0xB5B) - CHR(0xB)];
    s8 mode;            /* 0xB5B */
    f32 blend;          /* 0xB5C */
    u8 padB60[0xB94 - 0xB60];
    s16 pendingTrack;   /* 0xB94 */
#else
    u8 pad0B[CHR(0xB43) - CHR(0xB)];
    s8 mode;            /* 0xB43 */
    f32 blend;          /* 0xB44 */
    u8 padB48[0xB7C - 0xB48];
    s16 pendingTrack;   /* 0xB7C */
#endif
} ScriptedView;

/* Plays a cutscene's scripted animation: starts it in the first frame, then moves it on each frame; a second-layer
   animation the script asked for (pendingTrack) is started on layer 2.
   Runs every frame while a character is in action 1, step 0x23 (entry 0x23 of both games' action 1 step table; the
   cutscene enemy code in cutscene_actor.c also uses it); you see the character act out the scene. In: o, the
   character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Char_StepScriptedMotion(DrawObjFull *o) {
    s32 pending;
    ScriptedView *v = (ScriptedView *)o;

    /* For this frame: walls do not stop it, it keeps its floor, nothing can hit it, movement mark 0x10 (not known
       yet). */
    o->moveFlags |= 0x17;
    switch (v->step) {
    /* Piece 0: pick the motion bank, the set of loaded animations to play from: D_0048D990 when unkB40 is 1 (byte
       0xB40: scripted motions run at half speed while it is set), else D_004B9AF0 (both are loaded animation sets the
       game frees when it unloads the messages' scenes, message_data.c); then start the script's animation, its
       blend scaled by Char_BlendTimeFactor. */
    case 0:
        v->step++;
        o->motionKind = 0x14; /* what others see it doing: number 0x14, acting in a cutscene (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motions[0] = o->unkB40 == 1 ? D_0048D990 : D_004B9AF0;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        Motion_StartWithLayout(v->blend * Char_BlendTimeFactor(o), o, v->mode);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    /* Piece 1: move the animation on, at the character's speed. */
    case 1:
        advance_motion_with_temp_track_ids(Char_MotionSpeedFactor(o), o);
        break;
    }
    /* A second-layer animation is waiting, and the character's form (byte 0x54D: which of its models it shows) is not
       1: start it on layer 2, from the loaded animation set D_0048CD00. */
    pending = v->pendingTrack;
    if (pending != 0 && o->form != 1) {
        Actor_StartMotionTrack(o, D_0048CD00, (s16)pending, 2, 0.0f, 0.0f);
        v->pendingTrack = 0;
    }
}
