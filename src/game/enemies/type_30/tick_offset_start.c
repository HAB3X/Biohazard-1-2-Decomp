/* BOTH GAMES | game > enemies > type 30 > tick_offset_start.c */
/* Enemy type 30 (probably the small creatures the G mutant lets loose; see type_30_motion_and_target.c): the step in
   which it lies on the floor.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "giant_moth.h"
#include "game_enemies_type_30_decls.h"

/* The enemy's old action and step (prevAct), read at their place in the enemy (0xBE8 in File 1, 0xBFC in File 2). */
typedef struct {
    u8 pad0[VER(0xBE8, 0xBFC)];
    u8 unkBE8;
    u8 unkBE9;
} SavedActionView;


/* Functions from other files. */
void select_action_4_step_by_hp(DrawObjFull *o);
void switch_motion_with_action_blend(DrawObjFull *o, s32 motion);

/* Action 4, step 0: the enemy lies on the floor (animation 0xE), then gets up or dies, by its health. Coming from being
   thrown off its target (action 3, steps 1 and 2), it is first moved 70 or 10 units back, so it lies where that
   animation left it.

   When the game runs it: once a frame in that step. In: o, the enemy. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void tick_offset_start(DrawObjFull *o) {
    SavedActionView *v = (SavedActionView *)o;
    Vec3 first;
    Vec3 second;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(o, 0xE);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* The offset turned to its heading (rot[1]); last frame's position moves too, so it does not look like a step.
           */
        if (v->unkBE8 == 3 && v->unkBE9 == 1) {
            first = D_006DADE0;
            flvecRotY((f32 *)&first, kTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            Vec3_Add(o->pos, o->pos, (f32 *)&first);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        } else if (v->unkBE8 == 3 && v->unkBE9 == 2) {
            second = D_006DADF0;
            flvecRotY((f32 *)&second, kTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            Vec3_Add(o->pos, o->pos, (f32 *)&second);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
        break;
    case 1:
        /* Piece 1: when the animation ends, get up or die. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            select_action_4_step_by_hp(o);
        }
        break;
    }
}
