// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_38_f2.c */
/* Player. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "model.h"
#include "enemy.h"
#include "ver.h"
#include "vu0.h"
#include "actor_f2.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "gamma_hunter_f1.h"
#include "engine_maths_decls.h"
#include "shared_decls.h"
#include "motionm.h"
#include "room_model_turn.h"
#include "game_player_f2_decls.h"
#include "actor_step.h"
#include "game_partner_ai_decls.h"
#include "game_player_decls.h"
#include "player_38_f2_decls.h"
#include "enums/character.h"
#include "enums/scenario.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
void Zone_Trigger(f32 radius, f32 *pos, DrawObjFull *o, s32 kind);

s32 func_00545410(void *room, void *mark, u8 a, s32 b);
s32 run_underbelly_enemy_set_operation(void *room, void *mark, u8 a, s32 b);
s32 run_desperate_times_enemy_set_operation(void *room, void *mark, u8 a, s32 b);
s32 func_005454A0(void *room, void *mark, u8 a, s32 b);

typedef void (*StateFn)(Thing *t);
extern StateFn D_00249750[2];
extern StateFn D_00249758[2];
void Enemy_TiltBone(Thing *t, s32 down);

/* The cache view and candidate that Enemy_TakeCachedTarget reads (File 2 offsets). */
typedef struct {
    u8 pad0[0x24];
    void *target;       /* 0x024 */
    u8 pad28[0xB35 - 0x28];
    u8 unkB35;          /* 0xB35 */
    u8 unkB36;          /* 0xB36 */
    u8 padB37[0xB3C - 0xB37];
    u8 *cached;         /* 0xB3C */
    u8 padB40[0xC42 - 0xB40];
    s8 targetClass;     /* 0xC42 */
    u8 targetKind;      /* 0xC43 */
} CacheView;

void or_primary_motion_track_flags_82(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);
void Sound_StartFromBank(Thing *t, s32 id, u8 flag);
void func_005D8CF0(Thing *t);
void Actor_ChangeMotionSlow(Thing *t, f32 start, s32 motion);
/* Returns its argument as an unsigned 16-bit value.
   File 2 only. */
static inline u32 Identity_U16(s32 v) {
    return (u16)v;
}

f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);

/* A row of the actor's table at 0xC00: ten halfword values per slot. */
typedef struct {
    s16 value[10];
} SlotRow;
void func_00659200(ActorF2 *a);

s16 IdList_IndexOf(s32 id);

/* Sets our player's gun elevation: towards the enemy it aims at (bone unk551, 80 lower for an item with flag 0x1000000)
   when the auto-aim applies, otherwise from the up and down buttons, eased when `smooth` is set.
   File 2 only. */
void Player_UpdateGunElevation(DrawObjFull *o, s32 smooth) {
    f32 from[3];
    f32 to[3];
    s16 angle[4];
    Thing *t = NULL;
    FlBone **bones;
    f32 *b;

    if (o->type == ACTOR_TYPE_NPC) {
        return;
    }
    if (o->kind != gGame.playerNo) {
        return;
    }
    if (is_session_offline() == 1 && o->isNpc && single_actor_special_reason_or_slot_flag(o)) {
        o->aimPitch = 0;
        return;
    }
    if (o->unkCDC != 0xFF) {
        t = Actor_FindByNumber(o->unkCDC);
    }
    if ((is_session_offline() == 1 && o->isNpc) || (o->ctrl.cur & CTRL_USE_ITEM)) {
        if (t != NULL && t->active != 0) {
            *(Vec3 *)from = *(Vec3 *)((FlBone **)((Slot1468 *)o->model)->blockTable)[11]->world[3];
            if (t->model == NULL) {
                *(Vec3 *)to = *(Vec3 *)t->pos;
            } else {
                bones = (FlBone **)t->model->blockTable;
                if (bones[0] != NULL) {
                    b = bones[t->unk551]->world[3];
                } else {
                    b = t->pos;
                }
                *(Vec3 *)to = *(Vec3 *)b;
            }
            if (ItemSlot_GetInfo(o->handItem)->flags & 0x1000000) {
                to[1] -= 80.0f;
            }
            Geom_PitchAndHeadingTo(angle, from, to);
            Angle_Ease(&o->aimPitch, &o->aimPitch, angle, 1.0f, 4.0f);
            if (o->aimPitch > 0x2000) {
                o->aimPitch = 0x2000;
            }
            if (o->aimPitch < -0x2000) {
                o->aimPitch = -0x2000;
            }
        }
        return;
    }
    if (smooth) {
        switch (o->ctrl.cur & (CTRL_FORWARD | CTRL_BACK)) {
        case 1:
            Angle_TurnToward(&o->aimPitch, 0x1FFF, 0x492);
            break;
        case 2:
            Angle_TurnToward(&o->aimPitch, -0x1FFF, 0x492);
            break;
        default:
            Angle_TurnToward(&o->aimPitch, 0, 0xAAA);
            break;
        }
    } else {
        switch (o->ctrl.cur & (CTRL_FORWARD | CTRL_BACK)) {
        case 1:
            o->aimPitch = 0x2000;
            break;
        case 2:
            o->aimPitch = -0x2000;
            break;
        default:
            o->aimPitch = 0;
            break;
        }
    }
}

