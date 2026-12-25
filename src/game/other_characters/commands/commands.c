// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > other characters > commands > commands.c */
/* A scene's phase step and the first phase of a scene, shared by both games. Words used in these folders (state, way,
   request, held) are explained in ../command_steps/command_steps.c.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"

/* Moves a character's scene on to its next phase and clears the phase's steps. The scene steps of computer-run
   characters call it when each part of a scene ends (approach_fixed_exit_then_deactivate, Npc_WalkInToWaitPoint,
   approach_scenario29_fixed_position and others).
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: the step bytes and the phase sit further on in File 2's character record.

   Games: Both games.
   Versions: Japanese. */
static void Npc_AdvanceScriptPhase(void *o) {
    FIELD(o, u8, VER(0xFD0, 0xFEC)) = 0;
    FIELD(o, s32, VER(0x1150, 0x1168))++;
    FIELD(o, u8, VER(0xFD2, 0xFEE)) = 0;
    FIELD(o, u8, VER(0xFD3, 0xFEF)) = 0;
}

typedef struct {
    u8 pad[VER(0xFD2, 0xFEE)];
    u8 phase;           /* 0 and 1 are handled here */
} ScenView;

/* Phase 0 of a scene (File 1's Decisions, Decisions room 0x50 scene of NPC model 0xCB, and File 2's func_006A4720): the
   character stands (way 0) and is shown, unless it is held, and the scene moves on to phase 1 the same frame.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: the bytes sit further on in File 2's record, and its "held" bit is 0x08000000 (File 1 0x80000).
   match: (kept this way to rebuild the original exactly) the way byte is read and cleared through two different forms
   of its place, and the phase by its name, as the original's instructions need.

   Games: Both games.
   Versions: Japanese. */
void idle_then_advance_script_phase(Actor *t) {
    ScenView *v = (ScenView *)t;
    switch (FIELD(t, u8, VER(0xFD2, 0xFEE))) {
    case 0:
        if (!(FIELD(t, u32, VER(0xBA0, 0xBB8)) & VER(0x80000, 0x8000000))) {
            if (FIELD(t, u8, VER(0xFB7, 0xFD3)) != 0) {
                t->act[0] = 0;
                t->act[1] = 0;
                t->act[2] = 0;
                t->act[3] = 0;
                FIELD(t, u8, VER(0xFB8, 0xFD4)) = 0;
            }
            *(u8 *)((s32)t + VER(0xFB7, 0xFD3)) = 0;
            t->visible = 1; /* drawn */
        }
        v->phase++;
    case 1:
        Npc_AdvanceScriptPhase(t);
        return;
    }
}
