/* FILE 1 ONLY | game > scripts > scripts_12_f1.c */
/* File 1's copies of room script ops (instructions of the small program each room carries to run its events) on
   players, zones, counters, flags and items, plus four enemy steps placed here (a Thanatos's leaps among them).
   Each op gets the numbers after its code (args[0], args[1] ...) and answers 0 to go on, or 2 when an if failed and
   it jumped. File 2's copies are in scripts_f2.c and scripts_12_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "zone.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"
#include "game.h"
#include "script.h"
#include "message.h"
#include "job.h"
#include "effect.h"
#include "actor_steps_f2.h"
#include "caterpillar_init_f1.h"
#include "collection_f2.h"
#include "game_phases_decls.h"
#include "script_range_step.h"
#include "game_scripts_decls.h"
#include "shared_decls.h"
#include "neptune_shark.h"
#include "game_items_room_items_decls.h"
#include "scripts_12_f1_decls.h"

typedef struct {
    s8 v;
    u8 pad[3];
} ByteSlot4;

typedef struct {
    u32 flags;
    u8 pad[0x3C - 4];
} Flags3C;

typedef struct {
    s32 c[2];
} Pair;

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 pad3[0x24 - 3];
    s16 count;
} OwnedSlot;

typedef struct {
    u8 pad0[8];
    s16 max;
} InfoView;
extern ByteSlot4 D_003967B3[];
extern Flags3C D_00395744[];
extern Pair gSessionCounters[];
extern u8 D_0048C01E[];

void Zone_ResetKind5(Zone *z);
s32 Char_IsOutOfGame(DrawObjFull *o, s32 a);
OwnedSlot *ItemSlot_FindOwned(s16 id, u16 *who);
ItemInfo *ItemSlot_GetInfo(u8 item);
s32 Char_FindItemSlot(DrawObjFull *obj, u16 a, u8 who);
void Player_LeaveRoomTemporarily(DrawObjFull *p);
void bind_model_slot_to_pose(s32 slot, void *pose);
void SceneCurve_StepSlotMatrix(void *task);

extern Thing *D_0023C028;
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Enemy_RecoverFromHit(Thing *t);

/* Room script op 0x57: resets and switches on every kind 5 zone (a spot the player can check) with id args[0], and
   gives it three numbers: args[1] (its main value, the one ops 0x55 and 0x134 also set), args[2] and args[3] (two
   more; what all three hold for the player is not known yet). Nothing happens in a room with no zones. Returns 0 (the
   script goes on). You can now check that spot.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the two games keep args[2] at different places in the zone's record.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_restart_kind5_zone(u32 *args) {
    Zone *z;
    s32 id;
    u8 b;
    u16 w;
    u16 v;

    id = args[0];
    v = args[1];
    b = args[2];
    w = args[3];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk50 = v;
                FIELD(z, u8, 0x58) = b;
                FIELD(z, u16, 0x56) = w;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x60: unless our character is out of the game, sets two marks of the game's state that say they are
   away (two bytes; which code reads them is not known yet) and has them leave the room for a while
   (Player_LeaveRoomTemporarily), telling the others. Returns 0 (the script goes on). You see your character leave.
   Name: worked out from what it does (first given by a fan's label list). The name does not fit: it publishes no
   "terminal actor".
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_publish_terminal_actor(u32 *args) {
    if (Char_IsOutOfGame(&gPlayers[gGamePlayerNo[0]], 0) != 0) {
        return 0;
    }
    D_0048BF89[0] = 1;
    D_00389696[0] = 1;
    Player_LeaveRoomTemporarily(&gPlayers[gGamePlayerNo[0]]);
    return 0;
}

/* Room script op 0x64: sets every player's "form" number to args[0] (which version of the character's body and
   moves the game uses; what each number picks is not known yet). Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_all_actor_byte54d(u32 *args) {
    s32 i;
    u8 v = args[0];

    for (i = 0; i < gCharacterCount; i++) {
        gPlayers[i].form = v;
    }
    return 0;
}

/* Room script op 0x93: starts a task (a small job the game runs each frame) that moves one of the room script's
   models along a set path. args[0] picks the model from the script's list of models, args[2] picks the path from the
   script's list of paths, and args[1] and args[3] are two more numbers the task keeps (what they hold is not known
   yet). Returns 0 (the script goes on). You see a piece of the room move along its path.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_NewModelCallbackTask(u8 *args) {
    u8 *e;
    u8 *w;

    if ((e = create_callback_task(0,
        SceneCurve_StepSlotMatrix)) != NULL) {
        w = gOptions.script + 0x8000;
        e[6] = (*(u8 **)(w + 4))[args[0]];
        bind_model_slot_to_pose(e[6], e + 0x30);
        e[4] = *(s32 *)(args + 4);
        *(u8 **)(e + 0x24) = w + (*(s32 **)(w + 0x10))[args[8]];
        *(s16 *)(e + 0x10) = *(s32 *)(args + 0xC);
    }
    return 0;
}

/* Room script op 0xC3, an if on room object args[0] (a moving piece of the room; a fixed table turns the script's
   number into the object): with args[1] not 0 it passes when the object exists; with 0 it passes when it does not
   exist or is moving. When the test fails it skips to the matching else or endif and returns 2 (the script reads on
   from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list). The name says "item", but it tests a room
   object.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_if_mapped_item_present(u8 *args) {
    s8 k;
    s8 idx;
    u8 flag;

    idx = args[0];
    flag = args[4];
    gScriptIfDepth[D_0048BF51[0]]++;
    k = D_003967B3[idx].v;
    if (flag != 0) {
        if (k < 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else if (k >= 0) {
        if (!(D_00395744[k].flags & 2)) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xE9, an if on a use counter: one of two numbers the script sets (op 0xE8, in scripts_2.c) and
   counts down, for example how many times something may still happen; in single play each player has their own,
   online all share player 0's. With args[1] not 0 it passes while counter args[0] is above 0 and takes one off; with
   args[1] 0 it
   passes when the counter is 0, and a counter above 0 loses one and fails. When the test fails it skips to the matching
   else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_condition_use_counter(u32 *args) {
    s32 idx;
    s32 flag;
    s32 p;
    s32 *c;

    idx = args[0];
    flag = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    if (is_session_offline() == 1) {
        p = gGamePlayerNo[0];
    } else {
        p = 0;
    }
    if (flag != 0) {
        c = &gSessionCounters[p].c[idx];
        if (*c == 0) {
            Script_SkipFalseIf();
            return 2;
        }
        (*c)--;
    } else {
        c = &gSessionCounters[p].c[idx];
        if (*c != 0) {
            (*c)--;
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Room script op 0xED, an if on two flags of the same number args[0]: a scene flag (kept in the world state for this
   play-through) and the flag of that number in the world state's fourth group of flags (op 0x0C sets those). Why the
   scripts pair them is not known yet. With args[1] not 0 it passes when the scene flag is set and the other clear;
   with args[1] 0 it fails only when the scene flag is set and the other clear. When the test fails it skips to the
   matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_IfFlagPair(u32 *args) {
    u32 n;
    s32 v;
    u32 w;

    n = args[0];
    v = args[1];
    gScriptIfDepth[D_0048BF51[0]]++;
    if (v != 0) {
        if ((1 << (n & 0x1F)) & gWorldState.flags[n >> 5]) {
            w = gWorldState.flagBanks[3][n >> 5];
            if (w & (1 << (n & 0x1F))) {
                Script_SkipFalseIf();
                return 2;
            }
        } else {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((1 << (n & 0x1F)) & gWorldState.flags[n >> 5]) {
            w = gWorldState.flagBanks[3][n >> 5];
            if ((w & (1 << (n & 0x1F))) == 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
    }
    return 0;
}

/* Room script op 0x134: resets and switches on every kind 5 zone (a spot the player can check) with id args[0] and
   fills four of its values: args[3] its main value (the one op 0x57 also sets), args[4] a second value (the one op
   0x55 sets from its args[2]), args[1] and args[2] two more; it also clears one more value. Op 0x57 sets the main
   value and two others, so the two ops share only the main value. What each value holds for the player is not known
   yet. Returns 0 (the script goes on). You can now check that spot.
   Name: worked out from what it does.
   How the games differ: the two games keep args[4] (and the value cleared) at different places in the zone's record.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_RestartKind5ZoneFull(u32 *args) {
    Zone *z;
    s32 id;
    s32 x;
    u16 w;
    s16 h;
    s32 c;
    u16 t;

    id = args[0];
    x = args[1];
    t = args[2];
    w = args[3];
    h = args[4];
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    z = gZoneList;
    c = t;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                Zone_ResetKind5(z);
                z->on = 1;
                z->unk50 = w;
                z->unk6A = h;
                FIELD(z, s16, 0x6C) = 0;
                z->unk74 = x;
                FIELD(z, s32, 0x70) = c;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Room script op 0x152, an if: with args[0] not 0 it passes when no player is out of the game; with 0 it passes when at
   least one is (the name reads as the second case). When the test fails it skips to the matching else or endif and
   returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_if_any_player_out_of_game(s32 *args) {
    s32 i;
    s32 f;

    f = *args;
    gScriptIfDepth[D_0048BF51[0]]++;
    if (f != 0) {
        for (i = 0; i < gCharacterCount; i++) {
            if (Char_IsOutOfGame(&gPlayers[i], 0) != 0) {
                Script_SkipFalseIf();
                return 2;
            }
        }
        return 0;
    }
    for (i = 0; i < gCharacterCount; i++) {
        if (Char_IsOutOfGame(&gPlayers[i], 0) != 0) {
            return 0;
        }
    }
    Script_SkipFalseIf();
    return 2;
}

/* Room script op 0x153, an if on how many players are in room args[0]. With room -1 the count is all the players, which
   must be args[1]. Otherwise args[1] is the number wanted: 1 to 4 counts the players there in the game, 6 all of them;
   7 to 10 (6 added) counts those there out of the game instead; 5 is "at least one". The if passes when the count is
   right and args[2] is 1, or wrong and args[2] is 0. For example args[1] 2 asks "are exactly two players in the game
   in that room?", and 8 asks "are exactly two players there out of the game?". When the test fails it skips to the
   matching else or endif and returns 2 (the script reads on from there); when it passes it returns 0.
   Name: worked out from what it does.
   How the games differ: File 2's op 0x153 (Scr_IfPlayerCount) counts the players that have a given mark, not those in
   a room.
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_IfPlayerCountInRoom(u32 *args) {
    u32 room;
    s32 condition;
    u32 expected;
    u32 count;
    u32 i;
    s32 inGame;
    s32 outOfGame;
    DrawObjFull *p;
    s32 result;

    room = args[0];
    expected = args[1];
    condition = args[2];
    count = 0;
    inGame = 1;
    outOfGame = 0;
    gScriptIfDepth[D_0048BF51[0]]++;
    if (room == -1) {
        if (expected == gCharacterCount) {
            count = 1;
        }
    } else {
        if (expected > 6) {
            expected -= 6;
            inGame = 0;
            outOfGame = 1;
        }
        if (expected == 6) {
            expected = gCharacterCount;
        }
        for (i = 0; i < gCharacterCount; i++) {
            p = &gPlayers[i];
            if (room == p->room) {
                if ((u8)Char_IsOutOfGame(p, 0) == 0) {
                    count += inGame;
                } else {
                    count += outOfGame;
                }
            }
        }
        if (expected != 5) {
            if (expected != count) {
                count = 0;
            } else {
                count = 1;
            }
        }
    }
    result = 0;
    if ((condition == 1 && count == 0) || (condition == 0 && count != 0)) {
        Script_SkipFalseIf();
        result = 2;
    }
    return result;
}

/* Room script op 0x168: moves the first enemy set (a group of enemies placed together) whose flag is args[0] and group
   number args[1] to the point args[2], args[3], args[4] (game units), facing args[5] (0x10000 is a full turn).
   Returns 0 (the script goes on). The enemies of that set then appear there.
   Name: worked out from what it does (first given by a fan's label list). The "record transform" in the name is the
   enemy set's record and its place and turn.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_update_record_transform(u32 *args) {
    u16 w;
    s16 i;
    EnemySet *r;
    s32 x;
    u8 m;
    s32 y;
    u8 k;
    s32 z;

    x = args[2];
    y = args[3];
    z = args[4];
    w = args[5];
    k = args[0];
    m = args[1];
    r = gEnemySets;
    for (i = 0; i < D_0048C01E[0]; i++, r++) {
        if (r->flag == k) {
            if (r->groupNumber == m) {
                r->pos[0] = x;
                r->pos[1] = y;
                r->pos[2] = z;
                r->rot[1] = w;
                break;
            }
        }
    }
    return 0;
}

/* Room script op 0x170: sets how many are left of the carried item args[0] (such as bullets) to args[1], at most the
   item's full count. An item with item flag 0x40000 (what that flag marks is not known yet) and a count of 0 is taken
   away instead. In single play, item 31 (0x1F, the nail gun) is left alone when the first of the game's rule settings
   is on. Returns 0 (the script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2 skips the nail gun online too.
   Games: File 1 only.
   Versions: Japanese. */
