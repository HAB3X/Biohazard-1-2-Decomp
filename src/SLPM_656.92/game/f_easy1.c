#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"

/* Memory the symbol lists do not name, read by absolute address. */
#define D_00313814 (*(u8 **)0x313814)
#define D_00490105 (*(u8 *)0x490105)
#define D_003137BC (*(u16 *)0x3137BC)
#define D_003137BA (*(u16 *)0x3137BA)
#define D_003B31D5 (*(u8 *)0x3B31D5)
#define D_003137AC (*(u8 *)0x3137AC)
#define D_00491291 (*(u8 *)0x491291)
#define D_004912C8 (*(s8 *)0x4912C8)
#define D_003B31F5 (*(u8 *)0x3B31F5)
#define D_003134CE (*(s8 *)0x3134CE)
#define D_003134CD (*(s8 *)0x3134CD)

typedef struct {
    void (*fn[3])(ActorF2 *a);
} CallTable1;

typedef struct {
    u8 b; /* 0x00 */
    u8 pad1[3];
    s16 a; /* 0x04 */
    u8 pad6[2];
    s16 c; /* 0x08 */
    u8 pad0A[2];
    u32 hundredths; /* 0x0C */
} FxOp;

typedef struct {
    u8 padD84[0xD84];
    f32 goal[3]; /* 0xD84 */
} ActorGoalF2;

typedef struct {
    void *fn[4];
} ItemUpdateTable;

extern u8 D_00476DD0[];
extern RoomObjRec D_00395720[];
extern ActorF2 *D_24AFAC;
extern s8 D_24B1A8;
extern s32 D_0048BEE8[];
extern u32 D_0048AD90[];
extern CallTable1 D_00720238;
extern u8 D_004912BD[];
extern u32 D_00719628[];
extern s8 D_3134E4[];
extern u8 D_3134E8[];
extern u8 D_00712320[];
extern u8 D_007131A0[];
extern u8 D_007123A0[];
extern u8 D_3134A0[];
extern u8 D_3134AC[];
extern u8 D_003062B0[];
extern u8 D_003062A4[];
extern s32 D_007122A0[];
extern s32 D_24B1B4;
extern s8 D_24B1BC;
extern s8 D_24B1B8;
extern s32 D_24B1B0;
extern s8 D_24B1A4;
extern s8 D_24B19C;
extern ItemUpdateTable D_00726E30;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
s32 is_idle(void);
void *create_callback_task(void *owner, void *fn);
s32 f2_func_00687AD0(ActorF2 *a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void *memset(void *p, s32 c, u32 n);
s32 func_00659200();
s32 Char_IsOutOfGame(ActorF2 *a, s32 x);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void Script_SkipFalseIf(void);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorF2 *a);
/* match: no prototype, the callers pass two or three of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();
void func_00595390(f32 scale, s32 a, s32 b, s32 c, s32 mode);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(u8 id);
void func_00693D30(ActorF2 *a, s32 mode);
s32 func_00692E90(ActorF2 *a);
void serialize_actor_state_message_candidate(ActorF2 *a, s32 kind, s32 arg);
void func_005ABAE0(void);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void func_005E8600(void);
void RoomObj_MakeThing(RoomObjRec *r);
void RoomObj_AddCollision(RoomObjRec *r);
void func_006899A0(void);
ItemObj *ItemObj_Alloc(s32 at);
s32 is_session_submode_1_or_2(void);
s32 is_session_up(void);
s32 query_session_overlay(u8 who);
void route_claim_slot_owner_timer_update(s32 slot, s32 owner, s32 a, s32 b);
void func_00341EB0(ActorF2 *a);

/* Hides the actor when the current stage and the stage flag say the object is already taken, unless the actor's byte at 5 is 2. */
void f2_func_0065B4E0(ActorF2 *a) {
    u16 stage;
    u16 id;
    u32 word;

    if (a->unk5 != 2) {
        stage = D_003137BA;
        if (stage >= 0x15 && stage < 0x18) {
            id = D_003137BC;
            word = D_0048AD90[id >> 5];
            if (word & (1 << (id & 0x1F))) {
                a->visible = 0;
            }
        } else if (stage == 0xA && D_003137BC == 0x20 && D_003B31D5 == 3) {
            a->visible = 0;
        }
    }
}

