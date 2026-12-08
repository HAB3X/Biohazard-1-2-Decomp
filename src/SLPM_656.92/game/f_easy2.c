#include "common.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "item.h"
#include "zone.h"

/* Memory the symbol lists do not name, read by absolute address. */
#define D_00491291 (*(u8 *)0x491291)
#define D_00491366 (*(u8 *)0x491366)

typedef struct {
    f32 head[8]; /* 0x00 */
    Vec3 pos; /* 0x20 */
    f32 tail[2]; /* 0x2C */
} LightDef;

typedef struct {
    u8 pad0[0x24];
    void *aux; /* 0x24 */
    s32 primary; /* 0x28 */
} LightTask;

typedef struct {
    s8 active; /* 0x000 */
    u8 pad001[0x38 - 0x1];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x92 - 0x44];
    s16 rotY; /* 0x092 */
    u8 pad094[0xBC1 - 0x94];
    u8 unkBC1; /* 0xBC1 */
    u8 unkBC2; /* 0xBC2 */
    u8 padBC3[0xDB0 - 0xBC3];
} ThingRowF2;

typedef struct {
    s16 id; /* 0x00 */
    u16 count; /* 0x02 */
    u8 items[0x684]; /* 0x04 */
} ItemListF2;

typedef struct {
    u16 who; /* 0x00 */
    u8 pad2[2];
    s16 count; /* 0x04 */
} ItemCountOp;

extern u8 D_24B1D0;
extern s8 D_24AFCC;
extern u8 D_00476DD0[];
extern ActorF2 *D_24B1F4;
extern NpcRecord D_003614F0[];
extern s16 D_24B200;
extern u8 D_24B1F8;
extern s16 D_249FC8[4];
extern s32 D_0048BEE8[];
extern u8 D_004912BD[];
extern u8 D_0073C790[];
extern ThingRowF2 D_003FFCA0[0x32];
extern u8 D_003632F0[];
extern LightDef D_0072DA80;
extern LightDef D_0072DAC0;
extern f32 D_249238;
extern ItemListF2 D_003AD380[];
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
u16 func_001ADEF0(s32 n);
void *create_callback_task(void *owner, void *fn);
s32 f2_func_00687AD0(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorF2 *a, Vec3 *off, s16 ang, Vec3 *hit, Vec3 *normal);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(ActorF2 *a, s32 act, s32 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void *memset(void *p, s32 c, u32 n);
s32 disabled_feature_query_zero(s32 id);
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
void *allocate_lighting_auxiliary_record(LightDef *def, u8 group);
void func_005A8F20(void);
f32 Thing_MeasurePlayerDistance(ActorF2 *t, s8 p);
s32 func_00615C30(f32 *a, f32 *b, f32 dist);
s32 func_0069F590(ActorF2 *a);
s32 func_00611900(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
s32 func_0069F620(ActorF2 *a);
void *memcpy(void *dst, const void *src, u32 n);
s8 test_actor_and_related_flag176_bit_zero_candidate(s32 id);
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(ActorF2 *a);
void turn_actor_toward_world_position_with_bounded_step_candidate(ActorF2 *a, f32 *pos, s16 step);
void Script_SkipFalseIf(void);
ItemSlot *ItemSlot_NewOwned(u16 owner, u16 id, s16 arg);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void reset_collision_proxy_type_five_contact_status_fields_candidate(Zone *z);
void create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(Zone *z);
void func_005A92B0(void);
void func_0068D570(void);
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count);
void Thing_RotateVector(ActorF2 *t, f32 *v, f32 *out);
void func_005AE270(f32 radius, f32 *pos, ActorF2 *o, s32 kind);
ItemSlot *ItemSlot_FindOwned(s16 id, s16 *who);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
void Item_TakeFromHolder(s16 id);
ItemInfo *ItemSlot_GetInfo(u8 item);

static inline s32 IdS32(s32 v) {
    return v;
}

/* Script op: sets the count of the item owned by the character at +0 to the count at +4, limited to the item's maximum; an item with the remove-at-zero flag is taken from its holder when the count is 0; always returns 0 (character 0x1F is skipped when bit 0 of D_00491366 is set). */
s32 f2_func_00673DB0(ItemCountOp *op) {
    ItemSlot *slot;
    s16 who;
    s16 count;
    s16 holder;
    u16 raw;

    raw = op->who;
    count = op->count;
    if (D_00491366 & 1) {
        if (raw == 0x1F) {
            return 0;
        }
    }
    who = raw;
    slot = ItemSlot_FindOwned(who, &holder);
    if (slot != NULL && slot->active != 0) {
        if (ItemSlot_GetInfo(slot->index)->max < count) {
            count = ItemSlot_GetInfo(slot->index)->max;
        }
        if (ItemSlot_TestFlags(slot->index, 0x40000) != 0 && count == 0) {
            Item_TakeFromHolder(who);
        } else {
            slot->unk24 = count;
        }
    }
    return 0;
}

/* Walks the actor toward its goal position; when the probe in front of it hits something it enters action 1 step 0x12, and when it has arrived it hands over to the category control handler. */
void f2_func_00677320(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 probe;

    tick_actor_animation_tracks_candidate(a, D_249238);
    if (f2_func_00687AD0(a) == 0) {
        turn_actor_toward_world_position_with_bounded_step_candidate(a, a->unkC60, a->unkBF6);
        probe.x = 0.0f;
        probe.y = 110.0f;
        probe.z = 100.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, &probe, a->rot[1], &hit, &normal) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(a, 1, 0x12);
            return;
        }
        if (func_00615C30(a->unkC60, a->pos, 50.0f) != 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        }
    }
}

