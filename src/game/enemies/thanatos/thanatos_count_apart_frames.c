/* BOTH GAMES | game > enemies > thanatos > thanatos_count_apart_frames.c */
/* Thanatos Tyrant (enemy type 43): its chase action, and how long its target has been on another level.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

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

/* How long Thanatos and its target have stood on different levels of the room (the count at 0xD50 in File 1,
   0xD68 in File 2). */
typedef struct {
    u8 pad0[VER(0xD50, 0xD68)];
    s16 timer; /* 0xD50 / 0xD68 */
} ContactView;

#ifdef VERSION_F1
/* Action 6, chasing: Thanatos goes after its target. Unless unkD68 is set (what sets it is not known yet), it aims
   at where the target stands now (goalPos). Then it runs its chase step (the table D_0023B288: step 0
   Thanatos_ChaseWalkStep, step 1 Thanatos_ChaseRunStep, both still in machine code) and sets player flag 0x50 (what
   that flag marks is not known yet). With no target it chooses again.
   Runs every frame it is in action 6, from its action table; you see it stride or run after a player.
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

/* Counts how long Thanatos and its target have stood on different levels of the room, in rooms 80 and 86 (0x50 and
   0x56) only. The count goes back to 0 outside those rooms, while Thanatos's interest in that player is under 250
   (0xFA), when both stand on the same level, and in room 80 when one is on level 1 and the other on level 2 (those
   two count as the same). It stops growing at 0x12C / gFrameStep: 300 sixtieths, 5 seconds.
   Thanatos_ShouldLeaveForTarget reads the count: at 5 seconds Thanatos goes to jump across.
   Runs every frame, from Thanatos_Update. In: t, Thanatos; slot, which player it counts for (its target's number).
   Name: worked out from what it does.

   How the games differ: File 2 also counts in room 4, which it treats as room 80.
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
