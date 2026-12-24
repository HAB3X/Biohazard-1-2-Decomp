/* BOTH GAMES | game > enemies > type 30 > tick_offset_start.c */
/* GAME.BIN: two enemy motions, and how the buttons steer a character in special phases. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "giant_moth.h"
#include "game_enemies_type_30_decls.h"

/* The saved action bytes of an actor's previous state (see object.h's act[]). */
typedef struct {
    u8 pad0[VER(0xBE8, 0xBFC)];
    u8 unkBE8;
    u8 unkBE9;
} SavedActionView;


void select_action_4_step_by_hp(DrawObjFull *o);
void switch_motion_with_action_blend(DrawObjFull *o, s32 motion);

/* Plays motion 0xE, then picks the exit its health allows; coming from action 3, substate 1 or 2, it first moves by a
   fixed offset turned to its heading.
   Both games. */
void tick_offset_start(DrawObjFull *o) {
    SavedActionView *v = (SavedActionView *)o;
    Vec3 first;
    Vec3 second;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        switch_motion_with_action_blend(o, 0xE);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (v->unkBE8 == 3 && v->unkBE9 == 1) {
            first = D_006DADE0;
            flvecRotY((f32 *)&first, kTwoPi * (f32)(s32)(u16)o->unk92 / 65536.0f);
            Vec3_Add(o->pos, o->pos, (f32 *)&first);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        } else if (v->unkBE8 == 3 && v->unkBE9 == 2) {
            second = D_006DADF0;
            flvecRotY((f32 *)&second, kTwoPi * (f32)(s32)(u16)o->unk92 / 65536.0f);
            Vec3_Add(o->pos, o->pos, (f32 *)&second);
            *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            select_action_4_step_by_hp(o);
        }
        break;
    }
}