/* Moves the actor by its vector at 0x4E4, turned by the actor's rotation and a scale, times the speed at 0xF0. */
void func_00653E70(ActorF2 *a) {
    f32 move[3];
    Mat44 rot;
    Mat44 scale;

    flmatInit((f32 *)&rot);
    func_00340310(a->rot[0], a->rot[1], a->rot[2], &rot);
    flmatMakeScale(0.0f, a->unkC58, 0.0f, (f32 *)&scale);
    flmatMul33_2((f32 *)&rot, (f32 *)&scale);
    flvecApplyMat33(move, a->unk4E4, (f32 *)&rot);
    move[0] *= a->unkF0;
    move[1] *= a->unkF0;
    move[2] *= a->unkF0;
    a->pos[0] += move[0];
    a->pos[1] += move[1];
    a->pos[2] += move[2];
}

/* Counts the actors of the list that are active, of kind 0x3F, visible and in action 2, when the calling actor's byte at 5 is 2. */
s8 func_00654140(ActorF2 *a) {
    ActorF2 *node;
    s8 count;

    count = 0;
    node = D_24AFAC;
    switch (a->unk5) {
    case 2:
        while (node != NULL) {
            if (node->active != 0 && node->kind == 0x3F && node->visible == 1 && node->act[0] == 2) {
                count++;
            }
            node = node->next;
        }
        break;
    }
    return count;
}

/* Hands the actor over to the handler its byte at 5 selects: saves its action steps, clears them, runs the handler and marks the change. */
void func_00658A80(ActorF2 *a) {
    CallTable1 table;

    table = D_00720238;
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    table.fn[a->unk5](a);
    func_00659200(a);
    a->unkC54 = 1;
}

/* Frees the 16 claim slots whose owner is gone: an owner that is out of the game (when idle) or no longer in the session overlay loses its slot, its timer is set to -1 and the claim message is sent. */
void func_0065FA00(void) {
    s32 i;
    u8 *claim;
    u8 *slot;

    if (is_session_submode_1_or_2() != 0 && is_session_up() != 0) {
        if (is_idle() == 1) {
            for (i = 0; i < 0x10; i++) {
                claim = (u8 *)&D_0048AC10 + i;
                slot = claim + 0x210;
                if (claim[0x210] != 0xFF && Char_IsOutOfGame((ActorF2 *)(D_00476DD0 + claim[0x210] * 0x1100), 0) != 0) {
                    *slot = 0xFF;
                    *(s16 *)((u8 *)&D_0048AC10 + i * 2 + 0x240) = -1;
                    route_claim_slot_owner_timer_update(i, 0xFF, 0, -1);
                }
            }
            return;
        }
        for (i = 0; i < 0x10; i++) {
            claim = (u8 *)&D_0048AC10 + i;
            slot = claim + 0x210;
            if (claim[0x210] != 0xFF && query_session_overlay(claim[0x210]) == 0) {
                *slot = 0xFF;
                *(s16 *)((u8 *)&D_0048AC10 + i * 2 + 0x240) = -1;
                route_claim_slot_owner_timer_update(i, 0xFF, 0, -1);
            }
        }
    }
}

/* Script op: starts the effect (func_00595390) with the strength given in hundredths; always returns 0. */
s32 func_0066C950(FxOp *op) {
    func_00595390((f32)op->hundredths / 100.0f, op->a, op->b, op->c, 0);
    return 0;
}

/* Script op: same as func_0066C950 with the last mode argument 1; always returns 0. */
s32 func_0066CA50(FxOp *op) {
    func_00595390((f32)op->hundredths / 100.0f, op->a, op->b, op->c, 1);
    return 0;
}

