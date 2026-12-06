/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "object.h"
#include "item.h"
#include "zone.h"
#include "options.h"
#include "relation.h"

typedef struct {
    f32 x, y, z;
} Point3;

extern u8 *D_0024B518;
extern u8 D_003FFCA0[][0xDB0];
extern s16 *D_00725530[];
extern u8 D_0049135A[];
extern u8 D_003967F4[][0x3C];   /* ItemSlot 0x24 on */
extern ItemSlot D_003967D0[];
extern DrawObjFull D_00476DD0[];
extern f32 D_002492A4;
void func_007D4900(void);
void func_007D50F0(void);
void func_00838070(void);
Zone *func_007E37F0(f32 *pos);
u16 func_001ADEF0(s32 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 v);
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *o);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, s32 a);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
u8 get_single_inventory_priority_byte_candidate(DrawObjFull *o, u8 item);
s32 find_single_carried_item_id_by_type(DrawObjFull *o, u16 id);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj);
s32 select_single_actor_position_node_query_mode_candidate(DrawObjFull *obj, f32 *pos, s32 mode);
void copy_single_room_node_xyz(f32 *out, s32 room, s32 place);
s32 evaluate_single_policy_interruption_mask_candidate(DrawObjFull *obj, u32 mask);
void queue_single_actor_reaction_from_policy_candidate(DrawObjFull *o, s32 id);
s32 test_single_actor_goal_interruption_mask_candidate(DrawObjFull *o, s32 mask);
s32 test_single_actor_busy_state_candidate(DrawObjFull *o);
s32 test_other_single_actor_busy_state_candidate(DrawObjFull *o, DrawObjFull *other);
void publish_single_actor_control_byte_candidate(DrawObjFull *o, s32 a);
void func_006370E0(DrawObjFull *o, s32 a, s32 b);
void func_006605C0(s32 a, u8 b);
s32 func_005C5EC0(DrawObjFull *o, u8 item);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void func_007E97D0(DrawObjFull *o, u32 n);
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* Random frames from base up to base + range, half as many at 30 frames a second. */
#define WAIT_FRAMES(range, base)                                                            \
    (D_00306590.unkC ? (s32)((u16)func_001ADEF0(1) % (range) + (base)) / 2                   \
                     : (u16)func_001ADEF0(1) % (range) + (base))

void combine_single_inventory_pair_and_remove_consumed_id_candidate(DrawObjFull *o, u8 item, u8 v);
void func_007E5A60(DrawObjFull *o);

extern s32 D_008534C0[];
s32 func_007E9AD0(u8 *, s32);
s32 dispatch_single_actor_goal_with_immediate_reentry_candidate(u8 *);
s32 dispatch_single_actor_action_unless_paused_candidate(u8 *);
s32 dispatch_single_actor_off_room_action_candidate(u8 *);

s32 func_007D5ED0(void);
void func_007E99D0(u8 *arg0);

typedef struct {
    u8 unk0[2];
    u8 unk2;                /* 0x2: its kind (ItemSlot_GetInfo) */
    s8 unk3;
    u16 unk4;
    u8 unk6[0x22];
    u16 unk28;
} ItemEnt;

typedef struct {
    u8 unk0[0x15];
    u8 unk15;
    u8 unk16;
} ItemKind;

/* By stage (-1 ends): a table of rows and their count (func_007E97D0). */
typedef struct {
    s32 stage;
    u8 *rows;
    u32 count;
} StageRows;

/* By stage (-1 ends): seven-byte rows (0xFF ends): the area, its room and the mode there. */
typedef struct {
    s32 stage;
    u8 *rows;
} StageAreas;

typedef struct {
    u8 b[0x38];
} ModeEntry;

typedef struct {
    s32 off;
    s32 size;
} PackPair;

extern StageRows D_007F23C0[];
extern StageAreas D_008391A0[];
extern ModeEntry D_007F0000[];  /* the partner's mode entries */
extern u16 D_003137BA[];
extern u16 D_003137BC[];
extern u16 D_003137BE[];
extern s32 D_003137FC[];
extern char D_007F2650[];
ItemKind *ItemSlot_GetInfo(u8 kind);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
char *strcpy(char *d, const char *s);
s32 gfx_decode_image_dispatch(char *name, void *buf, s32 flags, s32 unused);
void lz_decompress_halfwords(void *src, void *dst);
void rescache_alloc_load_variantA(s32 id, void *data);
s32 rescache_lookup_current(s32 id);
void set_current_asset_registry_key_candidate(s32 id);
void func_006BA8C0(void);
void func_006AB4E0(s32 a);

/* Loads the offline mode's textures (rescache 0x2600 on, kept at D_0024B518 + 0xC) from D_007F2650. */
void func_007D40A0(void) {
    s32 *tex;
    s32 i;
    u8 *file;
    u8 *out;
    char path[0x100];
    PackPair *entry;
    s32 n;

    set_current_asset_registry_key_candidate(0x2600);
    file = (u8 *)D_003137FC[0];
    out = (u8 *)(D_003137FC[0] + 0x100000);
    strcpy(path, D_007F2650);
    if (gfx_decode_image_dispatch(path, file, 1, 0) != 0) {
        n = ((s32 *)file)[1];
        entry = (PackPair *)(file + 8);
        for (tex = (s32 *)(D_0024B518 + 0xC), i = 0; i < n; i++, tex++) {
            lz_decompress_halfwords(file + (entry++)->off, out);
            rescache_alloc_load_variantA(i + 0x2600, out);
            *tex = rescache_lookup_current(i + 0x2600);
        }
        func_006BA8C0();
        func_006AB4E0(-1);
    }
}

