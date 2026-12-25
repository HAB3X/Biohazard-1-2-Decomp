/* BOTH GAMES | game > enemies > thanatos > thanatos_get_room_floor_band.c */
/* Thanatos Tyrant (enemy type 43): which level of a room a point is on, taking a hit, and going through a door. Its
   actions are listed at the top of thanatos.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"
#include "game_enemies_thanatos_types.h"
#include "actor_step.h"
#include "regis_licker.h"
#include "enums/act_thanatos.h"
#include "thanatos_get_room_floor_band_decls.h"
#include "enums/scenario.h"


s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Thanatos_ChooseNext(Thing *t);

/* Which level of a room with several levels a point is on, or -1. The first value is the room (callers pass
   t->room; the code calls it "scenario"). Heights are game units above the room's base:
     room 80 (0x50): level 0 within 10 of 0; level 1 within 10 of 240; level 2 within 10 of 400; between those,
     above 0 and under 240 is level 1, from 240 to under 400 level 2;
     room 86 (0x56): level 0 within 10 of 0, level 1 within 10 of 400; anything else -1.
   Called by Thanatos_CountTargetApartFrames, Thanatos_WanderStep, Thanatos_ShouldLeaveForTarget and
   Thanatos_CompareFloorWithDoor, as Thanatos decides whether to jump to the player's level.
   Name: worked out from what it does.

   How the games differ: File 2 also knows room 4, laid out as room 80.
   Games: Both games.
   Versions: Japanese. */
s8 Thanatos_GetRoomFloorBand(u16 scenario, f32 *pos) {
    switch (scenario) {
#ifdef VERSION_F2
    case 4:
#endif
    case 0x50:
        if (pos[1] > -10.0f && pos[1] < 10.0f) {
            return 0;
        }
        if (pos[1] > 230.0f && pos[1] < 250.0f) {
            return 1;
        }
        if (pos[1] > 390.0f && pos[1] < 410.0f) {
            return 2;
        }
        if (pos[1] > 0.0f && pos[1] < 240.0f) {
            return 1;
        }
        if (pos[1] > 240.0f && pos[1] < 400.0f) {
            return 2;
        }
        break;
    case 0x56:
        if (pos[1] > -10.0f && pos[1] < 10.0f) {
            return 0;
        }
        if (pos[1] > 390.0f && pos[1] < 410.0f) {
            return 1;
        }
        break;
    }
    return -1;
}

/* Thanatos takes a hit that landed this frame: the damage, the hit's effect, and what it does about it.
   Runs from Thanatos_Update on a frame a hit landed; you see it flinch, reel or stagger. In: t, Thanatos. Out: 1.

   In order:
     note who hit it (in D_0023BFF0 and hitBy) and which of eight directions round it the blow came from (hitSector,
     the byte also called hitWhere: its facing less the direction to the attacker, in eighths of a turn);
     a hit-stop of 8 sixtieths (4 frames) in timer2;
     take the damage (Enemy_ApplyHitDamage: the answer 2 when its knock-down count reached 1000), play the hit's
     effect and reset a counter in the attacker (unkD2C; what it counts is not known yet);
     a hit with the 0x40 mark (func_006C4DA0) staggers it (hurt step 4); in room 85 (0x55) it also sets event flag
     0x77, in room 86 (0x56) flag 0x78 (Thanatos_ShowModelParts then leaves its fourth model part off);
     a knock-down (answer 2): hurt step 3 (Thanatos_FlinchMotion10), nothing can hit it, and it turns on the attacker;
     else by the hit's strength (hitStage, 0 to 2): a light hit only turns it on the attacker (and, when it had already
     turned on someone, tells the others with event 0x58); a stronger one starts hurt step 1 (Thanatos_ReactToHit).

    How the games differ: in File 2 a hit that kills it (Enemy_ApplyHitDamage answers 1) starts action 4, which in
   File 2's table is func_006D4680 (still in machine code).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Thanatos_TakeHit(Thing *t) {
    ThanatosHitView *v = (ThanatosHitView *)t;
    s16 angles[3];
    u16 diff;
    s8 resp;

    Enemy_RollWaitByDifficulty(t, v->diffParam); /* the answer is not used */
    D_0023BFF0 = Enemy_FindAttacker(t);
    v->hitBy = D_0023BFF0;
    get_angles_between_characters((DrawObjFull *)t, (DrawObjFull *)D_0023BFF0, angles);
    diff = t->rot[1] - angles[1];
    diff >>= 13;
    v->hitSector = diff;
    v->hitStop = 8 / gFrameStep;
    resp = Enemy_ApplyHitDamage(t, D_0023BFF0, 1000);
    gHitEffects[v->hitRow](t, 43);
    Player_ClearFrameCounterD2C((DrawObjFull *)D_0023BFF0);
    if (func_006C4DA0(t) != 0) {
        t->act[0] = THANATOS_ACT_HURT;
        t->act[1] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        switch (v->roomId) {
        case 0x55:
            EvFlag_PutAsOurs(0x77, 1);
            break;
        case 0x56:
            EvFlag_PutAsOurs(0x78, 1);
            break;
        }
        return 1;
    }
