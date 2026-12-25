/* BOTH GAMES | game > scripts > camera_step_sequence.c */
/* GAME.BIN: a scripted actor's camera move of three timed shots.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
#include "game_scripts_decls.h"

void Camera_AskForKind5View(f32 a, s32 b, s32 c, s8 d);
#ifdef VERSION_F2
void func_00595390(f32 a, s32 b, s32 c, s8 d, s32 e);
#endif

/* The camera sequence's mode and countdown. */
typedef struct {
    u8 pad0[VER(0xD6D, 0xD89)];
    u8 mode;
    s8 timer;
} CamView;

/* Runs a scripted actor's three-shot camera move, once a frame: modes 1 to 3 each wait out a countdown (frames, from
   D_0023B3B0's table, divided by the frame step), then ask for the next kind-5 camera view and go on to the next
   mode. Mode 4 ends the sequence; mode 0 is idle.
   Name: worked out from what it does.
   How the games differ: File 2 keeps the mode and countdown 0x1C bytes further on and asks for the view with its own
   routine, which takes one more argument (0).
   Games: Both games.
   Versions: Japanese. */
void Actor_StepCameraSequence(Thing *t) {
    CamView *v = (CamView *)t;

    switch (v->mode) {
    case 0:
        v->timer = 0;
        break;
    case 1:
    case 2:
    case 3:
        if (--v->timer <= 0) {
            v->timer = D_0023B3B1[v->mode * 2];
            v->timer = v->timer / gFrameStep;
#ifdef VERSION_F2
            func_00595390((f32)D_0023B3B0[v->mode * 2], 0, 0, v->timer, 0);
#else
            Camera_AskForKind5View((f32)D_0023B3B0[v->mode * 2], 0, 0,
                                                                             v->timer);
#endif
            v->mode++;
        }
        break;
    case 4:
        v->mode = 0;
        break;
    }
}
