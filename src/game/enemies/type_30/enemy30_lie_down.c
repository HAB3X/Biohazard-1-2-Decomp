/* BOTH GAMES | game > enemies > type 30 > enemy30_lie_down.c */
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



/* Functions from other files. */
void Enemy30_GetUpOrDie(DrawObjFull *o);
void switch_motion_with_action_blend(DrawObjFull *o, s32 motion);

/* Action 4, step 0: the enemy lies on the floor (animation 0xE), then gets up or dies, by its health. Coming from being
    thrown off its target (action 3, steps 1 and 2), it is first moved 70 or 10 game units back
   (gEnemy30LieOffsetFar and gEnemy30LieOffsetNear), so it lies where that animation left it.

   Runs every frame it is in action 4, step 0 (both games' step tables); you see it lie stunned on the floor. In: o, the
   enemy. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Enemy30_LieDown(DrawObjFull *o) {
    Enemy *e = (Enemy *)o; /* the same enemy, for its old action and step (prevAct) */
    Vec3 first;
    Vec3 second;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(o, 0xE);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* Coming from action 3, step 1 (recoil): moved 70 units back; from step 2 (thrown off): 10 back. The offset is
           turned the way it faces (rot[1]); last frame's place moves too, so the move does not show as a step. */
        if (e->prevAct[0] == 3 && e->prevAct[1] == 1) {
            first = gEnemy30LieOffsetFar;
            flvecRotY((f32 *)&first, kTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            Vec3_Add(o->pos, o->pos, (f32 *)&first);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        } else if (e->prevAct[0] == 3 && e->prevAct[1] == 2) {
            second = gEnemy30LieOffsetNear;
            flvecRotY((f32 *)&second, kTwoPi * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            Vec3_Add(o->pos, o->pos, (f32 *)&second);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
        break;
    case 1:
        /* Piece 1: when the animation ends, get up or die. */
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Enemy30_GetUpOrDie(o);
        }
        break;
    }
}