extern s32 D_00313814[];
extern s32 D_0031381C[];
extern char D_007F2680[];
extern char D_007F26B0[];
void func_001DAC80(void);
void func_007D40A0(void);
s32 func_006BA8B0(void);
void func_0034F0B0(s32 a);

/* The offline mode's work at D_0024B518, as far as func_007D4190 sets it up. */
typedef struct {
    u8 unk0[0x4C];
    s32 unk4C;              /* 0x4C: a buffer */
    u8 unk50[0x90 - 0x50];
    s32 unk90;
    u8 unk94[0xB4 - 0x94];
    s32 unkB4;              /* 0xB4: the next free byte of that buffer */
} SingleWork;

#define SW ((SingleWork *)D_0024B518)

/* Clears the offline mode's work and loads its images and textures. */
void func_007D4190(void) {
    s32 n;

    D_0024B518 = (u8 *)D_00313814[0];
    memset(D_0024B518, 0, 0x320);
    SW->unk4C = D_0031381C[0];
    n = gfx_decode_image_dispatch(D_007F2680, (void *)SW->unk4C, 1, 0);
    SW->unkB4 = SW->unk4C + n;
    gfx_decode_image_dispatch(D_007F26B0, (void *)SW->unkB4, 1, 0);
    func_001DAC80();
    func_007D40A0();
    SW->unk90 = func_006BA8B0();
    func_0034F0B0(1);
}

/* What makes a partner speak, by its own and the lead's characters (D_007F1370) and by itself
   (D_007F1320): by unk1078, by unk107A, and by the lead's or its own bad status. */
typedef struct {
    u8 by1078[4];
    u8 by107A[4];
    u8 hurt;
} RemarkRule;

extern RemarkRule D_007F1370[][8];
extern RemarkRule D_007F1320[];
extern u8 D_003967D6[][0x3C];   /* ItemSlot's item id */
extern u32 D_00728500[];
extern f32 D_00249154;
u8 Player_GetHealthLevel(s32 i);
u8 Player_GetVirusLevel(s32 i);

s32 flatten_single_actor_carried_item_ids(DrawObjFull *o, u8 *slots, s32 n);
u8 func_007E7060(DrawObjFull *o, u8 *slots, s32 n);
s16 Char_GetItemRoom(DrawObjFull *o);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *o, u8 kind);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 item);
void func_005860C0(u8 item);
void func_005C63C0(DrawObjFull *o, s32 kind);
void func_005C6420(DrawObjFull *o, s32 kind);
void func_00566860(s16 id);

/* Runs the step D_0024B518 asks for: 1 func_007D4900 or func_007D50F0, 2 func_00838070. */
void func_007D4890(void) {
    if (D_0024B518 != NULL) {
        if (D_0024B518[0] == 1) {
            if (D_0024B518[1] == 0) {
                func_007D4900();
            } else {
                func_007D50F0();
            }
            return;
        }
        if (D_0024B518[0] == 2) {
            func_00838070();
        }
    }
}

s32 func_007D5ED0(void) {
    return D_008534C0[0] != 0;
}

/* The thinking step towards the place it stands at: heads there, waits near it, and ends when
   evaluate_single_policy_interruption_mask_candidate allows. */