/* Script op: sets the four words at +4, +8, +0xC and +0x10 into the player's members at 0xABC to 0xAC8, converting the first three to floats (who = 4 means the local player). */
s32 func_00671BD0(u32 *op) {
    s32 who;
    ActorF2 *player;

    who = op[0];
    if (who == 4) {
        who = D_004912BD[0];
    }
    player = (ActorF2 *)(D_00476DD0 + who * 0x1100);
    player->unkABC[0] = (f32)op[1];
    player->unkABC[1] = (f32)op[2];
    player->unkABC[2] = (f32)op[3];
    player->unkAC8 = (s16)op[4];
    return 0;
}

/* Script op: tests the script flag number at +0 against the wanted state at +4 and skips the false branch of the script when they differ (2 = skipped); counts the test in the script's counter. */
s32 func_00672240(u32 *op) {
    u32 id;
    s32 expected;
    u32 *p;

    id = op[0];
    expected = op[1];
    D_0048BEE8[D_00491291]++;
    if (id >= 0x200) {
        Script_SkipFalseIf();
        return 2;
    }
    if (expected != 0) {
        p = &D_00719628[id >> 5];
        if (!(*p & (1 << (id & 0x1F)))) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        p = &D_00719628[id >> 5];
        if (*p & (1 << (id & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Walks the actor toward its goal position and saves its state when it has arrived. */
void func_00677C70(ActorF2 *a) {
    *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorGoalF2 *)a)->goal;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
    if (f2_func_00687AD0(a) == 0 && func_00615C30(a->unkC60, a->pos, 50.0f) != 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
    }
}

/* Ticks the actor's animation and, when it ends, marks the target's byte at 0xB36 as 2, enters action 5 step 0x11 and sends the action record. */
void func_0067BB30(ActorF2 *a) {
    ActorF2 *target;
    u32 flags;

    target = a->target;
    a->unkC9E = 0;
    a->unk32 = 0xFF;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
        target->unkB36 = 2;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 5, 0x11);
        flags = a->unkCB0;
        a->unkCB0 = flags & ~0x2000;
        a->unkC48 = 0x11;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, flags);
    }
}

/* Ticks the actor's animation and sets its step to 3 or 6 from the interaction status read from the room masks. */
void func_00683340(ActorF2 *a) {
    a->unk546 = 5;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(a->unkAD0)) {
    case 1:
    case 6:
        a->act[2] = 3;
        break;
    case 2:
    case 3:
    case 4:
        a->act[2] = 6;
        break;
    case 0:
    case 5:
    default:
        break;
    }
}

/* Resets the 16 room object records for a new room: clears their links and flags, and for the records of the current room that are enabled makes their thing and collision; then rebuilds the grid. */
void func_00688AE0(void) {
    s32 i;
    RoomObjRec *rec;

    func_005E8600();
    rec = D_00395720;
    for (i = 0; i < 0x10; i++, rec++) {
        if (rec->used == 0) {
            continue;
        }
        rec->unk2C = 0;
        rec->unk30 = 0;
        rec->unk34 = 0;
        rec->unk38 = 0;
        rec->unk3C = 0;
        rec->flags &= ~2;
        rec->unk1B = 0;
        rec->unk27 = 0;
        if (D_24B1A8 != 0 && (rec->flags & 1) && rec->room == D_003137BC) {
            RoomObj_MakeThing(rec);
            RoomObj_AddCollision(rec);
            D_24B1A4++;
        }
    }
    func_006899A0();
    D_24B19C = 1;
}

