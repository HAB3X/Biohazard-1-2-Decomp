/* FILE 2 ONLY | game > scripts > scripts_12_f2.c */
/* File 2's room script ifs and ops (instructions of the small program each room carries to run its events): a coin
   toss, random flags, room objects, players, reactions, items and partners; plus Thanatos and other enemy steps,
   the code entry screen's digits and an effect job placed here. Each op gets the numbers after its code (args[0],
   args[1] ...) and answers 0 to go on, or 2 when an if failed and it jumped.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "script.h"
#include "actor_f2.h"
#include "ver.h"
#include "options.h"
#include "talkcond.h"
#include "effect.h"
#include "zone.h"
#include "vu0.h"
#include "enemy.h"
#include "motionm.h"
#include "thanatos.h"
#include "script_range_step.h"
#include "game_items_inventory_decls.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "shared_types.h"
#include "actor_step.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "menus_in_game_decls.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/scenario.h"

extern s8 D_397B20[][4];    /* per id: [3] its room object, -1 for none */
extern RoomObjRec gRoomObjects[];

typedef struct {
    s32 packed; /* 0x00: a base flag in the low byte and a random span in the high byte */
    s32 want; /* 0x04 */
} FlagRandOp;
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
extern u8 D_47C804[];
extern u8 D_47C805[];
extern u8 D_47C806[];
void Char_ConsumeItemById(DrawObjFull *player, u16 item);

s32 Enemy_PickTarget(Thing *t, s32 a);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_RecoverFromHit(Thing *t);
void Thanatos_PickActionFromTable();

extern void (*D_0074DA90[])(Thing *);
extern void (*D_0074C878[])(Thing *);

void *EnemySet_FindRouteList(void *rec);
void EnemySet_AdvanceRouteCursor(void *rec, void *seq);
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);
s32 Char_StartDoorOrPose(s32 mode, s32 id, Thing *t);
extern Thing *D_0023C028;
void Thanatos_ChooseNext(Thing *t);
void Enemy_ForgetTargets(Thing *t);

s32 Enemy_IsInBusyAction();

extern s16 D_0024B2A4;
extern u8 D_0024B29C;
extern u8 D_0074DB10[][4];

s32 func_006D4380(Thing *t);
s8 func_006DE4B0(Thing *t);

s32 func_006DE5A0(Thing *t);

/* The code menu's work: which digit is selected, and the digits. */

extern u8 D_24A388[2];
extern u8 D_24A38C[2];

/* An effect job: the values it was started with are the words from 0x60; 0x68 and 0x100 are read by one handler
   each. */
typedef struct {
    u8 pad00[0x60];
    s32 w[6]; /* 0x60 */
} EffectJob;
extern Vec3 D_0074E0C0;
void Job_Clear(void *j);
void f2_func_005521B0(s32 a, f32 *m, Vec3 *pos, s32 id);