s32 script_op_set_item_count_capped(u16 *args) {
    OwnedSlot *slot;
    u16 who;
    u16 id;
    s16 n;

    id = args[0];
    n = args[2];
    if (is_session_offline() == 1 && (gRuleBits[0] & 1) && id == 0x1F) {
        return 0;
    }
    slot = ItemSlot_FindOwned((s16)id, &who);
    if (slot != NULL) {
        if (slot->used != 0) {
            if (ItemSlot_GetInfo(slot->id)->max < n) {
                n = ItemSlot_GetInfo(slot->id)->max;
            }
            if (ItemSlot_TestFlags(slot->id, 0x40000) != 0 && n == 0) {
                Item_TakeFromHolder((s16)id);
            } else {
                slot->count = n;
            }
        }
    }
    return 0;
}

/* Room script op 0x172: sets scene flag args[1] (a flag kept in the world state for this play-through) when our
   character carries item args[0], and clears it when not, so the script can later act on whether you have it (a
   line of talk, a door). Nothing happens for an inactive player or a computer-controlled partner. Returns 0 (the
   script goes on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Scr_SetFlagIfHasItem(u32 *args) {
    DrawObjFull *o;
    u32 n;
    u8 p;
    u16 id;

    p = gGamePlayerNo[0];
    id = args[0];
    n = args[1];
    o = &gPlayers[p];
    if (o == NULL || o->active == 0 || o->isNpc != 0) {
        return 0;
    }
    if (Char_FindItemSlot(o, id, p) & 0xFF) {
        gWorldState.flags[n >> 5] |= 1 << (n & 0x1F);
    } else {
        gWorldState.flags[n >> 5] &= ~(1 << (n & 0x1F));
    }
    return 0;
}

/* A hit-reaction step of the room script's Thanatos (the first two entries of its list of reaction steps). Its own
   step number (act[2]) runs: 255 (0xFF) or 0 to start, 1, 2, 3. To start, it picks by the motion now playing: when
   that is one particular motion (the first of a small fixed list), it plays motion 5 first (blended over 5 motion
   frames), then motion 25 or 26 (0x19 or 0x1A, by the action's sub-number: 0 picks 25); otherwise it plays 25 or 26
   at once (blended over 10 frames). While that plays, it notes when the target comes into Thanatos's view (within
   0x1554 of his heading, about 30 degrees; 0x10000 is a full turn) by setting his first timer to -1. When the motion
   ends it hands over to Enemy_RecoverFromHit. Starting from 255 also tells the other players (message 0x3C). Runs
   every frame while Thanatos is in this action: you see him reel from the hit.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D1360(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        t->act[2] = 2;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            Enemy_StartMotionForSet(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        t->act[2] = 2;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            Enemy_StartMotionForSet(t, t->act[1] == 0 ? 0x19 : 0x1A, 0, 0.0f, 10.0f);
            break;
        }
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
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
            t->timer0 = -1;
        }
    /* Step 2 runs on into step 3 (no break): it keeps playing the animation. */
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

