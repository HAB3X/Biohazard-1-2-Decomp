/* FILE 1 ONLY | game > scripts > scripts_12_f1.c */
/* Room script ops on players and zones (a player's end state, a byte in every player, kind 5 zones, a flag
   when someone holds an item) and a scripted actor's motion step. */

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

/* script_op_restart_kind5_zone: room script command, restart kind 5 zone.
   Room script command, restart type five byte parameter.
   Script op: restarts every type 5 zone with the given id and sets its on flag and three parameters.
   File 1 only. */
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

/* script_op_publish_terminal_actor: room script command, selected actor transition.
   Script command: unless the selected player is out of the game, sets two flags and publishes its terminal state.
   File 1 only. */
s32 script_op_publish_terminal_actor(u32 *args) {
    if (Char_IsOutOfGame(&gPlayers[gGamePlayerNo[0]], 0) != 0) {
        return 0;
    }
    D_0048BF89[0] = 1;
    D_00389696[0] = 1;
    Player_LeaveRoomTemporarily(&gPlayers[gGamePlayerNo[0]]);
    return 0;
}

/* Script command: stores a byte in every player actor's field at 0x54D.
   File 1 only. */
s32 script_op_set_all_actor_byte54d(u32 *args) {
    s32 i;
    u8 v = args[0];

    for (i = 0; i < gCharacterCount; i++) {
        gPlayers[i].form = v;
    }
    return 0;
}

/* Scr_NewModelCallbackTask: room script command new model callback task.
   Creates a callback task bound to the room script model named by args[0] (through the script's byte table at
   0x8004), with the task's fields filled from the other script arguments.
   File 1 only. */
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

/* script_op_if_mapped_item_present: room script command, condition mapped resource presence.
   Script condition: tests whether the resource mapped to the given slot exists (second byte set) or is absent, and
   skips the false branch otherwise.
   File 1 only. */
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

/* script_op_condition_use_counter: room script command, condition use counter.
   Room script command, condition consume session counter.
   Script condition: takes one from the per-player counter (the local player's while idle, else player 0) and
   skips the false branch when the test on it fails.
   File 1 only. */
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

/* Scr_IfFlagPair: room script command if flag pair.
   Script condition on a pair of flag banks (gWorldState and gWorldState.flagBanks[3]): with the second word set both
   bits must be
   set and clear respectively to continue, otherwise the first bit decides; skips the false branch otherwise.
   File 1 only. */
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

/* Scr_RestartKind5ZoneFull: room script command restart kind 5 zone full.
   Script op: like script_op_restart_kind5_zone with the full parameter set.
   File 1 only. */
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

/* script_op_if_any_player_out_of_game: room script command, if any player out of game.
   Room script command, condition any actor excluded predicate.
   Script condition over the actors (gPlayers, gCharacterCount of them): with the flag set it skips the false branch as
   soon as one is out of the game; with the flag clear it skips unless one is.
   File 1 only. */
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

/* Scr_IfPlayerCountInRoom: room script command if player count in room.
   Op 0x153 checks the number of characters in room args[0]. For args[1] above 6, subtract
   6 and count those out of the game. 5 is "any", 6 is "everyone". Room -1 tests the
   total number of characters directly.
   File 1 only. */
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

/* script_op_update_record_transform: room script command, update record transform.
   Room script command, update matching scene record transform.
   Script op: rewrites the position and one word of the first scene record that matches the given two bytes.
   File 1 only. */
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

/* script_op_set_item_count_capped: room script command, set resource quantity with cap.
   Script op: sets the owned item's count, capped at its maximum; an item that cannot be kept at zero is taken from
   its holder instead. Does nothing for item 0x1F while idle with bit 0 of gRuleBits set.
   File 1 only. */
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

/* Scr_SetFlagIfHasItem: room script command set flag if has item.
   Script op: sets or clears a bit of the session flag words according to Char_FindItemSlot on the local player.
   File 1 only. */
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

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the
   animation and the view check, then hands over to Enemy_RecoverFromHit.
   File 1 only. */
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
    case 3:
        if (Actor_AdvanceMotionTracks(t, 1.0f)) {
            Enemy_RecoverFromHit(t);
        }
        break;
    }
}

extern u32 D_00709280[];
Obj250L *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs, s32 counter);

/* Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x17 by the motion now playing, and at frame 110 of 0x17
   puts effect 0x81 on the floor under two bones of its model; then hands over to Enemy_RecoverFromHit unless feature
   0x27 is off. Alongside (act[3]), motion D_0070958E swaps its shadow from frame 104 to frame 284.
   File 1 only. */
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

/* A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but
   each time it comes
   down on the next waypoint of its route (Enemy_StepToWaypoint, starting at a random one), and it leaps again 30
   frames into each landing until its count of leaps (D_0023B3B8, 1 to 4 picked at random) runs out. Each landing
   raises dust (0x81) and sets landed; the last ends the action (Enemy_RecoverFromHit) when its motion ends.
   File 1 only. */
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

/* Sets up an enemy of the kind Enemy_RecoverFromHit finishes: targets the first player in play (D_0023C028), builds its
   matrix, shows it, starts motion 0, sets its full hp and the hp it staggers at (1000 less), clears its motion
   layers' byte 0x1B, its timers and prevAct, and gives it its collision mask, shadow, hit shape and start pose.
   Its name stays a number: the File 1 pointer tables hold 0x006D0150 as a pair of screen coordinates.
   File 1 only. */
void func_006D0150(Thing *t) {
    t->target = D_0023C028 = (Thing *)&gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    t->targetIndex = D_0023C028->kind;
    t->unkD45 = 0;
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->castsShadow = 0;
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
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