/* Tells whether the actor is out of play for the given id: true when it is inactive or flagged, when the id's flag test fails, in actions 0x1A, 0xA0 and 0xB0, in action 0x90 with the byte at 0x140 equal to 2, and in action 0x41 with the row byte at 0xBB0 equal to 2, 6 or 7. */
s32 func_0065A490(s32 id, ActorF2 *a) {
    if (test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(a) & 0xFF) {
        return 1;
    }
    if (test_actor_and_related_flag176_bit_zero_candidate(id) == 0) {
        return 1;
    }
    switch (a->unk54B) {
    case 0x1A:
    case 0xA0:
    case 0xB0:
        return 1;
    case 0x90:
        if (a->unk140 == 2) {
            return 1;
        }
        break;
    case 0x41:
        if (a->unkBB0 == 2 || a->unkBB0 == 6 || a->unkBB0 == 7) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Script op: creates an item owned by the player at +0 (item +4, count +8) and files its slot in the first free byte of the player's item list (the 32 bytes at 0xC98 for the items 0x190 to 0x1A1, otherwise the 4 bytes at 0xC94); always returns 0. */
s32 func_0066CE20(s16 *op) {
    ItemSlot *slot;
    ActorAltF2 *player;
    s32 j;
    s16 who;
    s16 count;
    s16 item;

    who = op[0];
    item = op[2];
    count = op[4];
    if (who < 0 || item < 0) {
        return 0;
    }
    slot = ItemSlot_NewOwned(who, item, count);
    if (slot == NULL) {
        return 0;
    }
    if (who < D_24AFCC) {
        player = (ActorAltF2 *)(D_00476DD0 + who * 0x1100);
        if (*(s8 *)player == 0) {
            return 0;
        }
        if (item >= 0x190 && item < 0x1A2) {
            for (j = 0; j < 0x20; j++) {
                if (player->unkC98[j] == 0) {
                    player->unkC98[j] = slot->index;
                    break;
                }
            }
        } else {
            for (j = 0; j < 4; j++) {
                if (player->unkC94[j] == 0) {
                    player->unkC94[j] = slot->index;
                    break;
                }
            }
        }
    }
    return 0;
}

/* Script op: for each player in the match whose byte at 0xBB0 equals the byte at +0, creates an item (item +4, count +8) and files its slot in the first free byte of the player's item list (0xC98 for the items 0x190 to 0x1A1, otherwise 0xC94); always returns 0. */
s32 func_0066CF40(s16 *op) {
    s32 i;
    s16 count;
    ItemSlot *slot;
    s32 j;
    s8 who;
    ActorF2 *player;
    s16 item;

    who = op[0];
    item = op[2];
    count = op[4];
    if (who < 0 || item < 0) {
        return 0;
    }
    player = (ActorF2 *)D_00476DD0;
    for (i = 0; i < D_24AFCC; i++, player = (ActorF2 *)((u8 *)player + 0x1100)) {
        if (player->active != 0 && player->unkBB0 == who) {
            slot = ItemSlot_NewOwned(i, item, count);
            if (slot == NULL) {
                return 0;
            }
            if (item >= 0x190 && item < 0x1A2) {
                for (j = 0; j < 0x20; j++) {
                    if (((ActorAltF2 *)player)->unkC98[j] == 0) {
                        ((ActorAltF2 *)player)->unkC98[j] = slot->index;
                        break;
                    }
                }
            } else {
                for (j = 0; j < 4; j++) {
                    if (((ActorAltF2 *)player)->unkC94[j] == 0) {
                        ((ActorAltF2 *)player)->unkC94[j] = slot->index;
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

/* Script op: creates an item owned by character +0 (item +4, count +8) and files its slot in the first free item byte of the room entity record with that owner and the kind at +0xC; always returns 0. */
s32 func_0066D090(s16 *op) {
    s16 id;
    ItemSlot *slot;
    s32 i;
    s32 j;
    NpcRecord *rec;
    s16 kind;
    s16 count;
    s16 item;

    id = op[0];
    item = op[2];
    count = op[4];
    kind = op[6];
    if (id < 0 || item < 0) {
        return 0;
    }
    slot = ItemSlot_NewOwned(id + 4, item, count);
    if (slot == NULL) {
        return 0;
    }
    rec = D_003614F0;
    for (i = 0; i < 0x40; i++, rec++) {
        if (rec->used != 0 && rec->unk4 == id && rec->unk3 == kind) {
            for (j = 0; j < 4; j++) {
                if (rec->unk4C[j] == 0) {
                    rec->unk4C[j] = slot->index;
                    break;
                }
            }
        }
    }
    return 0;
}

/* Script op: plays the scenario sound at +0 with no position (mode 0), at a player's position (mode 1, 4 means the local player) or at the position given at +8, +0xC and +0x10 (mode 2). */
s32 func_0066EC20(s32 *op) {
    f32 pos[3];
    s32 who;
    s32 sound;

    sound = op[0];
    switch (op[1]) {
    case 0:
        request_bank2_sound_remapped(NULL, sound);
        break;
    case 1:
        who = op[2];
        if (who == 4) {
            who = D_004912BD[0];
        }
        request_bank2_sound_remapped(((ActorF2 *)(D_00476DD0 + who * 0x1100))->pos, sound);
        break;
    case 2:
        pos[0] = op[2];
        pos[1] = op[3];
        pos[2] = op[4];
        request_bank2_sound_remapped(pos, sound);
        break;
    }
    return 0;
}

/* Script op: restarts the kind 5 zone whose id is args[0]: starts its periodic effect when it was not armed, arms it, lowers its priority and sets its three halfwords from args[1] to args[3], the second one with a random part added (limited by the top byte of args[2]). */
s32 func_006723F0(u32 *args) {
    Zone *z;
    s32 id;
    u16 a;
    u16 c;
    s32 packed;
    s32 b;

    id = args[0];
    a = args[1];
    packed = args[2];
    c = args[3];
    b = (packed & 0xFFFF) + ((((u32)packed & 0xFF000000) >> 24) & func_001ADEF0(0));
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    z = D_0023BD90;
    while (z != NULL) {
        if (z->kind == 5) {
            if (z->u.id == id) {
                if (z->on == 0) {
                    create_flag_gated_periodic_effect_task_at_source_payload_xyz_candidate(z);
                }
                reset_collision_proxy_type_five_contact_status_fields_candidate(z);
                z->on = 1;
                z->unk32--;
                z->unk50 = a;
                z->unk52 = b;
                z->unk54 = c;
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
    return 0;
}

/* Script op: finds the room entity with the id at +0 and the kind at +4 in the table of 64 and tests it against the wanted answer at +0x10 (type 4 asks whether it is enabled in the room at +0xC); when the answer differs it skips the false branch of the script (2 = skipped). */
s32 func_00673770(s32 *op) {
    s32 want;
    s32 id;
    s32 found;
    s32 kind;
    s32 type;
    s32 room;
    u32 i;
    NpcRecord *rec;

    id = op[0];
    kind = op[1];
    type = op[2];
    room = op[3];
    want = op[4];
    D_0048BEE8[D_00491291]++;
    rec = D_003614F0;
    for (i = 0; i < 0x40; rec++, i++) {
        if (rec->unk4 == id && rec->unk3 == kind) {
            break;
        }
    }
    found = 0;
    if ((u32)rec < (u32)D_003632F0) {
        switch (type) {
        case 4:
            if ((rec->unk7 & 1) && rec->unk1 == room) {
                found = 1;
            }
            break;
        }
    } else {
        found = want ^ 1;
    }
    if (found == want) {
        return 0;
    }
    Script_SkipFalseIf();
    return 2;
}

/* Script op: moves the first active thing whose bytes at 0xBC1 and 0xBC2 equal the op's bytes at +0 and +4 to the position in +8, +0xC and +0x10 and sets its heading from the halfword at +0x14. */
s32 func_00673870(u32 *op) {
    f32 x;
    f32 y;
    f32 z;
    s16 heading;
    u8 first;
    u8 second;
    s32 i;
    ThingRowF2 *t;

    x = (f32)op[2];
    y = (f32)op[3];
    z = (f32)op[4];
    heading = ((s16 *)op)[10];
    first = ((u8 *)op)[0];
    second = ((u8 *)op)[4];
    t = D_003FFCA0;
    for (i = 0; i < 0x32; i++, t++) {
        if (t->active != 0 && t->unkBC1 == first && t->unkBC2 == second) {
            t->pos[0] = x;
            t->pos[1] = y;
            t->pos[2] = z;
            t->rotY = heading;
            break;
        }
    }
    return 0;
}

/* Probes a point 70 units ahead of the actor (turned by its rotation); when the probe finds something it either starts the next step (probe value 7: motion 3 with a timer of 0x78 over the frame divisor) or hands over to the category control handler. */
void func_00683550(ActorF2 *a) {
    Vec3 mark;
    Vec3 forward;

    mark.x = 0.0f;
    mark.y = 0.0f;
    mark.z = 70.0f;
    Thing_RotateVector(a, &mark.x, &forward.x);
    mark.x = a->pos[0] + forward.x;
    mark.y = a->pos[1] + forward.y;
    mark.z = a->pos[2] + forward.z;
    func_005AE270(50.0f, &mark.x, a, 8);
    if (a->unkAB8 != 0) {
        switch (a->unkAB9) {
        case 7:
            a->act[2]++;
            a->act[3] = 0;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
            a->unkE = 0x78 / D_24B1D0;
            a->unkD92 = 1;
            a->unk32 = 0xFF;
            break;
        default:
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
            break;
        }
    }
}

/* Loads a block of item lists: clears the table, and for a block of type 4 copies each list's id, count and 52-byte entries from the offsets given in the block, then resets the slot tables (func_0068D570). */
void func_0068D6B0(s32 *data) {
    s32 i;
    s32 j;
    s32 count;
    s32 *offsets;
    u8 *src;
    ItemListF2 *list;

    list = D_003AD380;
    memset(list, 0, 0x1A20);
    count = data[1];
    offsets = data + 2;
    if (data[0] == 4) {
        for (i = 0; i < count; i++, list++, offsets++) {
            j = 0;
            src = (u8 *)data + *offsets;
            list->id = *(s32 *)src;
            list->count = *(s32 *)(src + 4);
            for (; j < list->count; j++) {
                memcpy(list->items + j * 0x34, src + j * 0x34 + 0x74, 0x34);
            }
        }
        func_0068D570();
    }
}

/* Starts a light task at the given position: copies the light definition, and when the resident feature query allows it, creates the task, reads the floor class below the position and gives the task a primary and an auxiliary light record for that group. */
void func_0068E020(Vec3 *pos) {
    LightDef def;
    LightTask *task;
    u8 group;

    def = D_0072DA80;
    if (disabled_feature_query_zero(0xAE) == 0) {
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A8F20)) != NULL) {
            query_floor_height_and_return_class_with_local_scratch_candidate((f32 *)pos, &group, 0xFF);
            task->primary = allocate_lighting_primary_record(&def, group, 0);
            task->aux = allocate_lighting_auxiliary_record(&def, group);
        }
    }
}

/* Starts a light task at the given position for the actor: when the resident feature query allows it and the actor is missing or in action 2 step 0x12, copies the light definition, creates the task, gives it a primary light record for the actor's group and remembers the actor. */
void func_0068E100(ActorF2 *a, Vec3 *pos) {
    LightDef def;
    LightTask *task;

    def = D_0072DAC0;
    if (disabled_feature_query_zero(0xAE) == 0) {
        if (a != NULL) {
            if (a->act[0] == 2) {
                if (a->act[1] != 0x12) {
                    return;
                }
            } else {
                return;
            }
        }
        def.pos = *pos;
        if ((task = create_callback_task(NULL, func_005A92B0)) != NULL) {
            task->primary = allocate_lighting_primary_record(&def, a->unk175, 0);
            task->aux = a;
        }
    }
}

/* Looks for a player in reach of the actor: when the actor's value at 0xD80 is spent and the local player's actor exists and func_0069F620 accepts, it remembers that position and, if the distance at 0xBEC is under 200, runs func_00611900 on the four player actors in turn; for the first with bit 0x8000 set it returns the result, or 0xFFFF when the halfword of the local player's slot at 0xC00 is under 0xFA and a roll of 16 stays under the actor's byte at 0xBCD; otherwise 0. */
s32 func_0069E7B0(ActorF2 *a) {
    u8 *p = D_00476DD0;
    s32 res;
    ActorF2 *player;
    s16 hp;

    if (((ActorAltF2 *)a)->unkD80 != 0) {
        return 0;
    }
    if (D_24B1F4 == NULL) {
        return 0;
    }
    *(Vec3 *)a->unkC60 = *(Vec3 *)D_24B1F4->pos;
    if (!(func_0069F620(a) & 0xFF)) {
        return 0;
    }
    if (!(a->unkBEC < 200.0f)) {
        return 0;
    }
    for (D_24B200 = 0; D_24B200 < 4; D_24B200++, p += 0x1100) {
        res = func_00611900(a, (ActorF2 *)p, 0x4718, 0x16, 200.0f) & 0xFFFF;
        if (res & 0x8000) {
            player = D_24B1F4;
            hp = player->unk540;
            if (hp <= player->unk542 / 3) {
                D_24B1F8 = func_001ADEF0(1) & 0xF;
                if (a->unkBCD > D_24B1F8) {
                    return 0xFFFF;
                }
            }
            return res;
        }
    }
    return 0;
}

/* Fills the actor's four action bytes from a random entry of the pattern table, sets its third byte to 0xFF and its timer from a random value of the table at D_249FC8 divided by the frame divisor; does nothing when func_0069F590 is set. */
void func_0069EDF0(ActorF2 *a, s32 pattern) {
    u8 *row;
    s32 i;

    if (func_0069F590(a) == 0) {
        D_24B1F8 = func_001ADEF0(1) & 0xF;
        D_24B200 = 0;
        row = D_0073C790 + ((u8)pattern << 6);
        while ((i = D_24B200) < 4) {
            a->act[i] = (row + D_24B1F8 * 4)[i];
            D_24B200++;
        }
        a->act[2] = 0xFF;
        a->unkE = D_249FC8[func_001ADEF0(1) & 3];
        a->unkE = a->unkE / D_24B1D0;
    }
}

/* Tells whether the actor can still be chosen: false when the value in the row at 0xC00 is below 250, when its action is 0 or 3, or when it is in action 1 step 5 or 6. */
s32 func_0069F3E0(ActorF2 *a) {
    u8 action;

    /* match: the integer sum with an identity inline gives the original's operand order */
    if (*(s16 *)(a->unkC43 * 2 + IdS32((s32)a) + 0xC00) < 0xFA) {
        return 0;
    }
    action = a->act[0];
    if (action == 0 || action == 3) {
        return 0;
    }
    if (action == 1 && a->act[1] == 6) {
        return 0;
    }
    if (action == 1 && a->act[1] == 5) {
        return 0;
    }
    return 1;
}

/* Tells whether a player is within 400 units of the actor, unless the actor's value at 0x1E4 is below the given range: returns 1 for the first present player in range, otherwise 0. */
s32 func_0069F7A0(ActorF2 *a, f32 range) {
    s32 i;

    if (a->unk1E4 < range) {
        return 0;
    }
    D_24B200 = 0;
    while ((i = D_24B200) < 4) {
        if (*(s8 *)(D_00476DD0 + i * 0x1100) != 0 && Thing_MeasurePlayerDistance(a, i) < 400.0f) {
            return 1;
        }
        D_24B200++;
    }
    return 0;
}
