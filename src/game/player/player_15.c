// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player_15.c */
/* Player. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "enemy.h"
#include "scene.h"
#include "caterpillar_init_f1.h"
#include "shared_decls.h"
#include "game_setup.h"
#include "game_player_decls.h"
#include "player_15_decls.h"
#include "effect_release_copies_f1_decls.h"

void Players_ResetAllProgress(void);

s8 Zone_IsNearCamera(f32 *pos, s8 range);

extern u16 D_0048C074[];
void initialize_scalar_frame_record_bind(f32 frame, s32 *model, void *track, u16 id, u32 sub);
s8 tick_track_frame(f32 step, s32 *model, void *track);
void add_matrix_translation_xyz(f32 x, f32 y, f32 z, f32 *m);
void Actor_StartRequestedMotion(TimelineActor *o);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: reading the bank's model
   through this accessor gives the original's registers. Both games.
   Games: Both games.
   Versions: Japanese. */
static inline s32 *Model(s32 **bank) {
    return *bank;
}

/* A job: step 0 sets its matrix (0x30) to identity and goes on as step 1, Actor_StartRequestedMotion; step
   2 idles.
   Both games. */
void init_matrix_and_start_requested_motion(u8 *j) {
    switch (j[4]) {
    case 0:
        j[4]++;
        flmatInit((f32 *)(j + 0x30));
    case 1:
        Actor_StartRequestedMotion((TimelineActor *)j);
        break;
    case 2:
        break;
    }
}

/* Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices (File 2 builds
   them from a copy of the actor's matrix).
   Both games. */
void Actor_StartRequestedMotion(TimelineActor *o) {
    s32 ***mp = o->model;
#ifdef VERSION_F2
    f32 mtx[16];
#define MTX mtx
#else
#define MTX o->mtx
#endif

    if (o->flags & 1) {
        u32 m = o->motion;

        initialize_scalar_frame_record_bind(0.0f, Model(*mp), o->track, D_0048C074[(m / 100) * 200 + m % 100], m % 100);
        o->phase = 0;
    }
    o->flags ^= 2;
    evaluate_timeline_pose_as_single_key_or_quadratic_position_and_degree_angles(o);
#ifdef VERSION_F2
    flmatCopy(mtx, o->mtx);
#else
    flmatInit(o->mtx);
#endif
    Mtx_RotAngles(o->rot[0], o->rot[1], o->rot[2], MTX);
    add_matrix_translation_xyz(o->pos[0], o->pos[1], o->pos[2], MTX);
    if (o->flags & 4) {
        o->flags ^= 4;
    }
    switch (o->phase) {
    case 0:
        if (o->flags & 1) {
            o->flags ^= 1;
            o->phase = 1;
        }
        break;
    case 1:
        if (tick_track_frame(0.5f, Model(*mp), o->track) == 1) {
            o->phase = 0;
        }
        break;
    }
    flCalcTransSI((FlBone *)Model(*mp), MTX);
#undef MTX
}

/* Resets the progress of every player slot the game is set up for.
   Both games. */
void Players_ResetAllProgress(void) {
    u32 i;

    for (i = 0; i < gCharacterCount; i++) {
#ifdef VERSION_F2
        Player_ResetProgressF2(&gPlayers[i]);
#else
        Player_ResetProgress(&gPlayers[i]);
#endif
    }
}

/* Draws each visible auxiliary actor that is within range, with its held object, and marks the others as not
   drawn.
   Both games. */
void Npcs_Draw(void) {
    DrawObjFull *o;
    s8 *held;

    for (o = gNpcList; o != NULL; o = o->next) {
        if (o->active != 0 && o->visible != 0 && Zone_IsNearCamera(o->pos, 1) == 0
            && gWorldState.cameraSwitch[3] == 0) {
            o->draw(o);
            o->drawn = 1;
            if (o->held != 0xFF) {
                held = D_003B9490[o->held];
                if (held[0] != 0) {
                    Character_QueueHeldItemParts(held, &D_00355A40[o->npcModel], o);
                }
            }
        } else {
            o->drawn = 0;
        }
    }
}
