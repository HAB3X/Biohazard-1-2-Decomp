// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > player_38_f2.c */
/* File 2's pieces of the player and monster code not yet sorted: the gun's up and down aim, the scenario enemy-set
   operations, an unidentified monster's normal steps, charge, strike and death, health and virus gauge changes, the
   stick turned into direction buttons, touching zones, settling on the floor after a move, sending a monster after
   its target, and making an effect from its id. Frames: 30 a second. Distances are in game units; angles: 0x10000 is
   a full turn.

   Games: File 2 only.
   Versions: Japanese. */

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

s32 EnemySet_RunEndOfTheRoadOp(void *room, void *mark, u8 a, s32 b);
s32 run_underbelly_enemy_set_operation(void *room, void *mark, u8 a, s32 b);
s32 run_desperate_times_enemy_set_operation(void *room, void *mark, u8 a, s32 b);
s32 EnemySet_RunFlashbackOp(void *room, void *mark, u8 a, s32 b);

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
void Enemy32_ChooseNextAction(Thing *t);
void Actor_ChangeMotionSlow(Thing *t, f32 start, s32 motion);
/* Hands back the amount it is given, kept to the range 0 to 65,535 (the most the virus gauge's amount can hold). It
   calls nothing and changes nothing in the game. Char_ChangeVirusGauge passes the virus amount through it (match:
   kept this way to rebuild the original exactly).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static inline u32 Identity_U16(s32 v) {
    return (u16)v;
}

f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);

/* A row of the actor's table at 0xC00: ten halfword values per slot. */
typedef struct {
    s16 value[10];
} SlotRow;
void Enemy18_SetStepTimer(ActorF2 *a);

s16 IdList_IndexOf(s32 id);

/* Sets how far up or down this machine's player points the gun (aimPitch: 0x2000 is 45 degrees up, -0x2000 45 degrees
   down; 0x10000 is a full turn). Runs every frame while the character readies or aims a weapon (Char_StepReadyWeapon,
   Char_ItemStepReady, Char_EndItemUse, func_00557680); the player sees the gun tilt toward an enemy or with the up and
   down buttons. In: o, the character; smooth, 1 to turn the gun gradually, 0 to set it at once. Out: nothing.
   Steps:
     1. NPCs and the other players' characters are left alone; an offline computer partner that is busy with its own
        task (single_actor_special_reason_or_slot_flag) aims level.
     2. While the use-item (fire) button is held, or for an offline partner, the gun turns gradually toward the aimed
        enemy: from the gun hand (model bone 11; a bone is one moving part of a character's skeleton) to the part of
        the enemy the game aims at (the bone the enemy keeps in byte unk551), 80 game units lower for an item whose
        info has flag 0x1000000 (which items have it is not known yet). It stays within 45 degrees up or down.
     3. Otherwise the up and down buttons set it. Gradually: toward 45 degrees up or down at about 6 degrees a frame
        (0x492), or back to level at 15 degrees a frame (0xAAA). At once: straight to 45 degrees up, down or level.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
    /* Step 2, aiming at an enemy: turn the gun gradually toward it, from bone 11 (the gun hand) to the enemy's aim
       bone. */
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
    /* Step 3: the up and down buttons tilt it, gradually or at once. */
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