/* Returns 10 for a distance up to 100 units and one more for every 10 units beyond that (40 at 400).
   File 2 only. */
s16 Distance_ToLevel(f32 d) {
    if (d <= 100.0f) {
        return 10;
    }
    return (s16)(0x1E - (s16)((400.0f - d) / 10.0f)) + 10;
}

/* Runs the scene's own record operation for the five scenes (6, 10, 15, 26 and 40) that have one.
   File 2 only. */
s32 EnemySet_RunScenarioOp(void *room, void *mark, u8 a, s32 b) {
    s32 result = 0;

    switch (gOptions.scenario) {
    case SCENARIO_END_OF_THE_ROAD:
        result = func_00545410(room, mark, a, b);
        break;
    case SCENARIO_UNDERBELLY:
        result = run_underbelly_enemy_set_operation(room, mark, a, b);
        break;
    case SCENARIO_DESPERATE_TIMES:
        result = run_desperate_times_enemy_set_operation(room, mark, a, b);
        break;
    case SCENARIO_FLASHBACK:
        result = func_005454A0(room, mark, a, b);
        break;
    case SCENARIO_WILD_THINGS:
        result = func_006F2740(room, mark, a, b);
        break;
    }
    return result;
}

/* Updates the enemy's interest in the players, shows it in full colour on its first frame, runs the handler for its
   substate and turns model bone 3 one step further out.
   File 2 only. */
void Enemy_UpdateStepA(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 8);
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_00249750[t->act[1]](t);
    Enemy_TiltBone(t, 0);
}

/* Shows the enemy in full colour on its first frame, runs the handler for its substate and turns model bone 3 one step
   back.
   File 2 only. */
void Enemy_UpdateStepB(Thing *t) {
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
    }
    D_00249758[t->act[1]](t);
    Enemy_TiltBone(t, 1);
}

/* Clears the enemy's wait; in action 4, substate 0 it gets the wait gGameDifficulty's difficulty gives for byte 0xC47.
   File 2 only.
   */
void Enemy_InitDifficultyTimer(Thing *t) {
    t->timer1 = 0;
    if (t->act[0] == 4 && t->act[1] == 0) {
        t->timer1 = Enemy_RollWaitByDifficulty(t, t->unkC2A);
    }
}

/* Takes the cached candidate as the target when it is a player or an enemy (class 0 or 1) and answers 1, else clears
   byte 0xB36 and answers 0.
   File 2 only. */
s32 Enemy_TakeCachedTarget(CacheView *o) {
    u8 *c = o->cached;
    s32 found = 0;

    if (c != NULL && (c[2] == 0 || c[2] == 1)) {
        if (c[2] == 1) {
            o->targetClass = 1;
        } else {
            o->targetClass = 0;
        }
        found = 1;
    }
    if (found != 0) {
        o->targetKind = o->unkB35;
        o->target = c;
    } else {
        o->unkB36 = 0;
    }
    return found;
}

/* Dashes ahead in motion 0xA with its contact bodies attached. The dash ends (and sets player flag 0x2C) when the way
   450 units ahead is blocked or the character passes z = 4000.
   File 2 only. */
