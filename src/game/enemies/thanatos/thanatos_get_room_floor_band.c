/* BOTH GAMES | game > enemies > thanatos > thanatos_get_room_floor_band.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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

/* Plays motion 0x14 and turns toward gThanatosTarget until the target enters the view cone. */
// src: BEHAVIOUR (action 6 turn and watch target)

/* Maps a world y coordinate in room 0x50 or 0x56 to floor band 0..2, or -1 outside those bands. */
// src: BEHAVIOUR (multi-level room floor band)

/* Applies incoming hit damage, runs the hit reaction callback, and sets defeat or flinch actions. */
// src: BEHAVIOUR (damage intake and defeat check)


/* Which floor of a two- or three-floor room a point is on, or -1. File 2 also knows scenario 4, laid out as 0x50.
   Name: worked out from what it does.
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

/* Takes a hit: damage, the hit effect, death, and the response to the hit. File 2 also starts action 4 on a
   response of 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Thanatos_TakeHit(Thing *t) {
    ThanatosHitView *v = (ThanatosHitView *)t;
    s16 angles[3];
    u16 diff;
    s8 resp;

    Enemy_RollWaitByDifficulty(t, v->diffParam);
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
        t->unk32 = 0xFF;
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        return 1;
    case 1:
        /* File 2 only: a hit that knocks it back starts action 4 */
        t->act[0] = 4;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF;
        return 1;
    }
#else
    if (resp == 2) {
        t->act[0] = THANATOS_ACT_HURT;
        t->act[1] = 3;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF;
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
        return 1;
    }
#endif
    switch (v->hitStage) {
    case 0:
        Enemy_SwitchTargetToAttacker(t, v->targetSlot);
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


/* Opens or enters the target door in motions 0x17, 0x12, and 3 while sliding toward saved.
   File 2 leaves flag 0x51 alone in scenarios 0x15 to 0x17.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_OpenAndCrossDoor(Thing *t) {
    ThanatosDoorLinkView *v = (ThanatosDoorLinkView *)t;
    ThanatosCrossTimerView *ct = (ThanatosCrossTimerView *)t;
    u8 active;
    u8 node = 0;
    u8 unused;

    t->unk54A = 0xF;
    t->unk32 = 0xFF;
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