/* Turns a distance (in game units) into a number from 10 up: 10 for up to 100 game units, then one more for each 10
   game units (40 at 400). Its one caller is File 2's Enemy_WaitForCharacterInView, so what the game uses the
   number for is not known yet.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s16 Distance_ToLevel(f32 d) {
    if (d <= 100.0f) {
        return 10;
    }
    return (s16)(0x1E - (s16)((400.0f - d) / 10.0f)) + 10;
}

/* File 2's copy of EnemySet_RunScenarioOp (player_4.c holds File 1's): runs the scenario's own code for a room mark in
   state 3 (an NPC or an enemy set, a group of monsters the room places, that the scenario moves itself). Five File 2
   scenarios have such code: End of the Road, Underbelly, Desperate Times, Flashback and Wild Things. In: room, the
   enemy set or NPC record; mark, its mark; a, the mark's operation; b, 0 to start the work and 1 to move it on one
   frame. Out: what that code answers, or 0 for the other scenarios. Runs online for marks no player's machine owns,
   from player_4.c's mark updates (EnemySetMark_InitTimers, EnemySetMark_UpdateRoute, NpcMark_InitTimers and
   NpcMark_UpdateRoute).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 EnemySet_RunScenarioOp(void *room, void *mark, u8 a, s32 b) {
    s32 result = 0;

    switch (gOptions.scenario) {
    case SCENARIO_END_OF_THE_ROAD:
        result = EnemySet_RunEndOfTheRoadOp(room, mark, a, b);
        break;
    case SCENARIO_UNDERBELLY:
        result = run_underbelly_enemy_set_operation(room, mark, a, b);
        break;
    case SCENARIO_DESPERATE_TIMES:
        result = run_desperate_times_enemy_set_operation(room, mark, a, b);
        break;
    case SCENARIO_FLASHBACK:
        result = EnemySet_RunFlashbackOp(room, mark, a, b);
        break;
    case SCENARIO_WILD_THINGS:
        result = func_006F2740(room, mark, a, b);
        break;
    }
    return result;
}

/* One frame of action 1 (its normal moves) for File 2's enemy type 35 (caprado's notes call it ivy, a plant monster;
   not proven). It notes how near the players are and how much it wants each (Enemy_UpdatePlayerInterest), shows the
   monster in full colour on the first frame of a step, runs the step's own function (from the monster's step list,
   D_00249750) and bends model bone 3 (one moving part of its body) a little further down (Enemy_TiltBone), so it
   droops while it moves. Runs every frame from the monster's action table (entry 1 of its action list).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* One frame of action 2 for the same monster (enemy type 35): shows it in full colour on the first frame of a step,
   runs the step's own function (from its second step list, D_00249758) and bends model bone 3 a little back up
   (Enemy_TiltBone). What action 2 is in the game is not known yet. Runs every frame from the monster's action table
   (entry 2 of its action list).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Sets a monster's wait timer (timer1, in frames) when it starts a new move (Enemy_SetAction): 0, except at the start
   of action 4 (its "dead" action), where the wait is picked by the game's difficulty (Enemy_RollWaitByDifficulty). How
   long the wait is, and what it holds back, is in that function.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_InitDifficultyTimer(Thing *t) {
    t->timer1 = 0;
    if (t->act[0] == 4 && t->act[1] == 0) {
        t->timer1 = Enemy_RollWaitByDifficulty(t, t->unkC2A);
    }
}

/* Makes a monster go after the character it last noticed (the one its sight check kept, at 0xB3C), when that is a
   player (kind 0) or another monster (kind 1): the monster takes it as its target and it answers 1. Otherwise it
   clears the "noticed" byte (0xB36), so it stops noticing, and answers 0. Runs in the attack steps of many monsters
   (zombies, the Gamma Hunter, the scissortail, lickers, severed arms and others) as they choose whom to attack.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* A charge of a File 2 monster not identified yet (one that charges, strikes and falls; its sounds pick Wild Things'
   room 0xC, so it is likely one of that scenario's animals): step 4 of its attack list (D_0071C450). It runs straight
   ahead with its charging animation (animation 0xA of its set) and two sounds (0x33 and 0x34 of its sound bank), with
   its hitting part switched off (bit 1 of parts[33]). Each frame it checks: when something blocks the way 450 game
   units ahead, or it is past 4000 game units along the room's depth (z), the hitting part comes back on, story flag
   0x2C is set and it goes to action 1, step 0xD. Runs every frame while the step lasts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_RunDash(Thing *t) {
    u8 anim;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 0.0f, 0xA);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->parts[33] &= 0xFE; /* its hitting part off while it runs */
        Sound_StartFromBank(t, 0x33, 1);
        Sound_StartFromBank(t, 0x34, 1);
        request_spatial_actor_sound_bank12(t, 0x33, 0);
        return;
    case 1:
        if (Enemy32_CheckWallAhead((ActorF2 *)t, 450.0f) != 0 || !(t->pos[2] <= 4000.0f)) {
            t->parts[33] |= 1;
            PlayerFlag_Put(0x2C, 1, 0);
            Actor_SetAction(t, 1, 0xD);
        }
        anim = t->speedRow;
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[anim * 3]);
        return;
    }
}

/* A strike of the same monster: step 6 of its attack list. It plays its striking animation (animation 0xE of its set)
   with two sounds (0x35 and 0x49), its hitting part off. When its blow lands (bit 1 of parts[39]) the hitting part
   comes back on and it goes to action 1, step 0xF if the animation was still before its 60th frame, else step 0x10.
   When the animation ends without a hit it chooses its next move (Enemy32_ChooseNextAction). Runs every
   frame while the step lasts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_RunStrike(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->parts[33] &= 0xFE; /* hitting part off */
        Actor_ChangeMotionSlow(t, 0.0f, 0xE);
        Sound_StartFromBank(t, 0x35, 1);
        Sound_StartFromBank(t, 0x49, 1);
        t->parts[39] = 0; /* no hit landed yet */
        return;
    case 1:
        /* the animation ended: hitting part on, choose the next move */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->parts[33] |= 1;
            Enemy32_ChooseNextAction(t);
            return;
        }
        /* the blow landed: hitting part on, and on to step 0xF or 0x10 by how far the animation got */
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