void Actor_RunDash(Thing *t) {
    u8 anim;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 0.0f, 0xA);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->parts[33] &= 0xFE;
        Sound_StartFromBank(t, 0x33, 1);
        Sound_StartFromBank(t, 0x34, 1);
        request_spatial_actor_sound_bank12(t, 0x33, 0);
        return;
    case 1:
        if (func_005D9EA0(t, 450.0f) != 0 || !(t->pos[2] <= 4000.0f)) {
            t->parts[33] |= 1;
            PlayerFlag_Put(0x2C, 1, 0);
            Actor_SetAction(t, 1, 0xD);
        }
        anim = t->speedRow;
        Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn1[anim * 3]); /* move the animation on by one frame */
        return;
    }
}

/* Strikes with the contact bodies attached for the length of the motion; when the hit lands it goes to
   action 1, substate 0xF (before frame 60 of the motion) or 0x10, and when the motion ends to its next state.
   File 2 only. */
void Actor_RunStrike(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE;
        Actor_ChangeMotionSlow(t, 0.0f, 0xE);
        Sound_StartFromBank(t, 0x35, 1);
        Sound_StartFromBank(t, 0x49, 1);
        t->parts[39] = 0;
        return;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005D8CF0(t);
            return;
        }
        if (t->parts[39] & 1) {
            t->parts[33] |= 1;
            if (t->layers[0].frame < 60.0f) {
                Actor_SetAction(t, 1, 0xF);
            } else {
                Actor_SetAction(t, 1, 0x10);
            }
        }
        break;
    }
}

/* Collapses: on entering it clears the health, sets the room flag 0x34 (outside room 27) and the reaction settings,
   then waits out the motion.
   File 2 only. */
void Actor_RunCollapse(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->hp = 0; /* no health left */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(t);
        Actor_ChangeMotionSlow(t, 0.0f, 0x17);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (t->room != 0x1B && !(D_0048FFF4[0] & 0x100000)) {
            EvFlag_PutAsOurs(0x34, 1);
        }
        t->shadowDef = D_0071E3D0[0];
        t->weight = 0x64;
        gEnemySets[t->set].dead = 1;
        return;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        return;
    case 5:
        t->act[2] = 1;
        Actor_ChangeMotionSlow(t, 0.0f, 0x17);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->shadowDef = D_0071E3D0[0];
        t->weight = 0x64;
        return;
    }
}

/* Changes a character's health by delta: mode 0 hurts (returns 1 when it reaches 0), mode 1 heals up to the maximum.
   A status bit scales the change to three quarters. Written this way so it rebuilds the original exactly; the game
   plays the same. match: scale keeps the scale in its own float register. File 2 only.
   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChangeHealth(DrawObjFull *o, s32 delta, s32 mode) {
    f32 scale = 0.75f;

    switch ((s8)mode) {
    case 0:
        if (o->status & 0x10000000) {
            return 0;
        }
        if ((gRuleBits[0] & 8) && (s16)delta < 0) {
            delta = (s16)((f32)delta * scale);
        }
        o->hp = o->hp - delta;
        if (o->hp <= 0) {
            o->hp = 0; /* no health left */
            return 1;
        }
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    case 1:
        if (gRuleBits[0] & 8) {
            delta = (s16)((f32)delta * scale);
        }
        o->hp = o->hp + delta;
        if (o->maxHp < o->hp) {
            o->hp = o->maxHp;
        }
        return 0;
    }
    return 0;
}

/* Adds (mode 0) or removes (mode 1) virus gauge for the player character being updated; a type 1 character is ignored.
   Adding returns 1 once the gauge reaches the cap of the character's stage, and does nothing while the character is
   busy or flagged. Written this way so it rebuilds the original exactly; the game plays the same. match: the first
   use of the amount is masked through Identity_U16 and the second through & 0xFFFF so each use keeps its own mask.
   File 2 only. */