/* Allocates an item object with the given id, picks its update function from the table by kind, sets its model, zero position and rotation and unit scale, and returns it (NULL when the pool is full). */
ItemObj *func_00688EF0(s16 id, s32 kind, s32 model) {
    ItemUpdateTable table;
    ItemObj *o;

    table = D_00726E30;
    if ((o = ItemObj_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk1 = 0;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 2;
    o->update = table.fn[(u8)kind];
    o->draw = func_00341EB0;
    o->model = (u8)model;
    o->flags = 0;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    return o;
}

/* Resets the queued slot tables and counters: zeroes the work tables, sets the four slot bytes at 0x3134E4 to -1 and their four flag bytes to 0. */
void func_0068D570(void) {
    s32 i;

    D_003134CE = -1;
    D_24B1B4 = 0;
    memset(D_00712320, 0, 0x80);
    memset(D_007131A0, 0, 0xE00);
    D_24B1BC = 0;
    memset(D_007123A0, 0, 0xE00);
    D_003134CD = -1;
    D_24B1B8 = 0;
    memset(D_3134A0, 0, 8);
    memset(D_3134AC, 0, 8);
    memset(D_003062B0, 0, 0xC);
    memset(D_003062A4, 0, 0xC);
    for (i = 0x1F; i >= 0; i--) {
        D_007122A0[i] = 0;
    }
    D_3134E4[3] = -1;
    D_24B1B0 = 0;
    D_3134E4[2] = -1;
    D_3134E4[1] = -1;
    D_3134E4[0] = -1;
    D_3134E8[3] = 0;
    D_3134E8[2] = 0;
    D_3134E8[1] = 0;
    D_3134E8[0] = 0;
}

/* Claims the slot of the actor's kind: when the slot is free (negative) and the callback task is created, sets the slot to 15 and stores the low two bits of the second argument. */
void func_0068FCB0(ActorF2 *a, s32 flags) {
    if (D_004912C8 == 0 && a != NULL && a->unk540 > 0) {
        switch (D_003B31F5) {
        default:
            return;
        case 0:
            break;
        }
        if (D_3134E4[a->kind] < 0 && create_callback_task(a, func_005ABAE0) != 0) {
            D_3134E4[a->kind] = 0xF;
            D_3134E8[a->kind] = flags & 3;
        }
    }
}

/* Looks up a signed byte of the current scenario table: counts the entries of the offset table at +0x60 up to the -1 end mark and, when the saved index is within the count, reads the byte at that entry's offset plus the saved column. */
s8 func_00692860(void) {
    u8 *base;
    s32 n;
    s32 *table;
    u8 index;

    base = D_00313814;
    table = *(s32 **)(base + 0x60);
    if (table == NULL) { return -1; }
    for (n = 0; table[n] != -1; n++) { }
    index = D_00490105;
    if (n < index) {
        return -1;
    }
    return *(s8 *)(base + table[index] + D_003137BC);
}

/* Runs the pending-flag update of the actor: with the byte at 0xDD0 set it runs func_00693D30 in mode 2, sets the timer at 0xDC0 to 30 or 60 and sends a state message when the local player's own actor passes the check, then clears the flag; otherwise it runs mode 1. */
void func_00693B50(ActorF2 *a) {
    s32 found;
    u8 flag;

    if (a->unkDD0 != 0) {
        func_00693D30(a, 2);
        found = func_00692E90(a);
        if (a->type == 0) {
            if (a->kind == D_004912BD[0] && found != 0) {
                flag = D_003137AC;
                a->unkDC0 = flag != 0 ? 0x1E : 0x3C;
                serialize_actor_state_message_candidate(a, 0xB, flag);
            }
        }
        a->unkDAE = 1;
        a->unkDD0 = 0;
    } else {
        func_00693D30(a, 1);
    }
}

/* Tells whether the actor's heading is within 0x2000 of its goal heading and its height lies between 1475 and 1505. */
s32 func_0069C620(ActorF2 *a) {
    u16 centre;
    u16 heading;
    f32 height;

    centre = a->unkD78;
    heading = a->rot[1];
    if (heading >= centre - 0x2000 && heading <= centre + 0x2000) {
        height = a->pos[2];
        if (!(height < 1475.0f) && height <= 1505.0f) {
            return 1;
        }
    }
    return 0;
}