/* The same monster's death: its health goes to 0, it plays its falling animation (animation 0x17 of its set) and stays
   down, and its enemy set (the group the room placed it in) is marked dead so it does not come back. Outside room 27
   (0x1B), and unless bit 0x100000 of the story-flag word D_0048FFF4 is set, it also sets story flag 0x34 (what that
   flag opens is not known yet). Piece 5 starts the fall again without the flag (what sends it there is not known
   yet). Runs every frame while the monster is dying.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
        /* its lying-down shadow, and a weight of 100 (how hard it is for others to push it) */
        t->shadowDef = D_0071E3D0[0];
        t->weight = 0x64;
        gEnemySets[t->set].dead = 1;
        return;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        return;
    case 5:
        t->act[2] = 1;
        Actor_ChangeMotionSlow(t, 0.0f, 0x17);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* the same lying-down shadow and weight */
        t->shadowDef = D_0071E3D0[0];
        t->weight = 0x64;
        return;
    }
}

/* Changes a character's health: mode 0 takes delta off (a negative delta heals) and answers 1 when the health reaches
   0; mode 1 adds delta. Health never goes past the character's maximum. When game rule bit 8 is on (one of the
   options of the game's rules, gRuleBits; which one is not known yet) any heal counts three quarters. With status bit
   0x10000000 mode 0 changes nothing at all, heals included (what sets that bit is not known yet). Runs when a
   character is hurt or healed on the machine that runs it (Char_ChangeHealthIfOurs in player_7.c); the player sees the
   health change on the status screen.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the 0.75 is kept in its own variable.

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

/* Adds to (mode 0) or takes off (mode 1) our player's virus gauge, the one that kills the character when it fills (up
   to its character's maximum, gVirusMax). NPCs and the other players' characters are left alone. Runs when a hit
   lands that carries the virus (Char_TakePendingHit); the player sees the virus percentage go up.
   Adding: nothing happens while one of the three virus holds is on (things that stop the gauge for a while), with
   flag 0x1000 or with status bit 0x10000000 (what those two are is not known yet). It records the percentages the
   gauge passes (Virus_SendThresholdMessages). Once the gauge is past a set percentage (D_00239DC8) it is set to the
   level actor_gauge_threshold gives for 100 percent. It answers 1 when the gauge is full, and the first time it fills
   on this machine it records play-log event 0x24 (the virus full). Taking off stops at 0.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) one use of the amount goes through Identity_U16
   and the other cuts it to 16 bits by hand.

   Games: File 2 only.
   Versions: Japanese. */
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
        /* past the set percentage: the gauge jumps to the level for 100 percent */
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