/* Room script op 0x05, an if on a coin toss (args[0] picks which of the game's random-number series it draws from):
   passes on heads (1) when args[1] is not 0, on
   tails when args[1] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads
   on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfCoinToss(s32 *args) {
    s32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if ((random_number(n) & 1) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (random_number(n) & 1) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x49, an if on one flag, picked at random, of the bank of 128 once-only flags (the flags zones and
   story items use so they happen only once). args[0] holds two numbers: its lowest 8 bits are the first flag of a
   run, and its top 8 bits say how far past it the random pick may go (a random number is cut down to those bits and
   added). Passes when the picked flag is set and args[1] is not 0, or clear and args[1] is 0. When the test fails it
   skips to the matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfRandomFlag(FlagRandOp *op) {
    s32 packed;
    s32 roll;
    s32 want;
    u32 flag;

    packed = op->packed;
    roll = random_number(0) & 0xFFFF;
    want = op->want;
    flag = (packed & 0xFF) + (((u32)(packed & 0xFF000000) >> 24) & roll);
    gScript.ifDepth[(u8)gScript.cur]++;
    if (want != 0) {
        if (!(D_0048AE10[flag >> 3] & (1 << (flag & 7)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else if (D_0048AE10[flag >> 3] & (1 << (flag & 7))) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Room script op 0xC2, an if: passes when room object args[0] (a moving piece of the room, such as a door or a lift;
   a fixed table turns the script's number into the object) exists, is in state args[1] and is not moving. When the
   test fails it skips to the matching else or endif and returns 2 (the script reads on from there); when it passes
   it returns 0.
   Name: worked out from what it does. "Room part" in the name stands for this room object.
   How the games differ: File 1's op 0xC2 is script_op_condition_mapped_resource_type.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfRoomPart(s8 *args) {
    s32 x;
    s32 a = args[0];
    s8 k = args[4];

    gScript.ifDepth[(u8)gScript.cur]++;
    x = D_397B20[a][3];
    if (x < 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (k != gRoomObjects[x].unk2 || (gRoomObjects[x].flags & 2)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Room script op 0xC3, an if on room object args[0] (a moving piece of the room): with args[1] not 0 it passes when
   the object exists; with 0 it passes when it does not exist or is moving. When the test fails it skips to the
   matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does. "Grid" in the name: room objects sit on the room's floor grid.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_IfGridPresent(s8 *args) {
    s32 x;
    s32 a = args[0];
    u8 v = args[4];

    gScript.ifDepth[(u8)gScript.cur]++;
    x = D_397B20[a][3];
    if (v != 0) {
        if ((s8)x < 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((s8)x >= 0 && !(gRoomObjects[(s8)x].flags & 2)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xEA, an if: passes when some player plays character args[0] and args[1] is 1, or none does and
   args[1] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on from
   there); when it passes it returns 0.
   Name: worked out from what it does.
   How the games differ: File 1's copy is in scripts.c.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfKindInGame(u8 *args) {
    u8 kind = args[0];
    u32 i;
    u8 want = args[4];
    u8 found = 0;

    gScript.ifDepth[(u8)gScript.cur]++;
    for (i = 0; i < gCharacterCount; i++) {
        if (kind == gPlayers[i].character) {
            found = 1;
            break;
        }
    }
    if ((want == 1 && found == 0) || (want == 0 && found == 1)) {
        Script_SkipFalseIf();
        return 2;
    }
    return 0;
}

/* Room script op 0x109: our character plays reaction args[0] (a short action, by its number), with args[1] as the
   number that goes with it. Which reactions the scripts use is not known yet. Returns 0 (the script goes on). You
   see your character act.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_00671D60(s32 *args) {
    s32 owner = args[0];
    s32 off = gGamePlayerNo[0] * 0x1100;

    D_47C804[off] = 1;
    D_47C805[off] = owner;
    *(s16 *)&D_47C806[off] = args[1];
    return 0;
}

/* Room script op 0x152, an if: with args[0] not 0 it passes when no player is out of the game ("all players in");
   with 0 it passes when at least one is. When the test fails it skips to the matching else or endif and returns 2
   (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfAllPlayersIn(s32 *op) {
    s32 i;
    s32 any;

    any = *op;
    gScript.ifDepth[(u8)gScript.cur]++;
    if (any != 0) {
        for (i = 0; i < (s32)gCharacterCount; i++) {
            if (Char_IsOutOfGame((ActorF2 *)&gPlayers[i], 0) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
        return 0;
    }
    for (i = 0; i < (s32)gCharacterCount; i++) {
        if (Char_IsOutOfGame((ActorF2 *)&gPlayers[i], 0) != 0) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Room script op 0x155, an if: passes when our character is character args[0] and args[1] is not 0, or is not and
   args[1] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on from
   there); when it passes it returns 0.
   Name: worked out from what it does.
   How the games differ: File 1's copy is in scripts.c.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfOurKind(u32 *args) {
    u8 kind = *(u8 *)&args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (kind != gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (kind == gPlayers[gGame.playerNo].character) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x159, an if: passes when our character is dead (status mark 0x20) and args[0] is not 0, or is not
   and args[0] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script reads on
   from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_IfPlayerStatus20(s32 *args) {
    s32 v = args[0];

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        if (!(gPlayers[gGame.playerNo].status & 0x20)) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (gPlayers[gGame.playerNo].status & 0x20) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x178, an if: passes when at least one item with id args[1] lies in room args[0] and args[2] is not 0,
   or none does and args[2] is 0. When the test fails it skips to the matching else or endif and returns 2 (the script
   reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_IfItemInRoom(u8 *args) {
    u8 room = args[0];
    u16 id = *(u16 *)(args + 4);
    s32 v = *(s32 *)(args + 8);
    s8 n;

    gScript.ifDepth[(u8)gScript.cur]++;
    n = RoomItem_CountInRoom(room, id);
    if (v != 0) {
        if (n <= 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (n > 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0x179: takes item args[1] from player args[0] (4 is ours), as if used up. Returns 0 (the script goes
   on).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_RemoveItemFromPlayer(s32 *args) {
    s32 who = args[0];
    s32 item = args[1];

    if (who == 4) {
        who = gGamePlayerNo[0];
    }
    Char_ConsumeItemById(&gPlayers[who], (u16)item);
    return 0;
}

/* File 2's Thanatos while he wanders: once his own step number (act[2]) is past its start (not 255 or 0), and a mark
   of his is clear (what that mark stands for is not known yet), he looks for a target up to 250 (0xFA) game units
   away; when he finds one he goes on to Thanatos_PickSpottedAction. Otherwise he runs this frame's wander sub-step
   (from his list of wander steps, by act[1]) and, outside the Showdown scenarios (1 to 3), the game sets player flag
   0x50 (what it does is not known yet). Runs every frame while he wanders: you see him roam until he spots you.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_StepMain(Thing *t) {
    if (t->act[2] != 0xFF && t->act[2] != 0 && t->unkD65 == 0 && Enemy_PickTarget(t, 0xFA)) {
        Thanatos_PickSpottedAction(t);
        return;
    }
    t->parts[33] |= 1;
    D_0074C878[t->act[1]](t);
    if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* As Thanatos goes through a door (Thanatos_OpenAndCrossDoor), moves his enemy set (the game's record of where he
   is) on to the next room of its route, picks a route point in the next room (a point it does not then use), and
   moves the set through door link b, telling the other players (with event 0x23 and a random number 0 to 7).
   You may later see him come through a door elsewhere.
   Games: File 2 only.
   Versions: Japanese. */