extern u32 D_00709280[];
Obj250L *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs, s32 counter);

/* A hit-reaction step of the room script's Thanatos (the third entry of its list of reaction steps). Its own step
   number (act[2]) runs 255 (0xFF) or 0 to start, then 1 to 3. It starts motion 5 first when the motion now playing
   is one particular motion (the first of a small fixed list), then motion 23 (0x17); at frame 110 of motion 23 it
   puts a dust effect (effect 0x81) on the floor under two of his bones (joints of the model's skeleton).
   Then it hands over to Enemy_RecoverFromHit, unless switch 0x27 of the game's feature switches says to hold. A
   second step number (act[3]) runs beside it: while a second particular motion plays, it swaps his shadow from that
   motion's frame 104 to its frame 284. Runs every frame while Thanatos is in this action; you see dust rise under
   his feet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scr_MotionStepSpawningFloorEffects(Thing *t) {
    Mat44 m;
    f32 *bone;

    switch (t->act[2]) {
    case 0xFF:
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, 0x17, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        t->tellOthers = 0x3C;
        break;
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            Enemy_StartMotionForSet(t, 0x17, 0, 0.0f, 10.0f);
        } else {
            t->act[2] = 1;
            Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
            t->parts[33] |= 1;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            Enemy_StartMotionForSet(t, 0x17, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 110.0f)) {
            t->act[2]++; /* on to the next piece */
            t->unkD6D[0] = 1;
            flmatInit(&m);
            bone = FIELD(t->model, f32 *, 0x8C4);
            bone[13] = t->floorY;
            Effect_SpawnWithCounter(0x81, &m, &bone[12], 0);
            bone = FIELD(t->model, f32 *, 0x8D0);
            bone[13] = t->floorY;
            Effect_SpawnWithCounter(0x81, &m, &bone[12], 0);
        }
        break;
    case 3:
        if (!disabled_feature_query_zero(0x27) && Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070958E[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 104.0f)) {
            t->act[3] = 1;
            t->shadowDef = D_00707D74[1];
            t->unkC80 = 1;
            t->unkC81 = 1;
            t->postureQuat.v[2] = (f32)(u32)((u16 *)D_00709280)[0];
            t->unkC68 = (f32)(u32)((u16 *)D_00709280)[1];
        }
        break;
    case 1:
        if (D_0070958E[0] == (u16)t->layers[0].motion && !(t->layers[0].frame < 284.0f)) {
            t->act[3]++;
            t->shadowDef = D_00707D74[0];
        }
        break;
    }
}