/* File 2's copy of Player_SetStickButtons (player.c holds File 1's): turns the analogue stick into the game's walking
   controls (forward, back, left, right and run), so pushing the stick works like the direction buttons. Runs once a
   frame for each player character; you see the character walk the way the stick points. In: o, the character. Out:
   nothing (its controls for this frame are set again).
   Steps:
     1. During a scripted reaction (unkBD0) or while the game holds the controls (D_0048C01D), the controls are
        cleared.
     2. The stick barely pushed (under 16 of 255): the "stick in use" status (bit 0x800000) goes off and nothing else
        changes, except that with the free-turn status (bit 0x20) and back held, off deep water (floor kind 3), back
        becomes a turn to the left or right instead.
     3. In some moves the stick is read as plain forward, back, left or right by its own angle: aiming (motion kind
        0x80, except in step 0x32), being held by an enemy (0xB0), the sideways stance (0x27), kinds 0x1A and 0x31, and
        Mark's kind 0x41.
     4. Otherwise the stick's angle is turned into a direction in the room, using the camera, and compared with the
        way the character faces. Straight ahead is forward; a little to either side is forward with a turn; behind is a
        turn round while walking, or backing away when an enemy is within 300 game units (320 in motion kind 2) and run
        is not held. Computer partners, and the free-turn status off deep water, always turn round.
     5. After a camera cut the stick keeps its old direction while it stays within about 10 degrees (0x71C of the full
        turn 0x10000) of where it was, so the character does not swing round when the view changes.
   How the games differ: File 2 waits out deep water (floor kind 3) for the free turn; it reads the computer-partner
   flag from isNpc; it finds the nearest enemy with its own search (Char_FindEnemyInView); after a camera cut it turns
   the kept heading (stickHeading) with the stick, and in action 2, step 0x32 it leaves the heading alone.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
    /* Step 1: controls held by a script */
    if (o->unkBD0 || D_0048C01D[0]) {
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    if (is_locally_controlled_actor(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    /* Step 2: the stick barely pushed */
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
    /* Step 3: moves that read the stick by its own angle; motion kinds 0x15 and 0x16 (0x16: carrying a partner on
       the shoulder) always walk */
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
    /* Step 5, part 1: just after a camera cut, keep the stick's old direction */
    if (D_003AEF54[0] && !o->isNpc) {
        if (o->keepDirection) {
            o->stickHeading += (s16)((o->ctrl.rangle & 0xFFF0) - (o->cutStick & 0xFFF0));
        }
        o->keepDirection = 1;
        o->cutStick = o->ctrl.rangle;
    }
    D_003AEF54[0] = 0;
    /* Step 4: the stick's direction in the room (by the camera), against the way the character faces; then which of
       five slices round the character it falls in (0 straight ahead to 4 behind) */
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
    /* Step 5, part 2: still within about 10 degrees of the stick's direction at the cut: keep going the same way */
    if (o->keepDirection) {
        if ((u16)(o->cutStick - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->motionKind == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    /* The slice gives the controls: forward, forward with a turn, or (behind) a turn round or a step back */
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
        /* an enemy close in view: back away from it instead of turning round, unless run is held */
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

/* Sets off the room's trigger zones (marked areas of the room floor, such as a door or an item spot, that run their own
   code when a character reaches them) that the character touches, at one of four places, by `what`: 0 where it
   stands, within 50 game units around it; 1 in front, 46 game units plus its own size away (53 plus its size for touch
   kind 6), within 50 around that point; 2 the point 46 game units in front, for the room's exit areas (which zone it
   is in, by dispatch_first_proxy_outside_polygon); 3 just in front, its own size away, within 60 around that point.
   `kind` says what kind of touch it is (passed on to Zone_Trigger). Runs when a character presses the action button
   or uses an item (item_actions_4.c, player_zone_actions_f2.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Runs once a frame after a character has moved: pushes it out of the walls (noting in lastMove how far it really
   moved), puts it on the floor, and hides its shadow on floor kinds 2 and 3 (kind 3 is deep water: the character
   sinks to 160 game units under the water line). On those floors it sinks half the way each frame, or all of it at
   once with flag 0x80 (what sets that flag is not known yet). Last, Pos_AdjustForFloorBand may move it once more, to
   keep it inside the floor's height band. Skipped for characters outside our room, unless a message plays.
   Runs once a frame for every player and NPC (not_sorted_yet_f2.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
    /* Push it out of the walls. Unless this frame's move flags have bit 1 (walls do not stop it), note how far it
       really moved (lastMove). */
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
    /* Put it on the floor, unless this frame's move flags have bit 2 (it keeps its height). In motion kind 0x14 (a
       scripted motion, Char_StepScriptedMotion) only the floor under model bone 2 (its hips) is noted. */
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
            Coll_GetFloorSubKind(b[2]->world[3], &o->floorSubKind, 0xFF);
            o->floorId = RoomSound_FindAtPoint(b[2]->world[3]);
        }
    } else {
        if ((o->status & 0x1000000) && (o->status & 0x400) && o->pos[1] < o->floorY) {
            o->pos[1] = o->floorY;
        }
    }
    /* No shadow on floor kinds 2 and 3. */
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
    /* Last: keep it inside the floor's height band (Pos_AdjustForFloorBand). */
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

/* Answers 1 when the floor 30 game units ahead of the character (behind it when its animation moves it backwards),
   looked at from 50 game units up, is of floor kind 1 (a slope, as its callers use it) and within 50 game units of
   the character's height; else 0xFF (255, "no"). `out` gets the point looked at. Runs as a character walks, so the
   walking steps can pick the slope animation (Char_StartWalkMotion and five steps of File 2's walking code).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Sends a File 2 monster after its target. It keeps its current action and step (to come back to them later), then
   checks how much it wants that target: its interest in it (a number per target, kept in the table at 0xC00 of the
   monster; row unkC42). Under 250 it picks a new move instead
   (Enemy_PickNextAction). Otherwise it runs the "go after" move of its own kind (from the list D_00720248; the
   monster's byte unk5 picks the entry). Runs at the end of many of a monster's steps (player_9_f2.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
        /* match: (kept this way to rebuild the original exactly) the table is reached by its place in the monster,
           not by name, or the compiler orders the sum the other way. */
        if (((SlotRow *)((u8 *)a + 0xC00))[slot].value[a->targetIndex] < 0xFA) {
            Enemy_PickNextAction(a);
            return;
        }
        table.fn[a->unk5](a, target, slot);
        Enemy18_SetStepTimer(a);
        a->unkC54 = 1;
    }
}

/* Starts an effect (a short-lived picture such as a spark or a splash) from loaded effect resource number `id`, with
   its model and size set fresh. Out: the effect, or nothing (NULL, an empty pointer) when that resource is not loaded
   or no effect slot is free. Its one caller,
   Effect_StartFromTable, starts effects listed in a table.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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