void func_006D35A0(Thing *t, s8 a, void *b) {
    void *seq;
    Vec3 pt;

    seq = EnemySet_FindRouteList(&gEnemySets[t->set]);
    if (seq != NULL) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[t->set], seq);
    }
    Enemy_PickRoutePoint(&pt, a, (s8)t->room);
    EnemySet_MoveThroughLinkAndTell(t, b, 0x23,
        (s16)(random_number(1) & 7));
}

/* Places Thanatos as he breaks through a door into one of four rooms (81, 83, 86 and 91; 0x51, 0x53, 0x56 and 0x5B)
   at a fixed position and heading for that room. In rooms 83 and 91 the spot depends on an event flag. Answers 0 for
   the room's usual spot, 1 for the other spot of rooms 83 and 91 (their flag not set yet); in any other room it
   starts the door or pose for door id (Char_StartDoorOrPose) and answers 2. Positions are in game units; -0x8000 is
   a half turn (0x10000 a full turn). Runs from both games' door breakthrough steps: you see him burst in.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Thanatos_PlaceAtRoomEntry(Thing *t, u8 id) {
    switch (t->room) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (gWorldState.flagBanks[6][1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (gWorldState.flagBanks[6][3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        Char_StartDoorOrPose(2, (u8)(id - 0x10), t);
        return 2;
    }
}

/* Thanatos waits 3 seconds, then chooses what to do next (Thanatos_ChooseNext) and forgets his targets. The wait is
   0xB4 (180) sixtieths of a second divided by gFrameStep: 90 frames at 30 a second in normal play. Outside the
   Showdown scenarios (1 to 3) it keeps player flag 0x50 set (what that flag does is not known yet). Runs every frame
   while he waits: you see him stand, still moving his body.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_WaitThenChooseNext(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer0 = 0xB4 / gFrameStep;
        break;
    case 1:
        if (--t->timer0 <= 0) {
            Thanatos_ChooseNext(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* When the enemy's saved action is one it slides back for (Enemy_IsInBusyAction: 1, 5 or 6), measures the way from
   the enemy to its saved place and the turn back to its saved heading. Returns 1 when the place is within 500 game
   units; it also notes which walk motion to slide back with (0 within 200 units, 1 beyond: Enemy_StepReturnToPost
   then plays motion 3 or 4). Else 0. One of the enemy pose checks (gEnemyPoseChecks): it decides whether he slides
   back to his post.
   Enemy_IsInBusyAction is called with no value written here, but the machine still holds this enemy in the place the
   first value goes, so it tests this same enemy (the original does the same).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_CheckNearSavedPoint(ActorF2 *a) {
    f32 len;

    if (Enemy_IsInBusyAction() != 0) {
        Vec3_Sub(a->unkCC8, a->unkCBC, a->pos);
        len = flvecCalcLength(a->unkCC8);
        a->unkCD8 = a->unkCD6 - a->rot[1];
        if (!(len < 500.0f)) {
            return 0;
        }
        if (len <= 200.0f) {
            a->unkCE2 = 0;
        } else {
            a->unkCE2 = 1;
        }
        return 1;
    }
    return 0;
}

/* Room script op 0x1A5 (421, found only in the per-player table used in single play): for each computer-controlled
   partner sets one of its settings to 1 when args[0] is 1, else to 0. What that setting changes in the partner is not
   known yet. Returns 0 (the script goes on).
   Name: worked out from what it does (its number is the setting's place in the partner's record).
   Games: File 2 only.
   Versions: Japanese. */
