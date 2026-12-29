/* FILE 1 ONLY | game > other characters > command steps > wait_global4_then_resolve_target_enqueue_f1.c */
/* Phase 0 of the room 8 scene (NPC model 0x0C). */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "crow_actions.h"

typedef struct {
    u8 pad[0xABC];
    Vec3 saved;
    s32 savedYaw;
    u8 padAC8[CHR(0xFB7) - 0xAC8 - 4];
    u8 mode;
    s8 sub;
    u8 padFB9[0x1124 - 0xFB9];
    Vec3 goal;
} WaitGoalView;
void advance_demo_room_script_phase(Thing *t);
void Switch_PlaceById(u8 a, Thing *t);
s32 enqueue_sound_bank_load();
extern u8 D_0070C180[];

/* Phase 0 of the room 8 scene, every frame: the character waits, hidden, until event flag 2 is set (value 4 in the
   first word of the event flags). Each frame it first sets the character standing (way 0) and
   shown unless it is held, then hides it again the same frame, so it stays hidden. Once the flag is set it is put at
   its door place (Switch_PlaceById) and at its saved place and facing, the scene's sounds (sound list 0xC) start
   loading, and the scene moves on to phase 1.
   Name: from a fan's label list. */
void Npc_StepRoom8DemoWait(Thing *t) {
    WaitGoalView *g = (WaitGoalView *)t;

    if (!(FIELD(t, s32, CHR(0xBA0)) & 0x80000)) {
        if (g->mode != 0) {
            t->act[0] = 0;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
            g->sub = 0;
        }
        g->mode = 0;
        t->visible = 1; /* drawn */
    }
    if (gWorldState.flagBanks[6][0] & 4) {
        t->visible = 0; /* not drawn */
        Switch_PlaceById(0, t);
        *(Vec3 *)t->pos = g->saved;
        t->rot[1] = g->savedYaw;
        enqueue_sound_bank_load(D_0070C180, 0xC);
        advance_demo_room_script_phase(t);
        return;
    }
    t->visible = 0; /* not drawn */
}