s32 func_007E0BC0(DrawObjFull *o) {
    Vec3 to;
    Vec3 pos;
    f32 dist;

    pos = *(Vec3 *)o->unk38;
    if (func_007E37F0(&pos.x) == NULL) {
        o->unkFFC[3] = 0xFF;
    } else {
        if (o->unk54F == 0x2B) {
            return 0;
        }
        dist = flvecCalcDistance(o->unk38, &pos.x);
    }
    switch (o->unkFFC[3]) {
    case 0:
        *(u16 *)o->unk1046 = D_00306590.unkC ? 0x96 : 0x12C;
        if (dist <= 80.0f) {
            o->unkFFC[3] = 2;
            func_006370E0(o, 1, 0);
        } else {
            o->unkFFC[3]++;
            to = pos;
            if (set_single_actor_navigation_destination_candidate(o, &to.x, o->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 1:
        o->unk105A = advance_single_actor_navigation_candidate(o);
        if (o->unk105A < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            o->unkFFC[3]++;
            func_006370E0(o, 1, 0);
        } else if (o->unk105A == 1 && o->unkFF8 == 0) {
            o->unkFFC[3] = 0;
        }
        break;
    case 2:
        if (o->unk54F != 0x2B) {
            o->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (o->unkFFC[3] == 0xFF) {
        o->unkFFC[3] = 0;
        return 1;
    }
    if (o->unkFFC[3] >= 2) {
        return 0;
    }
    if (evaluate_single_policy_interruption_mask_candidate(o, 0x0EF01004) != 0) {
        o->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Flags the partner (unk1048 & 2) when its watched character isn't the enemy unk106E names. */
void func_007E2270(DrawObjFull *o) {
    if ((u8)o->unk106E == 0xFF) {
        o->unk1048 |= 2;
    } else if (D_003FFCA0[(u8)o->unk106E] != (u8 *)o->unk1068) {
        o->unk1048 |= 2;
    }
}

/* Without a target (0x106E) and with func_007E37F0 at its place: half the time. */
s32 func_007E3A20(DrawObjFull *o) {
    f32 p[4];

    *(Point3 *)p = *(Point3 *)o->unk38;
    if (FIELD(o, u16, 0x106E) != 0) {    /* (File 2; object.h has no field there) */
        return 0;
    }
    if (func_007E37F0(p) == NULL) {
        return 0;
    }
    return func_001ADEF0(1) % 100 < 50;
}

/* Whether item entry e can be used here: not a kind with unk16 while unk28 is 0, nor entry 0x54 in
   stage 6. */
s32 func_007E4B20(void *o, ItemEnt *e) {
    if (e->unk28 == 0) {
        if (ItemSlot_GetInfo(e->unk2)->unk16 != 0) {
            return 0;
        }
    }
    if (D_003137BA[0] == 6) {
        if (e->unk28 == 0 && e->unk3 != 0 && e->unk4 == 0x54) {
            return 0;
        }
    }
    return 1;
}

/* For each of the four items on the partner (unkC84) other than the one in hand: loads the first of
   0x101-0x105 its kind (0x18-0x1B) allows. */
void func_007E5A60(DrawObjFull *o) {
    s32 i;
    u8 it;
    s16 kind;
    s32 j;
    s32 n;
    u8 r;

    for (i = 0; i < 4; i++) {
        it = o->unkC84[i];
        if (it != 0 && it != o->unkC7C) {
            kind = D_003967D0[it].unk6;
            if (kind >= 0x17 && kind < 0x1C && kind != 0x17) {
                n = kind - 0x17;
                for (j = 0; j < 5; j++) {
                    r = find_single_carried_item_id_by_type(o, j + 0x101);
                    if (j < n) {
                        combine_single_inventory_pair_and_remove_consumed_id_candidate(o, it, r);
                        break;
                    }
                }
            }
        }
    }
}

/* Of list's items 0x1A2-0x1A4, the one with the least get_single_inventory_priority_byte_candidate; -1 without. */
s8 func_007E85E0(DrawObjFull *o, u8 *list, s32 n) {
    s32 i;
    s8 best = -1;
    u8 low = 0xFF;
    u8 it;
    u16 kind;
    u8 v;

    for (i = 0; i < n; i++) {
        it = list[i];
        if (it != 0) {
            kind = D_003967D0[it].unk6;
            if ((u32)(kind - 0x1A2) <= 1 || kind == 0x1A4) {
                v = get_single_inventory_priority_byte_candidate(o, it);
                if (v < low) {
                    low = v;
                    best = i;
                }
            }
        }
    }
    return best;
}

/* Which of list's n room items with ids 0xF to 0x12 get_single_inventory_priority_byte_candidate rates lowest for obj (-1: none). */
s8 func_007E8790(DrawObjFull *obj, u8 *list, s32 n) {
    s32 i;
    s8 best;
    u8 low;
    u8 rate;

    best = -1;
    low = 0xFF;
    for (i = 0; i < n; i++) {
        if (list[i] != 0 && D_003967D0[list[i]].unk6 >= 0xF && D_003967D0[list[i]].unk6 < 0x13) {
            rate = get_single_inventory_priority_byte_candidate(obj, list[i]);
            if (rate < low) {
                best = i;
                low = rate;
            }
        }
    }
    return best;
}

/* How a partner reacts to the lead's item (0xFF: not): 0xF at low health, 0x10-0x11 by status, 0x12
   by unkBAC against the lead's D_00728500. */
u8 func_007E8930(DrawObjFull *o, s32 item) {
    f32 hp;
    u8 r = 0xFF;

    if (*(s16 *)D_003967F4[(u8)item] <= 0) {
        return r;
    }
    switch (*(u16 *)D_003967D6[(u8)item]) {
    case 0xF:
        hp = (f32)D_00476DD0[0].unk544 / (f32)D_00476DD0[0].unk546;
        if (hp <= D_002492A4) {
            r = 8;
        }
        break;
    case 0x10:
        if (D_00476DD0[0].unkBA0 & 2) {
            r = 7;
        }
        break;
    case 0x11:
        if (D_00476DD0[0].unkBA0 & 1) {
            r = 9;
        }
        break;
    case 0x12:
        if (!((f32)(u32)D_00476DD0[0].unkBAC / (f32)(u32)D_00728500[D_00476DD0[0].unkB98] <= D_00249154)) {
            r = 0xA;
        }
        break;
    }
    return r;
}

/* The item the partner should load: func_007E7060's (while talk state 2) or the one of its own
   (below 0x190) with the most get_single_inventory_priority_byte_candidate. */
u8 func_007E6EF0(DrawObjFull *o) {
    u8 r = 0;
    s32 n;
    u8 it;
    u8 slots[8];
    u8 v;
    s32 i;
    s32 best = -1;
    u8 most = 0;
    s32 j;

    if (o->unkBA4 & 0x2000000) {
        return 0;
    }
    if (o->f2_unk10BA & 0x20) {
        return 0;
    }
    n = flatten_single_actor_carried_item_ids(o, slots, 8);
    for (i = 0; i < n; i++) {
        if (slots[i] == o->unkC7C) {
            slots[i] = 0;
        }
    }
    if (o->unk1077 == 2) {
        r = func_007E7060(o, slots, n);
    }
    if (r == 0) {
        for (j = 0; j < n; j++) {
            it = slots[j];
            if (it != 0 && D_003967D0[it].unk6 < 0x190) {
                v = get_single_inventory_priority_byte_candidate(o, it);
                if (v >= most) {
                    most = v;
                    best = j;
                }
            }
        }
        if (best >= 0) {
            r = slots[best];
        }
    }
    return r;
}

/* match: partner.c has these return u8; this file reads the whole register and masks it itself. */
s32 find_single_carried_compatible_partner_id_candidate(DrawObjFull *o, u8 item);
extern s32 (*D_0083A1D0[])(DrawObjFull *o, u8 *slots, s32 n);

/* By the partner's character, the order to try the three item choices in. */
typedef struct {
    s8 v[8][3];
} ChoiceOrder;
extern ChoiceOrder D_007EFFE0;
extern f32 D_00728774[];

/* The item among slots the partner should pick for the lead: for characters 3 and 7 first by the lead's
   state (low health, status, the partner's status), then by what it can load, by the character's
   choices, and last by flag 0x10; 0 none. 

   match: the range 0x12F-0x132 as one unsigned compare; two compares add an instruction. */
u8 func_007E7060(DrawObjFull *o, u8 *slots, s32 n) {
    u8 best = 0xFF;
    s32 at;
    s32 i;
    DrawObjFull *lead = D_00476DD0;
    f32 low;
    u8 v;
    u8 r;
    u8 own[8];
    ChoiceOrder order;
    s32 m;

    if (o->unkB98 == 3 || o->unkB98 == 7) {
        low = (f32)lead->unk546 * D_00728774[0] / 100.0f;
        if (!(lead->unkBA0 & 8) && lead->unkB9B == 2 && lead->unk544 > 0 && (f32)lead->unk544 < low) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (D_003967D0[slots[i]].unk6 == 0x12C ||
                                      (u32)(D_003967D0[slots[i]].unk6 - 0x12F) <= 3 ||
                                      D_003967D0[slots[i]].unk6 == 0x134 || D_003967D0[slots[i]].unk6 == 0x136 ||
                                      D_003967D0[slots[i]].unk6 == 0x135)) {
                    v = get_single_inventory_priority_byte_candidate(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
        if (lead->unkBA0 & 1) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (D_003967D0[slots[i]].unk6 == 0x12D || D_003967D0[slots[i]].unk6 == 0x134 ||
                                      D_003967D0[slots[i]].unk6 == 0x13A)) {
                    v = get_single_inventory_priority_byte_candidate(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
        if (o->unkBA0 & 2) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (D_003967D0[slots[i]].unk6 == 0x137 || D_003967D0[slots[i]].unk6 == 0x135)) {
                    v = get_single_inventory_priority_byte_candidate(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
    }
    m = flatten_single_actor_carried_item_ids(lead, own, 8);
    for (i = 0; i < m; i++) {
        if (own[i] > 0 && ItemSlot_TestFlags(own[i], 1) && !(u8)find_single_carried_compatible_partner_id_candidate(lead, own[i]) &&
            (r = find_single_carried_compatible_partner_id_candidate(o, own[i])) != 0) {
            return r;
        }
    }
    order = D_007EFFE0;
    for (i = 0; i < 3; i++) {
        r = D_0083A1D0[order.v[o->unkB98][i]](o, slots, n);
        if (r != 0) {
            return r;
        }
    }
    for (at = -1, i = 0; i < n; i++) {
        if (slots[i] != 0 && ItemSlot_TestFlags(slots[i], 0x10)) {
            v = get_single_inventory_priority_byte_candidate(lead, slots[i]);
            if (v < best) {
                best = v;
                at = i;
            }
        }
    }
    if (at >= 0) {
        return slots[at];
    }
    return 0;
}

/* The partner says kind's line (unkB98 6 has a second set): with none left, first reloads the
   item that gives it; sound, when set, plays after. */
s32 func_007E9040(DrawObjFull *o, s32 kind, s16 sound) {
    s8 how = 0;
    s16 a;
    s16 b;
    s8 from;
    u8 item;
    s32 i;

    a = Char_GetItemRoom(o);
    b = o->unkB98 == 6 ? (s16)count_category_special_bank_capacity_for_active_resource_content_candidate(o, (u8)kind) : 0;
    if ((u8)kind == 0) {
        return 0;
    }
    if (a + b <= 0) {
        from = 0;
        item = 0;
        for (i = 0; i < 4; i++) {
            if (o->unkC84[i] != 0 && ItemSlot_GetInfo(o->unkC84[i])->unk15 <= 0 && get_single_inventory_priority_byte_candidate(o, o->unkC84[i]) > 0) {
                item = o->unkC84[i];
                from = 1;
            }
        }
        if (o->unkB98 == 6) {
            for (i = 0; i < 4; i++) {
                if (o->unkC88[i + 1] != 0 && ItemSlot_GetInfo(o->unkC88[i + 1])->unk15 <= 0 &&
                    get_single_inventory_priority_byte_candidate(o, o->unkC88[i + 1]) > 0) {
                    item = o->unkC88[i + 1];
                    from = 2;
                }
            }
        }
        if (from != 0 && remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, item) == 0) {
            func_005860C0(item);
            how = from;
        }
    } else if (a > 0) {
        how = 1;
    } else if (b > 0) {
        how = 2;
    }
    switch (how) {
    case 1:
        func_005C63C0(o, kind);
        break;
    case 2:
        func_005C6420(o, kind);
        break;
    default:
        return 0;
    }
    if (sound > 0) {
        func_00566860(sound);
    }
    return 1;
}

/* What the first player is told about item (its D_003967F4 count 0 or less) by status and health. */
u8 func_007E8AD0(DrawObjFull *o, u8 item) {
    f32 hp;
    s32 status;
    u8 r = 0;

    if (*(s16 *)D_003967F4[item] > 0) {
        return 0;
    }
    hp = (f32)D_00476DD0[0].unk544 / (f32)D_00476DD0[0].unk546;
    status = D_00476DD0[0].unkBA0;
    if (status & 2) {
        r = Char_FindItemSlot(o, 0x137);
    } else if (hp <= D_002492A4) {
        r = Char_FindItemSlot(o, 0x136);
    } else if (status & 1) {
        r = Char_FindItemSlot(o, 0x13A);
    }
    return r;
}

/* For a lead's request item (0x136, 0x137, 0x13A, 0x13C), picks the partner's item among its 0xF-0x12
   (the one asked for first, an empty one at once) into *out; 1 when the item picked isn't needed. */
#ifdef NON_MATCHING   /* build.py cannot place its .lit4 constants; registers also differ */
u8 func_007E8BA0(DrawObjFull *o, u8 item, u8 *out) {
    u8 r = 0;
    u8 state = 3;
    u8 need = 0;
    u16 kind;
    u8 slots[8];
    s32 n;
    s32 i;
    DrawObjFull *lead;
    ItemSlot *e;
    u8 slot;
    u16 id;

    switch (*(u16 *)D_003967D6[item]) {
    case 0x136:
        kind = 0xF;
        lead = D_00476DD0;
        if ((f32)lead->unk544 / (f32)lead->unk546 <= 0.6f) {
            need |= 1;
        }
        if ((f32)o->unk544 / (f32)o->unk546 <= 0.6f) {
            need |= 2;
        }
        break;
    case 0x137:
        kind = 0x10;
        if (D_00476DD0[0].unkBA0 & 2) {
            need |= 1;
        }
        if (o->unkBA0 & 2) {
            need |= 2;
        }
        break;
    case 0x13A:
        kind = 0x11;
        if (D_00476DD0[0].unkBA0 & 1) {
            need |= 1;
        }
        if (o->unkBA0 & 1) {
            need |= 2;
        }
        break;
    case 0x13C:
        kind = 0x12;
        if (!((f32)(u32)D_00476DD0[0].unkBAC / (f32)(u32)D_00728500[D_00476DD0[0].unkB98] <= 0.3f)) {
            need |= 1;
        }
        if (!((f32)(u32)o->unkBAC / (f32)(u32)D_00728500[o->unkB98] <= 0.5f)) {
            need |= 2;
        }
        break;
    }
    n = flatten_single_actor_carried_item_ids(o, slots, 8);
    for (i = 0; i < n; i++) {
        /* @bug: tests the first slot instead of slot i. */
        if (slots[0] != 0) {
            slot = slots[i];
            e = &D_003967D0[slot];
            id = e->unk6;
            if (id >= 0xF && id <= 0x12) {
                if (e->unk24 == 0) {
                    *out = slot;
                    state = 0;
                    break;
                } else if (state > 1 && kind == id) {
                    *out = slot;
                    state = 1;
                } else if (state > 2 && kind != id) {
                    *out = slot;
                    state = 2;
                }
            }
        }
    }
    switch (state) {
    case 0:
        if (need == 2) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    case 1:
        switch (*(u16 *)D_003967D6[*out]) {
        case 0xF:
            if (need == 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x10:
            if (need & 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x11:
            if (need & 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x12:
            if (need == 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        }
        break;
    case 2:
        if (need == 2) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    }
    return r;
}
#endif


/* The partner's remark fields as these set them (File 2's layout). */
typedef struct {
    u8 unk0[0x10BC];
    u8 unk10BC;             /* 0x10BC */
    u8 unk10BD;             /* 0x10BD */
    u8 unk10BE;             /* 0x10BE */
    u8 unk10BF;
    s16 unk10C0;            /* 0x10C0 */
    s16 unk10C2;            /* 0x10C2 */
} RemarkOrder;

extern u8 D_007F1E70[][8];      /* by character and the lead's: unk1077's start */

/* Starts a computer partner over: its AI's fields, the timers (random, half at 30 frames a second) and
   mode 0. */
void func_007E9290(DrawObjFull *o) {
    *(u8 *)D_008534C0 = 0;
    if (o->isNpc != 0) {
        func_006605C0(0, o->kind);
        publish_single_actor_control_byte_candidate(o, 0);
        o->unk105B = 0xFF;
        o->unk1064 = 0;
        o->unkFF1 = 0;
        ((RemarkOrder *)o)->unk10BC = 0;
        ((RemarkOrder *)o)->unk10BD = 0;
        ((RemarkOrder *)o)->unk10BE = 0;
        ((RemarkOrder *)o)->unk10C0 = 0;
        ((RemarkOrder *)o)->unk10C2 = 0;
        o->unk107C = 0xFFFF;
        o->unk1083 = 0;
        o->unk1072 = 0x3C;
        o->unk1034 = 0;
        o->unk10A0 = -1;
        o->f2_unk10BA = 0;
        o->unk1077 = D_007F1E70[o->unkB98][D_00476DD0[0].unkB98];
        FIELD(o, u16, 0x10B2) = WAIT_FRAMES(0x1C20, 0x1C20);
        FIELD(o, u16, 0x10D4) = WAIT_FRAMES(0x708, 0xE10);
        FIELD(o, u16, 0x106E) = WAIT_FRAMES(0x1A4, 0xB4);
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        set_single_actor_action_and_clear_substates(o, 0);
        func_007E97D0(o, 0);
    }
}

/* Puts partner o in mode n of the stage's table (by the lead's and its own character), with the
   mode's entry. */
/* (File 2's 0x10D8-0x10F3; object.h has no fields there.) */
void func_007E97D0(DrawObjFull *o, u32 n) {
    s32 mode = 0x309;
    u32 count;
    StageRows *s;
    u8 *rows;
    DrawObjFull *lead = D_00476DD0;

    for (s = D_007F23C0, rows = NULL; s->stage != -1; s++) {
        if (s->stage == D_003137BA[0]) {
            rows = s->rows;
            count = s->count;
            break;
        }
    }
    if (rows == NULL) {
        mode = 0;
    }
    if (n >= count) {
        mode = 0;
    }
    if (mode == 0x309) {
        mode = rows[lead->unkB98 + n * 0x40 + o->unkB98 * 8];
        if (mode >= 0x57U) {
            mode = 0;
        }
    }
    o->mode = n;
    o->f2_unk100C = mode;
    FIELD(o, ModeEntry *, 0x10D8) = &D_007F0000[mode];
    memcpy((u8 *)o + 0x10DC, &D_007F0000[mode], 8);
    memset((u8 *)o + 0x10E4, 0, 8);
    memset((u8 *)o + 0x10EC, 0, 8);
}

/* Gives the three players the area's mode (D_008391A0). */
void func_007E98E0(void) {
    StageAreas *s;
    u8 *rows;
    s32 mode = 0;
    u32 i;

    for (s = D_008391A0, rows = NULL; s->stage != -1; s++) {
        if (s->stage == D_003137BA[0]) {
            rows = s->rows;
            break;
        }
    }
    if (rows != NULL) {
        for (; rows[0] != 0xFF; rows += 7) {
            if (rows[0] == D_003137BC[0] && rows[1] == D_003137BE[0]) {
                mode = rows[2];
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        func_007E97D0(&D_00476DD0[i], mode);
    }
}

/* Once a frame, every player: remembers its states and sets what it has to say (f2_unk1094). */
void func_007E9620(void) {
    s32 i;
    DrawObjFull *p;
    DrawObjFull *lead = D_00476DD0;
    RemarkRule *r;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        p->unk1082 = 0;
        p->f2_unk1094[1] = 0;
        p->f2_unk1094[0] = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        p->unk106F = p->unk54F;
        p->unk1079 = p->unk1078;
        p->unk107B = p->unk107A;
        p->unk1078 = Player_GetHealthLevel(i);
        p->unk107A = Player_GetVirusLevel(i);
        /* match: the index in this order. */
        r = (RemarkRule *)((u8 *)D_007F1370 + (lead->unkB98 * 9 + p->unkB98 * 72));
        if (r->by1078[lead->unk1078] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (r->by107A[lead->unk107A] != 0) {
            p->f2_unk1094[0] = 1;
        }
        if (((lead->unkBA0 & 1) || (lead->unkBA0 & 2)) && r->hurt != 0) {
            p->f2_unk1094[0] = 1;
        }
        r = &D_007F1320[p->unkB98];
        if (r->by1078[p->unk1078] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (r->by107A[p->unk107A] != 0) {
            p->f2_unk1094[1] = 1;
        }
        if (((p->unkBA0 & 1) || (p->unkBA0 & 2)) && r->hurt != 0) {
            p->f2_unk1094[1] = 1;
        }
    }
}

void func_007E99D0(u8 *arg0) {
    s32 var_a1;
    u8 *temp_a0;

    var_a1 = 0;
    *(s32 *)((u8 *)arg0 + 0xF90) = 0;
    *(s32 *)((u8 *)arg0 + 0xF88) = 0;
    *(s32 *)((u8 *)arg0 + 0xF94) = 0;
    do {
        temp_a0 = arg0 + (var_a1 * 8);
        var_a1 += 1;
        *(s16 *)((u8 *)temp_a0 + 0xFA8) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAA) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAC) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAE) = 0;
    } while (var_a1 < 2);
    *(s8 *)((u8 *)arg0 + 0x100E) = 1;
    *(s8 *)((u8 *)arg0 + 0x100F) = 0;
    *(s8 *)((u8 *)arg0 + 0x10BC) = 0;
    if ((*(u8 *)0x3137B2 == 0) && (*(u8 *)((u8 *)arg0 + 0x100D) == 0) && (*(u8 *)((u8 *)arg0 + 0xBE8) == 0) && (*(u8 *)0x49135D == 0) && !(*(s32 *)((u8 *)arg0 + 0xBB8) & 0x40)) {
        func_007E9AD0(arg0, var_a1);
        if (*(u16 *)((u8 *)arg0 + 0x10BA) & 0x800) {
            *(u16 *)((u8 *)arg0 + 0x546) = (u16) (*(u16 *)((u8 *)arg0 + 0x546) | 4);
        }
        dispatch_single_actor_goal_with_immediate_reentry_candidate(arg0);
        if (*(u8 *)((u8 *)arg0 + 0x1077) != 0) {
            dispatch_single_actor_off_room_action_candidate(arg0);
            return;
        }
        dispatch_single_actor_action_unless_paused_candidate(arg0);
    }
}

#ifdef NON_MATCHING   /* n and ok take each other's registers */
extern s8 D_007F15E0[];
extern f32 D_0024925C;     /* two of .lit4's constants */
extern f32 D_00249238;

/* Whether the partner takes up kind k about other, by chance (D_007F15E0, scaled by its two flags); kind 3
   once per room. */
s32 func_007EA580(DrawObjFull *o, DrawObjFull *other, s32 k) {
    f32 chance = (D_007F15E0 + o->unk1077 + other->unkB98 * 12)[k * 3];
    s32 ok;
    s32 here;
    u16 r;
    s32 n;

    if (k == 3) {
        here = 0;
        if (o->unk1E2 == o->unk107C) {
            here = 1;
        }
        if (here) {
            return 0;
        }
    } else {
        if (o->f2_unk1094[0] != 0) {
            chance *= D_0024925C;
        }
        if (o->f2_unk1094[1] != 0) {
            chance *= D_00249238;
        }
    }
    n = (s32)chance;
    ok = 0;
    if (n >= 100) {
        ok = 1;
    } else if (chance <= 0.0f) {
        ok = 0;
    } else if ((r = func_001ADEF0(1)) != 0 && r % 100 <= n) {
        ok = 1;
    }
    if (ok) {
        return 1;
    }
    if (k == 3) {
        o->unk107C = o->unk1E2;
    }
    return 0;
}
#endif

/* The partner's thinking step 0xB: waits for unkFF8 to clear, then picks by 0xCBE. */
s32 func_007EDB70(DrawObjFull *o) {
    if (o->unkFFC[0] == 0) {
        o->unkFFC[0]++;
        set_single_actor_action_and_clear_substates(o, 0xB);
    }
    if (o->unkFF8 == 0) {
        if (o->unk1096 != 0 && service_single_actor_inventory_event_mask_candidate(o) != 0) {
            return 1;
        }
        switch (FIELD(o, u16, 0xCBE)) {    /* (File 2) */
        case 0x3201:
        case 0x2B02:
        case 0xA0:
            set_single_actor_goal_and_clear_nested_state_candidate(o, 3);
            break;
        case 0x2CF4:
        default:
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            break;
        }
    }
    return 0;
}

/* Of D_00725530's row, which of four columns is greatest for p's id (Char_FindItemSlot 0x19E on). */
s32 func_007EE0E0(DrawObjFull *o, u8 *p) {
    u32 i;
    s32 who;
    s16 *tbl = D_00725530[D_0049135A[0] & 3];
    s16 best;
    s32 n;

    if (p == NULL) {
        return 0;
    }
    n = FIELD(p, s16, 0x62);
    best = tbl[n];
    who = 0;
    for (i = 0; i < 4; i++) {
        if (best < tbl[i * 8 + n]) {
            best = tbl[i * 8 + n];
            who = i;
        }
    }
    return Char_FindItemSlot(o, who + 0x19E);
}

extern Zone *D_0023BD90;        /* the room's zones */
f32 flvecCalcDistance(const f32 *a, const f32 *b);

#ifdef NON_MATCHING   /* the 10000 range is converted at run time and the walk is entered at its test (15) */
/* Whether height y is within zone z (200 under it at most). */
static inline s32 ZoneAtHeight(Zone *z, f32 y) {
    s32 r = 0;

    if (z->top > y) {
        if (z->top <= 200.0f + y) {
            r = 1;
        }
    } else if (z->top < y) {
        if (!(z->bottom < y)) {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* The nearest on kind 7 zone of id 4 at pos's height (within 10000); pos moves to its centre. */
#pragma push
#pragma optimize_for_size off
Zone *func_007E37F0(f32 *pos) {
    Zone *z;
    Zone *found = NULL;
    f32 min = 10000;
    Vec3 at;
    Vec3 best;
    f32 d;

    best = *(Vec3 *)pos;
    z = D_0023BD90;
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (z->unk3D != 0) {
            z = z->next;
            continue;
        }
        if (z->kind != 7) {
            z = z->next;
            continue;
        }
        if (z->unk4C != 4) {
            z = z->next;
            continue;
        }
        if (ZoneAtHeight(z, pos[1])) {
            at.x = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) / 4;
            at.y = z->top;
            at.z = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) / 4;
            d = flvecCalcDistance(pos, &at.x);
            if (d <= min) {
                min = d;
                found = z;
                best = at;
            }
        }
        z = z->next;
    }
    *(Vec3 *)pos = best;
    return found;
}
#pragma pop
#endif

/* The partner's step beside the lead: while what the lead does matches unkFFC[3], goes to him, remarks on
   arriving and waits there up to 300 frames. */
s32 func_007EC8F0(DrawObjFull *o) {
    s32 wait;
    DrawObjFull *lead = D_00476DD0;
    f32 dist = D_00386110[o->kind][lead->kind].dist;
    f32 near;
    Vec3 to;
    Vec3 pos;

    FIELD(o, u16, 0x10D4) = WAIT_FRAMES(0x708, 0xE10);
    wait = 0;
    switch (o->unkFFC[3]) {
    case 0:     /* match: listed, so the 1 below isn't shared with the compare */
    default:
        if (!(lead->unkBA0 & 8)) {
            wait = 1;
        }
        near = 80.0f;
        break;
    case 1:
        if (lead->unk54F != 0x30 || !(lead->unkBA4 & 0x1000000)) {
            wait = 1;
        }
        near = 80.0f;
        break;
    case 2:
        if (lead->unk54F != 0x25) {
            wait = 1;
        }
        near = 100.0f;
        break;
    case 3:
        if (lead->unkB9B != 2) {
            wait = 1;
        }
        if (o->unk54F == 0x16) {
            set_single_actor_goal_and_clear_nested_state_candidate(o, 2);
            return 0;
        }
        near = 80.0f;
        break;
    }
    if (o->unk1E2 != lead->unk1E2) {
        wait = 1;
    }
    if (wait) {
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        set_single_actor_action_and_clear_substates(o, 0);
        return 0;
    }
    switch (o->unkFFC[0]) {
    case 0:
        o->unk1000[0] = 300;
        if (dist <= near) {
            o->unkFFC[0] = 2;
            queue_single_actor_reaction_from_policy_candidate(o, 0xD);
            set_single_actor_action_and_clear_substates(o, 7);
            o->unk1008[3] = o->unkFFC[3];
        } else {
            o->unkFFC[0]++;
            pos = *(Vec3 *)lead->unk38;
            to = pos;
            if (set_single_actor_navigation_destination_candidate(o, &to.x, lead->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 1:
        o->unk105A = advance_single_actor_navigation_candidate(o);
        if (o->unk105A < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= near) {
            o->unkFFC[0]++;
            queue_single_actor_reaction_from_policy_candidate(o, 0xD);
            set_single_actor_action_and_clear_substates(o, 7);
            o->unk1008[3] = o->unkFFC[3];
        } else if (o->unk105A == 1 && o->unkFF8 == 0) {
            o->unkFFC[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= near)) {
            o->unkFFC[0] = 0;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask_candidate(o, 0xFBE)) {
        wait = 1;
    }
    if (o->unk1000[0] == 0) {
        wait = 1;
    } else {
        o->unk1000[0]--;
    }
    if (lead->unk1E2 != o->unk1E2) {
        wait = 1;
    }
    if (wait) {
        set_single_actor_action_and_clear_substates(o, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
    }
    return 0;
}

extern Vec3 D_008055E0[];       /* by character: the lead's place the partner walks to */

/* The partner's step bringing the lead his item (unk10AC): walks to him (and back to where he was), waits
   within 200, and hands over; gives up when the lead is busy or gone or the item is. */
s32 func_007ECFC0(DrawObjFull *o) {
    s32 wait = 0;
    DrawObjFull *lead = D_00476DD0;
    f32 dist = D_00386110[o->kind][lead->kind].dist;
    Vec3 pos;
    s32 place;

    o->unk108A = 0;
    FIELD(o, u16, 0x10B2) = WAIT_FRAMES(0x1C20, 0x1C20);
    if (test_single_actor_goal_interruption_mask_candidate(o, 0x986)) {
        wait = 1;
    }
    switch (o->unk54F) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        wait = 1;
        break;
    }
    if (test_other_single_actor_busy_state_candidate(o, lead)) {
        wait = 1;
    }
    if (lead->unk1E2 != o->unk1E2) {
        wait = 1;
    }
    if ((u8)func_005C5EC0(o, o->unk108C[0]) == 0xFF) {
        wait = 1;
    }
    if (wait) {
        if (o->unk54F == 0x15) {
            o->unkFFC[0] = 5;
            if (o->unkFF8 == 9) {
                o->unk1008[0] = 2;
            }
        } else {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
    }
    switch (o->unkFFC[0]) {
    case 0:
        o->unk1000[0] = 1;
        queue_single_actor_reaction_from_policy_candidate(o, 0xE);
    case 1:
        if (dist <= 200.0f) {
            o->unkFFC[0] = 4;
            set_single_actor_action_and_clear_substates(o, 9);
        } else {
            o->unkFFC[0]++;
            pos = *(Vec3 *)lead->unk38;
            D_008055E0[o->kind] = pos;
            place = (s8)select_single_actor_position_node_query_mode_candidate(lead, &pos.x, 1);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            copy_single_room_node_xyz(&pos.x, lead->unk1E2, place);
            if (set_single_actor_navigation_destination_candidate(o, &pos.x, lead->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 2:
        o->unk105A = advance_single_actor_navigation_candidate(o);
        if (o->unk105A < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= 200.0f) {
            if (!test_single_actor_busy_state_candidate(o)) {
                o->unkFFC[0] = 4;
                set_single_actor_action_and_clear_substates(o, 9);
            }
        } else if (o->unk105A == 1 && o->unkFF8 == 0) {
            o->unkFFC[0]++;
            pos = D_008055E0[o->kind];
            if (set_single_actor_navigation_destination_candidate(o, &pos.x, lead->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 3:
        o->unk105A = advance_single_actor_navigation_candidate(o);
        if (o->unk105A < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= 200.0f) {
            if (!test_single_actor_busy_state_candidate(o)) {
                o->unkFFC[0] = 4;
                set_single_actor_action_and_clear_substates(o, 9);
            }
        } else if (o->unk105A == 1 && o->unkFF8 == 0) {
            if (o->unk1000[0] == 0) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            } else {
                o->unk1000[0]--;
                o->unkFFC[0] = 1;
            }
        }
        break;
    case 4:
        if (o->unk54F != 0x15) {
            break;
        }
        o->unk1000[0] = 0x96;
        o->unkFFC[0]++;
    case 5:
        if (o->unk1000[0] == 0) {
            o->unkFFC[0]++;
            o->unk1008[0] = 2;
        } else {
            o->unk1000[0]--;
        }
    case 6:
        if (o->unk54F != 0x15 && o->unkFF8 == 0) {
            o->unk1096 = 0xF;
            if (service_single_actor_inventory_event_mask_candidate(o)) {
                return 1;
            }
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        }
        break;
    }
    return 0;
}

/* A partner's remark table entry (D_007F1640, 0x23 bytes): by danger level three remarks and the chance of one
   for each character. */
typedef struct {
    s8 kind;                /* 0x00: 1: half the time with a gesture, 2: always */
    s8 unk1;                /* 0x01 */
    u8 say[3][3];           /* 0x02: per danger level (0 ends) */
    s8 chance[3][8];        /* 0x0B: percent, per level and character */
} Remark2;

extern Remark2 D_007F1640[];
extern u8 D_003137AC[];         /* (File 2's options, +0xC) 1: 30 frames a second */

/* Has the partner make remark id (bit 0x80: remark 9 straight away), by chance for its character and danger
   level; with a gesture (7) when the entry's kind asks. */
void func_007EDED0(DrawObjFull *obj, s32 id) {
    RemarkOrder *o = (RemarkOrder *)obj;
    s32 gesture;
    Remark2 *r = &D_007F1640[id & 0x7F];
    u8 say = 0;
    s32 next;

    /* match: the chance read summed in this order; chance[unk1077][unkB98] adds the row first */
    if (func_001ADEF0(1) % 100 < *(r->chance[0] + obj->unkB98 + obj->unk1077 * 8)) {
        switch (r->kind) {
        default:
            gesture = 0;
            break;
        case 1:
            gesture = func_001ADEF0(1) & 1;
            break;
        case 2:
            gesture = 1;
            break;
        }
        if (id & 0x80) {
            say = 9;
        } else if ((next = r->say[obj->unk1077][0]) != 0) {
            say = next;
            if (func_001ADEF0(1) % 100 >= 70) {
                if ((next = r->say[obj->unk1077][1]) != 0) {
                    say = next;
                    if (func_001ADEF0(1) % 100 >= 70) {
                        next = r->say[obj->unk1077][2];
                        if (next == 0) {
                            say = r->say[obj->unk1077][0];
                        } else {
                            say = next;
                        }
                    }
                }
            }
        }
        if (say != 0) {
            if (gesture != 0) {
                o->unk10BD = 7;
                o->unk10C0 = r->unk1;
                o->unk10BE = say;
                o->unk10C2 = D_003137AC[0] != 0 ? 0x1F : 0x3E;
            } else {
                o->unk10BD = say;
                o->unk10C0 = r->unk1;
                o->unk10BE = 0;
                o->unk10C2 = 0;
            }
        }
    }
}