s32 Char_ChangeVirusGauge(DrawObjFull *o, s32 amount, s8 mode) {
    u32 cap;

    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->kind != gGame.playerNo) {
            return 0;
        }
        break;
    case ACTOR_TYPE_NPC:
        return 0;
    }
    switch (mode) {
    case 0:
        if (o->virusHold1 != 0 || o->virusHold2 != 0 || o->virusHold3 != 0) {
            return 0;
        }
        if (o->flags & 0x1000) {
            return 0;
        }
        if (o->status & 0x10000000) {
            return 0;
        }
        Virus_SendThresholdMessages(o, o->virus, o->virus + Identity_U16(amount));
        o->virus = o->virus + (amount & 0xFFFF);
        if (!(Player_GetVirusPercent() < D_00239DC8)) {
            o->virus = actor_gauge_threshold(o, 100.0f);
        }
        cap = gVirusMax[o->character];
        if (o->virus >= cap) {
            o->virus = cap;
            if (is_locally_controlled_actor(o) == 1) {
                if (!(o->flags & 0x10000000)) {
                    o->flags |= 0x10000000;
                    Log_EventRecordWithValues(0x24, 0, 0);
                }
            }
            return 1;
        }
        return 0;
    case 1:
        if ((s32)(o->virus - Identity_U16(amount)) <= 0) {
            o->virus = 0;
        } else {
            o->virus = o->virus - Identity_U16(amount);
        }
        return 0;
    }
    return 0;
}

/* File 2's copy of Player_SetStickButtons (src/game/player/player.c has both games in one function). Its File 2
   branch reads the computer-partner flag through unkB9C, a different byte from the one File 2 reads (isNpc, 0xBB4), so
   the shared function stays out of File 2. File 2's stick-out status is bit 0x800000 and its free turn on a held back
   button is bit 0x20; the nearest-target search is File 2's own (Char_FindEnemyInView); the function also waits
   out a floor of kind 3, keeps the stick's heading (unkBCE) turning with it across a camera cut, and leaves it in
   action 2, 0x32.
   File 2 only. */