/* A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but each
   time it comes down on the next waypoint of its route (Enemy_StepToWaypoint, starting at a random one), and it leaps
   again at frame 30 of each landing motion (a frame of the animation, not a second) until its count of leaps (one of
   four numbers from a small fixed table, picked at random) runs out. Each landing raises dust (effect 0x81) and marks
   him as landed; the last ends the action (Enemy_RecoverFromHit) when its motion ends.
   Runs every frame while it leaps; you see it bound from point to point. Speeds are game units per frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ScriptedLeapAlongRoute(Thing *t) {
    LeapsView *v = (LeapsView *)t;
    Mat44 m;
    Vec3 dir;
    Vec3 fwd;
    s16 ang[4];
    s16 ang2[4];

    switch (t->act[2]) {
    case 0xFF:
        t->timer1 = D_0023B3B8[random_number(1) & 3];
        v->step = random_number(1) & 0xF;
        v->step++;
        t->tellOthers = 0x57;
        /* fall through */
    case 0:
        t->act[3] = 0;
        if (D_0070951C[0] != (u16)t->layers[0].motion) {
            t->act[2] = 2;
            if (D_0070956A[0] != (u16)t->layers[0].motion) {
                Enemy_StartMotionForSet(t, 0x11, 0, 0.0f, 10.0f);
            }
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            break;
        }
        t->act[2] = 1;
        Enemy_StartMotionForSet(t, 5, 0, 0.0f, 5.0f);
        t->parts[33] |= 1;
        return;
    case 1:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            t->act[2]++; /* on to the next piece */
            Enemy_StartMotionForSet(t, 0x11, 0, 0.0f, 10.0f);
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
        }
        return;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++; /* on to the next piece */
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
            t->castsShadow = 0;
        }
        break;
    case 3:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 4:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->act[2]++; /* on to the next piece */
        D_0023C020 = ((RouteGoalView *)t)->goal.x - t->pos[0];
        D_0023C01C = ((RouteGoalView *)t)->goal.z - t->pos[2];
        D_0023C018 = Math_SafeSqrt(D_0023C020 * D_0023C020 + D_0023C01C * D_0023C01C);
        t->timer0 = D_0023C018 / 1000.0f;
        t->timer0 = t->timer0 / gFrameStep;
        break;
    case 5:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (--t->timer0 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->castsShadow = 1;
            Enemy_PlayVariedSoundAtFrame(t->layers[0].frame, t, 0x33, 1, 1.0f);
            if (t->act[3] < 2) {
                t->act[3] = 0x63;
                Enemy_StepToWaypoint(t);
                Geom_PitchAndHeadingTo(ang, t->pos, D_0023C028->pos);
                t->rot[1] = ang[1];
            }
        }
        break;
    case 6:
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        if (t->pos[1] < t->floorY) {
            if (--t->timer1 <= 0) {
                t->act[2] = 8;
            } else {
                t->act[2]++; /* on to the next piece */
            }
            t->pos[1] = t->floorY;
            Enemy_StartMotionForSet(t, 0x12, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(&t->actor);
            flmatInit(&m);
            Effect_SpawnWithCounter(0x81, &m, t->pos, 0);
            v->landed = 1;
        }
        break;
    case 7:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 30.0f)) {
            t->act[2] = 2;
            t->act[3] = 0;
            fwd.x = 0.0f;
            fwd.z = 15.0f;
            fwd.y = 0.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&dir, &fwd, &m);
            *(Vec3 *)v->vel = dir;
            v->vel[1] = 150.0f;
            v->accel[0] = 0.0f;
            v->accel[1] = -5.0f;
            v->accel[2] = 0.0f;
            Enemy_StartMotionForSet(t, 0x11, 0, 20.0f, 16.0f);
        }
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
            return;
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        if (D_0070951C[0] != (u16)t->layers[0].motion && D_00709522[0] != (u16)t->layers[0].motion) {
            t->act[3]++;
            t->timer3 = random_number(1) & 0x7F;
            t->timer3 = t->timer3 + 0x3F;
            t->timer3 = t->timer3 & 0x7F;
        }
        break;
    case 1:
        if (--t->timer3 <= 0 && t->act[2] >= 4) {
            t->act[3]++;
            Enemy_StepToWaypoint(t);
            Geom_PitchAndHeadingTo(ang2, t->pos, D_0023C028->pos);
            t->rot[1] = ang2[1];
        }
        break;
    }
}

