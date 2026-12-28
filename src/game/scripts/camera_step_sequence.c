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
    u8 pad0[ENM_VER(0xD6D, 0xD89)];
    u8 mode;
    s8 timer;
} CamView;

/* Runs a scripted actor's three-shot camera move, once a frame: modes 1 to 3 each wait out a countdown, then ask for
   the next camera jolt and go on to the next mode. Mode 4 ends the sequence; mode 0 is idle. The countdowns come from
   a small fixed table in the game (two numbers per mode: one handed on to the jolt, and a time); the time is in 60ths
   of a second and is divided by gFrameStep (2 in normal play), so the countdown runs at 30 a second. A "jolt" is the
   room camera's kind 5 view: a short up-and-down move of the camera's height, as when Thanatos bursts in.
   Runs each frame while Thanatos plays a scripted scene (Thanatos_UpdateScripted): you see the camera shake three
   times. Name: worked out from what it does.
   How the games differ: File 2 keeps the mode and countdown 0x1C bytes further on in the actor's record and asks for
   the jolt with its own function, which takes one more value (0).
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
