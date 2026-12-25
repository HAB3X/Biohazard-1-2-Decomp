/* BOTH GAMES | game > enemies > thanatos > thanatos_count_apart_frames.c */
/* Thanatos Tyrant (type 43).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "thanatos.h"
#include "object.h"
#include "gamedecl.h"
#include "actor_steps_f2.h"
#include "regis_licker.h"
#include "game_enemies_thanatos_decls.h"

extern Thing *gThanatosTarget;
void Thanatos_ChooseNext(Thing *t);

/* A thing's zone timer. */
typedef struct {
    u8 pad0[VER(0xD50, 0xD68)];
    s16 timer; /* 0xD50 / 0xD68 */
} ContactView;

#ifdef VERSION_F1
/* Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it
   has no target.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_Chase(Thing *t) {
    if ((gThanatosTarget = t->target) == NULL) {
        Thanatos_ChooseNext(t);
        return;
    }
    if (t->unkD68 == 0) {
        t->goalPosVec = *(Vec3 *)gThanatosTarget->pos;
    }
    D_0023B288[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}
#endif

/* Counts up how long the two sides have stood in different zones of the room (rooms 0x50 and 0x56 only) and
   clamps the count to three seconds. File 2 also counts in room 4, laid out as 0x50.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_CountTargetApartFrames(Thing *t, u8 slot) {
    ContactView *v = (ContactView *)t;
    s8 mine;
    s8 theirs;
    s32 limit;

    if (t->room != 0x50 && t->room != 0x56 && VER(1, t->room != 4)) {
        v->timer = 0;
        return;
    }
    if (t->interest[0][slot] < 0xFA) {
        v->timer = 0;
        return;
    }
    mine = Thanatos_GetRoomFloorBand(t->room, t->pos);
    theirs = Thanatos_GetRoomFloorBand(gThanatosTarget->room, gThanatosTarget->pos);
    if (mine == theirs) {
        v->timer = 0;
        return;
    }
    if (VER(t->room == 0x50, (t->room == 0x50 || t->room == 4)) &&
        ((mine == 1 && theirs == 2) || (mine == 2 && theirs == 1))) {
        v->timer = 0;
        return;
    }
    limit = 0x12C / gFrameStep;
    if (++v->timer >= limit) {
        v->timer = limit;
    }
}