s32 Script_SetPlayerFlag1050(s32 *args) {
    ActorF2 *row;
    s32 i;
    s32 mode = args[0];

    for (i = 0; i < 8; i++) {
        row = (ActorF2 *)&gPlayers[i];
        if (row->active != 0 && row->unkBB4 != 0) {
            if (mode != 1) {
                row->unk1050 = 0;
            } else {
                row->unk1050 = 1;
            }
        }
    }
    return 0;
}

/* Room script op 0x1A9 (425, found only in the per-player table used in single play): takes computer-controlled
   partner args[0] out of the game: it sets five of its status marks (0x1F0: marks 0x10 to 0x100, among them dying
   and dead), drops what it holds, and stops it being in play or drawn. Nothing happens for a character a person plays.
   Returns 0. You see the partner vanish, leaving its items.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Scr_RemovePartner(u32 *args) {
    DrawObjFull *p = &gPlayers[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->status |= 0x1F0;
    Char_DropHeldItems(p, 0); /* drop what it holds */
    p->active = 0;
    p->visible = 0; /* not drawn */
    return 0;
}

/* Waits out the enemy's second timer (frames, counting down by 1 each frame at 30 a second) in its current motion,
   then runs Enemy_RecoverFromHit. Runs every frame while it waits; nothing can hit it meanwhile.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepWaitThenAct(Thing *t) {
    t->moveFlags = 0xB;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->act[3] = 0;
            FIELD(t, u8, 0xC48) = 0;
            Enemy_RecoverFromHit(t);
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* The room script Thanatos's version of Thanatos_StepMain: once his own step number (act[2]) is past its start, and
   a mark of his is clear (not known yet), he looks for a target up to 250 game units away and, on finding one, goes
   on to his spotted step (Thanatos_PickActionFromTable). Otherwise it sets one of his contact marks and runs this
   frame's sub-step (from his list of steps, by act[1]). Runs every frame while he is in this action.
   Games: File 2 only.
   Versions: Japanese. */
void func_006DB4C0(Thing *t) {
    if (t->act[2] != 0xFF && t->act[2] != 0 && t->unkD65 == 0 && Enemy_PickTarget(t, 0xFA)) {
        Thanatos_PickActionFromTable(t);
        return;
    }
    t->parts[33] |= 1;
    D_0074DA90[t->act[1]](t);
}