void Player_SetStickButtons(DrawObjFull *o) {
    s32 dir;
    u8 eight;
    u16 d;
    u16 sect;
    u8 hold;
    u8 walk;
    u16 i;
    s32 a;
    s32 r;

    dir = 0;
    hold = 1;
    walk = hold;
    eight = 0;
    if (o->unkBD0 || D_0048C01D[0]) {
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    if (is_locally_controlled_actor(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    if (o->ctrl.rmag < 0x10) {
        o->keepDirection = 0;
        o->cutStick = 0;
        o->status &= ~0x800000;
        if (o->floorKind != 3 && (o->status & 0x20) && (o->ctrl.cur & CTRL_BACK)) {
            dir &= ~2;
            r = o->ctrl.cur & 0xC;
            dir |= r ? r : 4;
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= dir;
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        return;
    }
    o->status |= 0x800000;
    switch (o->motionKind) {
    case 0x1A:
    case 0xB0:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
    case 0x80:
        if (o->act[1] != 0x32) {
            eight = 1;
        }
        break;
    case 0x15:
        hold = 1;
    case 0x16:
        walk = 1;
        break;
    }
    if (o->character == CHARACTER_MARK && o->motionKind == 0x41) {
        eight = 1;
    }
    if (eight) {
        switch ((o->ctrl.rangle + 0x2000) & 0xC000) {
        case 0:
            dir = 1;
            break;
        case 0x2000:
            dir = 5;
            break;
        case 0x4000:
            dir = 4;
            break;
        case 0x6000:
            dir = 6;
            break;
        case 0x8000:
            dir = 2;
            break;
        case 0xA000:
            dir = 10;
            break;
        case 0xC000:
            dir = 8;
            break;
        case 0xE000:
            dir = 9;
            break;
        }
        o->ctrl.cur &= ~0xF;
        o->ctrl.cur |= dir;
        if (o->unkBD0) {
            o->ctrl.cur = 0;
        }
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        return;
    }
    if (D_003AEF54[0] && !o->isNpc) {
        if (o->keepDirection) {
            o->stickHeading += (s16)((o->ctrl.rangle & 0xFFF0) - (o->cutStick & 0xFFF0));
        }
        o->keepDirection = 1;
        o->cutStick = o->ctrl.rangle;
    }
    D_003AEF54[0] = 0;
    a = (s16)((s16)Geom_HeadingTo(gCameraPos, gCameraTarget) & 0xFFF0);
    a = a + (s16)(o->ctrl.rangle & 0xFFF0);
    d = a - o->rot[1];
    if (!(o->keepDirection && o->act[0] == 2 && o->act[1] == 0x32)) {
        o->stickHeading = a;
    }
    for (i = 0; i < 5; i++) {
        if (o->motionKind == 0x16) {
            if (d >= D_006DEC10[i][0] || d <= D_006DEC10[i][1]) {
                sect = i;
                break;
            }
        } else {
            if (d >= D_006DEBF0[i][0] || d <= D_006DEBF0[i][1]) {
                sect = i;
                break;
            }
        }
    }
    if (o->keepDirection) {
        if ((u16)(o->cutStick - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->motionKind == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    switch (sect) {
    case 0:
        dir |= 1;
        break;
    case 1:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 2:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 3:
    case 4:
        if (o->isNpc) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if ((o->status & 0x20) && o->floorKind != 3) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if (o->keepDirection) {
            hold = 1;
        }
        r = (s32)Char_FindEnemyInView(o, 0, -0x8000, 0, o->motionKind == 2 ? 320.0f : 300.0f);
        if (r && !(o->ctrl.cur & CTRL_RUN)) {
            walk = 1;
            hold = 0;
        }
        if (o->motionKind == 2 && o->keepDirection && ((o->ctrl.pressed & CTRL_RUN) || !r)) {
            walk = 0;
            hold = 1;
        }
        if (hold && walk) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
        } else {
            dir |= 2;
        }
        if (!walk) {
            dir |= 0x10;
            o->ctrl.prev[0] &= ~0x10;
        }
        break;
    }
    o->ctrl.cur &= ~0xF;
    o->ctrl.cur |= dir;
    if (o->unkBD0) {
        o->ctrl.cur = 0;
    }
    o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
    o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
}

/* Triggers the zones around a character: what 0 at its feet, 1 in front (further for kind 6), 2 the polygon-exit proxy
   in front, 3 close in front.
   File 2 only. */
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind) {
    f32 pos[3];
    f32 reach;

    switch (what) {
    case 0:
        pos[0] = o->pos[0];
        pos[1] = o->pos[1];
        pos[2] = o->pos[2];
        Zone_Trigger(50.0f, pos, o, kind);
        break;
    case 1:
        reach = 46.0f;
        if ((u8)kind == 6) {
            reach += 7.0f;
        }
        pos[0] = o->pos[0] + (reach + o->unk1B4[0]) * Angle_Sin16(o->rot[1]);
        pos[2] = o->pos[2] + (reach + o->unk1B4[0]) * Angle_Cos16(o->rot[1]);
        pos[1] = o->pos[1];
        Zone_Trigger(50.0f, pos, o, kind);
        break;
    case 2:
        pos[0] = o->pos[0] + 46.0f * Angle_Sin16(o->rot[1]);
        pos[2] = o->pos[2] + 46.0f * Angle_Cos16(o->rot[1]);
        pos[1] = o->pos[1];
        dispatch_first_proxy_outside_polygon(pos, o, o->unkCB0);
        break;
    case 3:
        pos[0] = o->pos[0] + o->unk1B4[0] * Angle_Sin16(o->rot[1]);
        pos[2] = o->pos[2] + o->unk1B4[0] * Angle_Cos16(o->rot[1]);
        pos[1] = o->pos[1];
        Zone_Trigger(60.0f, pos, o, kind);
        break;
    }
}

/* Settles a character after its move: pushes it out of the walls (keeping how far it moved in unkCF4), puts it on the
   floor under it, half way there each frame on floors of kind 2 and 3 unless unkBA4 has 0x80, and hides its shadow on
   those floors. Pos_AdjustForFloorBand has the last word on where it stands.
   File 2 only. */
void Char_SettleAfterMove(DrawObjFull *o) {
    Vec3 v;
    Vec3 v2;
    FlBone **b;
    f32 y;
    f32 d;
    f32 d2;
    f32 y2;

    if (o->active == 0) {
        return;
    }
    if (gGame.msgPlaying == 0 && o->room != gOptions.room) {
        return;
    }
    if (!(o->moveFlags & 1)) {
        *(Vec3 *)o->lastMove = *(Vec3 *)o->pos;
        if (o->status & 0x20) {
            o->collMask = 0x41FFFF;
        }
        Char_MoveCollSphere(o);
        o->lastMove[0] = o->pos[0] - o->lastMove[0];
        o->lastMove[1] = o->pos[1] - o->lastMove[1];
        o->lastMove[2] = o->pos[2] - o->lastMove[2];
    } else {
        Char_MoveCollSphere(o);
    }
    if (!(o->moveFlags & 2)) {
        if (o->motionKind != 0x14) {
            switch (o->floorKind) {
            case 1:
                break;
            case 3:
                y = o->pos[1];
                d = o->waterY - 160.0f - y;
                if (o->flags & 0x80) {
                    o->floorY = y + d;
                } else {
                    o->floorY = y + d / 2.0f;
                }
                break;
            case 2:
                y2 = o->pos[1];
                d2 = o->floorY - y2;
                if (o->flags & 0x80) {
                    o->floorY = y2 + d2;
                } else {
                    o->floorY = y2 + d2 / 2.0f;
                }
                break;
            }
            if (o->pushTime == 0 || (o->moveFlags & 0x4000)) {
                o->pos[1] = o->floorY;
            }
            o->floorId = RoomSound_FindAtPoint(o->pos);
        } else {
            b = (FlBone **)((Slot1468 *)o->model)->blockTable;
            find_floor_with_local_scratch(b[2]->world[3], &o->floorSubKind, 0xFF);
            o->floorId = RoomSound_FindAtPoint(b[2]->world[3]);
        }
    } else {
        if ((o->status & 0x1000000) && (o->status & 0x400) && o->pos[1] < o->floorY) {
            o->pos[1] = o->floorY;
        }
    }
    switch (o->floorKind) {
    case 1:
        break;
    case 2:
        o->castsShadow = 0;
        break;
    case 3:
        o->castsShadow = 0;
        break;
    }
    if (!(o->moveFlags & 1) || ((o->moveFlags & 1) && (o->status & 0x1000000))) {
        if (!(o->moveFlags & 2)) {
            Pos_AdjustForFloorBand(o->pos, o->prevPos, &v.x);
            *(Vec3 *)o->pos = v;
            return;
        }
    }
    if ((o->status & 0x1000000) && (o->status & 0x400)) {
        Pos_AdjustForFloorBand(o->pos, o->prevPos, &v2.x);
        *(Vec3 *)o->pos = v2;
    }
}

/* Checks the floor at a point 30 units ahead of the character (behind it while it moves backwards) and 50 up: 1 when it
   is a kind-1 floor within 50 of the character's own height, 0xFF otherwise.
   File 2 only. */
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out) {
    f32 floorY;
    u8 kind = 0;
    u8 found = 0xFF;

    out[0] = 0.0f;
    out[1] = 50.0f;
    out[2] = 30.0f;
    if (!(*(f32 *)&o->rootMove[2] < 0.0f)) {
        flvecRotY(out, kGpTwoPi * (s32)(u16)o->rot[1] / 65536.0f);
    } else {
        flvecRotY(out, kGpTwoPi * (s32)((o->rot[1] + 0x7FFF + 1) & 0xFFFF) / 65536.0f);
    }
    out[0] += o->pos[0];
    out[1] += o->pos[1];
    out[2] += o->pos[2];
    floorY = Coll_GetFloorHeight(out, &kind, 1);
    if (kind == 1) {
        if (flAbs(o->pos[1] - floorY) < 50.0f) {
            found = 1;
        }
    }
    Coll_GetFloorHeight(out, &kind, 0xFF);
    return found;
}

/* Hands the actor over to its target: saves its action, clears its steps and runs the handler its byte at 5 selects;
   with a score below 250 (0xC00) it calls Enemy_PickNextAction instead.
   File 2 only. */
void hand_actor_over_to_target(ActorF2 *a) {
    CallTable table;
    ActorF2 *target;
    u8 slot;

    table = D_00720248;
    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        slot = a->unkC42;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the array member
           ActorAltF2.unkC00 swaps two operands. */
        if (((SlotRow *)((u8 *)a + 0xC00))[slot].value[a->targetIndex] < 0xFA) {
            Enemy_PickNextAction(a);
            return;
        }
        table.fn[a->unk5](a, target, slot);
        func_00659200(a);
        a->unkC54 = 1;
    }
}

/* Makes an effect of the kind that resource id has in the resource table; returns it, or NULL.
   File 2 only. */
Obj250L *Effect_AllocFromId(s16 id) {
    Obj250L *p;
    s16 k = IdList_IndexOf(id);

    if (k != -1) {
        if ((p = Effect_Alloc(NULL, 0, 1)) != NULL) {
            Effect_ResetModelAndScale(p, k);
        }
        return p;
    }
    return NULL;
}
