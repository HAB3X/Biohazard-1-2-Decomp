/* BOTH GAMES | game > other characters > command steps > start_command.c */
/* The scene that plays scripted motion 0x64D over and over (admit_actor_6c_command_sequence starts it). Only File 1
   uses these functions, so the File 2 build leaves them out; the lines here written for File 2 are never built. File
   2's own version is request_command_phase_move and Npc_HoldCommandPhaseMove in command_steps_f2.c. Words used here
   (state, way, request, held) are explained in command_steps.c.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "npc.h"
#include "gamedecl.h"
#include "world_state.h"


#ifdef VERSION_F2
#define D_0048AD94 D_0048FFF4
#endif

extern u32 D_0048AD94[];

typedef struct {
    u8 pad0[VER(0xFB7, 0xFD3)];
    u8 mode;
    s8 sub;
    u8 padFB9[0xFCC - 0xFB9];
    s8 pending;
    u8 padFCD[0xFD2 - 0xFCD];
    u8 phase;
    u8 padFD3;
    s16 request;
#ifdef VERSION_F2
    s16 extra;
    u8 padFF4[0x1167 - 0xFF4];
#else
    u8 padFD6[0x1155 - 0xFD6];
#endif
    s8 flag1155;
} CommandView;

/* Starts scripted motion 0x64D (what it looks like is not known yet): the character takes way 8 (play a scripted
   motion; its actions start again when it was on another way) unless it is held, and the motion is marked as waiting to
   start and under way. Used by initialize_actor_6c_command_phase. Only File 1 uses it (see the top of this file).
   Name: worked out from what it does.

   How the games differ: the File 2 lines (never built) also clear the word after the motion number.

   Games: File 1 only.
   Versions: Japanese. */
static inline void request_6c_command(Npc *t, CommandView *v) {
    v->request = 0x64D;
#ifdef VERSION_F2
    v->extra = 0;
#endif
    v->flag1155 = 1;
    v->pending = 1;
    v->mode = 0xFF;
    if (!(FIELD(t, u32, VER(0xBA0, 0xBB8)) & VER(0x80000, 0x8000000))) {
        if (v->mode != 8) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            v->sub = 0;
        }
        v->mode = 8;
        t->visible = 1; /* drawn */
    }
}

/* The scene of admit_actor_6c_command_sequence, every frame while the character lives: plays scripted motion 0x64D,
   starting it again each time it ends. Outside Outbreak, an NPC model 0x79 character moves on (and so stops) once event
   flag 0x28 is set. Its name says "initialize", but it runs every frame. Only File 1 uses it (see the top of this
   file).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void initialize_actor_6c_command_phase(Npc *t) {
    CommandView *v = (CommandView *)t;
    u8 phase = v->phase;

    switch (phase) {
    case 0:
        request_6c_command(t, v);
        v->phase++;
        break;
    case 1:
        if (gOptionsScenario[0] != 1 && FIELD(t, u16, VER(0xBB4, 0xBC8)) == 0x79 &&
            (gWorldState.flagBanks[6][1] & 0x100)) {
            v->phase = phase + 1;
        }
        if (!v->pending) {
            request_6c_command(t, v);
        }
        break;
    case 2:
        break;
    }
}