/* File 2's copy of the room script Thanatos's hit-reaction step (File 1's func_006D1360, scripts_12_f1.c, has the same
   steps). Its own step number (act[2]) runs: 255 (0xFF) or 0 to start, 1, 2, 3. To start, it picks by the motion now
   playing: when that is one particular motion (the first of a small fixed list), it plays motion 5 first (blended
   over 5 motion frames), then motion 25 or 26 (0x19 or 0x1A, by the action's sub-number: 0 picks 25); otherwise it
   plays 25 or 26 at once (blended over 10 frames). While that plays, it notes when the target comes into his view
   (within 0x1554 of his heading, about 30 degrees; 0x10000 is a full turn) by setting his first timer to -1. When the
   motion ends it hands over to Enemy_RecoverFromHit. Starting from 255 also tells the other players (message 0x3C).
   Runs every frame while he is in this action: you see him reel from the hit.
   Games: File 2 only.
   Versions: Japanese. */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (D_0070951C[0] != ((ActorF2 *)t)->unk1F2) {
            Enemy_StartMotionForSet(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
            ((ActorF2 *)t)->contactFlags |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (D_0070951C[0] != ((ActorF2 *)t)->unk1F2) {
            Enemy_StartMotionForSet(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
            break;
        }
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
        ((ActorF2 *)t)->contactFlags |= 1;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            Enemy_StartMotionForSet(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        if (Enemy_IsInView(&t->actor, D_0023C028->pos, 0x1554)) {
            t->act[2] = 2;
            ((ActorF2 *)t)->timer0 = -1;
        }
    /* Step 2 runs on into step 3 (no break): it keeps playing the animation. */
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

/* Starts motion 5 (a reaction motion, by its number; blended over 5 motion frames) on the room script's Thanatos and
   plays it to its end, then hands over to Enemy_RecoverFromHit. Starting from 255 (0xFF) also tells the other players
   (message 0x43). Runs every frame while he is in this action.
   Games: File 2 only.
   Versions: Japanese. */
void func_006DCF50(Thing *t) {
    switch (t->act[2]) {
    default:
        return;
    case 0xFF:
        t->tellOthers = 0x43;
    /* A fresh start (0xFF) runs on into step 0 (no break). */
    case 0:
        t->act[2] = 1;
        t->parts[33] |= 1;
        Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
        Actor_ClearTrackRestartMarks(t);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

/* Picks a new action (four numbers) for the room script's Thanatos from a random row (0 to 15) of a fixed table, and
   starts its wait, unless another player's game runs him (func_006D4380 then sends him to wait). It also asks
   func_006DE4B0 (whether a player is behind him) and does not use the answer. The wait is one of four from a small
   fixed table, in 60ths of a second, divided by gFrameStep (2 in normal play), so it counts down at 30 a second.
   Runs when he recovers from a hit (Enemy_RecoverFromHit): you see him choose his next move.
   Games: File 2 only.
   Versions: Japanese. */
void func_006DDFB0(Thing *t) {
    s32 i;

    if (func_006D4380(t) == 0) {
        func_006DE4B0(t);
        D_0024B29C = random_number(1) & 0xF;
        /* match: (kept this way to rebuild the original exactly) the loop number is copied as it is tested, as the
           original does. */
        for (D_0024B2A4 = 0; (i = D_0024B2A4) < 4; D_0024B2A4++) {
            t->act[i] = D_0074DB10[D_0024B29C][i];
        }
        t->act[2] = 0xFF;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
    }
}

/* When another player's game runs this enemy (online, each enemy is run by one player's PlayStation and the others
   copy it), sends it to action 5 (waiting) with a random wait (60ths of a second, divided by gFrameStep); returns 1
   when it did, else 0. The room script Thanatos's pick steps ask it first.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4380(Thing *t) {
    if ((u8)func_006DE5A0(t) == 0) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023B3D0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* The animation events of Thanatos variants other than 0 (enemy type 43, Thanatos's type number;
   Thanatos_PlayMotionEvents hands them here): the
   sounds and attacks tied to frames of each animation. In: t, Thanatos; speed, how fast its animation plays. Out:
   nothing. Runs every frame its animation plays.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1 has its own copy in scripts_2.c.
   Games: File 2 only.
   Versions: Japanese. */
void MotionActor_PlayFrameSounds(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0xD2:
        Enemy_PlayVariedSoundAtFrame(0x38, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x60, t, 0, 1, speed);
        break;
    case 0xD3:
        Enemy_PlayVariedSoundAtFrame(0x18, t, 0, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2A, t, 0, 1, speed);
        break;
    case 0xCB:
        Enemy_SetAttackAtFrame(0x14, t, 0, 0x6E, speed);
        Enemy_PlayVariedSoundAtFrame(0x16, t, 7, 0, speed);
        break;
    case 0x136:
        Enemy_PlayVariedSoundAtFrame(0x24, t, 3, 0, speed);
        Enemy_SetAttackAtFrame(0x3C, t, 0, 0x83, speed);
        break;
    case 0x137:
        Enemy_PlayVariedSoundAtFrame(0, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(8, t, 2, 0, speed);
        break;
    case 0x140:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        Enemy_SetAttackAtFrame(0x32, t, 0, 0x7A, speed);
        Enemy_SetAttackAtFrame(0x32, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x38, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x46, t, 0, 1, speed);
        Enemy_SetAttackAtFrame(0x48, t, 2, 0, speed);
        Enemy_SetAttackAtFrame(0x5E, t, 0, 0x7A, speed);
        Enemy_SetAttackAtFrame(0x5E, t, 0, 0x7E, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 8, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x70, t, 0, 1, speed);
        Enemy_SetAttackAtFrame(0x7C, t, 2, 0, speed);
        break;
    case 0x141:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x33, 1, speed);
        Enemy_PlayVariedSoundAtFrame(0x2E, t, 8, 0, speed);
        Enemy_SetAttackAtFrame(0x5E, t, 0, 0x7C, speed);
        Enemy_PlayVariedSoundAtFrame(0x6C, t, 0xC, 0, speed);
        break;
    case 0x190:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x191:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x192:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x193:
        Enemy_PlayVariedSoundAtFrame(0xA, t, 0x30, 1, speed);
        break;
    case 0x194:
        Enemy_PlayVariedSoundAtFrame(8, t, 0x30, 1, speed);
        break;
    case 0x195:
        Enemy_PlayVariedSoundAtFrame(4, t, 0x30, 1, speed);
        break;
    case 0x196:
        Enemy_PlayVariedSoundAtFrame(6, t, 0x30, 1, speed);
        break;
    case 0x199:
        Enemy_PlayVariedSoundAtFrame(0, t, 0x32, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0x4A, t, 5, 0, speed);
        Enemy_PlayVariedSoundAtFrame(0xFE, t, 4, 0, speed);
        break;
    }
}

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a picture of a character
   (a glyph) for each digit. Runs while the code entry screen (four digits to type in) shows, each time a digit
   changes (CodeInput_EditDigits).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CodeMenu_BuildEntries(CodeMenu *m) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;
    s16 v;

    tbl = D_0070E2A4[0];
    for (i = 0; i < 4; i++) {
        mark = 0x37;
        if (i == m->cursor) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        v = m->digit[i];
        if (v < 10) {
            base = (u16)(D_24A388[0] << 8) | D_24A388[1];
            g = base + (u8)v;
        } else {
            base = (u16)(D_24A38C[0] << 8) | D_24A38C[1];
            g = base + (u8)(v - 10);
        }
        /* match: (kept this way to rebuild the original exactly) each of the two stores cuts the sum to 16 bits
           again, as the original does. */
        e[0xA] = (u16)g >> 8;
        e[0xB] = (u16)g;
    }
}

/* A File 2 room job (one of its scenario jobs): starts effect 3 (a visual effect, by its number; which one is not
   known yet) at the position chosen by the job's first value, then ends the job. You see the effect appear.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EffectJob_SpawnAtPosition(EffectJob *job) {
    f32 m[16];
    Vec3 pos[1];

    pos[0] = D_0074E0C0;
    flmatInit(m);
    /* @bug: the copy holds one position, so any value but 0 reads past it. */
    f2_func_005521B0(0, m, &pos[job->w[0]], 3);
    Job_Clear(job);
}