extern Vec4f **D_006F4D2C[];

/* Sets up the room script's Thanatos as he appears: he targets the first player in play (kept in a shared place the
   steps read), gets his place and turn (the 4x4 grid of numbers that places a model), is shown, starts motion 0, and
   gets his full hit points and the hit points at which he staggers (1000 less). It clears each animation layer's
   motion bank number, his timers and his last action, and gives him which walls he collides with, his shadow, the
   shape hits test against, and his start pose. Runs once when he appears.
   Its name stays a number for now: the same number also shows up in File 1's data as a plain value, so a rename
   needs care.
   Games: File 1 only.
   Versions: Japanese. */
void func_006D0150(Thing *t) {
    t->target = D_0023C028 = (Thing *)&gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    t->targetIndex = D_0023C028->kind;
    t->unkD45 = 0;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->castsShadow = 0;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Enemy_StartMotionForSet(t, 0, 0, 0.0f, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->unk_D56 = 0;
    t->unkD66[1] = 0;
    t->unk_D4A = 1;
    t->unk_D50 = 0;
    t->nextNode = 0;
    t->node = 0;
    t->maxHp = t->hp;
    t->staggerHp = t->hp - 1000;
    for (D_0023C034 = 0; D_0023C034 < t->anims->per; D_0023C034++) {
        t->layers[D_0023C034].unk10[0xB] = 0;
    }
    t->unkD30[1] = 8;
    t->unkD41[2] = 12;
    t->shadowDef = D_00707D74[0];
    t->hitShape = D_0023B31C[0];
    t->postureQuat = *D_006F4D2C[0][1];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0x10;
    t->lookBone = 0x16;
    t->unkC84 = 1;
    t->unkD48 = 0;
    FIELD(t, u8, 0xCE8) = 0;
    FIELD(t, u8, 0xCFC) = 0;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    Enemy_RecoverFromHit(t);
}