#ifdef VERSION_F2
    switch (resp) {
    case 2:
        t->act[0] = THANATOS_ACT_HURT;
        t->act[1] = 3;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF; /* noHitTimer (the byte at 0x32): 0xFF, nothing can hit it */
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        return 1;
    case 1:
        /* File 2 only: a hit that killed it starts action 4 */
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF; /* noHitTimer (the byte at 0x32): 0xFF, nothing can hit it */
        return 1;
    }
#else
    if (resp == 2) {
        t->act[0] = THANATOS_ACT_HURT;
        t->act[1] = 3;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF; /* noHitTimer (the byte at 0x32): 0xFF, nothing can hit it */
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        return 1;
    }
#endif
    switch (v->hitStage) {
    case 0:
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        /* flagsC94 is enemyFlags; its 0x20 mark: it has turned on someone who hit it. waitTimer is the byte
           tellOthers: event 0x58 for the others */
        if (v->flagsC94 & 0x20) {
            v->waitTimer = 0x58;
        }
        break;
    case 1:
    case 2:
        t->act[0] = THANATOS_ACT_HURT;
        t->act[1] = 1;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        break;
    }
    return 1;
}


/* Action 8, step 1: Thanatos goes through the door it walked to.

   What the player sees: at the door it opens it (motion 0x17) if it must, then bursts through (motion 0x12), stands
   (motion 3) for 4 seconds (240 sixtieths) and moves on along its route to the next room. All the while it slides to
   its spot at the door (Thanatos_SlideToSpot, over 40 sixtieths, two thirds of a second), nothing can hit it, and
   the players' aim skips it.
   Runs every frame it is in action 8, step 1: entry 1 of the table D_0023B2A0 (Thanatos_GoToNextRoom) points at it.

   The pieces, by the number in act[2]:
     0xFF  chosen by its pickers: tell the others (event 0x3C), then as piece 0
     0     by the door's state (Switch_GetStatus; what each state stands for is not proven yet): states 2 to 4, open it
           (motion 0x17, piece 1); states 5 and 6, set the door moving (Switch_SetUpFromZone) and burst through
           (piece 2); state 1, burst through (piece 2)
     1     when the opening ends, burst through (motion 0x12)
     2     when that ends: set player flag 0x51 (what it marks is not known yet); if the door leads nowhere now (its
           zone link is not active), choose again; else stand 4 seconds (piece 3)
     3     then follow the route through the door (Thanatos_AdvanceRoute) and tell the others (event 0x48)

   How the games differ: File 2 leaves flag 0x51 alone in scenarios 21 to 23 (Showdown 1 to 3), and goes on with its
   own route routine (func_006D35A0).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_OpenAndCrossDoor(Thing *t) {
    ThanatosDoorLinkView *v = (ThanatosDoorLinkView *)t;
    ThanatosCrossTimerView *ct = (ThanatosCrossTimerView *)t;
    u8 active;
    u8 node = 0;
    u8 unused;

    t->unk54A = 0xF; /* unk54A: set to 15 (what it is for is not known yet) */
    t->unk32 = 0xFF; /* noHitTimer (the byte at 0x32): 0xFF, nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x3C;
    case 0:
        switch (Switch_GetStatus(v->link)) {
        case 2:
        case 3:
        case 4:
            t->act[2] = 1;
            Thanatos_SetMotion(t, 0x17, 0, 0.0f, 10.0f);
            break;
        case 5:
        case 6:
            Switch_SetUpFromZone(t, v->link);
        case 1:
            t->act[2] = 2;
            Thanatos_SetMotion(t, 0x12, 0, 0.0f, 10.0f);
            break;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
            Thanatos_SetMotion(t, 0x12, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(t, 1.0f) != 0) {
            t->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
            /* File 2 leaves the flag alone in scenarios 0x15 to 0x17 */
            if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3)
#endif
            PlayerFlag_Put(0x51, 1, 0);
            if (read_zone_link_endpoint(v->link, &active, &node, &unused) != 0 &&
                active == 0) {
                Thanatos_ChooseNext(t);
            }
            ct->crossTimer = 240 / gFrameStep;
            Thanatos_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--ct->crossTimer <= 0) {
            VER(Thanatos_AdvanceRoute, func_006D35A0)(t, node, (void *)(u32)v->link);
            t->tellOthers = 0x48;
        }
        break;
    }
    Thanatos_SlideToSpot(t, &v->saved, v->savedYaw, 0x28);
}

