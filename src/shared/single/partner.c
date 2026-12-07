// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "sgl.h"
#include "item.h"

#ifdef VERSION_F2   /* File 2 names the partner's per-frame look func_007E9AD0 */
#define func_00822520 func_007E9AD0
#endif

typedef struct {
    f32 v[3];
} F3;

extern s32 D_0023C264;
extern Zone *D_0084E0A0[];      /* the zones by the partner (collect_actor_current_or_forward_region_candidates_candidate) */
f32 flvecCalcDistance(const f32 *a, const f32 *b);
#ifdef VERSION_F2   /* the partner status that rules out other rooms' links */
#define PARTNER_NO_LINKS 0x20
#else
#define PARTNER_NO_LINKS 0x80
#endif

#ifdef VERSION_F2   /* File 2: how 1 adds flag 2 */
s8 find_group_zero_node_with_segment_filter_candidate(f32 *pos, s32 id, s32 how);
s8 find_nearest_group_zero_room_node_candidate(f32 *pos, s32 id, s32 how);
#else
s8 find_group_zero_node_with_segment_filter_candidate(f32 *pos, s32 id);
s8 find_nearest_group_zero_room_node_candidate(f32 *pos, s32 id);
#endif
s8 dispatch_single_room_route_policy_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode);

/* SINGLE.BIN: the computer-controlled partners' AI state. */

s32 admit_single_cross_room_link_condition_candidate(DrawObjFull *obj, SglLink *l);

#pragma optimization_level 4

/* The links out of room id's variant that obj can take and a way reaches (dispatch_single_room_route_policy_candidate, from place
   to the link's place, or back with reverse): lists them nearest first with each way's next two places and
   their positions (not with noPaths); how many. */
s32 collect_and_sort_admitted_cross_room_links_candidate(DrawObjFull *obj, s32 id, s32 variant, s32 place, u16 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths) {
    f32 cost[16];
    F3 p;
    F3 q;
    f32 d;
    s16 link;
    s8 a;
    s8 b;
    u8 t;
    s32 i;
    s32 n;
    s32 j;
    s8 r;
    SglLink *l;

    n = 0;
    l = D_0084E2A0.links;
    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (used[i] == 0 && l->room == id && l->variant == variant && admit_single_cross_room_link_condition_candidate(obj, l) != 0) {
            if (reverse == 0) {
                r = dispatch_single_room_route_policy_candidate(obj, id, place, l->place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            } else {
                r = dispatch_single_room_route_policy_candidate(obj, id, l->place, place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            }
            if (r != -1) {
                idx[n] = i;
                cost[n] = d;
                if (noPaths == 0) {
                    na[n] = a;
                    nb[n] = b;
                    pa[n] = p;
                    pb[n] = q;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cost[i] > cost[j]) {
                t = idx[i];
                d = cost[i];
                idx[i] = idx[j];
                cost[i] = cost[j];
                idx[j] = t;
                cost[j] = d;
                if (noPaths == 0) {
                    a = na[i];
                    b = nb[i];
                    p = pa[i];
                    q = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = p;
                    pb[j] = q;
                }
            }
        }
    }
    return n;
}

#pragma optimization_level reset


typedef struct {
    u8 unk0[8];         /* 0x00: copied to the partner's unk10B0 */
    u8 unk8[0x38 - 8];
} PartnerMode;          /* 0x38 */

extern PartnerMode D_00838860[0x14];
extern u8 D_008534C0[];

void register_unique_room_entity_kind_and_id_in_first_free_slot(u8 type, s16 id);
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, s32 id, u8 *b, s32 player);
void memcpy(void *dst, const void *src, s32 n);
void *memset(void *p, s32 c, u32 n);
void publish_single_actor_control_byte_candidate(DrawObjFull *obj, s8 v);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v);
void select_single_actor_weight_profile_candidate(DrawObjFull *obj, s32 mode);

extern DrawObjFull D_00476DD0[8];   /* the players */
extern u8 D_00838CD0[][2][9];       /* per character, partner or not: by unk1078 (0-3), unk107A
                                       (4-7), and 8 for 0xBA0 & 3 */
s32 Player_GetHealthLevel(s32 player);
s32 Player_GetVirusLevel(s32 player);

/* Every player's per-frame AI inputs: what changed since last frame and whether it is in
   danger (unk1077). */
void refresh_eight_single_actor_status_snapshots_candidate(void) {
    s32 i;
    DrawObjFull *p;
    u8 *t;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        p->unk1082 = 0;
        p->unk1077 = 0;
        if (p->unk1076 != p->unk1075) {
            p->unk1082 = 1;
        }
        p->unk1076 = p->unk1075;
        p->unk106F = p->unk54F;
        p->unk1079 = p->unk1078;
        p->unk107B = p->unk107A;
        p->unk1078 = Player_GetHealthLevel(i);
        p->unk107A = Player_GetVirusLevel(i);
        t = &D_00838CD0[0][0][p->isNpc * 9 + p->unkB98 * 18];
        if (t[p->unk1078]) {
            p->unk1077 = 1;
        }
        if (t[4 + p->unk107A]) {
            p->unk1077 = 1;
        }
        if (((p->unkBA0 & 1) || (p->unkBA0 & 2)) && t[8]) {
            p->unk1077 = 1;
        }
    }
}

/* A stick as Ctrl keeps it. */
typedef struct {
    s16 mag;
    s16 angle;
    s16 x;
    s16 y;
} CtrlStick;

void func_00822520(DrawObjFull *obj);
void reevaluate_single_actor_goal_from_priority_weights_candidate(DrawObjFull *obj);
void synthesize_single_actor_off_room_state_code_candidate(DrawObjFull *obj);
extern s32 (*D_00839240[])(DrawObjFull *obj);  /* the thinking steps (by unkFF4): 1 to go on */
extern void (*D_008394D0[])(DrawObjFull *obj); /* the moving steps while unk105B (by unkFF8) */
extern void (*D_00839460[])(DrawObjFull *obj); /* the moving steps (by unkFF8) */
extern u8 D_0048C01D[];

s32 get_single_room_node_count(s32 id);
s8 select_single_character_seven_item_for_other_actor_candidate(DrawObjFull *obj, DrawObjFull *player, u8 *item);
s32 single_actor_dynamic_state_busy_candidate(DrawObjFull *obj);

/* The partner picks what to think about (set_single_actor_goal_and_clear_nested_state_candidate's step) when it may: the urgent cases
   first, then its strongest wish (unk10C8). */
void reevaluate_single_actor_goal_from_priority_weights_candidate(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    DrawObjFull *other;
    s32 i;
    u8 best;
    u8 sel;

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    if (obj->unk1074 == 0) {
        return;
    }
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0x1A:
    case 0x27:
    case 0x31:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return;
    }
    if (obj->unkBA4 & 0x4010000) {
        return;
    }
    if (get_single_room_node_count(obj->unk1E2) == 0) {
        return;
    }
    obj->unk1083 = 0;
    if (obj->unkBA0 & 8) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 13);
        return;
    }
    if (obj->unk54F == 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 14);
        return;
    }
    if (me->unk1E2 == obj->unk1E2 && obj->unk1081 == 0 && other->unkFF4 != 10) {
        if (me->unkBA0 & 8) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->unkFFC[3] = 0;
            return;
        }
        if (me->unk54F == 0x30 && (me->unkBA4 & 0x1000000)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->unkFFC[3] = 1;
            return;
        }
        if (me->unk54F == 0x25) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 10);
            obj->unkFFC[3] = 2;
            return;
        }
    }
    if (obj->unk1080 == 1) {
        obj->unk1090 = me->unkC7F;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 11);
        return;
    }
    if (obj->unk108A != 0 && obj->unk1E2 == me->unk1E2) {
        obj->unk108A = 0;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 12);
        return;
    }
    if (obj->unkB98 == 7 && me->unk1E2 == obj->unk1E2 &&
        select_single_character_seven_item_for_other_actor_candidate(obj, me, (u8 *)&obj->unk1090) != 0) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 15);
        return;
    }
    sel = 0xFF;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < obj->unk10C8[i]) {
            best = obj->unk10C8[i];
            sel = i;
        }
    }
    switch (sel) {
    case 0:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 3);
        break;
    case 1:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 4);
        break;
    case 2:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        break;
    case 3:
        if (single_actor_dynamic_state_busy_candidate(obj) == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 5);
        } else {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
        }
        break;
    case 4:
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 1);
        break;
    }
}

s8 choose_weighted_admitted_room_node_candidate(DrawObjFull *obj, s32 not, s32 room, s32 check);
void clear_single_actor_link_visits_and_all_room_occupancy(s32 n);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place);
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj);
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place);
u16 func_001ADEF0(s32 n);

/* A random wait: 1-hi (at least lo) half-seconds, in frames. */
s32 make_single_actor_random_counter_multiple_of_thirty_candidate(s32 lo, s32 hi) {
    s32 n = func_001ADEF0(1) & 0xFFFF;

    if (n != 0) {
        n %= hi;
    }
    n++;
    if (n < lo) {
        n = lo;
    }
    return n * 30;
}
s32 test_single_actor_busy_state_candidate(DrawObjFull *obj);
void select_nearby_unclaimed_room_record_candidate(DrawObjFull *obj);
extern u16 D_003065AC[];        /* the room we're in */
s32 test_resource_contact_actor_selector_and_expected_boolean_candidate(Zone *z, DrawObjFull *obj);
s32 Item_CanTake(u8 who, u8 item);
u8 *ItemSlot_GetInfo(u8 item);
u8 find_single_carried_item_id_by_type(DrawObjFull *obj, u16 id);
s32 Item_GetCombineKind(u8 a, u8 b);
s32 Char_GetItemRoom(DrawObjFull *obj);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *obj, s32 item);
s32 ItemSlot_TestFlags(u8 item, s32 flag);

/* Whether the partner can take item: 1 it has room (Char_GetItemRoom, two for 0x20000 items),
   3 character 6 in her extra slots, 4 it combines (3) with one it has (in *at), 2 by using up an
   item of its own; 0 not. */
s32 classify_single_item_capacity_or_combination_candidate(DrawObjFull *obj, u8 item, u8 *at);
#ifdef NON_MATCHING   /* one instruction short; register allocation differs */
static inline s32 S32Val(s32 v) { return v; }
s32 classify_single_item_capacity_or_combination_candidate(DrawObjFull *obj, u8 item, u8 *at) {
    s32 need = ItemSlot_TestFlags(item, 0x20000) != 0 ? 2 : 1;
    s32 room = Char_GetItemRoom(obj);
    s32 extra;
    s32 i;
    u8 k;

    if (room >= need) {
        return 1;
    }
    if (obj->unkB98 == 6) {
        extra = count_category_special_bank_capacity_for_active_resource_content_candidate(obj, item);
        if (extra >= need) {
            return 3;
        }
    }
    k = find_single_carried_item_id_by_type(obj, D_003967D0[item].unk6);
    if ((s32)k > 0 && (s16)Item_GetCombineKind(item, k) == 3) {
        *at = k;
        return 4;
    }
    for (i = 0; i < 4; i++) {
        if (obj->unkC84[i] != 0 && ItemSlot_GetInfo(obj->unkC84[i])[0x15] <= 0 &&
            (ItemSlot_TestFlags(obj->unkC84[i], 0x20000) != 0 ? 2 : 1) + S32Val(room) >= need) {
            return 2;
        }
    }
    if (obj->unkB98 == 6) {
        for (i = 0; i < 4; i++) {
            if (obj->unkC84[i] != 0 && ItemSlot_GetInfo(obj->unkC88[i + 1])[0x15] <= 0 &&
                (ItemSlot_TestFlags(obj->unkC88[i + 1], 0x20000) != 0 ? 2 : 1) + S32Val(extra) >= need) {
                return 2;
            }
        }
    }
    return 0;
}
#endif

extern u8 D_00839D20[][5];      /* per character: the order plan_single_inventory_keep_or_replace_candidate gives items up in */
extern s32 (*D_0083A1D0[])(DrawObjFull *obj, u8 *drop, s32 n);
#ifdef VERSION_F2
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots, s32 max);
void func_007E2270(DrawObjFull *o);
s32 func_007E4640(DrawObjFull *obj, u8 item);
s32 func_007E4960(DrawObjFull *obj, u8 item, u8 *x, u8 *y);
#else
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots);
#endif
s32 classify_single_item_combine_or_consume_candidate(DrawObjFull *obj, u8 item, u8 *at);
u8 get_single_inventory_priority_byte_candidate(DrawObjFull *obj, u8 slot);

/* @bug: r is read by the rules loop even when classify_single_item_combine_or_consume_candidate (File 2: func_007E4960) never set it. */
/* match: only -O4 keeps this function's local array addresses as the original does. */
#pragma push
#pragma optimization_level 4

/* With no room for item: which of the partner's items to give up for it. Items it must keep
   (ItemSlot_GetInfo's byte 0x15) go into keep first; the rest fill the room left in the order its
   character's rules (D_00839D20, rule 0 the weakest weapon) pick. 1 nothing to give up, 2 give up
   *at, 0 leave item. */
s32 plan_single_inventory_keep_or_replace_candidate(DrawObjFull *obj, u8 item, u8 *at) {
    s32 ndrop = 0;
#ifdef VERSION_F2
    s32 done = 0;
#endif
    s32 n;
    s32 k;
    u8 drop[9];
    u8 keep[9];
    u8 best;
    s32 cost;
    s32 room;
    s32 count;
    s32 r;
    s32 j;
    s32 need = 0;
    s32 i;
    u8 rule;
    u8 v;
    u8 items[8];
    u8 worst;
    s32 want = item;
    u8 x;
#ifdef VERSION_F2
    u8 y;
    s32 next;
#endif
    s32 nkeep = 0;

    if (want == 0) {
        return 0;
    }
#ifdef VERSION_F2
    room = obj->unkB98 == 6 ? 8 : 4;
    count = flatten_single_actor_carried_item_ids(obj, items, 9);
    memset(keep, 0, 9);
#else
    memset(drop, 0, 9);
    memset(keep, 0, 9);
    room = obj->unkB98 == 6 ? 8 : 4;
    count = flatten_single_actor_carried_item_ids(obj, items);
#endif
    for (i = 0; i < count; i++) {
        u8 *p = &items[i];

        if (*p != 0) {
            if (ItemSlot_GetInfo(*p)[0x15] > 0) {
                need += ItemSlot_TestFlags(keep[nkeep++] = *p, 0x20000) ? 2 : 1;
            } else {
                drop[ndrop++] = *p;
            }
        }
    }
#ifdef VERSION_F2
    x = 0;
    y = 0;
    if ((u16)D_003967D0[item].owner != 0 &&
        (D_003967D0[item].unk6 >= 10000 || ItemSlot_GetInfo(item)[0x15] > 0)) {
        need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
    } else if ((s8)func_007E4640(obj, item)) {
        need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
    } else {
        r = (s8)func_007E4960(obj, item, &x, &y);
        if (r == 2) {
            if (x != 0 && y != 0) {
                need += ItemSlot_TestFlags(keep[nkeep] = x, 0x20000) ? 2 : 1;
                next = nkeep + 1;
                nkeep += 2;
                need += ItemSlot_TestFlags(keep[next] = y, 0x20000) ? 2 : 1;
                if (want != y) {
                    drop[ndrop++] = item;
                }
                for (i = 0; i < ndrop; i++) {
                    if (drop[i] == x) {
                        for (j = i; j < ndrop; j++) {
                            drop[j] = drop[j + 1];
                        }
                        ndrop--;
                    } else if (drop[i] == y) {
                        for (j = i; j < ndrop; j++) {
                            drop[j] = drop[j + 1];
                        }
                        ndrop--;
                    }
                }
            }
        } else {
            drop[ndrop++] = item;
        }
    }
#else
    if ((u16)D_003967D0[item].owner != 0) {
        x = 0;
        if (ItemSlot_GetInfo(item)[0x15] > 0) {
            need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
        } else {
            r = (s8)classify_single_item_combine_or_consume_candidate(obj, item, &x);
            if (r != 0) {
                if (r == 2 && x != 0) {
                    for (i = 0; i < ndrop; i++) {
                        if (drop[i] == x) {
                            /* match: x read again through its address; a plain x reuses the copy
                               the compare keeps in a register (two instructions short). */
                            need += ItemSlot_TestFlags(keep[nkeep++] = *(u8 *)&x, 0x20000) ? 2 : 1;
                            for (; i < ndrop; i++) {
                                drop[i] = drop[i + 1];
                            }
                            ndrop--;
                            break;
                        }
                    }
                }
                need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
            } else {
                drop[ndrop++] = item;
            }
        }
    } else {
        drop[ndrop++] = item;
    }
#endif
    if (need > room && ndrop == 0) {
        best = 0;
        k = -1;
        for (j = 0; j < nkeep; j++) {
            if (keep[j] != 0) {
                v = get_single_inventory_priority_byte_candidate(obj, keep[j]);
                if (v >= best) {
                    best = v;
                    k = j;
                }
            }
        }
        if (k >= 0) {
            if (want == keep[k]) {
                return 0;
            }
            *at = keep[k];
            return 2;
        }
        return 0;
    }
    n = ndrop;
    for (j = 0; ndrop > 0; j++) {
        rule = j < 5 ? D_00839D20[obj->unkB98][j] : 0;
        if (rule != 0) {
#ifdef VERSION_F2
            if (r == 2) {
                if (!(done & 1) && (rule == 1 || rule == 2)) {
                    done |= 1;
                    continue;
                }
                if (!(done & 2) && rule == 4) {
                    done |= 2;
                    continue;
                }
            }
#else
            if (r == 2 && (rule == 1 || rule == 2)) {
                r = 0;
                continue;
            }
#endif
            k = (s8)D_0083A1D0[rule - 1](obj, drop, n);
        } else {
            worst = 0xFF;
            k = -1;
            for (i = 0; i < n; i++) {
                if (drop[i] != 0) {
                    v = get_single_inventory_priority_byte_candidate(obj, drop[i]);
                    if (v < worst) {
                        worst = v;
                        k = i;
                    } else if (v == 0xFF && worst == 0xFF) {
                        worst = v;
                        k = i;
                    }
                }
            }
            if (k < 0) {
                break;
            }
        }
        if (k >= 0) {
            cost = ItemSlot_TestFlags(drop[k], 0x20000) ? 2 : 1;
#ifdef VERSION_F2
            if (nkeep < room && need + cost <= room) {
                need += cost;
                keep[nkeep++] = drop[k];
                ndrop--;
                drop[k] = 0;
            }
#else
            if (nkeep >= room || need + cost > room) {
                break;
            }
            need += cost;
            keep[nkeep++] = drop[k];
            ndrop--;
            drop[k] = 0;
#endif
        }
#ifdef VERSION_F2
        if (nkeep >= room && need >= room) {
            break;
        }
#endif
    }
    if (ndrop > 1) {
        return 0;
    }
    if (ndrop == 0) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        if (drop[i] != 0) {
            if (want == drop[i]) {
                return 0;
            }
            *at = drop[i];
            return 2;
        }
    }
    return 0;
}
#pragma pop
/* An item the partner can take among the zones (kind 0x80 item spots) in our room: found gets
   its zone, the result classify_single_item_capacity_or_combination_candidate's (2: and then plan_single_inventory_keep_or_replace_candidate's). */
typedef struct {
    f32 chance;         /* (per character) the percent chance of ... */
    u8 unk4[0x34 - 4];
} PartnerOdds;
extern PartnerOdds D_0083952C[];

/* While the leader is in action 5, maybe (by the character's odds) start step 5 with a 100-frame timer. */
#ifdef VERSION_F2
/* File 2: the odds are 30% when D_007F1EB9[unk1077] is set or player 0's unk1075 is 5 while unk1084 runs, else
   none. */
extern s8 D_007F1EB9[];

s32 select_single_reference_state_five_task_candidate(DrawObjFull *obj) {
    f32 chance;
    s32 held;

    if (D_00476DD0[0].act[0] != 5) {
        return 0;
    }
    held = D_00476DD0[0].unk1075 == 5 && obj->unk1084 != 0;
    if ((f32)D_007F1EB9[obj->unk1077] + (f32)held) {
        chance = 30.0f;
    } else {
        chance = 0.0f;
    }
    if ((f32)((func_001ADEF0(1) & 0xFFFF) % 100) < chance) {
        obj->unk103B = 5;
        obj->unkFFC[1] = 100;
        return 1;
    }
    return 0;
}
#else
s32 select_single_reference_state_five_task_candidate(DrawObjFull *obj) {
    if (D_00476DD0[0].act[0] != 5) {
        return 0;
    }
    if ((f32)((func_001ADEF0(1) & 0xFFFF) % 100) < D_0083952C[obj->unk103E].chance) {
        obj->unk103B = 5;
        obj->unkFFC[1] = 100;
        return 1;
    }
    return 0;
}
#endif

/* 0 in actions 0x1A, 0xA, 0x27, 6, 0x31 or with flag 0x10000; 1 when poisoned (8), in action 0x3B, when unk1080
   is 1, unk108A is set or status 0x200; else 0 while unk1070 runs, and otherwise whether busy is 0. */
s32 single_actor_ready_for_policy_action_candidate(DrawObjFull *obj, s32 busy) {
    u8 a = obj->unk54F;

    if (a == 0x1A) {
        return 0;
    }
    if (a == 0x0A) {
        return 0;
    }
    if (a == 0x27) {
        return 0;
    }
    if (a == 0x06) {
        return 0;
    }
    if (a == 0x31) {
        return 0;
    }
    if (obj->unkBA4 & 0x10000) {
        return 0;
    }
    if (obj->unkBA0 & 8) {
        return 1;
    }
    if (a == 0x3B) {
        return 1;
    }
    if (obj->unk1080 == 1) {
        return 1;
    }
    if (obj->unk108A != 0) {
        return 1;
    }
#ifdef VERSION_F2   /* File 2 also tests its unk10B4, and status 0x400 */
    if (obj->f2_unk10B4 != 0) {
        return 1;
    }
    if (obj->unkBA0 & 0x400) {
        return 1;
    }
#else
    if (obj->unkBA0 & 0x200) {
        return 1;
    }
#endif
    if (obj->unk1070 != 0) {
        return 0;
    }
    return busy == 0;
}

#pragma optimization_level 4

/* collect_and_sort_admitted_cross_room_links_candidate with the listed indices kept as bytes. */
s32 collect_sorted_single_cross_room_links_as_bytes_candidate(DrawObjFull *obj, s32 id, s32 variant, s32 place, u8 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths) {
    f32 cost[16];
    F3 p;
    F3 q;
    f32 d;
    s16 link;
    s8 a;
    s8 b;
    u8 t;
    s32 i;
    s32 n;
    s32 j;
    s8 r;
    SglLink *l;

    n = 0;
    l = D_0084E2A0.links;
    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (used[i] == 0 && l->room == id && l->variant == variant && admit_single_cross_room_link_condition_candidate(obj, l) != 0) {
            if (reverse == 0) {
                r = dispatch_single_room_route_policy_candidate(obj, id, place, l->place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            } else {
                r = dispatch_single_room_route_policy_candidate(obj, id, l->place, place, &a, &b, (f32 *)&p, (f32 *)&q, &d, &link, 1);
            }
            if (r != -1) {
                idx[n] = i;
                cost[n] = d;
                if (noPaths == 0) {
                    na[n] = a;
                    nb[n] = b;
                    pa[n] = p;
                    pb[n] = q;
                }
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (cost[i] > cost[j]) {
                t = idx[i];
                d = cost[i];
                idx[i] = idx[j];
                cost[i] = cost[j];
                idx[j] = t;
                cost[j] = d;
                if (noPaths == 0) {
                    a = na[i];
                    b = nb[i];
                    p = pa[i];
                    q = pb[i];
                    na[i] = na[j];
                    nb[i] = nb[j];
                    pa[i] = pa[j];
                    pb[i] = pb[j];
                    na[j] = a;
                    nb[j] = b;
                    pa[j] = p;
                    pb[j] = q;
                }
            }
        }
    }
    return n;
}

#pragma optimization_level reset

s32 evaluate_single_policy_interruption_mask_candidate(DrawObjFull *obj, u32 mask);
s32 test_single_actor_goal_interruption_mask_candidate(DrawObjFull *obj, s32 mask);
u8 get_single_item_priority_without_actor_or_ff(u8 item);
extern u8 D_0071A075[];         /* (GAME.BIN) per character, 0x60 bytes of flags */

#ifdef VERSION_F2   /* File 2 tests status 0x400 where File 1 tests 0x200 */
#define PARTNER_STATUS_200 0x400
#else
#define PARTNER_STATUS_200 0x200
#endif

/* Whether any of the conditions mask asks about holds, so the partner's step should stop; 1 too
   when it watches no character. Mask 0x200000 counts the step's frames down. */
s32 evaluate_single_policy_interruption_mask_candidate(DrawObjFull *obj, u32 mask) {
    /* match: item (mask 0x4000) read into an s32, then masked again, as the original does. */
    s32 r = 0;
    DrawObjFull *p = obj->unk1068;
    s32 item;

    if (p == NULL) {
        return 1;
    }
    if (mask == 0) {
        return 0;
    }
    if ((mask & 4) && (obj->unkBA0 & PARTNER_STATUS_200)) {
        r = 1;
    }
    if ((mask & 8) && obj->unkB9C < 2 && obj->unkB9B == 2) {
        r = 1;
    }
    if ((mask & 0x10) && obj->unkB9C == 2 && obj->unkB9B < 2) {
        r = 1;
    }
    if ((mask & 0x20) && (obj->unkBA0 & 8)) {
        r = 1;
    }
    if ((mask & 0x40) && (obj->unkBA0 & 2)) {
        r = 1;
    }
    if ((mask & 0x80) && obj->unkC5A == 1) {
        r = 1;
    }
    if ((mask & 0x100) && (D_00476DD0[0].unkBA0 & PARTNER_STATUS_200)) {
        r = 1;
    }
    if ((mask & 0x200) && D_00476DD0[0].unkB9C < 2 && D_00476DD0[0].unkB9B == 2) {
        r = 1;
    }
    if ((mask & 0x400) && (D_00476DD0[0].unkBA0 & 2)) {
        r = 1;
    }
    if ((mask & 0x800) && (D_00476DD0[0].unkBA0 & 8)) {
        r = 1;
    }
    if (mask & 0x1000) {
        if (D_00476DD0[0].unkBA0 & PARTNER_STATUS_200) {
            r = 1;
        }
        if (D_00476DD0[0].unkB9C < 2 && D_00476DD0[0].unkB9B == 2) {
            r = 1;
        }
        if (D_00476DD0[0].unkBA0 & 2) {
            r = 1;
        }
        if (D_00476DD0[0].unkBA0 & 8) {
            r = 1;
        }
    }
    if ((mask & 0x2000) && obj->unk104C[5] != get_single_item_priority_without_actor_or_ff(obj->unkC7C)) {
        r = 1;
    }
    if ((mask & 0x4000) && (item = obj->unkC7C) != 0 && D_003967D0[(u8)item].unk24 == 0) {
        r = 1;
    }
    if ((mask & 0x8000) && (obj->unk1048 & 1) && obj->unkC7C == 0) {
        r = 1;
    }
    if ((mask & 0x10000) && (obj->unkBA0 & 2)) {
        r = 1;
    }
    if ((mask & 0x20000) && (D_0071A075[p->unkB98 * 0x60] & 1)) {
        r = 1;
    }
    if ((mask & 0x40000) && (D_0071A075[p->unkB98 * 0x60] & 0x10)) {
        r = 1;
    }
    if ((mask & 0x80000) && obj->unk103B != 4 && (D_0071A075[p->unkB98 * 0x60] & 2)) {
        r = 1;
    }
    if ((mask & 0x100000) && test_single_actor_goal_interruption_mask_candidate(obj, 1)) {
        r = 1;
    }
    if (mask & 0x200000) {
        if (obj->unk1040 != 0) {
            obj->unk1040--;
        } else {
            r = 1;
        }
    }
    if ((mask & 0x400000) && test_single_actor_goal_interruption_mask_candidate(obj, 0x20)) {
        r = 1;
    }
    if ((mask & 0x800000) && test_single_actor_goal_interruption_mask_candidate(obj, 0x40)) {
        r = 1;
    }
    if ((mask & 0x1000000) && D_00476DD0[0].act[0] != 5) {
        r = 1;
    }
    if ((mask & 0x2000000) && obj->unk1080 == 1) {
        r = 1;
    }
#ifdef VERSION_F2
    if (mask & 0x4000000) {
        if (obj->unk108A != 0) {
            r = 1;
        }
        if (obj->f2_unk10B4 != 0) {
            r = 1;
        }
    }
#else
    if ((mask & 0x4000000) && obj->unk108A != 0) {
        r = 1;
    }
#endif
    if ((mask & 0x8000000) && obj->unk54F == 0x3B) {
        r = 1;
    }
    return r;
}

s32 single_policy_optional_gate_always_false(DrawObjFull *obj, s32 k);
s32 dispatch_single_policy_condition_by_id_candidate(DrawObjFull *obj, s32 k);

/* Thinking step 0xD (0x12C frames, 0x258 on normal) */
s32 run_single_nested_condition_thirteen_mask_0feee004_candidate(DrawObjFull *obj);
s32 run_single_nested_condition_thirteen_mask_0feee004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = 0;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0xD)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask_candidate(obj, 0xFEEE004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0xD)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x16 */
s32 run_single_nested_condition_twenty_two_mask_0efbd004_candidate(DrawObjFull *obj);
s32 run_single_nested_condition_twenty_two_mask_0efbd004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x3C : 0x78;
        obj->unk1040 = D_00306590.unkC ? 0x1C2 : 0x384;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x16)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEFBD004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

s32 dispatch_single_alternate_task_with_status_flag_candidate(DrawObjFull *obj, s32 k);

/* Thinking step 2 (as step 1) */
s32 run_single_nested_alternate_task_two_with_random_flag_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
        obj->unk1048 |= (func_001ADEF0(1) & 0xFFFF) % 100 < 70 ? 0x10 : 0;
    case 1:
        if (dispatch_single_alternate_task_with_status_flag_candidate(obj, 2)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 1 */
s32 run_single_nested_alternate_task_one_with_random_flag_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
        obj->unk1048 |= (func_001ADEF0(1) & 0xFFFF) % 100 < 70 ? 0x10 : 0;
    case 1:
        if (dispatch_single_alternate_task_with_status_flag_candidate(obj, 1)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

typedef struct {
    f32 unk0[2][4];     /* 0x00: percent chances by unk104C[4] (0x1050); the second row when the watched character faces us */
    f32 lead;           /* 0x20: percent chance to take the lead */
    f32 near;           /* 0x24: to stay near */
    f32 nearer;         /* 0x28: to stay nearer (added to near) */
    u8 unk2C[0x34 - 0x2C];
} PartnerPlan;
extern PartnerPlan D_00839500[];
extern u8 D_0071A075[];         /* (GAME.BIN) per character, 0x60 bytes: flags (2: ...) */

/* Picks the partner's next step by its character's odds, when the character it watches allows it. */
s32 select_single_target_flag_sensitive_policy_task_candidate(DrawObjFull *obj) {
    PartnerPlan *p = &D_00839500[obj->unk103E];
    f32 r;

    if (!(D_0071A075[obj->unk1068->unkB98 * 0x60] & 2)) {
        return 0;
    }
    if ((f32)((func_001ADEF0(1) & 0xFFFF) % 100) < p->lead) {
        obj->unk103B = 2;
        obj->unkFFC[1] = 0xD2;
    } else {
        r = (f32)((func_001ADEF0(1) & 0xFFFF) % 100);
        if (r < p->near) {
            obj->unk103B = 4;
            obj->unkFFC[1] = 0x96;
        } else if (r < p->near + p->nearer) {
            obj->unk103B = 4;
            obj->unkFFC[1] = 0xA0;
        } else {
            obj->unk103B = 2;
            obj->unkFFC[1] = 0xD2;
        }
    }
    return 1;
}

/* A step that never finishes */
s32 single_policy_optional_gate_always_false(DrawObjFull *obj, s32 k) {
    return 0;
}

typedef s32 (*PartnerStep)(DrawObjFull *obj, s32 k);
extern PartnerStep jtbl_00839C10[];
extern PartnerStep jtbl_00839C70[];
extern PartnerStep jtbl_00839CA0[];

/* Runs step k of the table at 0x839C10 */
s32 dispatch_single_policy_condition_by_id_candidate(DrawObjFull *obj, s32 k) {
    return jtbl_00839C10[k](obj, k);
}

/* Runs step k of the table at 0x839C70; with flag 0x10, sets status bit 0x2000000 first */
s32 dispatch_single_alternate_task_with_status_flag_candidate(DrawObjFull *obj, s32 k) {
    if (obj->unk1048 & 0x10) {
#ifdef VERSION_F2
        obj->unkBA0 |= 0x8000;
#else
        obj->unkBA0 |= 0x2000000;
#endif
    }
    return jtbl_00839C70[k](obj, k);
}

/* Ends the current step: clears flag 4, keeps v, and switches to step 3. */
s32 start_single_actor_action_three_behavior(DrawObjFull *obj, s32 v) {
    obj->unk1048 &= ~4;
    obj->unk103F = v;
    set_single_actor_action_and_clear_substates(obj, 3);
    return 0;
}

/* Runs step k of the table at 0x839CA0 */
s32 dispatch_single_control_primitive_by_id(DrawObjFull *obj, s32 k) {
    return jtbl_00839CA0[k](obj, k);
}

extern u8 D_0048AEB0[];

/* Looks for the way on (advance_single_actor_navigation_candidate into unk105A): 3 when there is none; 4 when, waiting (unkFF6 3-5),
   the place it heads for is a room link; when the way is direct (1) and unkFF8 is 0, starts moving (unk1096
   15 frames; flag 8 when service_single_actor_inventory_event_mask_candidate sets off) and 1; else 0. */
s32 poll_single_navigation_with_completion_status_candidate(DrawObjFull *obj, s32 quick) {
    obj->unk105A = advance_single_actor_navigation_candidate(obj);
    if (obj->unk105A < 0) {
        return 3;
    }
    if (quick == 0) {
        switch (obj->unkFF6) {
        case 3:
        case 4:
        case 5:
            if (find_single_cross_room_link_by_triplet(obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100E) != NULL) {
                return 4;
            }
        }
    }
    if (obj->unk105A == 1) {
        if (obj->unkFF8 == 0) {
            obj->unk1096 = 15;
            if (service_single_actor_inventory_event_mask_candidate(obj)) {
                obj->unk1048 |= 8;
            }
            return 1;
        }
    }
    return 0;
}

s32 single_target_within_descriptor_reach_candidate(DrawObjFull *obj);

/* Thinking step 1 (needs single_target_within_descriptor_reach_candidate first, else step 2 for 200 frames) */
s32 run_single_nested_condition_one_mask_0ef01004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach_candidate(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x3C : 0x78;
        obj->unk1040 = D_00306590.unkC ? 0x12C : 0x258;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 1)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEF01004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 2 (needs single_target_within_descriptor_reach_candidate first, else step 2 for 200 frames) */
s32 run_single_nested_condition_two_mask_0ef3d004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach_candidate(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 2)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEF3D004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x6: needs single_target_within_descriptor_reach_candidate (else step 2 for 200 frames); then on to its second stage */
s32 run_single_nested_condition_six_mask_0efbd004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach_candidate(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x6)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEFBD004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x6: needs single_target_within_descriptor_reach_candidate (else step 2 for 200 frames); then on to its second stage */
s32 run_single_nested_condition_six_mask_0ef3d004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach_candidate(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x6)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEF3D004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0x6: needs single_target_within_descriptor_reach_candidate (else step 2 for 200 frames); then on to its second stage */
s32 run_single_nested_condition_six_mask_0efff004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        if (!single_target_within_descriptor_reach_candidate(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            break;
        }
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x6)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEFFF004)) {
            obj->unkFFC[2]++;
            obj->unkFFC[3] = 100;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x6)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0xa */
s32 run_single_nested_condition_ten_mask_0ef31004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0xa)) {
            return 1;
        }
        if (single_actor_ready_for_policy_action_candidate(obj, 0) && !single_policy_optional_gate_always_false(obj, 2) && evaluate_single_policy_interruption_mask_candidate(obj, 0xEF31004)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    return 0;
}

/* Thinking step 0xa: set up, then once set up (stage 1) looks for its chance */
s32 run_single_nested_condition_ten_mask_0ef31004_variant_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0xa)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Thinking step 0x15: set up, then once set up (stage 1) looks for its chance */
s32 run_single_nested_condition_twenty_one_mask_0ef0d004_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x15)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEF0D004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Thinking step 0xa: set up, then once set up (stage 1) looks for its chance */
s32 run_single_nested_condition_ten_mask_0ef31004_second_variant_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0xa)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

typedef struct {
    u32 flags;          /* 0x00: 0x10 needs to be loaded */
    u8 unk4[0x40];
} PartnerWeapon;        /* (D_006E5940, 0x44 bytes) */
extern PartnerWeapon D_006E5940[];   /* (GAME.BIN) per weapon */

typedef struct {
    u8 unk0[0x820];
    u8 *bone[16];       /* 0x820: its bones (position at 0x30) */
} PartnerModel;
static s32 classify_single_current_record_empty_state_candidate(DrawObjFull *obj);
extern u8 D_006E594B[][0x44];       /* (D_006E5940 + 0xB) a weapon's reach, in hundreds */

extern PartnerOdds D_00839530[];     /* (D_00839500 + 0x30) */
s16 func_00346C50(const f32 *a, const f32 *b);

/* Picks the next thinking step by the character's odds (the facing row when mode is 1 and the watched character
   looks our way): step 1 for 50 frames, or step 2 for 200 (1), or with D_00839530's odds and nothing usable in
   hand step 6 for 60. */
s32 select_single_policy_task_from_random_thresholds_candidate(DrawObjFull *obj, s32 mode) {
    f32 *odds = D_00839500[obj->unk103E].unk0[0];
    DrawObjFull *t;
    s16 a;

    if (mode == 1) {
        t = obj->unk1068;
        if (t != NULL) {
            a = func_00346C50(obj->unk38, t->unk38);
            /* match: the byte cast keeps 0x8001 and the result in ordinary registers (a plain test uses $at) */
            if ((u8)((u16)(s16)(t->unk92 - a + 0x4000) < 0x8001)) {
                odds = D_00839500[obj->unk103E].unk0[1];
            }
        }
    }
    if ((f32)((func_001ADEF0(1) & 0xFFFF) % 100) < odds[obj->unk104C[4]]) {
        if ((f32)((func_001ADEF0(1) & 0xFFFF) % 100) < D_00839530[obj->unk103E].chance && !classify_single_current_record_empty_state_candidate(obj)) {
            obj->unk103B = 6;
            obj->unkFFC[1] = 0x3C;
            return 0;
        }
        obj->unk103B = 2;
        obj->unkFFC[1] = 0xC8;
        return 1;
    }
    obj->unk103B = 1;
    obj->unkFFC[1] = 0x32;
    return 0;
}

/* The attack step (sub-step unk1008[2]): holds button 0x400, presses 0x800 when ready, then by what is in hand
   (classify_single_current_record_empty_state_candidate) 0x20 or 0x10, and keeps 0x20 held for unk1042 frames with a loaded weapon. 1 when done. */
s32 run_single_control_mask_400_trigger_and_repeat_candidate(DrawObjFull *obj) {
    s32 k;

    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] == 0 && !(D_006E5940[(u16)obj->unkCA8].flags & 2))) {
                obj->unk1008[2]++;
                obj->ctrl.pressed |= 0x800;
            }
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] != 10 && !(D_006E5940[(u16)obj->unkCA8].flags & 2))) {
                obj->unk1008[2]++;
                k = classify_single_current_record_empty_state_candidate(obj);
                if (obj->unkCDC == 0xFF) {
                    k = 2;
                }
                switch (k) {
                case 0:
                    obj->ctrl.pressed |= 0x20;
                    obj->ctrl.prev[0] &= ~0x20;
                    break;
                case 1:
                    obj->ctrl.pressed |= 0x10;
                    obj->ctrl.prev[0] &= ~0x10;
                    break;
                case 2:
                default:
                    obj->unk1070 = 0;
                    obj->unk1042 = 0;
                    obj->unk1008[2] = 0xFF;
                    break;                }
            }
        }
        break;
    case 3:
        obj->ctrl.cur |= 0x400;
        if ((D_006E5940[(u16)obj->unkCA8].flags & 8) && D_003967D0[obj->unkC7C].unk24 != 0) {
            if (obj->unk1042 != 0) {
                obj->ctrl.cur |= 0x20;
            }
            if (obj->unkC == 0 && obj->unk1042 != 0) {
                obj->unk1042--;
            }
        }
        if (obj->unk54F != 0x80 || obj->act[1] != 1) {
            break;
        }
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    if (obj->unk1008[2] == 0xFF) {
        obj->unk1008[2] = 0;
        return 1;
    }
    return 0;
}

/* Whether the watched character (unk1068) is within reach: 100 for classify_single_current_record_empty_state_candidate's 1, else the weapon's reach
   (at least 200 for character kind 0x13; 100 more in thinking step 6 with a weapon that needn't be loaded);
   1 at once when it is the target already (unkC53, unkC54). */
s32 single_target_within_descriptor_reach_candidate(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;
    s32 k = classify_single_current_record_empty_state_candidate(obj);
    f32 *b;
    f32 lim;
    PartnerModel *m;
    f32 step;
    u8 *a;
#ifdef VERSION_F2
    u8 **bones;
#endif

    if (obj->unkC53 != 0 && obj->unkC54 == (s32)obj->unk1068) {
        return 1;
    }
    step = 100.0f;
    if (k == 1) {
        lim = step;
    } else {
        lim = 100.0f * (f32)(u32)D_006E594B[(u16)obj->unkCA8][0];
    }
    if (t->kind == 0x13 && lim < 200.0f) {
        lim = 200.0f;
    }
    if (obj->unk103B == 6 && k == 0 && !(D_006E5940[(u16)obj->unkCA8].flags & 0x10)) {
        lim += step;
    }
#ifdef VERSION_F2
    /* File 2 also takes the position when the watched character has no model */
    m = (PartnerModel *)t->model;
    bones = m->bone;
    if (m == NULL) {
        b = t->unk38;
    } else if (m->bone[0] != NULL) {
        b = (f32 *)(bones[t->unk550[1]] + 0x30);
    } else {
        b = t->unk38;
    }
    if (lim > flvecCalcDistance((f32 *)(((PartnerModel *)obj->model)->bone[11] + 0x30), b)) {
        return 1;
    }
    return 0;
#else
    a = ((PartnerModel *)obj->model)->bone[11];
    m = (PartnerModel *)t->model;
    /* match: b holds the bone table first and the address is summed as integers; the original keeps both in one
       register and adds table + index (struct indexing and a separate local give other registers) */
    b = (f32 *)m->bone;
    if (m->bone[0] != NULL) {
        b = (f32 *)(*(u8 **)((s32)b + t->unk550[1] * 4) + 0x30);
    } else {
        b = t->unk38;
    }
    if (lim > flvecCalcDistance((f32 *)(a + 0x30), b)) {
        return 1;
    }
    return 0;
#endif
}

extern s8 D_00838D60[][4];
extern u8 D_00839AB0[];
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

#pragma optimization_level 4

/* Of room's places anyone may use within the watched enemy's danger distance `which` of obj, the
   nearest to pos that nothing hides from it (-1: none). */
s8 find_clear_room_node_near_query_beyond_actor_range_candidate(DrawObjFull *obj, const f32 *pos, s32 which) {
    s32 nplaces;
    s32 r;
    s32 room;
    SglPlace *pl;
    s32 j;
    s32 ids[0x80];
    f32 dist[0x80];
    s32 hit;
    s32 k;              /* the last pass counts on its own */
    f32 range;
    s32 t;
    s32 i;
    s32 count;
    f32 d;

    /* indexed as one column of D_00838D60 (the original adds `which` first) */
    range = 100.0f * (&D_00838D60[0][which])[D_00839AB0[obj->unk1068->kind] * 4];
    room = obj->unk1E2;
    count = 0;
    pl = D_0084E2B0[room].places;
    nplaces = D_0084E2B0[room].nplaces;
    for (i = 0; i < nplaces; i++, pl++) {
        if (pl->used != 0 && pl->who == 0 && flvecCalcDistance(pl->pos, obj->unk38) >= range) {
            d = flvecCalcDistance(pl->pos, pos);
            ids[count] = i;
            dist[count] = d;
            count++;
        }
    }
    if (count == 0) {
        return -1;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (dist[i] > dist[j]) {
                t = ids[i];
                d = dist[i];
                dist[i] = dist[j];
                ids[i] = ids[j];
                dist[j] = d;
                ids[j] = t;
            }
        }
    }
    r = -1;
    for (k = 0; k < count; k++) {
        if (Coll_IsBlockedOnGrid0(D_0084E2B0[room].places[ids[k]].pos, pos, -1, 0, &hit) == 0) {
            r = ids[k];
            break;
        }
    }
    return r;
}

#pragma optimization_level reset

#ifdef NON_MATCHING   /* the original does not form the addresses of the point's parts; the outer switch shares its index */
extern f32 D_00239E18;          /* 2 pi */
extern s8 D_00838D60[][4];
extern u8 D_00839AB0[];
void flvecRotY(f32 *v, f32 angle);
s16 func_00346C50(const f32 *a, const f32 *b);
s8 find_clear_room_node_near_query_beyond_actor_range_candidate(DrawObjFull *obj, const f32 *pos, s32 which);

static inline f32 AngleRad(s16 a) {
    return D_00239E18 * (s32)(u16)a / 65536.0f;
}

#pragma opt_common_subs off
/* The partner heads for a place by the watched enemy: kinds 0-2 and 4-6 by its danger distance 0-2,
   toward it or (4-6) away; kind 3 by the player's position, in the player's room. File 2's kind 7 walks
   straight to the player. 0 when it starts walking (step 2), 1 when there is no way or it is there. */
s32 func_008327C0(DrawObjFull *obj, s32 kind) {
    DrawObjFull *t = obj->unk1068;
    f32 at[3];
    f32 to[3];
    s32 which;
    s32 away;
    s32 ang;
    s32 place;

    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        switch (kind) {
        case 0:
        default:
            away = 0;
            which = 0;
            break;
        case 4:
            away = 1;
            which = 0;
            break;
        case 1:
            away = 0;
            which = 1;
            break;
        case 5:
            away = 1;
            which = 1;
            break;
        case 2:
            away = 0;
            which = 2;
            break;
        case 6:
            away = 1;
            which = 2;
            break;
        }
        at[0] = 0;
        at[1] = 0;
        at[2] = 100.0f * (&D_00838D60[0][which])[D_00839AB0[t->kind] * 4];
        ang = func_00346C50(t->unk38, obj->unk38);
        if (away) {
            ang = (s16)(ang - 0x8000);
        }
        flvecRotY(at, AngleRad(ang));
        at[0] += t->unk38[0];
        at[1] += t->unk38[1];
        at[2] += t->unk38[2];
        break;
    case 3:
        if (obj->unk1E2 != D_003065AC[0]) {
            return 1;
        }
        *(F3 *)at = *(F3 *)D_00476DD0[0].unk38;
        break;
#ifdef VERSION_F2
    case 7:
        if (obj->unk1E2 != D_003065AC[0]) {
            return 1;
        }
        *(F3 *)at = *(F3 *)D_00476DD0[0].unk38;
        if (set_single_actor_navigation_destination_candidate(obj, at, obj->unk1E2) == -1) {
            return 1;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        return 0;
#endif
    default:
        return 1;
    }
    place = find_clear_room_node_near_query_beyond_actor_range_candidate(obj, at, which);
    if (place == -1) {
        return 1;
    }
    if (obj->unk100C == place) {
        return 1;
    }
    copy_single_room_node_xyz(to, obj->unk1E2, place);
    if (set_single_actor_navigation_destination_candidate(obj, to, obj->unk1E2) == -1) {
        return 1;
    }
    set_single_actor_action_and_clear_substates(obj, 2);
    return 0;
}
#pragma opt_common_subs reset
#endif

/* What the partner can do with the item in hand: 0 nothing in hand, or one with a count (unk24) left; else 1 for
   characters 0 and 3, 2 for the others. */
static s32 classify_single_current_record_empty_state_candidate(DrawObjFull *obj) {
    s32 item = obj->unkC7C;

    if (item == 0) {
        return 0;
    }
    if (D_003967D0[(u8)item].unk24 != 0) {
        return 0;
    }
    switch (obj->unkB98) {
    case 0:
        return 1;
    case 3:
        return 1;
#ifdef VERSION_F2
    case 4:
        return 1;
#endif
    }
    return 2;
}

/* When classify_single_current_record_empty_state_candidate gives 2: step 2 for 200 frames */
s32 select_single_empty_record_fallback_task_candidate(DrawObjFull *obj) {
    if (classify_single_current_record_empty_state_candidate(obj) == 2) {
        obj->unk103B = 2;
        obj->unkFFC[1] = 0xC8;
        return 1;
    }
    return 0;
}

/* Thinking step 3: set up, then stage 1 (a weapon that needs loading, flag 0x10) or 2 */
s32 run_single_nested_descriptor_condition_three_or_one_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        if (D_006E5940[(u16)obj->unkCA8].flags & 0x10) {
            obj->unkFFC[2] = 1;
        } else {
            obj->unkFFC[2] = 2;
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 3)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 1)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEF0D004)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Thinking step 0x10: when waiting (unkFF6 3 or 4) stage 1 half the time, stage 2 30%, else step 4 for
   160 frames; otherwise stage 3 */
s32 run_single_nested_randomized_condition_twelve_or_sixteen_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        switch (obj->unkFF6) {
        case 3:
        case 4:
            if ((func_001ADEF0(1) & 0xFFFF) % 100 < 50) {
                obj->unkFFC[2] = 1;
            } else if ((func_001ADEF0(1) & 0xFFFF) % 100 < 80) {
                obj->unkFFC[2] = 2;
            } else {
                obj->unk103B = 4;
                obj->unkFFC[1] = 0xA0;
                obj->unkFFC[2] = 0;
            }
            break;
        default:
            obj->unkFFC[2] = 3;
            obj->unk1044 = D_00306590.unkC ? 0x5A : 0xB4;
            break;
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x10)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_alternate_task_with_status_flag_candidate(obj, 2)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0xC)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEF31004)) {
                return 1;
            }
        }
    }
    return 0;
}

typedef struct {
    SglPlace *places;
    u8 unk4[0xA4 - 4];
} SglRoomPlaces;                /* SglRoom from its places field */
extern SglRoomPlaces D_0084E2BC[];

#pragma push
#pragma opt_strength_reduction off
/* Whether place `place` of room id has a way of kind 12. */
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place) {
    s32 i;
    SglPlace *pl;

    pl = &D_0084E2BC[id].places[place];
    if (pl->n > 0) {
        for (i = 0; i < pl->n; i++) {
            if (*(u8 *)&pl->kind[i] == 12) {
                return 1;
            }
        }
    }
    return 0;
}
#pragma pop

s8 select_single_inventory_candidate_from_region_list_candidate(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at);
#ifdef VERSION_F2
s32 func_007E4B20(DrawObjFull *obj, ItemSlot *it);
#endif
/* match: the owner read as u16 */
s8 select_single_inventory_candidate_from_region_list_candidate(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at) {
    s8 r = 0;
    u8 k;
    s32 i;
    Zone *z;
    ItemSlot *it;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 1, and asks func_007E4B20 instead of the item's
                       info byte 0x16 */
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 1) {
        return 0;
    }
#endif
    if (D_003065AC[0] != obj->unk1E2) {
        return 0;
    }
    *at = 0;
    for (i = 0; i < n; i++) {
        z = zones[i];
        if (z == NULL || z->kind != 0x80) {
            continue;
        }
        k = *(u8 *)&z->u;
        it = &D_003967D0[k];
        if (k == 0 || *(s8 *)it == 0 || *(u16 *)&it->owner != 0) {
            continue;
        }
        if (!test_resource_contact_actor_selector_and_expected_boolean_candidate(z, obj)) {
            continue;
        }
#ifdef VERSION_F2
        if (!(s8)func_007E4B20(obj, it)) {
            continue;
        }
#else
        if (*(u16 *)&it->owner == 0 && ItemSlot_GetInfo(k)[0x16] != 0) {
            continue;
        }
#endif
        if (!Item_CanTake(obj->kind, k)) {
            continue;
        }
        r = classify_single_item_capacity_or_combination_candidate(obj, k, at);
        if (r == 0) {
            continue;
        }
        *found = z;
        if (r == 2) {
            r = plan_single_inventory_keep_or_replace_candidate(obj, k, at);
        }
        break;
    }
    return r;
}
typedef struct {
    u16 v[5];
} ItemIds5;
extern ItemIds5 D_0083A228;     /* items that refill ... */
extern ItemIds5 D_0083A238;     /* ... these */
s32 Char_FindItemSlot(DrawObjFull *obj, u16 a);

/* The item slot (in the character's four, 0xC84) holding item id; character 6 asks
   Char_FindItemSlot. 0: none. */
u8 find_single_carried_item_id_by_type(DrawObjFull *obj, u16 id) {
    s32 i;
    u8 k;
    u8 r = 0;

    if (obj->unkB98 == 6) {
        r = Char_FindItemSlot(obj, id);
    } else {
        for (i = 0; i < 4; i++) {
            k = obj->unkC84[i];
            if (k != 0 && id == D_003967D0[k].unk6) {
                r = k;
                break;
            }
        }
    }
    return r;
}
s32 Item_Combine(u8 a, u8 b);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *obj, u8 slot);

/* Combines item slots a and b (Item_Combine): 2 used a up, 3 used b up (then dropped from
   the partner, remove_actor_inventory_reference_and_detach_selected_instances_candidate). */
s32 combine_single_inventory_pair_and_remove_consumed_id_candidate(DrawObjFull *obj, u8 a, u8 b) {
    s32 r;

    if (a == b) {
        return 0;
    }
    r = (s8)Item_Combine(a, b);
    if (r == 2) {
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, a);
    } else if (r == 3) {
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, b);
    }
    return r;
}
/* The partner's item slots in use into slots (character 6's four extra ones, 0xC89, too); how many. */
#ifdef VERSION_F2   /* File 2 clears the max slots first */
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots, s32 max) {
    s32 n = 0;
    s32 i;

    if (max > 0) {
        memset(slots, 0, max);
    }
    for (i = 0; i < 4; i++) {
        if (obj->unkC84[i] != 0) {
            slots[n++] = obj->unkC84[i];
        }
    }
    if (obj->unkB98 == 6) {
        for (i = 0; i < 4; i++) {
            if (obj->unkC88[i + 1] != 0) {
                slots[n++] = obj->unkC88[i + 1];
            }
        }
    }
    return n;
}
#else
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (obj->unkC84[i] != 0) {
            slots[n++] = obj->unkC84[i];
        }
    }
    if (obj->unkB98 == 6) {
        for (i = 0; i < 4; i++) {
            if (obj->unkC88[i + 1] != 0) {
                slots[n++] = obj->unkC88[i + 1];
            }
        }
    }
    return n;
}
#endif
void Char_AddItem(DrawObjFull *obj, u8 slot);
void Char_AddExtraItem(DrawObjFull *obj, u8 slot);
void ItemSlot_UseUp(u8 slot);
void ItemPlace_Take(s16 a);
u8 get_single_inventory_priority_byte_candidate(DrawObjFull *obj, u8 slot);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *obj, u8 slot);

#ifndef VERSION_F2   /* File 2 has its own (own1.c's func_007E9040) */
/* Takes item into a free slot (Char_AddItem), or character 6's extra slots; with none free first
   gives up one of its own it need not keep (the last usable one). floor above 0 goes to
   ItemPlace_Take. 1 when taken. */
s32 func_00836C40(DrawObjFull *obj, u8 item, s16 floor) {
    /* match: room and extra are kept as s32 and sign-extended again at each use. */
    s8 how = 0;
    s8 got;
    s32 room = (s16)Char_GetItemRoom(obj);
    u8 *q;
    u8 drop;
    s32 i;
    u8 *p;
    s32 extra = obj->unkB98 == 6 ? (s16)count_category_special_bank_capacity_for_active_resource_content_candidate(obj, item) : 0;
    s32 j;

    if ((s16)room + (s16)extra <= 0) {
        got = 0;
        drop = 0;
        for (i = 0; i < 4; i++) {
            p = &obj->unkC84[i];
            if (*p != 0 && ItemSlot_GetInfo(*p)[0x15] <= 0 && get_single_inventory_priority_byte_candidate(obj, *p) > 0) {
                drop = *p;
                got = 1;
            }
        }
        if (obj->unkB98 == 6) {
            for (j = 0; j < 4; j++) {
                q = &(obj->unkC88 + 1)[j];
                if (*q != 0 && ItemSlot_GetInfo(*q)[0x15] <= 0 && get_single_inventory_priority_byte_candidate(obj, *q) > 0) {
                    drop = *q;
                    got = 2;
                }
            }
        }
        if (got != 0 && !remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, drop)) {
            ItemSlot_UseUp(drop);
            how = got;
        }
    } else if ((s16)room > 0) {
        how = 1;
    } else if ((s16)extra > 0) {
        how = 2;
    }
    switch (how) {
    case 1:
        Char_AddItem(obj, item);
        break;
    case 2:
        Char_AddExtraItem(obj, item);
        break;
    default:
        return 0;
    }
    if (floor > 0) {
        ItemPlace_Take(floor);
    }
    return 1;
}
#endif

s32 ItemSlot_GetFullCount(u8 slot);
s32 Item_GetCombineKind(u8 a, u8 b);

/* The partner tidies its items: refills each of D_0083A238's from D_0083A228's, then merges
   pairs of part-full stacks that combine (Item_GetCombineKind 3). */
void combine_single_inventory_preferred_pairs_and_partial_stacks_candidate(DrawObjFull *obj) {
    ItemIds5 from = D_0083A228;
    ItemIds5 to = D_0083A238;
    u8 slots[8];
    s32 i;
    s32 j;
    s32 n;
    u8 a;
    u8 b;
    s8 r;

    for (i = 0; i < 5; i++) {
        a = find_single_carried_item_id_by_type(obj, from.v[i]);
        if (a != 0) {
            b = find_single_carried_item_id_by_type(obj, to.v[i]);
            if (b != 0) {
                combine_single_inventory_pair_and_remove_consumed_id_candidate(obj, a, b);
            }
        }
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    for (i = 0; i < n; i++) {
        if (slots[i] == 0) {
            continue;
        }
        if (!(D_003967D0[slots[i]].unk24 < (s16)ItemSlot_GetFullCount(slots[i]))) {
            continue;
        }
        for (j = i + 1; j < n; j++) {
            if (slots[j] == 0) {
                continue;
            }
            if (!(D_003967D0[slots[j]].unk24 < (s16)ItemSlot_GetFullCount(slots[j]))) {
                continue;
            }
            if ((s16)Item_GetCombineKind(slots[i], slots[j]) != 3) {
                continue;
            }
            r = combine_single_inventory_pair_and_remove_consumed_id_candidate(obj, slots[i], slots[j]);
            switch (r) {
            case 2:
                slots[i] = 0;
                break;
            case 3:
                slots[j] = 0;
                break;
            }
            break;
        }
    }
}
typedef struct {
    s16 v[6];
} ItemIds6;
extern ItemIds6 D_0083A248;     /* (character 3) what goes with her item 0x195 */
void Char_TidyItems(DrawObjFull *obj);

/* The partner combines items its character knows how to: character 3's 0x195 (with
   D_0083A248's, some only hurt or ...), character 4's 0x19A and pairs Item_GetCombineKind rates,
   character 7's 0x12C with 0x12E (in her extra slots). */
void combine_single_character_specific_inventory_types_candidate(DrawObjFull *obj);
#ifdef NON_MATCHING   /* first draft: registers and loop layout */
void combine_single_character_specific_inventory_types_candidate(DrawObjFull *obj) {
    u8 a = 0;
    u8 b = 0;
    ItemIds6 ids;
    s32 i;
    s32 j;
    u8 x;
    u8 y;
    s32 ok;
    u16 *id;

    if (obj->unkB98 == 3) {
        ids = D_0083A248;
        if (D_003967D0[obj->unkC88[0]].unk6 != 0x195) {
            return;
        }
        for (i = 0; i < 6; i++) {
            if (i == 1 && (obj->unkBA0 & 1)) {
                continue;
            }
            if (i >= 3 && obj->unk544 < obj->unk546 / 2) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                x = obj->unkC84[j];
                if (x != 0 && D_003967D0[x].unk6 == ids.v[i]) {
                    b = x;
                    a = obj->unkC88[0];
                    combine_single_inventory_pair_and_remove_consumed_id_candidate(obj, a, x);
                }
            }
        }
    } else if (obj->unkB98 == 4) {
        a = Char_FindItemSlot(obj, 0x19A);
        if (a != 0 && D_003967D0[a].unk24 > 0) {
            for (j = 0; j < 4; j++) {
                x = obj->unkC84[j];
                if (x != 0) {
                    b = x;
                    switch (D_003967D0[x].unk6) {
                    case 0x1C6:
                    case 0x1C8:
                    case 0x1C5:
                        combine_single_inventory_pair_and_remove_consumed_id_candidate(obj, a, x);
                        break;
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            x = obj->unkC84[i];
            if (x == 0 || x == obj->unkC7C) {
                continue;
            }
            a = x;
            id = &D_003967D0[x].unk6;
            for (j = 0; j < 4; j++) {
                y = obj->unkC84[j];
                if (y == 0 || y == x) {
                    continue;
                }
                b = y;
                ok = 0;
                switch ((s16)Item_GetCombineKind(a, y)) {
                case 0x11:
                    ok = 1;
                    break;
                case 5:
                case 6:
                    if (*id == 0x27A6 || *id == 0x1C3) {
                        ok = 1;
                    }
                    break;
                case 9:
                case 0xA:
                    if (*id == 0x1C2 || *id == 0x1C4) {
                        ok = 1;
                    }
                    break;
                }
                if (ok) {
                    combine_single_inventory_pair_and_remove_consumed_id_candidate(obj, a, y);
                }
            }
        }
    }
    if (obj->unkB98 == 7 && obj->unkC88[0x1C] == 0) {
        for (i = 0; i < 9; i++) {
            x = obj->unkC88[i + 1];
            if (x != 0 && D_003967D0[x].unk6 == 0x12C) {
                a = x;
                break;
            }
        }
        for (i = 0; i < 9; i++) {
            x = obj->unkC88[i + 0x13];
            if (x != 0 && D_003967D0[x].unk6 == 0x12E) {
                b = x;
                break;
            }
        }
        if (a != 0 && b != 0) {
            combine_single_inventory_pair_and_remove_consumed_id_candidate(obj, a, b);
            Char_TidyItems(obj);
        }
    }
}
#endif

#ifdef VERSION_F2
void func_007E5A60(DrawObjFull *obj);
#endif
void service_single_inventory_combinations_if_actor_present(DrawObjFull *obj) {
    if (obj != NULL) {
        combine_single_inventory_preferred_pairs_and_partial_stacks_candidate(obj);
        combine_single_character_specific_inventory_types_candidate(obj);
#ifdef VERSION_F2
        func_007E5A60(obj);
#endif
    }
}
typedef struct {
    s8 hp;              /* when (Player_GetVirusPercent under) to heal */
    s8 pct;             /* healing below this share of the maximum health */
    u16 flags;          /* 1, 2, 4: try the lists from the end */
} PartnerHeal;
typedef struct {
#ifdef VERSION_F2
    u16 v[2];
#define HEAL_IDS 2
#else
    u16 v[3];
#define HEAL_IDS 3
#endif
} HealIds;
extern PartnerHeal D_0083A1B0[];
extern ItemIds6 D_0083A258;     /* what cures poison, in order */
#ifdef VERSION_F2
extern HealIds D_0024AB5C;      /* what heals (File 2: one fewer; File 2's asm has D_0023B990 elsewhere) */
#define HEAL_LIST D_0024AB5C
#else
extern HealIds D_0023B990;      /* what heals */
#define HEAL_LIST D_0023B990
#endif
s8 apply_owned_resource_effect_by_exact_template_mask_candidate(u8 slot, DrawObjFull *obj);
void Char_TakeOutItem(DrawObjFull *obj, u8 slot);
f32 Player_GetVirusPercent(void);
#ifdef VERSION_F2
f32 flAbs(f32 x);
#endif

/* Request 2's second pass: the partner uses item 0x137 when bleeding, a cure when poisoned
   (0xBA0 & 1), item 0x138 or (unhurt otherwise and its health low) a healing item. */
void use_single_inventory_status_recovery_types_candidate(DrawObjFull *obj);
void use_single_inventory_status_recovery_types_candidate(DrawObjFull *obj) {
    u8 k;
    s32 i;
    ItemIds6 cure;
    HealIds heal;

    if (obj->unkBA0 & 2) {
        k = find_single_carried_item_id_by_type(obj, 0x137);
        if (k != 0 && apply_owned_resource_effect_by_exact_template_mask_candidate(k, obj) == 2) {
            Char_TakeOutItem(obj, k);
        }
    }
    if (obj->unkBA0 & 1) {
        cure = D_0083A258;
        for (i = 0; i < 6; i++) {
            k = find_single_carried_item_id_by_type(obj, cure.v[D_0083A1B0[obj->unkB98].flags & 1 ? 5 - i : i]);
            if (k != 0) {
                if (apply_owned_resource_effect_by_exact_template_mask_candidate(k, obj) == 2) {
                    Char_TakeOutItem(obj, k);
                }
                break;
            }
        }
    }
    if (obj->unkBA4 & 0x1000) {
        goto end;
    }
#ifndef VERSION_F2   /* File 2 has no item 0x138 */
    k = find_single_carried_item_id_by_type(obj, 0x138);
    if (k != 0) {
        if (apply_owned_resource_effect_by_exact_template_mask_candidate(k, obj) == 2) {
            Char_TakeOutItem(obj, k);
        }
        goto end;
    }
#endif
    if (obj->unkBB6 != 0 || obj->unkBB8 != 0 || obj->unkBBA != 0) {
        goto end;
    }
    if (Player_GetVirusPercent() < D_0083A1B0[obj->unkB98].hp) {
        goto end;
    }
    heal = HEAL_LIST;
    for (i = 0; i < HEAL_IDS; i++) {
        k = find_single_carried_item_id_by_type(obj, heal.v[D_0083A1B0[obj->unkB98].flags & 2 ? HEAL_IDS - 1 - i : i]);
        if (k != 0) {
            if (apply_owned_resource_effect_by_exact_template_mask_candidate(k, obj) == 2) {
                Char_TakeOutItem(obj, k);
            }
            goto end;
        }
    }
end:
    return;
}
typedef struct {
    u16 v[10];
} ItemIds10;
extern ItemIds10 D_0083A270;    /* the healing items, in order */

/* Request 2's third pass: while its health is under its character's share, the partner uses
   healing items (0 from apply_owned_resource_effect_by_exact_template_mask_candidate stops it). */
void use_single_inventory_percentage_recovery_types_candidate(DrawObjFull *obj);
void use_single_inventory_percentage_recovery_types_candidate(DrawObjFull *obj) {
    ItemIds10 ids = D_0083A270;
    f32 limit = (f32)obj->unk546 * D_0083A1B0[obj->unkB98].pct / 100.0f;
    s32 i;
    u8 k;
    s8 r;

    while (obj->unk544 <= limit) {
        for (i = 0; i < 10; i++) {
#ifdef VERSION_F2   /* File 2 always tries them in order */
            k = find_single_carried_item_id_by_type(obj, ids.v[i]);
#else
            k = find_single_carried_item_id_by_type(obj, ids.v[D_0083A1B0[obj->unkB98].flags & 4 ? 9 - i : i]);
#endif
            if (k != 0) {
                r = apply_owned_resource_effect_by_exact_template_mask_candidate(k, obj);
                switch (r) {
                case 0:
                    return;
                case 2:
                    Char_TakeOutItem(obj, k);
                }
                break;
            }
        }
        if (i >= 10) {
            return;
        }
    }
}
void single_inventory_refresh_main_thunk(DrawObjFull *obj) {
    Char_TidyItems(obj);
}

#ifndef VERSION_F2   /* File 2 asks this elsewhere (func_007E4640, func_007E4960) */
typedef struct {
    s16 v[3];
} ItemIds3;
typedef struct {
    s16 v[10];
} ItemIds10s;
extern ItemIds6 D_0083A200;     /* by condition, in the order classify_single_item_combine_or_consume_candidate asks for */
extern ItemIds10s D_0083A210;
extern ItemIds3 D_0023B988;

/* Whether the partner wants item: for an item with flag 2, 2 (and *at) when it has a stack of it
   that isn't full; for flag 4 (a cure), 1 when it helps what ails it (bleeding, status 1, the
   virus level, or health under its character's share). */
s32 classify_single_item_combine_or_consume_candidate(DrawObjFull *obj, u8 item, u8 *at) {
    u8 slots[8];
    s32 i;
    u8 best;
    s16 count;
    s32 n;
    PartnerHeal *h;

    if (ItemSlot_TestFlags(item, 2)) {
        best = 0;
        count = -1;
        n = flatten_single_actor_carried_item_ids(obj, slots);
        for (i = 0; i < n; i++) {
            u8 *p = &slots[i];

            if (*p != 0 && (s16)Item_GetCombineKind(item, *p) == 2 && count < D_003967D0[*p].unk24) {
                count = D_003967D0[*p].unk24;
                best = *p;
            }
        }
        if (best == 0) {
            return 0;
        }
        if (count < (s16)ItemSlot_GetFullCount(best)) {
            *at = best;
            return 2;
        }
    } else if (ItemSlot_TestFlags(item, 4)) {
        if ((obj->unkBA0 & 2) && D_003967D0[item].unk6 == 0x137) {
            return 1;
        }
        if (obj->unkBA0 & 1) {
            ItemIds6 cure = D_0083A200;

            for (i = 0; i < 6; i++) {
                if (D_003967D0[item].unk6 == cure.v[D_0083A1B0[obj->unkB98].flags & 1 ? 5 - i : i]) {
                    return 1;
                }
            }
        }
        if (!(obj->unkBA4 & 0x1000) && obj->unkBB6 == 0 && obj->unkBB8 == 0 && obj->unkBBA == 0) {
            h = &D_0083A1B0[obj->unkB98];
            if (!(Player_GetVirusPercent() < h->hp)) {
                ItemIds3 heal = D_0023B988;

                for (i = 0; i < 3; i++) {
                    if (D_003967D0[item].unk6 == heal.v[h->flags & 2 ? 2 - i : i]) {
                        return 1;
                    }
                }
            }
        }
        if (100.0f * ((f32)obj->unk544 / (f32)obj->unk546) <= D_0083A1B0[obj->unkB98].pct) {
            ItemIds10s rest = D_0083A210;

            for (i = 0; i < 10; i++) {
                if (D_003967D0[item].unk6 == rest.v[D_0083A1B0[obj->unkB98].flags & 4 ? 9 - i : i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
/* File 2 splits classify_single_item_combine_or_consume_candidate in two: func_007E4640 the cures, func_007E4960 the ammunition. */
typedef struct {
    s16 v[2];
} ItemIds2;
typedef struct {
    s16 v[10];
} ItemIds10s;
extern ItemIds6 D_007EFF40;     /* by condition, in the order asked for */
extern ItemIds10s D_007EFF50;
extern ItemIds2 D_0024AB58;
s32 flatten_single_actor_carried_item_ids(DrawObjFull *obj, u8 *slots, s32 max);
s8 select_single_candidate_index_by_compatible_priority_candidate(DrawObjFull *obj, u8 *slots, s32 n);
s8 func_00584800(u8 slot);

/* 1 when a cure (item flag 4) helps what ails the partner (bleeding, status 1, the virus level, or health
   under its character's share). */
s32 func_007E4640(DrawObjFull *obj, u8 item) {
    s32 i;
    PartnerHeal *h;

    if (ItemSlot_TestFlags(item, 4)) {
        if ((obj->unkBA0 & 2) && D_003967D0[item].unk6 == 0x137) {
            return 1;
        }
        if (obj->unkBA0 & 1) {
            ItemIds6 cure = D_007EFF40;

            for (i = 0; i < 6; i++) {
                if (D_003967D0[item].unk6 == cure.v[D_0083A1B0[obj->unkB98].flags & 1 ? 5 - i : i]) {
                    return 1;
                }
            }
        }
        if (!(obj->unkBA4 & 0x1000) && obj->unkBB6 == 0 && obj->unkBB8 == 0 && obj->unkBBA == 0) {
            h = &D_0083A1B0[obj->unkB98];
            if (!(Player_GetVirusPercent() < h->hp)) {
                ItemIds2 heal = D_0024AB58;

                for (i = 0; i < 2; i++) {
                    if (D_003967D0[item].unk6 == heal.v[h->flags & 2 ? 1 - i : i]) {
                        return 1;
                    }
                }
            }
        }
        if (100.0f * ((f32)obj->unk544 / (f32)obj->unk546) <= D_0083A1B0[obj->unkB98].pct) {
            ItemIds10s rest = D_007EFF50;

            for (i = 0; i < 10; i++) {
                if (D_003967D0[item].unk6 == rest.v[D_0083A1B0[obj->unkB98].flags & 4 ? 9 - i : i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* For ammunition (item flags 0xC02): when the weapon picked from what the partner holds takes it
   (Item_GetCombineKind 1, 7, 0xC or 0x16), 2 with the weapon in *ammo and the fullest such stack in *at. */
s32 func_007E4960(DrawObjFull *obj, u8 item, u8 *ammo, u8 *at) {
    u8 slots[8];
    s32 t;
    u8 best;
    u8 weapon;
    s32 i;
    s32 n;
    s16 count;

    if (ItemSlot_TestFlags(item, 0xC02)) {
        best = 0;
        n = flatten_single_actor_carried_item_ids(obj, slots, 8);
        weapon = slots[(s8)select_single_candidate_index_by_compatible_priority_candidate(obj, slots, n)];
        if (weapon > 0) {
            t = func_00584800(weapon);
            count = -1;
            if (t > 0 && (D_006E5940[t].flags & 0x10)) {
                slots[n] = item;
                for (i = 0; i < n + 1; i++) {
                    u8 *p = &slots[i];

                    switch ((s16)Item_GetCombineKind(weapon, *p)) {
                    case 1:
                    case 7:
                    case 0xC:
                    case 0x16:
                        if (count < D_003967D0[*p].unk24) {
                            count = D_003967D0[*p].unk24;
                            best = *p;
                        }
                        break;
                    }
                }
                if (best > 0) {
                    *ammo = weapon;
                    *at = best;
                    return 2;
                }
            }
        }
    }
    return 0;
}
#endif

s8 ItemSlot_PickUp(u8 item, u8 who);
s8 exchange_world_and_owned_resource_metadata_candidate(u8 item, u8 at);
s8 swap_owned_resource_contents_preserving_slot_ids_and_owners_candidate(u8 item, u8 at);
void Char_AddItem(DrawObjFull *obj, u8 slot);
void Char_AddExtraItem(DrawObjFull *obj, u8 slot);
u8 Char_GetItemPlace(DrawObjFull *obj, u8 slot);
void ItemSlot_PutAway(u8 slot);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void func_0034B7D0(s32 a, u16 b, s32 c);
extern u16 D_0038968E[];        /* (file notes) items taken from others */
extern u16 D_00389690[];        /* items given */

/* The partner takes item (at 0) or combines it with at: from the floor or from the player who
   holds it (unkD92 says which, for the others online). */
s8 acquire_or_replace_single_inventory_item_candidate(DrawObjFull *obj, u8 item, u8 at);
static inline u16 U16Val(u16 v) { return v; }
/* match: the result is an s8 (callers cast it anyway), the owner is read through U16Val (a load before the item's other
   reads), and func_0034B7D0 takes its second argument as u16. */
s8 acquire_or_replace_single_inventory_item_candidate(DrawObjFull *obj, u8 item, u8 at) {
    s8 r = 0;
    u16 own = U16Val(D_003967D0[item].owner);
    DrawObjFull *p;
    u8 k;

    if (at == 0) {
        if ((s8)ItemSlot_PickUp(item, obj->kind) == 1) {
            Char_AddItem(obj, item);
            if (own != 0) {
                p = &D_00476DD0[own - 1];
                remove_actor_inventory_reference_and_detach_selected_instances_candidate(p, item);
                Char_TidyItems(p);
                if (is_locally_controlled_actor_candidate(p) == 1) {
                    D_0038968E[0]++;
                    func_0034B7D0(10, D_003967D0[item].unk6, obj->unkB98);
                }
            }
            r = 1;
            obj->unkD92 |= 1;
            obj->unkDA2 = item;
            obj->unkDA3 = own;
        }
    } else {
        if (obj->unkC7C == at) {
            obj->unkC7C = 0;
            obj->unkCA8 = 0;
        }
        ItemSlot_PutAway(at);
        if (own == 0) {
            if ((s8)exchange_world_and_owned_resource_metadata_candidate(item, at) == 1) {
                if (obj->unkB98 == 6) {
                    k = Char_GetItemPlace(obj, at);
                    remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, at);
                    if (k & 0x80) {
                        Char_AddExtraItem(obj, item);
                    } else {
                        Char_AddItem(obj, item);
                    }
                } else {
                    remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, at);
                    Char_AddItem(obj, item);
                }
                r = 1;
            }
        } else if ((s8)swap_owned_resource_contents_preserving_slot_ids_and_owners_candidate(item, at) == 1) {
            r = 1;
            obj->unkD92 |= 4;
            obj->unkDA2 = item;
            obj->unkDA3 = at;
            obj->unkDA4 = own;
            if (is_locally_controlled_actor_candidate(&D_00476DD0[own - 1]) == 1) {
                D_0038968E[0]++;
                func_0034B7D0(10, D_003967D0[at].unk6, obj->unkB98);
                D_00389690[0]++;
                func_0034B7D0(11, D_003967D0[item].unk6, obj->unkB98);
            }
        }
    }
    return r;
}
s32 acquire_single_character_six_extra_inventory_item_candidate(DrawObjFull *obj, u8 item, u8 at);
s32 combine_single_inventory_item_with_partner_candidate(DrawObjFull *obj, u8 item, u8 at);
void ItemSlot_Release(u8 item, u8 who);

/* The partner does what it picked up item for (how: 1 take it, 2 with at, 3, 4 ...), then the
   reservations go; single_inventory_refresh_main_thunk if it did. */
s32 execute_single_inventory_admission_result_candidate(DrawObjFull *obj, u8 item, u8 at, s8 how) {
    s32 r = 0;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 */
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
#endif
    if (item == 0) {
        return 0;
    }
    switch (how) {
    case 1:
        r = (s8)acquire_or_replace_single_inventory_item_candidate(obj, item, 0);
        break;
    case 2:
        r = (s8)acquire_or_replace_single_inventory_item_candidate(obj, item, at);
        break;
    case 3:
        r = (s8)acquire_single_character_six_extra_inventory_item_candidate(obj, item, at);
        break;
    case 4:
        r = (s8)combine_single_inventory_item_with_partner_candidate(obj, item, at);
        break;
    }
    if (item != 0) {
        ItemSlot_Release(item, 0xFF);
    }
    if (at != 0) {
        ItemSlot_Release(at, 0xFF);
    }
    if ((s8)r != 0) {
#ifdef VERSION_F2
        Char_TidyItems(obj);
#else
        single_inventory_refresh_main_thunk(obj);
#endif
    }
    return r;
}

/* Request 2: the partner looks over its items (four passes). */
void service_single_inventory_automatic_actions_candidate(DrawObjFull *obj) {
#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or unk10BA 2 */
    if (!(obj->unkBA4 & 0x2000000) && !(obj->f2_unk10BA & 2)) {
        service_single_inventory_combinations_if_actor_present(obj);
        use_single_inventory_status_recovery_types_candidate(obj);
        use_single_inventory_percentage_recovery_types_candidate(obj);
        Char_TidyItems(obj);
    }
#else
    service_single_inventory_combinations_if_actor_present(obj);
    use_single_inventory_status_recovery_types_candidate(obj);
    use_single_inventory_percentage_recovery_types_candidate(obj);
    single_inventory_refresh_main_thunk(obj);
#endif
}

typedef struct {
    s32 v[4];
} RangeBits;

s8 func_00584800(u8 slot);
extern RangeBits D_0083A290;    /* per rounds left (0-3): bit character * 4 + range */
extern s16 D_0083A1F0[];         /* per character: the range to keep from its enemy */
extern s8 D_0023B980[8];        /* per character: rounds below which to reload with the enemy near */
/* Ammunition for the weapon in slot w when it isn't full: the fullest other weapon of its kind
   (Item_GetCombineKind 12) with more in it, else the fullest box that loads it (1 or 0x16); 0 none. */
u8 find_single_carried_compatible_partner_id_candidate(DrawObjFull *obj, u8 w);
#ifdef VERSION_F2
s32 func_007E8AD0(DrawObjFull *obj, u8 w);     /* (File 2) */
#endif
/* File 2: 23 instructions differ (saved registers), so File 2 still links its assembly. */
u8 find_single_carried_compatible_partner_id_candidate(DrawObjFull *obj, u8 w) {
    u8 slots[8];
    s16 have;
    s32 i;
    u8 gun = 0;
    u8 box = 0;
    s8 k;
    s16 most = 0;
    s32 n;
    s16 boxes = 0;

    k = func_00584800(w);
    if (k == 0 || !(D_006E5940[k].flags & 0x10)) {
        return 0;
    }
    have = D_003967D0[w].unk24;
    if (!(have < (s16)ItemSlot_GetFullCount(w))) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
#ifdef VERSION_F2   /* File 2 handles items 0xF to 0x12 apart */
    if (D_003967D0[w].unk6 >= 0xF && D_003967D0[w].unk6 < 0x13) {
        return func_007E8AD0(obj, w);
    }
#endif
    for (i = 0; i < n; i++) {
        ItemSlot *e;
        u8 *p = &slots[i];
        if (*p != 0 && *p != w) {
            e = &D_003967D0[*p];
            if (e != NULL && e->active != 0) {
                s16 c = Item_GetCombineKind(w, *p);
                if (c == 12 && have < e->unk24 && most < e->unk24) {
                    gun = *p;
                    most = e->unk24;
                } else if (c == 1 || c == 0x16) {
                    if (boxes < e->unk24) {
                        box = *p;
                        boxes = e->unk24;
                    }
                }
            }
        }
    }
    if (gun == 0) {
        if (box != 0) {
            gun = box;
        }
    }
    return gun;
}
typedef struct {
    u16 id;             /* 0xFFFF ends */
    u8 min;             /* rounds in it, min-max */
    u8 max;
    u8 rank;            /* lower is better */
    u8 unk5;
} WeaponRank;

extern WeaponRank D_00839D50[];     /* by weapon class (ItemSlot_TestFlags 0xF000): 0x1000 */
extern WeaponRank D_00839DF0[];     /* 0x2000 */
extern WeaponRank D_00839ED0[];     /* 0x4000 */
extern WeaponRank D_00839FD0[];     /* 0x8000 */
extern WeaponRank D_0083A020[];     /* not a weapon: flag 4 */
extern WeaponRank D_0083A0A0[];     /* flag 0xC02 */
extern WeaponRank D_0083A180[];     /* others */

/* How good the item in slot is to the partner in hand (lower better, 0xFF never): breakable
   ones by what's left of them, others by D_00839D50's tables of id and rounds. */
u8 get_single_inventory_priority_byte_candidate(DrawObjFull *obj, u8 slot) {
    u8 rank;
    ItemSlot *e;
    s32 i;
    WeaponRank *t;

    rank = 0xFF;
    e = &D_003967D0[slot];
    if (e == NULL || e->active == 0) {
        return 0xFF;
    }
    if (e->unk6 >= 10000 || ItemSlot_GetInfo(slot)[0x15] > 0) {
        if ((u16)e->owner > 0) {
            return 3 - ItemSlot_GetInfo(slot)[0x15];
        }
        return 0xFF;
    }
#ifdef VERSION_F2   /* File 2: one more such item, and other ranks for the two special ones */
    if (func_00584800(slot) == 0 || e->unk6 == 0x135 || e->unk6 == 0x1C2) {
        if (obj != NULL && obj->unkB98 == 0) {
            if (e->unk6 == 0x106) {
                return 0x35;
            }
            if (e->unk6 == 0xD2) {
                return 0x36;
            }
        }
#else
    if (func_00584800(slot) == 0 || e->unk6 == 0x135) {
        if (obj != NULL && obj->unkB98 == 0 && e->unk6 == 0x106) {
            return 0x6B;
        }
#endif
        if (ItemSlot_TestFlags(slot, 4) != 0) {
            t = D_0083A020;
        } else if (ItemSlot_TestFlags(slot, 0xC02) != 0) {
            t = D_0083A0A0;
        } else {
            t = D_0083A180;
        }
    } else {
        switch (ItemSlot_TestFlags(slot, 0xF000)) {
        case 0x1000:
            t = D_00839D50;
            break;
        case 0x2000:
            t = D_00839DF0;
            break;
        case 0x4000:
            t = D_00839ED0;
            break;
        case 0x8000:
            t = D_00839FD0;
            break;
        default:
            return 0xFF;
        }
    }
#ifdef VERSION_F2
    if (t == NULL) {
        return 0xFF;
    }
#endif
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (e->unk6 == t[i].id && !(e->unk24 < (s16)t[i].min) && !(e->unk24 > (s16)t[i].max)) {
            rank = t[i].rank;
            break;
        }
    }
    return rank;
}

/* With its enemy out of D_0083A1F0's range: the best (get_single_inventory_priority_byte_candidate) of the partner's other
   weapons that can be loaded (find_single_carried_compatible_partner_id_candidate) into *item, 1; else 0. */
s32 func_008356E0(DrawObjFull *obj, u8 *item);
s32 func_008356E0(DrawObjFull *obj, u8 *item) {
    u8 rank = 0xFF;
    u8 slots[8];
    s32 i;
    s32 n;
    u8 best = 0;
    f32 dist = 10000;
    u8 c;

    if ((u8)obj->unk106E != 0xFF) {
        dist = D_00385490[obj->kind][(u8)obj->unk106E].dist;
    }
    if (dist <= D_0083A1F0[obj->unkB98]) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->unkB98;
    if (c == 0 || c == 1) {
        if (obj->unkC88[0] != 0 && obj->unkC88[0] != obj->unkC7C) {
            slots[n] = obj->unkC88[0];
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && *p != obj->unkC7C) {
            u8 w = find_single_carried_compatible_partner_id_candidate(obj, *p);
            if (w != 0) {
                if ((u8)obj->unk106E != 0xFF && D_003967D0[*p].unk24 > D_0023B980[obj->unkB98]) {
                    continue;
                }
                {
                    u8 v = get_single_inventory_priority_byte_candidate(obj, w);
                    if (v < rank) {
                        best = *p;
                        rank = v;
                    }
                }
            }
        }
    }
    if (best > 0) {
        *item = best;
        return 1;
    }
    return 0;
}

s16 sum_single_carried_compatible_item_quantities_candidate(DrawObjFull *obj, u8 slot);

#ifdef VERSION_F2
u8 func_007E8930(DrawObjFull *obj, u8 item);     /* (defined taking an s32) */
#endif
/* The weapon the partner should hold (the best get_single_inventory_priority_byte_candidate ranks of the weapons it has, not
   0x135 or 0x20) into *item: 1 to change to it, 2 an empty one it keeps in hand at the range of its
   enemy (D_0083A290), 0 none. */
s32 select_single_current_inventory_item_candidate(DrawObjFull *obj, u8 *item);
s32 select_single_current_inventory_item_candidate(DrawObjFull *obj, u8 *item) {
    u8 slots[8];
    RangeBits bits;
    f32 dist;
    s32 i;
    s32 n;
    u8 rank = 0xFF;
    s32 r;
    u8 best;
    u8 c;
    s8 k;
    s8 bit;

    r = 0;
    best = 0;
#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 4; it leaves out items 0x13 and 0x6C instead
                       of 0x20, and ranks items 0xF-0x12 by func_007E8930 */
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 4) {
        return 0;
    }
#endif
    *item = obj->unkC7C;
    if ((s8)func_008356E0(obj, item) != 0) {
        return 1;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->unkB98;
    if (c == 0 || c == 1) {
        if (obj->unkC88[0] != 0) {
            slots[n] = obj->unkC88[0];
            n++;
        }
    } else if (c == 4) {
        for (i = 0; i < 4; i++) {
            u8 x = obj->unkC88[1 + i];
            if (x != 0 && D_003967D0[x].unk6 == 0x197) {
                slots[n] = x;
                n++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && ItemSlot_TestFlags(*p, 1) != 0) {
            u16 id = D_003967D0[*p].unk6;
#ifdef VERSION_F2
            if (id != 0x135 && id != 0x13 && id != 0x6C) {
                u8 v;

                if (id >= 0xF && id < 0x13) {
                    v = func_007E8930(obj, *p);
                } else {
                    v = get_single_inventory_priority_byte_candidate(obj, *p);
                }
#else
            if (id != 0x135 && id != 0x20) {
                u8 v = get_single_inventory_priority_byte_candidate(obj, *p);
#endif
                if (v < rank) {
                    best = *p;
                    rank = v;
                }
            }
        }
    }
    if (best == 0) {
        return 0;
    }
    if (D_003967D0[best].unk24 <= 0) {
        k = func_00584800(best);
        if (k != 0 && (D_006E5940[k].flags & 0x10)) {
            dist = 10000;
            bits = D_0083A290;
            if ((u8)obj->unk106E != 0xFF) {
                dist = D_00385490[obj->kind][(u8)obj->unk106E].dist;
            }
            {
                s16 q = sum_single_carried_compatible_item_quantities_candidate(obj, best);

                k = q < 3 ? q : 3;
            }
            if (dist == 10000) {
                bit = obj->unkB98 * 4 + 3;
            } else if (!(dist <= 500.0f)) {
                bit = obj->unkB98 * 4 + 2;
            } else if (!(dist <= 200.0f)) {
                bit = obj->unkB98 * 4 + 1;
            } else {
                bit = obj->unkB98 * 4;
            }
            if ((1 << bit) & bits.v[k]) {
                r = 2;
            }
            if ((s8)r == 2) {     /* match: r held as a word and read as its low byte */
                return obj->unkC7C != 0 ? 2 : 0;
            }
            if (obj->unkC7C == 0) {
                return 0;
            }
        }
    }
    if (obj->unkC7C != best) {
        *item = best;
        return 1;
    }
    return r;
}
/* Whether the partner should load the weapon in hand (the ammunition find_single_carried_compatible_partner_id_candidate finds into
   *at): with no enemy, or with few rounds left and its enemy out of D_0083A1F0's range. */
s32 select_single_current_item_compatible_partner_action_candidate(DrawObjFull *obj, u8 *item, u8 *at);
s32 select_single_current_item_compatible_partner_action_candidate(DrawObjFull *obj, u8 *item, u8 *at) {
    s32 r = 0;
    u8 a;

#ifdef VERSION_F2
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 8) {
        return 0;
    }
    if (*at != 0 && Item_GetCombineKind(obj->unkC7C, *at)) {
        *item = obj->unkC7C;
        return 1;
    }
#endif
    if ((u8)obj->unk106E == 0xFF) {
        if (obj->unkC7C != 0) {
            a = find_single_carried_compatible_partner_id_candidate(obj, obj->unkC7C);
            if (a != 0) {
                r = 1;
                *item = obj->unkC7C;
                *at = a;
            }
        }
    } else {
        if (obj->unkC7C == 0) {
            return 0;
        }
        a = find_single_carried_compatible_partner_id_candidate(obj, obj->unkC7C);
        if (a != 0 && D_003967D0[obj->unkC7C].unk24 <= D_0023B980[obj->unkB98]) {
            if (!(D_00385490[obj->kind][(u8)obj->unk106E].dist <= D_0083A1F0[obj->unkB98])) {
                *item = obj->unkC7C;
                r = 1;
                *at = a;
            }
        }
    }
    return r;
}

/* The partner's requests (0x1096: 1 pick up an item, 2 ..., 4, 8 items), each taken once: 1 when
   one starts its thinking step (7, 8, 9); none while test_single_actor_busy_state_candidate. */
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *obj) {
    s32 busy = 0;
    Zone *found;

    if (test_single_actor_busy_state_candidate(obj)) {
        busy = 1;
    }
    if (busy) {
        obj->unk1096 = 0;
        return 0;
    }
    if (obj->unk1096 & 1) {
        obj->unk1096 &= ~1;
        if (!(obj->unkBA0 & 8) && obj->act[0] == 1) {
            if (obj->unk105B == 0) {
                obj->unk1095 = select_single_inventory_candidate_from_region_list_candidate(obj, D_0084E0A0, D_0023C264, &found, &obj->unk1094);
                if (obj->unk1095) {
                    obj->unk1090 = found->u.id;
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 7);
                    return 1;
                }
            } else {
                select_nearby_unclaimed_room_record_candidate(obj);
                if (obj->unk1095) {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 7);
                    return 1;
                }
            }
        }
    }
    if (obj->unk1096 & 2) {
        obj->unk1096 &= ~2;
        if (obj->act[0] == 1) {
            service_single_inventory_automatic_actions_candidate(obj);
        }
    }
    if (obj->unk1096 & 4) {
        obj->unk1096 &= ~4;
        if (!(obj->unkBA0 & 8) && obj->act[0] == 1 && (s8)select_single_current_inventory_item_candidate(obj, (u8 *)&obj->unk1090)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 8);
            return 1;
        }
    }
    if (obj->unk1096 & 8) {
        obj->unk1096 &= ~8;
        if (!(obj->unkBA0 & 8) && obj->act[0] == 1 && (s8)select_single_current_item_compatible_partner_action_candidate(obj, (u8 *)&obj->unk1090, &obj->unk1094)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 9);
            return 1;
        }
    }
    return 0;
}

void queue_single_actor_reaction_from_policy_candidate(DrawObjFull *obj, u32 what);

/* Thinking step 0 (idle): on first entry set_single_actor_action_and_clear_substates 4; when it isn't moving, service_single_actor_inventory_event_mask_candidate
   on unk1096 (1 if that acted), else back to step 0. */
s32 run_single_actor_goal_seven_action_four_candidate(DrawObjFull *obj) {
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        set_single_actor_action_and_clear_substates(obj, 4);
    }
    if (obj->unkFF8 == 0) {
#ifdef VERSION_F2
        queue_single_actor_reaction_from_policy_candidate(obj, 0x10);
#endif
        if (obj->unk1096 != 0 && service_single_actor_inventory_event_mask_candidate(obj) != 0) {
            return 1;
        }
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The same with set_single_actor_action_and_clear_substates 5. */
s32 run_single_actor_goal_eight_action_five_candidate(DrawObjFull *obj) {
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        set_single_actor_action_and_clear_substates(obj, 5);
    }
    if (obj->unkFF8 == 0) {
        if (obj->unk1096 != 0 && service_single_actor_inventory_event_mask_candidate(obj) != 0) {
            return 1;
        }
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The same with set_single_actor_action_and_clear_substates 6. */
s32 run_single_actor_goal_nine_action_six_candidate(DrawObjFull *obj) {
    if (obj->unkFFC[0] == 0) {
        obj->unkFFC[0]++;
        set_single_actor_action_and_clear_substates(obj, 6);
    }
    if (obj->unkFF8 == 0) {
#ifdef VERSION_F2
        queue_single_actor_reaction_from_policy_candidate(obj, 0x11);
#endif
        if (obj->unk1096 != 0 && service_single_actor_inventory_event_mask_candidate(obj) != 0) {
            return 1;
        }
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

s32 admit_single_inventory_item_candidate(DrawObjFull *obj, u8 item, u8 *at);
s32 test_single_actor_busy_state_candidate(DrawObjFull *obj);

s32 test_single_actor_busy_state_candidate(DrawObjFull *obj);
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj);
s32 select_single_actor_position_node_query_mode_candidate(DrawObjFull *obj, f32 *pos, s32 mode);
s32 test_single_actor_goal_interruption_mask_candidate(DrawObjFull *obj, s32 mask);
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *obj);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
u8 Char_GetItemPlace(DrawObjFull *obj, u8 slot);
s32 test_other_single_actor_busy_state_candidate(s32 obj, DrawObjFull *other);

/* Thinking step following the first player, by unkFFF as maintain_single_actor_reference_interaction_candidate by unk100B: walks to it
   (to select_single_actor_position_node_query_mode_candidate's place when unkFFF), waits (movement 7) within 80 or 100 of it. */
s32 run_single_actor_reference_state_interaction_goal_candidate(DrawObjFull *obj) {
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    f32 limit;
    DrawObjFull *p = D_00476DD0;
    s32 stop = 0;
    F3 pos;
    s8 place;

    switch (obj->unkFFC[3]) {
    case 0:
    default:
        if (!(p->unkBA0 & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->unk54F == 0x30 && (p->unkBA4 & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->unk54F != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
    }
    if (obj->unk1E2 != p->unk1E2) {
        stop = 1;
    }
    if (stop) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    switch (obj->unkFFC[0]) {
    case 0:
        if (dist <= limit) {
            obj->unkFFC[0] = 3;
            set_single_actor_action_and_clear_substates(obj, 7);
            obj->unk1008[3] = obj->unkFFC[3];
        } else {
            obj->unkFFC[0]++;
            pos = *(F3 *)p->unk38;
            if (obj->unkFFC[3] != 0) {
                place = select_single_actor_position_node_query_mode_candidate(p, pos.v, 1);
                if (place == -1) {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                    return 0;
                }
                copy_single_room_node_xyz(pos.v, p->unk1E2, place);
            }
            if (set_single_actor_navigation_destination_candidate(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
        }
        break;
    case 1:
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= limit) {
            obj->unkFFC[0]++;
            set_single_actor_action_and_clear_substates(obj, 7);
            obj->unk1008[3] = obj->unkFFC[3];
        } else if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            obj->unkFFC[0] = 0;
        }
        break;
    case 2:
        if (!(dist <= limit)) {
            obj->unkFFC[0] = 0;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask_candidate(obj, 0x9BE)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The partner's step bringing the player an item (player's unk54F 0x15): walks within 80 of it,
   hands over unk1090 when the place admit_single_inventory_item_candidate gives allows, gives up after 300 frames or when the
   player is busy or gone. */
s32 run_single_actor_reference_item_interaction_goal_candidate(DrawObjFull *obj) {
    s32 quit = 0;
    DrawObjFull *p = &D_00476DD0[0];
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    F3 pos;

    switch (obj->unkFFC[0]) {
    case 0:
        obj->unk1000[0] = 300;
        obj->unk1080 = 2;
        if (dist <= 80.0f) {
            obj->unkFFC[0]++;
            goto near;
        }
        obj->unkFFC[0]++;
        pos = *(F3 *)p->unk38;
        if (set_single_actor_navigation_destination_candidate(obj, pos.v, p->unk1E2) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= 80.0f || (obj->unk105A == 1 && obj->unkFF8 == 0)) {
        near:
            if (p->unk54F == 0x15) {
                obj->unk1095 = admit_single_inventory_item_candidate(obj, (u8)obj->unk1090, &obj->unk1094);
                if (obj->unk1095 != 0) {
                    if (!test_single_actor_busy_state_candidate(obj)) {
                        obj->unkFFC[0]++;
                        set_single_actor_action_and_clear_substates(obj, 8);
                    }
                } else {
                    obj->unkFFC[0] = 4;
                    obj->unk1000[0] = 0xF;
                    set_single_actor_action_and_clear_substates(obj, 0);
                }
            }
        }
        if (p->unk54F != 0x15) {
            quit = 1;
        }
        break;
    case 2:
        if (obj->unk54F != 9) {
            break;
        }
        obj->unkFFC[0]++;
        /* fallthrough */
    case 3:
        if (obj->unk54F != 9 && obj->unkFF8 == 0) {
            obj->unk1096 = 0xF;
            if (service_single_actor_inventory_event_mask_candidate(obj)) {
                return 1;
            }
            quit = 1;
        }
        break;
    case 4:
        break;
    }
    if (test_single_actor_goal_interruption_mask_candidate(obj, 0x99E)) {
        quit = 1;
    }
    if (obj->unk1000[0] == 0) {
        quit = 1;
    } else {
        obj->unk1000[0]--;
    }
    if (p->unk1E2 != obj->unk1E2) {
        quit = 1;
    }
    if (quit) {
        if (obj->unk1080 != 2) {
            obj->unk1080 = 2;
        }
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* Thinking step bringing the player the item unk108C: within 80 of it, holds it out (movement 9),
   giving up after 0x96 frames or when the player, the room or the item changed. */
s32 run_single_actor_owned_item_reference_interaction_goal_candidate(DrawObjFull *obj) {
    s32 stop = 0;
    DrawObjFull *p = D_00476DD0;
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    F3 pos;

    obj->unk108A = 0;
    if (test_single_actor_goal_interruption_mask_candidate(obj, 0x986)) {
        stop = 1;
    }
    if (test_other_single_actor_busy_state_candidate((s32)obj, p)) {
        stop = 1;
    }
    if (p->unk1E2 != obj->unk1E2) {
        stop = 1;
    }
    if ((u8)Char_GetItemPlace(obj, obj->unk108C[0]) == 0xFF) {
        stop = 1;
    }
    if (stop) {
        if (obj->unk54F == 0x15) {
            obj->unkFFC[0] = 4;
            if (obj->unkFF8 == 9) {
                obj->unk1008[0] = 2;
            }
        } else {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unk1000[0] = 0x96;
        if (dist <= 80.0f) {
            obj->unkFFC[0] = 2;
            set_single_actor_action_and_clear_substates(obj, 9);
        } else {
            obj->unkFFC[0]++;
            pos = *(F3 *)p->unk38;
            if (set_single_actor_navigation_destination_candidate(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
        }
        break;
    case 1:
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            if (!test_single_actor_busy_state_candidate(obj)) {
                obj->unkFFC[0]++;
                set_single_actor_action_and_clear_substates(obj, 9);
            }
        } else if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
        break;
    case 2:
        if (obj->unk54F != 0x15) {
            break;
        }
        obj->unkFFC[0]++;
        /* fallthrough */
    case 3:
        if (obj->unk1000[0] == 0) {
            obj->unkFFC[0]++;
            obj->unk1008[0] = 2;
        } else {
            obj->unk1000[0]--;
        }
        /* fallthrough */
    case 4:
        if (obj->unk54F != 0x15 && obj->unkFF8 == 0) {
            obj->unk1096 = 0xF;
            if (service_single_actor_inventory_event_mask_candidate(obj)) {
                return 1;
            }
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
        break;
    }
    return 0;
}

s32 select_single_actor_position_node_query_mode_candidate(DrawObjFull *obj, f32 *pos, s32 mode);
extern u8 D_0048AEB0[];
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place);
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place);
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *obj);
void queue_single_actor_reaction_from_policy_candidate(DrawObjFull *obj, u32 what);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj);

/* The partner's step to the player's place: every 90 frames counts unkFFC[1] up (queue_single_actor_reaction_from_policy_candidate 4 once
   it has), starts toward the player's nearest place when in the player's room, and walks there. 1 while
   service_single_actor_inventory_event_mask_candidate takes over. */
s32 run_single_actor_flag_eight_reference_navigation_goal_candidate(DrawObjFull *obj) {
    DrawObjFull *p = &D_00476DD0[0];
    F3 pos;
    s32 place;

    if (obj->unk54F == 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0xE);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    if (!(obj->unkBA0 & 8)) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    }
    if (obj->unk1000[0] != 0) {
        obj->unk1000[0]--;
    } else {
        obj->unk1000[0] = 0x5A;
        if (obj->unkFFC[1] != 0) {
            queue_single_actor_reaction_from_policy_candidate(obj, 4);
        } else {
            obj->unkFFC[1]++;
        }
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unk1096 = 2;
        if (service_single_actor_inventory_event_mask_candidate(obj)) {
            return 1;
        }
        /* fallthrough */
    case 1:
        if (obj->unk1E2 != p->unk1E2) {
            break;
        }
        pos = *(F3 *)p->unk38;
        place = select_single_actor_position_node_query_mode_candidate(obj, pos.v, 1);
        if (room_node_has_action_twelve(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], place)) {
            return 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->unk1E2, D_0048AEB0[obj->unk1E2], place)) {
            return 0;
        }
        if (obj->unk100C == place) {
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->unk1E2, place);
        if (set_single_actor_navigation_destination_candidate(obj, pos.v, obj->unk1E2) == -1) {
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unkFFC[0]++;
        /* fallthrough */
    case 2:
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            return 0;
        }
        if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            obj->unkFFC[0] = 1;
        }
        break;
    }
    return 0;
}
s32 positions_not_strictly_within_radius(f32 r, f32 *pos, f32 *to);
extern u8 D_0048AEB0[];

u16 func_00340140(const f32 *from, const f32 *to);

s8 select_single_cross_room_route_candidate(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link);

/* The partner's next two places (and points) toward unk100D in room `room` (another room:
   select_single_cross_room_route_candidate). */
s8 select_single_actor_same_or_cross_room_route_candidate(DrawObjFull *obj, s32 unused, s32 room) {
    s8 r;
    f32 dist;

    if (obj->unk1E2 == room) {
        r = dispatch_single_room_route_policy_candidate(obj, obj->unk1E2, obj->unk100C, obj->unk100D, &obj->unk100E,
                          &obj->unk100F, obj->unk101C, obj->unk1028, &dist, &obj->unk10AA, 0);
    } else {
        r = select_single_cross_room_route_candidate(obj, obj->unk1E2, obj->unk1058, obj->unk100C, obj->unk100D, &obj->unk100E,
                          &obj->unk100F, obj->unk101C, obj->unk1028, &obj->unk10AA);
    }
    obj->unk1065 = obj->unk100C;
    return r;
}

s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *closed);
u8 get_single_cross_room_adjacency_byte(s32 i, s32 player);
u8 *get_single_actor_cross_room_visit_mask(s32 n);
/* The partner's way from place `from` of room id to place `to` of another room: through a link of id's
   that leads into room and is a link's pair there, else through a pair the link table joins
   (func_008277E0). Gives the first two places and their positions and the link taken (-1: none);
   returns the first place. */
s8 select_single_cross_room_route_candidate(DrawObjFull *obj, s32 id, s32 room, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa,
                 f32 *pb, s16 *link) {
    s32 i;
    u16 out[16];
    s32 r;
    u16 in[16];
    s8 first[16];
    s32 m;
    s32 j;
    s8 second[16];
    F3 posA[16];
    s32 n;
    u8 *used;
    F3 posB[16];
    s32 k;
    u8 closed[0x200];
    SglLink *l;

    r = -1;
    if (obj->unkBA0 & 8) {
        return r;
    }
    if (obj->unkBA0 & PARTNER_NO_LINKS) {
        return r;
    }
    used = get_single_actor_cross_room_visit_mask(obj->kind);
    n = collect_and_sort_admitted_cross_room_links_candidate(obj, id, D_0048AEB0[id], from, out, first, second, posA, posB, used, 0, 0);
    if (n == 0) {
        return r;
    }
    m = collect_and_sort_admitted_cross_room_links_candidate(obj, room, D_0048AEB0[room], to, in, NULL, NULL, NULL, NULL, used, 1, 1);
    if (m == 0) {
        return r;
    }
    for (i = 0; i < n; i++) {
        l = &D_0084E2A0.links[out[i]];
        if (l->toRoom == room) {
            for (j = 0; j < m; j++) {
                if (l->pair == in[j]) {
                    r = i;
                    goto found;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            if (get_single_cross_room_adjacency_byte(out[i], in[j]) == 1) {
                l = &D_0084E2A0.links[out[i]];
                memcpy(closed, used, D_0084E2A0.size);
                for (k = 0; k < n; k++) {
                    closed[out[k]] = 1;
                }
                r = func_008277E0(obj, l->pair, in[j], closed);
                if (r != -1) {
                    r = i;
                    goto found;
                }
            }
        }
    }
found:
    *link = -1;
    if (r != -1) {
        k = out[r];
        l = &D_0084E2A0.links[k];
        *link = k;
        *na = first[r];
        *nb = second[r];
        *(F3 *)pa = posA[r];
        *(F3 *)pb = posB[r];
        r = first[r];
        if (l->place == r) {
            for (k = 0; k < n; k++) {
                used[out[k]] = 1;
            }
        }
    }
    return r;
}

extern u8 D_0048AEB0[];
u8 get_single_cross_room_adjacency_byte(s32 i, s32 player);
s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *closed);

#ifdef VERSION_F2   /* File 2 keeps collect_and_sort_admitted_cross_room_links_candidate's links in the type it writes */
typedef u16 LinkId;
#else
typedef u8 LinkId;  /* @bug collect_and_sort_admitted_cross_room_links_candidate writes u16s; File 1 reads them back as bytes */
#endif

#pragma optimization_level 4

/* The way from link from's room on to link to: a link out of it that obj can take whose other end is
   to, or else, through links the table joins to `to` (get_single_cross_room_adjacency_byte), from theirs; which of the room's
   links (-1: none). The links tried go into closed. */
s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *closed) {
    LinkId ids[16];
    SglLink *l;
    s32 i;
    s32 r;
    s32 n;

    r = -1;
    l = &D_0084E2A0.links[from];
    n = collect_and_sort_admitted_cross_room_links_candidate(obj, l->room, D_0048AEB0[l->room], l->place, (u16 *)ids, NULL, NULL, NULL, NULL, closed, 0,
                      1);
    if (n == 0) {
        return r;
    }
    for (i = 0; i < n; i++) {
        if (ids[i] != from) {
            l = &D_0084E2A0.links[ids[i]];
            if (l->pair == to) {
                r = i;
                goto done;
            }
        }
    }
    for (i = 0; i < n; i++) {
        closed[ids[i]] = 1;
    }
    for (i = 0; i < n; i++) {
        if (ids[i] != from && get_single_cross_room_adjacency_byte(ids[i], to) == 1) {
            r = func_008277E0(obj, D_0084E2A0.links[ids[i]].pair, to, closed);
        }
    }
done:
    return r;
}

#pragma optimization_level reset

/* Each step of the partner's walk: on to the next place when it reaches the one it heads for
   (within 50, 100 when running); 1 when it has arrived, -1 when there is no way. */
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj) {
    s32 res;
    f32 r;
    F3 a;
    F3 b;

    res = 0;
    if (obj->unk105A != 0) {
        return obj->unk105A;
    }
    if (obj->unk1064 != 0) {
        obj->unk1064 = 0;
        return refresh_single_actor_route_and_action_candidate(obj);
    }
    if (obj->unk54F == 0x1A) {
        r = 100.0f;
    } else if (obj->unkBA4 & 0x10000) {
        r = 100.0f;
    } else {
        r = 50.0f;
    }
    if (admit_single_room_node_edge_candidate(obj, obj->unk1065, obj->unk100E, obj->unk1E2) == 0) {
        return -1;
    }
    if (obj->unk1E2 == D_00306590.unk1C && obj->unk10A9 != 0) {
        return -1;
    }
    if (obj->unk1E2 != obj->unk1058) {
        if (obj->unk100E != obj->unk100F && obj->unk100C == obj->unk100E) {
            res = refresh_single_actor_route_and_action_candidate(obj);
        }
    } else if (obj->unk100D != obj->unk100E) {
        if (obj->unk100E == obj->unk100C) {
            a = *(F3 *)obj->unk38;
            b = *(F3 *)obj->unk101C;
            switch (obj->unk54F) {
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
                a.v[1] = 0.0f;
                b.v[1] = 0.0f;
                break;
            }
            if (positions_not_strictly_within_radius(r, a.v, b.v) == 0) {
                res = refresh_single_actor_route_and_action_candidate(obj);
            }
        }
    } else if (obj->unk100D == obj->unk100C) {
        a = *(F3 *)obj->unk38;
        b = *(F3 *)obj->unk1010;
        switch (obj->unk54F) {
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
            a.v[1] = 0.0f;
            b.v[1] = 0.0f;
            break;
        }
        if (positions_not_strictly_within_radius(r, a.v, b.v) == 0) {
            res = 1;
        }
    }
    if (obj->unk1E2 == obj->unk1058 && obj->unk100D == obj->unk100E) {
        *(F3 *)obj->unk101C = *(F3 *)obj->unk1010;
        *(F3 *)obj->unk1028 = *(F3 *)obj->unk1010;
        obj->unk100E = obj->unk100D;
        obj->unk100F = obj->unk100D;
    }
    return res;
}

/* The partner's next steps toward unk100D (select_single_actor_same_or_cross_room_route_candidate), its place marked seen, and how it
   moves on the way (unk1056). -1: no way. */
s32 refresh_single_actor_route_and_action_candidate(DrawObjFull *obj) {
    u16 kind = 0;
    SglLink *l;
    s32 i;
    SglPlace *pl;
    s32 j;
    SglPlace *q;

    if (select_single_actor_same_or_cross_room_route_candidate(obj, obj->unk100D, obj->unk1058) == -1) {
        return -1;
    }
    D_0084E2B0[obj->unk1E2].seen[obj->unk100C] |= (u8)(1 << obj->kind);
    pl = &D_0084E2B0[obj->unk1E2].places[obj->unk100C];
    for (i = 0; i < pl->n; i++) {
        if (pl->next[i] == obj->unk100E) {
            kind = pl->kind[i];
            break;
        }
    }
    if (obj->unk10AA != -1) {
        l = &D_0084E2A0.links[obj->unk10AA];
        if (l->room == obj->unk1E2 && l->place == obj->unk100C) {
            for (i = 0; i < pl->n; i++) {
                q = &D_0084E2B0[obj->unk1E2].places[pl->next[i]];
                for (j = 0; j < q->n; j++) {
                    if (q->next[j] == obj->unk100C) {
                        kind = q->kind[j];
                    }
                }
            }
        }
    }
    obj->unk1056 = kind;
    if (obj->unk1E2 == obj->unk1058 && obj->unk100D == obj->unk100E) {
        *(F3 *)obj->unk101C = *(F3 *)obj->unk1010;
        *(F3 *)obj->unk1028 = *(F3 *)obj->unk1010;
    }
    return 0;
}

/* Sets the partner off to pos in room `room`: its target place and the first steps (-1: no
   way). */
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room) {
    s32 r;
    s32 turn;
    u16 a;
    u16 b;
    f32 rr;
    f32 v[4];

    obj->unk105A = 0;
    obj->unk1064 = 0;
    obj->unk10AA = -1;
    *(F3 *)obj->unk1010 = *(F3 *)pos;
    obj->unk1058 = room;
#ifdef VERSION_F2   /* File 2's find_nearest_group_zero_room_node_candidate takes a third argument */
    obj->unk100D = find_nearest_group_zero_room_node_candidate(pos, room, 0);
#else
    obj->unk100D = find_nearest_group_zero_room_node_candidate(pos, room);
#endif
    clear_single_actor_link_visits_and_all_room_occupancy(obj->kind);
    r = refresh_single_actor_route_and_action_candidate(obj);
    if (r != -1) {
        switch (obj->unk54F) {
        case 0x1A:
            switch ((u8)obj->unk1056) {
            case 1:
            case 2:
            case 8:
            case 9:
                break;
            default:
                obj->unk1056 = 1;
                break;
            }
            break;
        case 0x27:
            switch ((u8)obj->unk1056) {
            case 6:
            case 7:
                break;
            default:
                obj->unk1056 = 6;
                break;
            }
            break;
        case 0x31:
            switch ((u8)obj->unk1056) {
            case 0xD:
                break;
            default:
                obj->unk1056 = 0xD;
                break;
            }
            break;
        }
        obj->unk1054 = obj->unk1056;
        obj->unk105A = 0;
        if (obj->unk1E2 == D_00306590.unk1C) {
            if (find_single_cross_room_link_by_triplet(obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C) == NULL) {
                copy_single_room_node_xyz(v, obj->unk1E2, obj->unk100C);
                turn = 0;
                switch ((u8)obj->unk1054) {
                case 1:
                case 2:
                case 8:
                case 9:
                    if (obj->unk38[1] < v[1]) {
                        if (obj->unk38[1] < obj->unk101C[1]) {
                            turn = 1;
                        }
                    } else if (!(obj->unk38[1] < obj->unk101C[1])) {
                        turn = 1;
                    }
                    break;
                default:
                    a = func_00340140(obj->unk38, v);
                    b = func_00340140(obj->unk38, obj->unk101C);
                    if ((u16)((u16)(a - b) + 0x4000) < 0x8000) {
                        if (obj->unk54F == 0x1A) {
                            rr = 100.0f;
                        } else if (obj->unkBA4 & 0x10000) {
                            rr = 100.0f;
                        } else {
                            rr = 50.0f;
                        }
                        if (positions_not_strictly_within_radius(rr, obj->unk38, v) != 0) {
                            turn = 1;
                        }
                    }
                    break;
                }
                if (turn != 0) {
                    obj->unk100F = obj->unk100E;
                    *(F3 *)obj->unk1028 = *(F3 *)obj->unk101C;
                    obj->unk100E = obj->unk100C;
                    *(F3 *)obj->unk101C = *(F3 *)v;
                }
            }
            if (obj->unk10A9 != 0) {
                return -1;
            }
        }
    }
    if (obj->unk1E2 == obj->unk1058 && obj->unk100D == obj->unk100E) {
        *(F3 *)obj->unk101C = *(F3 *)obj->unk1010;
        *(F3 *)obj->unk1028 = *(F3 *)obj->unk1010;
        obj->unk100E = obj->unk100D;
        obj->unk100F = obj->unk100D;
    }
    return r;
}

/* Whether something in `mask` happened that should stop the partner's thinking step (0: it
   is busy and can't be stopped). */
s32 test_single_actor_goal_interruption_mask_candidate(DrawObjFull *obj, s32 mask) {
    DrawObjFull *me = &D_00476DD0[0];

#ifdef VERSION_F2   /* File 2 tests status 0x400 (its 0x200) first: test_single_actor_busy_state_candidate counts it as busy */
    if ((mask & 0x800) && (obj->unkBA0 & 0x400)) {
        return 1;
    }
#endif
    if (test_single_actor_busy_state_candidate(obj) != 0) {
        return 0;
    }
    if ((mask & 0x80) && (obj->unkBA0 & 8)) {
        return 1;
    }
    if ((mask & 0x100) && obj->unk54F == 0x3B) {
        return 1;
    }
    if ((mask & 0x200) && obj->unk1080 == 1) {
        return 1;
    }
#ifdef VERSION_F2
    if (mask & 0x400) {
        if (obj->unk108A != 0) {
            return 1;
        }
        if (obj->f2_unk10B4 != 0) {
            return 1;
        }
    }
#else
    if ((mask & 0x400) && obj->unk108A != 0) {
        return 1;
    }
    if ((mask & 0x800) && (obj->unkBA0 & 0x200)) {
        return 1;
    }
#endif
    if (obj->unk1070 != 0) {
        return 0;
    }
    if (mask == 0) {
        return 1;
    }
    if ((mask & 1) && obj->unk1083 != 0) {
        return 1;
    }
    if (mask & 2) {
        if (me->unk1078 != me->unk1079) {
            return 1;
        }
        if (me->unk107A != me->unk107B) {
            return 1;
        }
    }
    if (mask & 4) {
        if (obj->unk1078 != obj->unk1079) {
            return 1;
        }
        if (obj->unk107A != obj->unk107B) {
            return 1;
        }
    }
    if ((mask & 8) && obj->unk107F == 0 && obj->unk107E != 0) {
        return 1;
    }
    if ((mask & 0x10) && obj->unk106C != obj->unk106D) {
        return 1;
    }
    return 0;
}

/* Thinking step: go to a place (0: pick and set off, 1: on the way, 2: wait there). */
s32 func_00823FF0(DrawObjFull *obj) {
    s32 done = 0;
    s8 place;
    f32 pos[4];

    switch (obj->unkFFC[0]) {
    case 0:
        place = choose_weighted_admitted_room_node_candidate(obj, obj->unk100C, obj->unk1E2, 0);
        if (place == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos, obj->unk1E2, place);
        if (set_single_actor_navigation_destination_candidate(obj, pos, obj->unk1E2) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unk1070 = 60;
        obj->unkFFC[0]++;
        break;
    case 1:
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && positions_not_strictly_within_radius(400.0f, obj->unk38, obj->unk1010) == 0) {
            obj->unkFF2[0] = 0;
        }
        if (find_single_cross_room_link_by_triplet(obj->unk1058, D_0048AEB0[obj->unk1058], obj->unk100D) != 0) {
            if (obj->unk1E2 != obj->unk1058) {
                done = 1;
            }
        } else if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 15;
                if (service_single_actor_inventory_event_mask_candidate(obj) != 0) {
                    return 1;
                }
                obj->unkFFC[0]++;
                obj->unk1000[0] = make_single_actor_random_counter_multiple_of_thirty_candidate(1, 4);
            } else {
                done = 1;
            }
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            done = 1;
        } else {
            obj->unk1000[0]--;
        }
        break;
    }
#ifdef VERSION_F2   /* File 2: holding 0x16, 0x100E follows the u16 at 0x10D6 */
    if (obj->unk54F == 0x16) {
        if (FIELD(obj, u16, 0x10D6) != 0) {
            obj->unkFF2[0] = 0;
        } else {
            obj->unkFF2[0] = 1;
        }
    }
#endif
    if (test_single_actor_goal_interruption_mask_candidate(obj, 0xFFF) != 0) {
        done = 1;
    }
    if (done != 0) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

s32 test_single_actor_busy_state_candidate(DrawObjFull *obj);
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place);
s32 test_filtered_navigation_segment_collision_candidate(f32 *from, f32 *to, u16 *hit);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj);
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *obj);
s32 test_single_actor_goal_interruption_mask_candidate(DrawObjFull *obj, s32 mask);
s32 select_single_actor_position_node_query_mode_candidate(DrawObjFull *obj, f32 *pos, s32 mode);
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place);
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place);
extern u8 D_0048AEB0[];

/* Thinking step: go to the first player (or, near it in its room, to a spot beside it) by
   select_single_actor_position_node_query_mode_candidate, 0x12C frames at most when it set out from afar. 1 once it stops there. */
/* @bug: mask is not set when unk1000[0] has just run out; test_single_actor_goal_interruption_mask_candidate gets what the register held. */
s32 run_single_actor_reference_offset_follow_goal_candidate(DrawObjFull *obj) {
    s32 mask;
    DrawObjFull *p = &D_00476DD0[0];
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    F3 pos;
    s32 out;
    s8 place;

    switch (obj->unkFFC[0]) {
    case 0:
        if (!(dist <= 300.0f) || obj->unk1E2 != p->unk1E2) {
            obj->unkFFC[1] = 0;
            pos = *(F3 *)p->unk38;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_filtered_navigation_segment_collision_candidate(p->unk38, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->unk38;
            }
            place = select_single_actor_position_node_query_mode_candidate(p, pos.v, 2);
            if (room_node_has_action_twelve(obj, p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (obj->unk1E2 == p->unk1E2 && obj->unk100C == place) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->unk1E2, place);
            if (set_single_actor_navigation_destination_candidate(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
            obj->unk1070 = 0x3C;
            obj->unk1000[0] = 0x12C;
        } else {
            obj->unkFFC[1] = 1;
            pos = *(F3 *)p->unk38;
            if (obj->kind & 1) {
                pos.v[2] -= 100.0f;
            } else {
                pos.v[2] += 100.0f;
            }
            if (test_filtered_navigation_segment_collision_candidate(p->unk38, pos.v, (u16 *)&out)) {
                pos = *(F3 *)p->unk38;
            }
            place = select_single_actor_position_node_query_mode_candidate(p, pos.v, 2);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (room_node_has_action_twelve(obj, p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (obj->unk100C == place) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, p->unk1E2, place);
            if (set_single_actor_navigation_destination_candidate(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
            if (!(obj->unk1034 & 1)) {
                obj->unkFF2[0] = 0;
            }
            obj->unk1070 = 0x3C;
        }
        obj->unkFFC[0]++;
        break;
    case 1:
        if (obj->unkFFC[1] == 0 && obj->unk103A == 0 && dist <= 300.0f && !test_single_actor_busy_state_candidate(obj)) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 1;
        }
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
                if (service_single_actor_inventory_event_mask_candidate(obj)) {
                    return 1;
                }
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            } else {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            }
        }
        break;
    }
    if (obj->unkFFC[1] == 0) {
        if (obj->unk1000[0] == 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        } else {
            if (obj->unk1E2 == D_003065AC[0]) {
                obj->unk1000[0]--;
            }
            mask = 0xFF9;
        }
    } else {
        mask = 0xFFF;
    }
    if (test_single_actor_goal_interruption_mask_candidate(obj, mask)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

s8 choose_weighted_admitted_room_node_candidate(DrawObjFull *obj, s32 not, s32 room, s32 check);
s32 select_single_actor_position_node_query_mode_candidate(DrawObjFull *obj, f32 *pos, s32 mode);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj);
s32 positions_not_strictly_within_radius(f32 r, f32 *pos, f32 *to);
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *obj);
s32 test_single_actor_goal_interruption_mask_candidate(DrawObjFull *obj, s32 mask);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place);
s32 room_node_has_action_twelve(DrawObjFull *obj, s32 id, s32 unused, s32 place);
s32 make_single_actor_random_counter_multiple_of_thirty_candidate(s32 lo, s32 hi);
extern u8 D_0048AEB0[];

/* The partner's step to the player: starts for a place in its own room, or for the player's nearest
   place from another room; walks there, giving up when the player leaves or enters its room; then waits
   make_single_actor_random_counter_multiple_of_thirty_candidate's frames. 1 while service_single_actor_inventory_event_mask_candidate takes over (or on giving up). */
s32 run_single_actor_room_sensitive_wander_follow_goal_candidate(DrawObjFull *obj) {
    DrawObjFull *p = &D_00476DD0[0];
    F3 pos;
    s8 place;
    s32 left;
    s32 room;

    switch (obj->unkFFC[0]) {
    case 0:
        if (obj->unk1E2 == p->unk1E2) {
            obj->unkFFC[1] = 0;
            place = choose_weighted_admitted_room_node_candidate(obj, obj->unk100C, obj->unk1E2, 1);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            copy_single_room_node_xyz(pos.v, obj->unk1E2, place);
            room = obj->unk1E2;
        } else {
            obj->unkFFC[1] = 1;
            pos = *(F3 *)p->unk38;
            place = select_single_actor_position_node_query_mode_candidate(p, pos.v, 1);
            if (room_node_has_action_twelve(obj, p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            if (find_single_cross_room_link_by_triplet(p->unk1E2, D_0048AEB0[p->unk1E2], place)) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            room = p->unk1E2;
        }
        if (set_single_actor_navigation_destination_candidate(obj, pos.v, room) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 2);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unk1070 = 0x3C;
        obj->unkFFC[0]++;
        break;
    case 1:
        left = 0;
        if (obj->unk1E2 == p->unk1E2) {
            if (obj->unkFFC[1] == 1) {
                left = 1;
            }
        } else if (obj->unkFFC[1] == 0) {
            left = 1;
        }
        if (left) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 1;
        }
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (!(obj->unk1034 & 1) && !positions_not_strictly_within_radius(400.0f, obj->unk38, obj->unk1010)) {
            obj->unkFF2[0] = 0;     /* 0xFF2 */
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                obj->unk1096 = 0xF;
                if (service_single_actor_inventory_event_mask_candidate(obj)) {
                    return 1;
                }
                obj->unkFFC[0]++;
                obj->unk1000[0] = make_single_actor_random_counter_multiple_of_thirty_candidate(1, 4);
                set_single_actor_action_and_clear_substates(obj, 1);
            } else {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            }
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        } else {
            obj->unk1000[0]--;
        }
        break;
    }
    if (test_single_actor_goal_interruption_mask_candidate(obj, 0xFFF)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* A partner's thinking: its steps until one says stop. */
void dispatch_single_actor_goal_with_immediate_reentry_candidate(DrawObjFull *obj) {
    do {
        reevaluate_single_actor_goal_from_priority_weights_candidate(obj);
    } while (D_00839240[obj->unkFF4](obj));
}

extern void (*jtbl_00839490[])(DrawObjFull *obj); /* the moving steps' movements (by unk1054) */

/* Moving step: unk1054 follows unk1056 (when the step's state allows, clearing it), then the
   movement it says. */
void dispatch_single_waypoint_action_candidate(DrawObjFull *obj) {
    s32 i;

    if ((u8)obj->unk1054 != (u8)obj->unk1056) {
        if (obj->unk103A == 0) {
            obj->unk1054 = obj->unk1056;
            for (i = 0; i < 4; i++) {
                obj->unk1008[i] = 0;
            }
        }
    } else {
        obj->unk1054 = obj->unk1056;
    }
    jtbl_00839490[(u8)obj->unk1054](obj);
}


Zone *find_global_region_object_for_actor_condition_candidate(DrawObjFull *obj, s32 n);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
s32 derive_single_actor_condition_steering_mode_candidate(DrawObjFull *obj, s32 sw);
void apply_single_actor_steering_control_flags_candidate(DrawObjFull *obj, s32 how);

/* Thinking step: going through the zone obj->unk1054 >> 8 names (a door or the like): (0, 1)
   until derive_single_actor_condition_steering_mode_candidate gets it there, (2) by what classify_interaction_status_from_room_masks_and_scene_slot_state_candidate says of it (2 done, 3-5 ..., 1 / 6
   turn to it), into motion 10 or the 0x20000 state, (3) until it's through (or back to 2). */
void run_single_waypoint_region_status_actions_three_four_candidate(DrawObjFull *obj) {
    s32 r = -1;
    u16 dir;
    s32 k;
    Zone *z;
    s32 id;

    z = find_global_region_object_for_actor_condition_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
    if (z == NULL) {
        return;
    }
    if (z->kind == 2) {
        id = z->u.id;
        dir = z->unk4C;
    } else {
        id = z->u.id;
        dir = *(s32 *)&z->unk56[2] - 0x8000;
    }
    k = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(id & 0xFFFF);
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk103A = 1;
        /* fall through */
    case 1:
#ifdef VERSION_F2
        if (z->kind == 2 && k == 6) {
            obj->unk103A = 0;
        }
#endif
        r = derive_single_actor_condition_steering_mode_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
        if (r == 0) {
            break;
        }
        obj->unk1066 = obj->unk100C;
        obj->unk1008[0]++;
        /* fall through */
    case 2:
        r = derive_single_actor_condition_steering_mode_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
        switch (k) {
        case 2:
            set_single_actor_action_and_clear_substates(obj, 0);
            return;
        case 3:
        case 4:
        case 5:
            obj->unkFF2[1] = 1;
            break;
        case 1:
        case 6:
            obj->unk1038 = dir;
            r = 0;
            break;
        }
        if ((u8)obj->unk1054 == 3) {
            if (obj->unk1066 == obj->unk100C) {
                break;
            }
            if (obj->unk54F != 10 && !(obj->unkBA4 & 0x20000)) {
                break;
            }
        } else if (obj->unk54F != 10 && !(obj->unkBA4 & 0x20000)) {
            break;
        }
        obj->unk103A = 0;
        obj->unk1008[0]++;
        /* fall through */
    case 3:
        if ((u8)obj->unk1054 == 3) {
            if (obj->unk105A == 1) {
                set_single_actor_action_and_clear_substates(obj, 0);
                return;
            }
        } else if (!(obj->unkBA4 & 0x10000)) {
            obj->unk1008[0] = 2;
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, r);
}
Zone *find_region_candidate_for_actor_condition_candidate(DrawObjFull *obj, Zone **zones, s32 n, s32 sw);

s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b,
                  s32 *kind);
s32 test_actor_yaw_against_opposite_direction_vector_heading_with_threshold_zero_bypass(DrawObjFull *obj, s32 a, f32 r);

/* Whether something (of the kinds that can be opened or pushed) stands in the way to the next
   point, near enough (55) and test_actor_yaw_against_opposite_direction_vector_heading_with_threshold_zero_bypass says so. */
s32 test_near_selected_waypoint_collision_candidate(DrawObjFull *obj);
s32 test_near_selected_waypoint_collision_candidate(DrawObjFull *obj) {
    s32 r = 0;
    s32 kind;
    f32 normal[3];
    f32 v[4];
    f32 hit[4];

    v[0] = obj->unk101C[0];
    v[2] = obj->unk101C[2];
    v[1] = 10.0f + obj->unk38[1];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(obj->unk38, v, hit, normal, -1, 0, &kind) != 0) {
        switch ((u16)kind) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
#ifdef VERSION_F2   /* File 2: and only when it faces within 0xE39 of the heading kept at 0x1038 */
            if (flvecCalcDistance(obj->unk38, hit) < 55.0f &&
                flAbs((s16)(obj->unk92 - obj->unk1038)) <= 0xE39 && test_actor_yaw_against_opposite_direction_vector_heading_with_threshold_zero_bypass(obj, 0x2000, 50.0f) != 0) {
#else
        case 0x800:
        case 0x200:
            if (flvecCalcDistance(obj->unk38, hit) < 55.0f && test_actor_yaw_against_opposite_direction_vector_heading_with_threshold_zero_bypass(obj, 0x2000, 50.0f) != 0) {
#endif
                r = 1;
            }
            break;
        }
    }
    return r;
}

s32 Char_StartPickUp(DrawObjFull *obj, u8 item);

s32 derive_single_actor_condition_steering_mode_candidate(DrawObjFull *obj, s32 sw);
void apply_single_actor_steering_control_flags_candidate(DrawObjFull *obj, s32 how);
void start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(DrawObjFull *obj);
u16 func_00340140(const f32 *from, const f32 *to);

#ifdef VERSION_F2
extern u8 D_003137AC[];         /* (File 2's options, +0xC) 1: 30 frames a second */
#endif

/* Following step toward the first player, by unk100B: 0 (and others) while the status 8 holds,
   1 while that player is in action 0x30 with flag 0x1000000, 2 while in 0x25 (100 away at most, else
   80). Once it faces the player: 0 start_nearby_related_actor_request_and_clear_interaction_bytes_candidate, else holds the stick's second button. */
void maintain_single_actor_reference_interaction_candidate(DrawObjFull *obj) {
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    f32 limit;
    s32 r;
    DrawObjFull *p = D_00476DD0;
    s32 stop = 0;

    switch (obj->unk1008[3]) {
    case 0:
    default:
        if (!(p->unkBA0 & 8)) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 1:
        if (!(p->unk54F == 0x30 && (p->unkBA4 & 0x1000000))) {
            stop = 1;
        }
        limit = 80.0f;
        break;
    case 2:
        if (p->unk54F != 0x25) {
            stop = 1;
        }
        limit = 100.0f;
        break;
#ifdef VERSION_F2   /* File 2: unk1008[3] 3, while the player isn't in danger */
    case 3:
        if (p->unkB9B != 2) {
            stop = 1;
        }
        limit = 80.0f;
        break;
#endif
    }
    if (obj->unk1E2 != p->unk1E2) {
        stop = 1;
    }
    if (!(dist <= limit)) {
        stop = 1;
    }
    if (stop) {
        set_single_actor_action_and_clear_substates(obj, 0);
        return;
    }
    obj->unk1038 = func_00340140(obj->unk38, p->unk38);
    r = derive_single_actor_condition_steering_mode_candidate(obj, -2);
#ifdef VERSION_F2   /* File 2: then waits out the u16 at 0x10D6 before stopping; holding 0x16, it starts that
                       wait (600-1199 frames, half at 30 a second) instead of calling start_nearby_related_actor_request_and_clear_interaction_bytes_candidate */
    switch (obj->unk1008[0]) {
    case 0:
        if ((u16)((u16)((u16)D_00386110[obj->kind][p->kind].angle - obj->unk1038) + 0x4000) < 0x8000) {
            switch (obj->unk1008[3]) {
            case 0:
            case 3:
                if (obj->unk54F == 0x16) {
                    obj->unk1008[0]++;
                    FIELD(obj, u16, 0x10D6) = D_003137AC[0] != 0 ? ((func_001ADEF0(1) & 0xFFFF) % 600 + 600) / 2
                                                                 : (func_001ADEF0(1) & 0xFFFF) % 600 + 600;
                } else {
                    start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(obj);
                }
                break;
            case 1:
            case 2:
            default:
                obj->unk1008[0]++;
                obj->unkFF2[1] = 1;
                break;
            }
        }
        break;
    default:
        if (FIELD(obj, u16, 0x10D6) == 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
#else
    if ((u16)((u16)((u16)D_00386110[obj->kind][p->kind].angle - obj->unk1038) + 0x4000) < 0x8000) {
        switch (obj->unk1008[3]) {
        case 0:
            start_nearby_related_actor_request_and_clear_interaction_bytes_candidate(obj);
            break;
        case 1:
        case 2:
        default:
            obj->unkFF2[1] = 1;
            break;
        }
    }
#endif
    apply_single_actor_steering_control_flags_candidate(obj, r);
}

/* Fetching step: (0) goes to the first player while it faces it, until func_00637810 stops asking for
   item unk1090, (1) once the item's owner isn't that player, on (with remark 0xB for a plain item), (2)
   done when the weapon is no longer 9. */
void run_single_reference_facing_request_669340_candidate(DrawObjFull *obj) {
    DrawObjFull *p = D_00476DD0;
    s32 r = -1;
    ItemSlot *e;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1038 = func_00340140(obj->unk38, p->unk38);
        r = derive_single_actor_condition_steering_mode_candidate(obj, -2);
        if ((u16)((u16)((u16)obj->unk92 - obj->unk1038) + 0x4000) < 0x8000) {
            r = -1;
            if (Char_StartPickUp(obj, obj->unk1090) == 0) {
                obj->unk1008[0]++;
            }
        }
        break;
    case 1:
        e = &D_003967D0[obj->unk1090];
        if ((u16)e->owner != p->kind + 1) {
            obj->unk1008[0]++;
            if (e->unk6 < 10000) {
                queue_single_actor_reaction_from_policy_candidate(obj, 0xB);
            }
        }
        break;
    case 2:
        if (obj->unk54F != 9) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    obj->unkFF2[0] = 0;
    apply_single_actor_steering_control_flags_candidate(obj, r);
}

/* The heading the partner should take (unk1038): toward its next point (sw -1), or at the
   zone of switch sw (its own heading for kinds 0/1/2/6, else toward it); 0 when it may walk
   on, 2 when it must turn first, -1 otherwise. sw -2: whether it faces unk1038 already. */
s32 derive_single_actor_condition_steering_mode_candidate(DrawObjFull *obj, s32 sw) {
    s32 r = -1;
    Zone *z;
    u16 a;
    u16 d;
    f32 rr;
    f32 c[3];
    f32 p[3];

    if (sw == -1) {
        obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
        r = 0;
    } else if (sw == -2) {
        if ((u16)((u16)((u16)obj->unk92 - obj->unk1038) + 0x800) < 0x1000) {
            r = -1;
        } else {
            r = 2;
        }
    } else {
        z = find_global_region_object_for_actor_condition_candidate(obj, sw);
        switch (z->kind) {
        default:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            a = func_00340140(obj->unk38, obj->unk101C);
            break;
        case 1:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 0:
            a = FIELD(z, s32, 0x58) - 0x8000;
            break;
        case 2:
            a = FIELD(z, u16, 0x4C);
            break;
        case 6:
            a = FIELD(z, u16, 0x48);
            break;
        }
        d = (u16)obj->unk92 - a;
        if (find_region_candidate_for_actor_condition_candidate(obj, D_0084E0A0, D_0023C264, sw) != 0) {
            r = -1;
            obj->unkFF2[1] = 1;
            if ((u16)(d + 0x1000) > 0x2000) {
                obj->unk1038 = a;
                r = 2;
            }
        } else {
            c[0] = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) >> 2;
            c[2] = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) >> 2;
            c[1] = z->top;
#ifdef VERSION_F2   /* File 2 always turns to the target; the distance it still takes is unused */
            switch (z->kind) {
            default:
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                break;
            case 1:
            case 6:
                p[0] = z->corner[0][0];
                p[2] = z->corner[0][1];
                p[1] = c[1];
                flvecCalcDistance(c, p);
                break;
            }
            obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
            r = 0;
#else
            switch (z->kind) {
            default:
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                rr = 30.0f;
                break;
            case 1:
            case 6:
                rr = 0.0f;
                p[0] = z->corner[0][0];
                p[2] = z->corner[0][1];
                p[1] = c[1];
                rr += flvecCalcDistance(c, p);
                break;
            }
            if (positions_not_strictly_within_radius(rr, obj->unk38, c) != 0) {
                obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
                r = 0;
            } else {
                obj->unk1038 = func_00340140(obj->unk38, c);
                r = 2;
                obj->unkFF2[1] = 1;
            }
#endif
        }
    }
    if (test_near_selected_waypoint_collision_candidate(obj) != 0) {
        obj->unkFF2[1] = 1;
#ifdef VERSION_F2
        if (obj->unk54F == 0x16) {
            obj->unkFF2[0] = 1;
        }
#endif
    }
    return r;
}

extern f32 D_00306338[3];       /* the camera */
extern f32 D_00306344[3];       /* and what it looks at */
s16 func_00346C50(const f32 *a, const f32 *b);

/* The partner's controls for this frame by how it should turn (derive_single_actor_condition_steering_mode_candidate's: 0 walk the
   stick toward unk1038, 1/2 press, 3 turn, 4 turn and step; -1 nothing). */
void apply_single_actor_steering_control_flags_candidate(DrawObjFull *obj, s32 how);
s32 Char_StartPickUp(DrawObjFull *obj, u8 item);

/* Thinking step: (0) until Char_StartPickUp says no for item unk1090 (then step 0), and on to 1 at
   motion 9; (1) step 0 once out of motion 9; each frame apply_single_actor_steering_control_flags_candidate. */
void run_single_actor_request_669340_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        if (Char_StartPickUp(obj, obj->unk1090) != 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            return;
        }
        if (obj->unk54F == 9) {
            obj->unk1008[0]++;
        }
        break;
    case 1:
        if (obj->unk54F != 9) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, -1);
}

s32 Char_StartUseItem(DrawObjFull *obj, u8 item);

/* Thinking step: the same with Char_StartUseItem and motion 0x17, without apply_single_actor_steering_control_flags_candidate. */
void run_single_actor_request_669040_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        if (Char_StartUseItem(obj, obj->unk1090) != 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            return;
        }
        if (obj->unk54F == 0x17) {
            obj->unk1008[0]++;
        }
        break;
    case 1:
        if (obj->unk54F != 0x17) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
}

#ifdef VERSION_F2
s32 func_0063D680(DrawObjFull *obj);

/* File 2: as run_single_actor_request_669040_candidate, for weapon 0x3F. */
void func_007DB970(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        if (func_0063D680(obj) != 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            return;
        }
        if (obj->unk54F == 0x3F) {
            obj->unk1008[0]++;
        }
        break;
    case 1:
        if (obj->unk54F != 0x3F) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
}
#endif

void apply_single_actor_steering_control_flags_candidate(DrawObjFull *obj, s32 how) {
    u16 d; u16 h;
    u16 cam;

    switch (how) {
    case -1:
        break;
    default:
    case 0:
        h = obj->unk1038;
        d = (u16)obj->unk92 - h;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->unk54F != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else if ((u16)(d + 0x3000) > 0x6000) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (d > 0x8000) {
                obj->ctrl.cur |= 4;
            }
        } else {
            cam = func_00346C50(D_00306338, D_00306344);
            obj->ctrl.rangle = obj->unk1038 - cam;
            obj->ctrl.rmag = 0x7F;
        }
        break;
    case 1:
        if (obj->unk1038 == 1) {
            obj->ctrl.cur |= 1;
        } else if (obj->unk1038 == 2) {
            obj->ctrl.cur |= 2;
        }
        break;
    case 2:
        h = obj->unk1038;
        d = (u16)obj->unk92 - h;
        if ((u16)(d + 0x100) > 0x200) {
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            } else {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    case 3:
        if (obj->unk1038 == 0) {
            obj->ctrl.cur |= 4;
        } else {
            obj->ctrl.cur |= 8;
        }
        break;
    case 4:
        h = obj->unk1038;
        d = (u16)obj->unk92 - h;
        if ((u16)(d - 0x7800) < 0x1000) {
            if (obj->unk54F != 5) {
                obj->ctrl.cur |= 2;
                obj->ctrl.cur |= 0x10;
                obj->ctrl.pressed |= 0x10;
            }
        } else {
            if ((u16)(d + 0x800) < 0x1000) {
                obj->ctrl.cur |= 1;
            }
            if (d < 0x8001) {
                obj->ctrl.cur |= 8;
            }
            if (d > 0x8000) {
                obj->ctrl.cur |= 4;
            }
        }
        break;
    }
    if ((s8)obj->unkFF2[0] == 1) {
        obj->ctrl.cur |= 0x10;
        obj->ctrl.pressed |= 0x10;
    }
    if ((s8)obj->unkFF2[1] == 1) {
        obj->ctrl.cur |= 0x20;
        obj->ctrl.pressed |= 0x20;
    }
    obj->ctrl.released = 0;
}

/* Movement 0: stop (or wait for the way). */
void steer_single_waypoint_default_action_candidate(DrawObjFull *obj) {
    if (obj->unk105A == 1) {
        set_single_actor_action_and_clear_substates(obj, 0);
    } else {
        apply_single_actor_steering_control_flags_candidate(obj, derive_single_actor_condition_steering_mode_candidate(obj, -1));
    }
}

s32 derive_single_actor_condition_steering_mode_candidate(DrawObjFull *obj, s32 sw);
void apply_single_actor_steering_control_flags_candidate(DrawObjFull *obj, s32 how);

/* A thinking step through a switch: walk to it (unk1054 >> 8), wait to reach the start, note a free
   switch zone in the way and turn to climb, then go. */
void run_single_waypoint_actions_one_two_eight_nine_candidate(DrawObjFull *obj) {
    s32 r = -1;
    s32 i;
    u8 how;             /* unk1054's low byte */

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk103A = 1;
        /* fallthrough */
    case 1:
        if (obj->unk54F == 0x1A) {
            obj->unk1008[0]++;
        } else {
            r = derive_single_actor_condition_steering_mode_candidate(obj, (u8)(obj->unk1054 >> 8));
            if (r == -1) {
                obj->unkFF2[1] = 1;     /* 0xFF3 */
            } else if (obj->unk10A4 >= 0x1E) {
                obj->unk1064 = 1;
            }
            break;
        }
        /* fallthrough */
    case 2:
        if (obj->unk54F != 0x1A) {
            obj->unk1008[0]++;
        } else {
            how = obj->unk1054;
            switch (how) {
            case 1:
            case 2:
                if (how != (u8)obj->unk1056 || obj->unk105A == 1) {
                    for (i = 0; i < D_0023C264; i++) {
                        if (D_0084E0A0[i]->kind == 6) {
                            switch (D_0084E0A0[i]->unk4C) {
                            case 0:
                            case 1:
                            case 2:
                                obj->unkFF2[1] = 1;
                                break;
                            }
                        }
                    }
                }
                /* fallthrough */
            case 8:
            case 9:
                obj->unk1038 = 0;
                break;
            default:
                obj->unk1038 = 0;
                break;
            }
            if (obj->unk38[1] < obj->unk101C[1]) {
                obj->unk1038 = 1;
            } else {
                obj->unk1038 = 2;
            }
            r = 1;
            break;
        }
        /* fallthrough */
    case 3:
        if (obj->unk105A == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        } else {
            obj->unk103A = 0;
            obj->unk1008[0]++;
        }
        break;
    case 4:
        set_single_actor_action_and_clear_substates(obj, 0);
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, r);
}

/* The partner's moves for this frame (unk105B set). */
void dispatch_single_actor_off_room_action_candidate(DrawObjFull *obj) {
    synthesize_single_actor_off_room_state_code_candidate(obj);
    D_008394D0[obj->unkFF8](obj);
}

/* The partner's moves for this frame. */
void dispatch_single_actor_action_unless_paused_candidate(DrawObjFull *obj) {
    if (D_00306590.unk10[2] == 0) {
        D_00839460[obj->unkFF8](obj);
    }
}

/* A partner's frame: its controls cleared, then (unless paused or held) its AI drives them. */
void update_single_actor_observations_goal_and_action_candidate(DrawObjFull *obj) {
    s32 i;

    obj->ctrl.cur = 0;
    obj->ctrl.pressed = 0;
    obj->ctrl.prev[0] = 0;
    for (i = 0; i < 2; i++) {
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->mag = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->angle = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->x = 0;
        ((CtrlStick *)((u8 *)obj + i * 8 + 0xF98))->y = 0;
    }
    obj->unkFF2[0] = 1;
    obj->unkFF2[1] = 0;
    obj->unk1098 = 0;
    if (D_00306590.unk10[2] == 0 && !obj->unkFF1 && !obj->unkBD0 && !D_0048C01D[0] &&
        !(obj->unkBA0 & 0x20)) {
        func_00822520(obj);
        dispatch_single_actor_goal_with_immediate_reentry_candidate(obj);
        if (obj->unk105B) {
            dispatch_single_actor_off_room_action_candidate(obj);
        } else {
            dispatch_single_actor_action_unless_paused_candidate(obj);
        }
    }
}

extern Thing D_003FFCA0[50];
extern u16 D_00838CC0[];        /* per character: frames a reaction's unk10B8 holds */
extern s8 D_00838D60[][4];      /* danger by enemy class: three distances (in 100s), priority */
extern u8 D_00839AB0[];         /* each enemy kind's class */
extern u8 D_0023B900[4];        /* by unk106C */
s32 select_single_actor_position_node_query_mode_candidate(DrawObjFull *obj, f32 *pos, s32 a);
s32 test_single_actor_busy_state_candidate(DrawObjFull *obj);
s32 collect_actor_current_or_forward_region_candidates_candidate(DrawObjFull *obj, Zone **out);
f32 turn65536_units_to_radians_single_wrap(u32 a);
void flvecRotY(f32 *v, f32 angle);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s32 func_00822EC0(DrawObjFull *obj, DrawObjFull *player, s32 a);
extern s8 *D_00839200[];        /* per remark: the chance (in 100) per character */
typedef struct {
    s8 delay;           /* frames before it's said */
    s8 say;
    s8 chance;          /* the chance (in 100) to say 0xB instead (5-8: the strongest feeling wanted) */
} Remark;
extern Remark D_008391D0[];     /* per remark */
extern Remark D_008391D1[];     /* the same table by its say byte ... */
extern Remark D_008391D2[];     /* ... and its chance byte, which the original addresses through their own symbols (read as .delay) */
u16 func_001ADEF0(s32 n);

/* Queues a remark (what, 0-12) for the partner, by chance: 0x109A frames on, it says 0x1099. 5-8
   ask for its strongest feeling (0x10C8): otherwise 0xB (3, fear) or 0xA. */
void queue_single_actor_reaction_from_policy_candidate(DrawObjFull *obj, u32 what);
#pragma push
#pragma optimization_level 4
void queue_single_actor_reaction_from_policy_candidate(DrawObjFull *obj, u32 what) {
    s8 *t;
    s8 *e;
    s32 i;
    u8 best;
    u8 max;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        t = D_00839200[what];
        if ((func_001ADEF0(1) & 0xFFFF) % 100 > t[obj->unkB98]) {
            break;
        }
        obj->unk109A = D_008391D0[what].delay;
        obj->unk1099 = D_008391D1[what].delay;
        e = &D_008391D2[what].delay;
        if (*e != 0 && (func_001ADEF0(1) & 0xFFFF) % 100 <= *e) {
            obj->unk1099 = 0xB;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        best = 0;
        max = 0;
        for (i = 0; i < 8; i++) {
            if (max < obj->unk10C8[i]) {
                max = obj->unk10C8[i];
                best = i;
            }
        }
        if (best == D_008391D2[what].delay) {
            t = D_00839200[what];
            if ((func_001ADEF0(1) & 0xFFFF) % 100 > t[obj->unkB98]) {
                break;
            }
            obj->unk1099 = D_008391D1[what].delay;
            obj->unk109A = D_008391D0[what].delay;
        } else if (best == 3) {
            obj->unk1099 = 0xB;
            obj->unk109A = D_008391D0[what].delay;
        } else {
            obj->unk1099 = 0xA;
            obj->unk109A = D_008391D0[what].delay;
        }
        break;
    case 12:
        obj->unk109A = D_008391D0[what].delay;
        obj->unk1099 = D_008391D1[what].delay;
        break;
    }
}

#pragma pop
s32 Char_FindItemSlot(DrawObjFull *obj, u16 a);

#ifdef VERSION_F2
/* File 2's DrawObjFull from 0x106E on, as this function reads it (include/object.h has several of these a few bytes
   low, and File 2 has fields File 1 lacks: a third queued reminder, more timers). */
typedef struct {
    u8 unk0[0x106E];
    u16 w106E;          /* 0x106E */
    u8 unk1070[0x1094 - 0x1070];
    u8 flag94;          /* 0x1094 */
    u8 flag95;          /* 0x1095 */
    u8 unk1096;
    u8 f97;             /* 0x1097 */
    u8 unk1098[0x10B2 - 0x1098];
    u16 w10B2;
    u16 w10B4;
    u8 unk10B6[2];
    u16 w10B8;
    u16 w10BA;
    u8 q0;              /* 0x10BC */
    u8 q1;              /* 0x10BD */
    u8 q2;              /* 0x10BE */
    u8 unk10BF;
    u16 t0;             /* 0x10C0 */
    u16 t1;             /* 0x10C2 */
    s32 item;           /* 0x10C4 */
    u16 itemId;         /* 0x10C8 */
    u8 unk10CA[0x10D4 - 0x10CA];
    u16 w10D4;
    u16 w10D6;
    u8 *mode;           /* 0x10D8 */
    u8 b0[8];           /* 0x10DC */
    u8 b8[8];           /* 0x10E4 */
    u8 c0[8];           /* 0x10EC */
    u8 c8[8];           /* 0x10F4 */
} PartnerF2;
#define P2(o) ((PartnerF2 *)(o))
s32 func_007EA580(DrawObjFull *obj, DrawObjFull *player, s32 a);

/* A partner's look at the scene each frame (File 2's version of func_00822520: it adds reaction 18 and 19, a third
   queued reminder and more timers, and passes func_007EA580 which wish it asks about). */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &D_00476DD0[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;
    PartnerF2 *p = P2(obj);

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    obj->unk100C = select_single_actor_position_node_query_mode_candidate(obj, obj->unk38, 0);
    if (obj->unk1E2 == D_00306590.unk1C) {
        D_0023C264 = collect_actor_current_or_forward_region_candidates_candidate(obj, D_0084E0A0);
        if (test_single_actor_busy_state_candidate(obj) == 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, turn65536_units_to_radians_single_wrap((u16)obj->unk92));
            v[0] += obj->unk38[0];
            v[1] += 10.0f + obj->unk38[1];
            v[2] += obj->unk38[2];
            if (Coll_IsBlockedOnGrid0(obj->unk38, v, 0x1FFFF, 0, &hit) != 0) {
                obj->unk10A4++;
                if (obj->unk10A4 >= 150) {
                    obj->unk10A4 = 0;
                    set_single_actor_action_and_clear_substates(obj, 0);
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->unk10A4 = 0;
            }
        } else {
            obj->unk10A4 = 0;
        }
        if (obj->unk54F == 8) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->unk10A4 = 0;
    }
    obj->unk1081 = 0;
    if (obj->unk1E2 == other->unk1E2 && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(D_00386110[obj->kind][me->kind].dist <= D_00386110[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    if (p->flag94 == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], p->mode + 0x28, 8);
    }
    if (p->flag95 == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], p->mode + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            p->c0[i] = w[0][i];
        } else {
            p->c0[i] = w[1][i];
        }
    }
    if (me->unkBA0 & 8) {
        p->c0[0] = 0x32;
    }
    if (D_00386110[obj->kind][me->kind].dist < 1500 && obj->unk1086 == 0 && me->unk1082 != 0) {
        switch (me->unk1075) {
        case 1:
            if (!(obj->unkBA0 & 8)) {
                say = 10;
            }
            break;
        case 3:
            if (obj->unk1081 != 2) {
                if (!(obj->unkBA0 & 8)) {
                    say = 18;
                }
            }
            break;
        case 9:
        case 10:
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 5;
                }
                if (func_007EA580(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (func_007EA580(obj, me, 2) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->unkBA0 & 8)) {
                say = 7;
            }
            if (func_007EA580(obj, me, 1) != 0) {
                obj->unk1084 = D_00838CC0[obj->unkB98];
                obj->unk1083 = 1;
                memcpy(p->b8, p->mode + 0x10, 8);
            }
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 8;
                }
                if (func_007EA580(obj, me, 3) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(p->b8, p->mode + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(p->b8, 0, 8);
    }
    n = 0;
    i = 0;
    near = 0xFF;
    while (D_003840E0[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->unk107F = obj->unk107E;
    obj->unk107E = n;
    for (j = 0; j < n; j++) {
        id = D_003840E0[obj->kind][j];
        t = (Thing *)((u8 *)D_003FFCA0 + id * 0xDB0);   /* File 2's things are 0xDB0 bytes each */
        r = &D_00385490[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->unkC94 & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->unk106D = obj->unk106C;
    obj->unk106E = near;
    obj->unk106C = best;
    memset(p->c8, 0, 8);
    for (i = 0; i < 8; i++) {
        p->c8[i] += p->b0[i];
        p->c8[i] += p->b8[i];
        p->c8[i] += p->c0[i];
    }
    p->c8[3] += D_0023B900[obj->unk106C];
    if (p->item != -1) {
        if ((u8)Char_FindItemSlot(obj, p->itemId) == 0) {
            p->item = -1;
        } else {
            /* match: index first, then the array's offset (a real array member adds the offset to the index) */
            FIELD((u8 *)(p->item + (s32)obj), u8, 0x10F4) = 0xFF;
        }
    }
    if (p->w10BA & 0x10) {
        obj->unk1080 = 0;
    } else if (me->unk54F == 0x15 && me->act[2] == 10 && me->unk1E2 == obj->unk1E2) {
        if (obj->unk1081 == 0 && other->unkFF4 != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    if (obj->unk1072 != 0) {
        obj->unk1072--;
    } else {
        obj->unk1072 = 60;
        if (say == -1) {
            say = 9;
        }
    }
    if (obj->unkBA4 & 0x200000) {
        say = 0;
    }
    if (obj->unkBA4 & 0x400000) {
        say = 1;
    }
    if (obj->unk54F == 0xB0 && FIELD(obj, u8, 0xB36) == 6 && p->f97 == 1) {
        say = 19;
    }
    if (say != -1) {
        queue_single_actor_reaction_from_policy_candidate(obj, say);
    }
    if (p->t0 != 0) {
        (p->t0)--;
        if (p->t0 == 0) {
            p->q0 = p->q1;
            p->q1 = p->q2;
            p->t0 = p->t1;
            p->q2 = 0;
            p->t1 = 0;
        }
    }
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (p->w10B4 != 0) {
        p->w10B4--;
    }
    if (p->w10B2 != 0) {
        p->w10B2--;
    }
    if (p->w10B8 != 0) {
        p->w10B8--;
    }
    if (p->w10D4 != 0) {
        p->w10D4--;
    }
    if (p->w10D6 != 0) {
        p->w10D6--;
    }
    if (p->w106E != 0) {
        p->w106E--;
    }
    if (obj->unk1070 != 0) {
        obj->unk1070--;
    }
    if (obj->unk107C != obj->unk1E2) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#else
/* A partner's look at the scene each frame: where it waits, whether it is stuck, how it
   stands to us and the other partner, its wishes (unk10C8: mode's + reaction's + danger's),
   the nearest dangerous enemy, and what to say (queue_single_actor_reaction_from_policy_candidate). */
void func_00822520(DrawObjFull *obj) {
    s32 say = -1;
    DrawObjFull *me = &D_00476DD0[0];
    f32 v[3];
    s32 prio;
    s32 hit;
    u8 w[2][8];
    s32 i;
    s32 k;
    s32 n;
    s32 best;
    s32 near;
    DrawObjFull *other;
    s32 dist;
    Thing *t;
    Relation *r;
    s8 *d;
    s32 id;
    s32 cls;
    s32 j;

    if (obj->kind == 1) {
        other = &D_00476DD0[2];
    } else {
        other = &D_00476DD0[1];
    }
    obj->unk100C = select_single_actor_position_node_query_mode_candidate(obj, obj->unk38, 0);
    if (obj->unk1E2 == D_00306590.unk1C) {
        D_0023C264 = collect_actor_current_or_forward_region_candidates_candidate(obj, D_0084E0A0);
        if (test_single_actor_busy_state_candidate(obj) == 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 100.0f;
            flvecRotY(v, turn65536_units_to_radians_single_wrap((u16)obj->unk92));
            v[0] += obj->unk38[0];
            v[1] += 10.0f + obj->unk38[1];
            v[2] += obj->unk38[2];
            if (Coll_IsBlockedOnGrid0(obj->unk38, v, 0x1FFFF, 0, &hit) != 0) {
                obj->unk10A4++;
                if (obj->unk10A4 >= 150) {
                    obj->unk10A4 = 0;
                    set_single_actor_action_and_clear_substates(obj, 0);
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->unk10A4 = 0;
            }
        } else {
            obj->unk10A4 = 0;
        }
        if (obj->unk54F == 8) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
    } else {
        D_0023C264 = 0;
        obj->unk10A4 = 0;
    }
    obj->unk1081 = 0;
    if (obj->unk1E2 == other->unk1E2 && obj->unk1088 == 0) {
        if (other->unk1088 != 0) {
            obj->unk1081 = 2;
        } else if (!(D_00386110[obj->kind][me->kind].dist <= D_00386110[other->kind][me->kind].dist)) {
            obj->unk1081 = 1;
        }
    }
    if (me->unk1077 == 0) {
        memset(w[0], 0, 8);
    } else {
        memcpy(w[0], (u8 *)obj->modeInfo + 0x28, 8);
    }
    if (obj->unk1077 == 0) {
        memset(w[1], 0, 8);
    } else {
        memcpy(w[1], (u8 *)obj->modeInfo + 0x30, 8);
    }
    for (i = 0; i < 8; i++) {
        if (w[0][i] >= w[1][i]) {
            obj->unk10C0[i] = w[0][i];
        } else {
            obj->unk10C0[i] = w[1][i];
        }
    }
    if (me->unkBA0 & 8) {
        obj->unk10C0[0] = 0x32;
    }
    if (D_00386110[obj->kind][me->kind].dist < 1000.0f && obj->unk1086 == 0 && me->unk1082 != 0) {
        switch (me->unk1075) {
        case 1:
            if (!(obj->unkBA0 & 8)) {
                say = 10;
            }
            break;
        case 9:
        case 10:
            if (obj->kind == me->unk1075 - 8) {
                obj->unk1088 = 300;
                other->unk1088 = 0;
            }
            break;
        case 2:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 5;
                }
                if (func_00822EC0(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x8, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 4:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                say = 6;
                if (func_00822EC0(obj, me, 0) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x18, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 5:
            if (obj->unk1081 == 2) {
                break;
            }
            if (!(obj->unkBA0 & 8)) {
                say = 7;
            }
            obj->unk1084 = D_00838CC0[obj->unkB98];
            obj->unk1083 = 1;
            memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x10, 8);
            obj->unk1086 = 90;
            break;
        case 8:
            if (obj->unk1081 == 2) {
                break;
            }
            if (obj->unk1081 == 0) {
                if (!(obj->unkBA0 & 8)) {
                    say = 8;
                }
                if (func_00822EC0(obj, me, 1) != 0) {
                    obj->unk1084 = D_00838CC0[obj->unkB98];
                    obj->unk1083 = 1;
                    memcpy(obj->unk10B8, (u8 *)obj->modeInfo + 0x20, 8);
                }
            }
            obj->unk1086 = 90;
            break;
        case 0:
            break;
        case 3:
            break;
        case 6:
            break;
        case 7:
            break;
        case 11:
            break;
        }
    }
    if (obj->unk1084 == 0) {
        memset(obj->unk10B8, 0, 8);
    }
    n = 0;
    i = 0;
    near = 0xFF;
    while (D_003840E0[obj->kind][i] != 0xFF) {
        n++;
        i++;
    }
    best = 3;
    obj->unk107F = obj->unk107E;
    obj->unk107E = n;
    for (j = 0; j < n; j++) {
        id = D_003840E0[obj->kind][j];
        t = &D_003FFCA0[id];
        r = &D_00385490[obj->kind][t->index];
        cls = D_00839AB0[t->kind];
        dist = r->dist;
        if (*(u8 *)&r->hidden == 0 && *(u8 *)&r->unk7 == 0 && !(t->unkC94 & 0x200)) {
            d = D_00838D60[cls];
            for (k = 0; k < 3; k++) {
                if (dist < d[k] * 100) {
                    if (k < best) {
                        prio = d[3];
                        best = k;
                        near = (u8)id;
                    } else if (best == k && prio < d[3]) {
                        best = k;
                        near = (u8)id;
                        prio = d[3];
                    }
                    break;
                }
            }
        }
    }
    obj->unk106D = obj->unk106C;
    obj->unk106E = near;
    obj->unk106C = best;
    memset(obj->unk10C8, 0, 8);
    for (i = 0; i < 8; i++) {
        obj->unk10C8[i] += obj->unk10B0[i];
        obj->unk10C8[i] += obj->unk10B8[i];
        obj->unk10C8[i] += obj->unk10C0[i];
    }
    obj->unk10C8[3] += D_0023B900[obj->unk106C];
    if (obj->unk109C != -1) {
        if ((u8)Char_FindItemSlot(obj, *(u16 *)&obj->unk10A0) == 0) {
            obj->unk109C = -1;
        } else {
            obj->unk10C8[obj->unk109C] = 0xFF;
        }
    }
    if (me->unk54F == 0x15 && me->act[2] == 10 && me->unk1E2 == obj->unk1E2) {
        if (obj->unk1081 == 0 && other->unkFF4 != 11 && obj->unk1080 == 0) {
            obj->unk1080 = 1;
        }
    } else {
        obj->unk1080 = 0;
    }
    if (obj->unk1072 != 0) {
        obj->unk1072--;
    } else {
        obj->unk1072 = 60;
        say = 9;
    }
    if (obj->unkBA4 & 0x200000) {
        say = 0;
    }
    if (obj->unkBA4 & 0x400000) {
        say = 1;
    }
    if (say != -1) {
        queue_single_actor_reaction_from_policy_candidate(obj, say);
    }
    if (obj->unk109A != 0) {
        obj->unk109A--;
        if (obj->unk109A == 0) {
            obj->unk1098 = obj->unk1099;
            obj->unk1099 = 0;
        }
    }
    if (obj->unk1084 != 0) {
        obj->unk1084--;
    } else {
        obj->unk1083 = 0;
    }
    if (obj->unk1086 != 0) {
        obj->unk1086--;
    }
    if (obj->unk1088 != 0) {
        obj->unk1088--;
    }
    if (obj->unk108A != 0) {
        obj->unk108A--;
    }
    if (obj->unk1070 != 0) {
        obj->unk1070--;
    }
    if (obj->unk107C != obj->unk1E2) {
        obj->unk107C = 0xFFFF;
    }
    if (obj->unk1060 != 0) {
        obj->unk1060--;
    }
}
#endif

/* A partner's AI from the start (players that are partners only). */
void reset_single_actor_ai_session_state_candidate(DrawObjFull *obj) {
    D_008534C0[0] = 0;
    if (obj->isNpc != 0) {
        register_unique_room_entity_kind_and_id_in_first_free_slot(0, obj->kind);
        publish_single_actor_control_byte_candidate(obj, 0);
        obj->unk105B = 0xFF;
        obj->unk1064 = 0;
        obj->unkFF1 = 0;
        obj->unk1098 = 0;
        obj->unk1099 = 0;
        obj->unk109A = 0;
        obj->unk107C = 0xFFFF;
        obj->unk1083 = 0;
        obj->unk1072 = 0x3C;
        obj->unk1034 = 0;
        obj->unk109C = -1;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        select_single_actor_weight_profile_candidate(obj, 0);
    }
}

/* Its mode (one of 0x14). */
void select_single_actor_weight_profile_candidate(DrawObjFull *obj, s32 mode) {
    PartnerMode *m;

    if (mode < 0x14) {
        obj->mode = mode;
        obj->modeInfo = m = &D_00838860[mode];
        memcpy(obj->unk10B0, m, 8);
        memset(obj->unk10B8, 0, 8);
        memset(obj->unk10C0, 0, 8);
    }
}

void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unkFFC[i] = 0;
        obj->unk1000[i] = 0;
    }
    if (v != 0) {
        obj->unk1074 = 0;
    } else {
        obj->unk1074 = 1;
        obj->unkFF6 = obj->unkFF4;
    }
    obj->unkFF4 = v;
}

void clear_single_actor_action_substates(DrawObjFull *obj, u16 v);

void set_single_actor_action_and_clear_substates(DrawObjFull *obj, u16 v) {
    obj->unkFFA = obj->unkFF8;
    obj->unkFF8 = v;
    clear_single_actor_action_substates(obj, v);
}

void clear_single_actor_action_substates(DrawObjFull *obj, u16 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unk1008[i] = 0;
    }
    obj->unk103A = 0;
}

s32 test_filtered_navigation_segment_collision_candidate(f32 *from, f32 *to, u16 *hit);

/* 0 when pos is within r of to. */
s32 positions_not_strictly_within_radius(f32 r, f32 *pos, f32 *to) {
    return !(flvecCalcDistance(pos, to) < r);
}

s32 admit_single_room_node_edge_candidate(DrawObjFull *obj, s32 place, s32 a, s32 id);
s8 select_room_route_from_four_ranked_candidates_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 select_room_route_from_first_ranked_candidate_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s8 select_lowest_bounded_cost_room_route_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s32 admit_single_cross_room_link_condition_candidate(DrawObjFull *obj, SglLink *l);

/* The way from place `from` to place `to` of room id (mode 0, 1 or 2 picks the search): the
   next places and their points; *link gets the room link at `to` the partner may take (-1:
   none). -1 when there is none. */
s8 dispatch_single_room_route_policy_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *e, s16 *link, s32 mode) {
    s32 r;
    s32 i;
    SglLink *l;
    u8 *rv;
    f32 v[4];

    if (from == to) {
        *na = from;
        *nb = from;
        copy_single_room_node_xyz(v, id, from);
        *(F3 *)pa = *(F3 *)v;
        *(F3 *)pb = *(F3 *)v;
        r = from;
    } else {
        if (find_single_cross_room_link_by_triplet(id, D_0048AEB0[id], to) != 0 && admit_single_room_node_edge_candidate(obj, to, -1, id) == 0) {
            return -1;
        }
        if (mode == 0) {
            r = select_room_route_from_four_ranked_candidates_candidate(obj, id, from, to, na, nb, pa, pb, e);
        } else if (mode == 1) {
            r = select_room_route_from_first_ranked_candidate_candidate(obj, id, from, to, na, nb, pa, pb, e);
        } else {
            r = select_lowest_bounded_cost_room_route_candidate(obj, id, from, to, na, nb, pa, pb, e);
        }
    }
    *link = -1;
    if (r != -1) {
        l = D_0084E2A0.links;
        rv = &D_0048AC10.roomVariant[id];
        for (i = 0; i < D_0084E2A0.size; i++, l++) {
            if (l->room == id && l->variant == *rv && l->place == to) {
                if (admit_single_cross_room_link_condition_candidate(obj, l) == 1) {
                    *link = i;
                    break;
                }
            }
        }
    }
    return r;
}

/* The room link at place `place` of room/variant, or NULL. */
SglLink *find_single_cross_room_link_by_triplet(s32 room, s32 variant, s32 place) {
    SglLink *l = D_0084E2A0.links;
    s32 i;

    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place) {
            return l;
        }
    }
    return NULL;
}

/* The room link at place `place` of room/variant that obj can take (admit_single_cross_room_link_condition_candidate), or NULL. */
SglLink *find_admitted_single_cross_room_link_candidate(DrawObjFull *obj, s32 room, s32 variant, s32 place) {
    s32 i;
    SglLink *l = D_0084E2A0.links;

    for (i = 0; i < D_0084E2A0.size; i++, l++) {
        if (l->room == room && l->variant == variant && l->place == place) {
            if (admit_single_cross_room_link_condition_candidate(obj, l) == 1) {
                return l;
            }
        }
    }
    return NULL;
}


s32 admit_single_room_condition_record_candidate(DrawObjFull *obj, s32 n, s32 id);

s32 admit_single_cross_room_link_condition_candidate(DrawObjFull *obj, SglLink *l) {
    return admit_single_room_condition_record_candidate(obj, l->unk3, l->room);
}

extern s8 D_008A34C0[0x80];     /* the search's places: 1 visited/closed, -1 open */
s32 follow_first_ranked_room_route_recursive_candidate(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist);
s8 select_room_route_from_four_ranked_candidates_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist);
s32 follow_first_ranked_room_route_recursive_candidate(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got;
    s32 found;
    u8 c;

    D_008A34C0[at] = 1;
    got = -1;
    found = got;
    for (; k < 1; k++) {
        c = D_0084E2B0[id].routes[at * 4 + k + to * D_0084E2B0[id].nplaces * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge_candidate(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (follow_first_ranked_room_route_recursive_candidate(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    D_008A34C0[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}

f32 search_four_neighbor_room_costs_recursive_candidate(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next, f32 total);

/* Search 3 for the shortest way from `from` to `to`: each place `from` leads to, then search_four_neighbor_room_costs_recursive_candidate on. */
s8 select_lowest_bounded_cost_room_route_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    f32 best;
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    SglPlace *pl;
    s32 next;
    f32 d;

    best = 10000;
    r = nb2;
    pl = D_0084E2B0[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 4; k++) {
            hop = pl[from].next[k];
            if (hop < 0) {
                continue;
            }
            if (admit_single_room_node_edge_candidate(obj, from, hop, id) == 0) {
                continue;
            }
            if (hop == to) {
                r = hop;
                break;
            }
            memset(D_008A34C0, 0xFF, 0x80);
            D_008A34C0[from] = 1;
            d = search_four_neighbor_room_costs_recursive_candidate(obj, id, pl, hop, to, 1, &next, (u32)pl[from].cost[k]);
            if (!(best <= d)) {
                r = hop;
                best = d;
                nb2 = next;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
        *dist = best;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

/* The search's walk from place at toward to (four links a place): the length of the shortest way found
   (10000: none), its first step in *next at depth 1. */
f32 search_four_neighbor_room_costs_recursive_candidate(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next, f32 total) {
    f32 r;
    f32 best = 10000;
    s32 k;
    f32 d;
    s32 hop;
    s32 n = 0;
    s32 got = -1;

    D_008A34C0[at] = 1;
    for (k = 0; k < 4; k++) {
        hop = pl[at].next[k];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge_candidate(obj, at, hop, id) == 0) {
            continue;
        }
        n++;
        d = total + pl[at].cost[k];
        if (to == hop) {
            best = d;
            got = hop;
            break;
        }
        r = search_four_neighbor_room_costs_recursive_candidate(obj, id, pl, hop, to, depth + 1, next, d);
        if (!(best <= r)) {
            best = r;
            got = hop;
        }
    }
    D_008A34C0[at] = -1;
    if (n == 0) {
        best = 10000;
    }
    if (depth == 1) {
        *next = got;
    }
    return best;
}

s8 select_room_route_from_four_ranked_candidates_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = D_0084E2B0[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 4; k++) {
            c = D_0084E2B0[id].routes[from * 4 + k + to * D_0084E2B0[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & D_0084E2B0[id].seen[hop]) {
                continue;
            }
            if (admit_single_room_node_edge_candidate(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            for (i = 0; i < 0x80; i++) {
                if ((1 << obj->kind) & D_0084E2B0[id].seen[i]) {
                    D_008A34C0[i] = 1;
                } else {
                    D_008A34C0[i] = -1;
                }
            }
            D_008A34C0[from] = 1;
            if (follow_first_ranked_room_route_recursive_candidate(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

s32 follow_first_ranked_room_route_policy_one_recursive_candidate(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist);

/* The depth-first part of search 1: from place `at` on to `to`; *next gets the second step
   (at depth 1), *dist adds up. 1 when found, -1 not. */
s32 follow_first_ranked_room_route_policy_one_recursive_candidate(DrawObjFull *obj, s32 id, SglPlace *pl, s32 at, s32 to, s32 depth, s32 *next,
                  f32 *dist) {
    s32 k = 0;
    s32 hop;
    s32 got;
    s32 found;
    u8 c;

    D_008A34C0[at] = 1;
    got = -1;
    found = got;
    for (; k < 1; k++) {
        c = D_0084E2B0[id].routes[at * 4 + k + to * D_0084E2B0[id].nplaces * 4];
        if (c == 0xFF) {
            continue;
        }
        hop = pl[at].next[c];
        if (hop < 0) {
            continue;
        }
        if (D_008A34C0[hop] != -1) {
            continue;
        }
        if (admit_single_room_node_edge_candidate(obj, at, hop, id) == 0) {
            continue;
        }
        *dist += pl[at].cost[k];
        if (to == hop) {
            got = hop;
            found = 1;
            break;
        }
        if (follow_first_ranked_room_route_policy_one_recursive_candidate(obj, id, pl, hop, to, depth + 1, next, dist) != -1) {
            got = hop;
            found = 1;
            break;
        }
    }
    D_008A34C0[at] = -1;
    if (depth == 1) {
        *next = got;
    }
    return found;
}

/* Search 1 for the way from `from` to `to`: the first route step, then follow_first_ranked_room_route_policy_one_recursive_candidate on. */
s8 select_room_route_from_first_ranked_candidate_candidate(DrawObjFull *obj, s32 id, s32 from, s32 to, s8 *na, s8 *nb, f32 *pa, f32 *pb,
                 f32 *dist) {
    s32 nb2 = -1;
    s32 hop;
    s32 r;
    s32 k;
    u8 c;
    SglPlace *pl;
    s32 i;
    s32 next;

    r = nb2;
    pl = D_0084E2B0[id].places;
    if (from == to) {
        r = from;
    } else {
        for (k = 0; k < 1; k++) {
            c = D_0084E2B0[id].routes[from * 4 + k + to * D_0084E2B0[id].nplaces * 4];
            if (c == 0xFF) {
                continue;
            }
            hop = pl[from].next[c];
            if (hop < 0) {
                continue;
            }
            if ((1 << obj->kind) & D_0084E2B0[id].seen[hop]) {
                continue;
            }
            if (admit_single_room_node_edge_candidate(obj, from, hop, id) == 0) {
                continue;
            }
            *dist = pl[from].cost[k];
            if (hop == to) {
                r = hop;
                break;
            }
            for (i = 0; i < 0x80; i++) {
                if ((1 << obj->kind) & D_0084E2B0[id].seen[i]) {
                    D_008A34C0[i] = 1;
                } else {
                    D_008A34C0[i] = -1;
                }
            }
            D_008A34C0[from] = 1;
            if (follow_first_ranked_room_route_policy_one_recursive_candidate(obj, id, pl, hop, to, 1, &next, dist) != -1) {
                nb2 = next;
                r = hop;
                break;
            }
        }
    }
    if (r != -1) {
        *na = r;
        if (nb2 != -1) {
            *nb = nb2;
        } else {
            *nb = to;
        }
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    } else {
        *na = from;
        *nb = from;
        *(F3 *)pa = *(F3 *)((SglPlace *)((*na << 6) + (s32)pl))->pos;
        *(F3 *)pb = *(F3 *)((SglPlace *)((*nb << 6) + (s32)pl))->pos;
    }
    return r;
}

extern u16 D_0048AFB0[][6];

/* Bit b of w. (Through an inline the test stays a branch, as in the original, instead of
   folding into a set-if.) */
static inline s32 BitOf(u16 w, s32 b) {
    return w & (1 << b);
}
s32 resolve_actor_applicable_room_condition_candidate(DrawObjFull *obj, s32 n, s32 id);

/* Switch n of room id if it concerns the partner (kind 1: by who), else -1. */
s32 resolve_actor_applicable_room_condition_candidate(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw;
    SglRoom *rm;
    s32 r = -1;

    rm = &D_0084E2B0[id];
    sw = &rm->sw[n];

    if (sw->on != 0) {
        switch (sw->kind) {
        default:
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            r = n;
            break;
        case 1:
            switch (sw->who) {
            default:
            case 0:
            case 1:
                r = n;
                break;
            case 2:
                if (sw->whoArg == obj->unkB98) {
                    r = n;
                }
                break;
            case 3:
                if (sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 4:
                if (obj->isNpc != 0) {
                    r = n;
                }
                break;
            case 5:
                if (obj->isNpc != 0 && sw->whoArg == obj->unkB98) {
                    r = n;
                }
                break;
            case 6:
                if (obj->isNpc != 0 && sw->whoArg == obj->kind) {
                    r = n;
                }
                break;
            case 7:
            case 8:
                break;
            }
            break;
        }
    }
    return r;
}

/* The room's zone that resolve_actor_applicable_room_condition_candidate's choice n names (by unk3F, + 1); NULL if none. */
Zone *find_global_region_object_for_actor_condition_candidate(DrawObjFull *obj, s32 n) {
    Zone *found = NULL;
    Zone *z;

    n = resolve_actor_applicable_room_condition_candidate(obj, n, obj->unk1E2);
    for (z = D_0023BD90; z != NULL; z = z->next) {
        if ((s8)z->unk3F == n + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* The same among zones[0..n). */
Zone *find_region_candidate_for_actor_condition_candidate(DrawObjFull *obj, Zone **zones, s32 n, s32 sw) {
    Zone *found = NULL;
    s32 i;

    sw = resolve_actor_applicable_room_condition_candidate(obj, sw, obj->unk1E2);
    for (i = 0; i < n; i++) {
        Zone *z = zones[i];
        if ((s8)z->unk3F == sw + 1) {
            found = z;
            break;
        }
    }
    return found;
}

/* Whether switch n of room id lets the partner through. */
s32 admit_single_room_condition_record_candidate(DrawObjFull *obj, s32 n, s32 id) {
    SglSwitch *sw = D_0084E2B0[id].sw + n;

    switch (sw->kind) {
    case 0:
    case 2:
        if (resolve_actor_applicable_room_condition_candidate(obj, n, id) == -1) {
            return 0;
        }
        if (BitOf(D_0048AFB0[id][0], sw->id)) {
            return 0;
        }
        break;
    case 1:
    case 6:
    case 13:
        if (resolve_actor_applicable_room_condition_candidate(obj, n, id) == -1) {
            return 0;
        }
        break;
    case 7:
        switch (sw->id2) {
        case 19:
        case 20:
            if (resolve_actor_applicable_room_condition_candidate(obj, n, id) == -1) {
                return 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
#ifdef VERSION_F2   /* File 2 has four more switches */
        case 41:
        case 42:
        case 43:
        case 44:
#endif
            break;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
    return 1;
}

/* Whether the partner may go from place `from` to `to` (-1: just whether it may leave `from`)
   in room id: the way's kind, its conditions, and the place's switch. */
#ifdef NON_MATCHING   /* the default case's block sits after the jump table's cases in the original */
s32 admit_single_room_node_edge_candidate(DrawObjFull *obj, s32 from, s32 to, s32 id) {
    s32 slot = -1;
    s32 sw = 0;
    SglPlace *pl;
    s32 i;
    u32 w;
    u8 c;
    u8 **ids;

    if (from == to) {
        return 1;
    }
    pl = &D_0084E2B0[id].places[from];
    if (to == -1) {
        sw = 1;
    } else {
        for (i = 0; i < 4; i++) {
            if (pl->next[i] == to) {
                slot = i;
                break;
            }
        }
        if (slot == -1) {
            return 0;
        }
        switch ((u8)pl->kind[slot]) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12:
        case 13:
            if (obj->unkBA0 & 8) {
                return 0;
            }
            sw = 1;
            if (obj->unkBA0 & 0x80) {
                return 0;
            }
            break;
        case 10:
            if (obj->unkBA0 & 8) {
                return 0;
            }
            sw = 1;
            if (obj->unkBA0 & 0x80) {
                return 0;
            }
            goto check;
        case 0:
        default:
            break;
        }
        w = pl->keys[slot];
        ids = &D_0084E2B0[id].ids;
        for (i = 0; i < 4; i++) {
            c = w >> (i * 8);
            switch (c) {
            case 0:
                break;
            case 3:
            case 1:
                if ((*ids)[i] == 0) {
                    return 0;
                }
                break;
            case 2:
                if ((*ids)[i] != 0) {
                    return 0;
                }
                break;
            }
        }
    }
check:
    if (sw != 0) {
        if (pl->sw != -1 && admit_single_room_condition_record_candidate(obj, pl->sw, id) == 0) {
            return 0;
        }
    }
    return 1;
}
#endif

/* How many places room id has. */
s32 get_single_room_node_count(s32 id) {
    return D_0084E2B0[id].nplaces;
}

s32 get_single_resource_variant_or_minus_one(s32 room, s32 variant);
u16 func_001ADEF0(s32 n);

/* A place of room `room` to go to (not `not`; with check 1 only ones find_single_cross_room_link_by_triplet allows) that
   the partner can reach, picked at random by the places' weights; -1 none. */
#ifdef NON_MATCHING   /* spill slots and the pick loop's slt at; registers in the sort */
s8 choose_weighted_admitted_room_node_candidate(DrawObjFull *obj, s32 not, s32 room, s32 check) {
    s32 i;
    s32 n;
    s32 total;
    SglPlace *p;
    s32 off;
    SglPlace *base;
    u8 *wt;
    u8 *rv;
    s32 *np;
    s32 j;
    s32 a;
    s32 b;
    s32 acc;
    s32 pick;
    s32 r;
    s8 h;
    s8 g;
    s16 f;
    f32 e;
    f32 c[4];
    f32 d[4];
    s32 list[0x80];

    clear_single_actor_link_visits_and_all_room_occupancy(obj->kind);
    off = get_single_resource_variant_or_minus_one(obj->unk1E2, D_0048AEB0[obj->unk1E2]);
    n = 0;
    total = 0;
    i = 0;
    base = D_0084E2B0[room].places;
    rv = &D_0048AC10.roomVariant[room];
    np = &D_0084E2B0[room].nplaces;
    for (p = base; i < *np; i++, p++) {
        if (p->used != 0) {
            wt = (u8 *)p + off + 0x20;
            if (*wt != 0) {
                if (check == 1 && find_single_cross_room_link_by_triplet(room, *rv, i) != 0) {
                    continue;
                }
                if (dispatch_single_room_route_policy_candidate(obj, obj->unk1E2, obj->unk100C, i, &h, &g, c, d, &e, &f, 1) != -1 &&
                    not != i) {
                    list[n++] = i;
                    total += *wt;
                }
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    wt = (u8 *)base + off;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            a = list[i];
            b = list[j];
            if (wt[a * 0x40 + 0x20] < wt[b * 0x40 + 0x20]) {
                list[i] = b;
                list[j] = a;
            }
        }
    }
    r = func_001ADEF0(1) & 0xFFFF;
    if (total != 0 && r != 0) {
        total = r % total;
    }
    pick = 0;
    acc = 0;
    for (i = 0; i < n; i++) {
        a = list[i];
        acc += ((u8 *)&base[a] + off)[0x20];
        if (acc >= total) {
            pick = a;
            break;
        }
    }
    return pick;
}
#endif


/* Player n's buffer. */
u8 *get_single_actor_cross_room_visit_mask(s32 n) {
    return D_0084E2A0.buf + n * D_0084E2A0.size;
}

/* Clears player n's buffer and its bit in every room's places. */
void clear_single_actor_link_visits_and_all_room_occupancy(s32 n) {
    s32 i;
    u8 *p;
    s32 k;
    u8 mask;
    s32 room;

    p = get_single_actor_cross_room_visit_mask(n);
    for (i = 0; (u32)i < D_0084E2A0.size; i++) {
        *p++ = 0;
    }
    mask = ~(1 << n);
    for (i = 0; i < 0x80; i++) {
        for (k = 0x7F; k >= 0; k--) {
            D_0084E2B0[i].seen[k] &= mask;
        }
    }
}

/* Place `place` of room id's: its point. */
void copy_single_room_node_xyz(f32 *out, s32 id, s32 place) {
    *(F3 *)out = *(F3 *)D_0084E2B0[id].places[place].pos;
}

/* The nearest place of the room (for who, any when < 0) to pos; with flags & 1 the nearest
   that test_filtered_navigation_segment_collision_candidate says is free to reach. */
s8 sort_nearest_active_room_nodes_and_filter_candidate(f32 *pos, s8 who, s32 room, s32 flags);
#ifdef NON_MATCHING   /* regalloc in the sort; the original addresses d[j] off sp */
s8 sort_nearest_active_room_nodes_and_filter_candidate(f32 *pos, s8 who, s32 room, s32 flags) {
    SglPlace *p;
    s32 n;
    s32 i;
    s32 cnt = 0;
    s32 best = -1;
    s32 j;
    s32 idx[0x80];
    f32 d[0x80];
    s32 out;
    f32 t;
    SglPlace **pl;

    p = D_0084E2B0[room].places;
    n = D_0084E2B0[room].nplaces;
    for (i = 0; i < n; i++, p++) {
        if (p->used != 0 && (who < 0 || p->who == who)) {
            t = flvecCalcDistance(p->pos, pos);
            idx[cnt] = i;
            d[cnt] = t;
            cnt++;
        }
    }
    for (i = 0; i < cnt - 1; i++) {
        for (j = i + 1; j < cnt; j++) {
            if (!(d[i] <= d[j])) {
                t = d[i];
                best = idx[i];
                d[i] = d[j];
                idx[i] = idx[j];
                d[j] = t;
                idx[j] = best;
            }
        }
    }
    if (flags & 1) {
        pl = &D_0084E2B0[room].places;
        for (i = 0; i < cnt; i++) {
            if (test_filtered_navigation_segment_collision_candidate(pos, (*pl)[idx[i]].pos, (u16 *)&out) == 0) {
                best = idx[i];
                break;
            }
        }
    } else {
        best = idx[0];
    }
    return best;
}
#endif

#ifdef VERSION_F2
s8 find_group_zero_node_with_segment_filter_candidate(f32 *pos, s32 id, s32 how) {
    s32 flags = 1;

    if (how == 1) {
        flags |= 2;
    }
    return sort_nearest_active_room_nodes_and_filter_candidate(pos, 0, id, flags);
}
#else
s8 find_group_zero_node_with_segment_filter_candidate(f32 *pos, s32 id) {
    return sort_nearest_active_room_nodes_and_filter_candidate(pos, 0, id, 1);
}
#endif

#ifdef VERSION_F2
s8 find_nearest_group_zero_room_node_candidate(f32 *pos, s32 id, s32 how) {
    s32 flags = 0;

    if (how == 1) {
        flags |= 2;
    }
    return sort_nearest_active_room_nodes_and_filter_candidate(pos, 0, id, flags);
}
#else
s8 find_nearest_group_zero_room_node_candidate(f32 *pos, s32 id) {
    return sort_nearest_active_room_nodes_and_filter_candidate(pos, 0, id, 0);
}
#endif

/* Whether the way from `from` to `to` (10 up, `to` 20 up) is blocked by something other than
   the kinds a partner can pass (hit gets what it hit). */
s32 test_filtered_navigation_segment_collision_candidate(f32 *from, f32 *to, u16 *hit) {
    f32 a[4];
    f32 b[4];

    *(F3 *)a = *(F3 *)from;
    *(F3 *)b = *(F3 *)to;
    a[1] += 10.0f;
    b[1] = a[1];
    b[1] += 10.0f;
    if (Coll_IsBlockedOnGrid0(a, b, 0x1FFFF, 0, (s32 *)hit) != 0) {
        switch (*hit) {
        case 0x4:
        case 0x10:
        case 0x8:
        case 0x20:
        case 0x40:
        case 0x100:
        case 0x80:
#ifdef VERSION_F2   /* File 2's kinds: 0x1000 and 0x8000 */
        case 0x1000:
        case 0x8000:
#else
        case 0x800:
        case 0x200:
        case 0x1000:
#endif
            break;
        default:
            return 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING   /* 6 instructions short: the original keeps a test for case 1 beside the same default */
extern f32 D_00839280[][8];     /* by the partner's motion row and its unkB98: how far it gets a frame */
extern u8 D_0030659C[];

/* How many frames motion takes the partner from `from` to `to`, by its speed for the motion's row
   (rows 0-6 also by unkB9B); half as many while D_0030659C. */
u32 estimate_actor_travel_units_from_distance_candidate(DrawObjFull *obj, s32 motion, const f32 *from, const f32 *to) {
    f32 d;
    f32 t;
    f32 speed;
    s32 row;

    d = flvecCalcDistance(from, to);
    switch (motion) {
    case 1:
        switch (obj->unkB9B) {
        case 1:
        default:
            row = 0;
            break;
        case 2:
            row = 1;
            break;
        case 3:
            row = 2;
            break;
        }
        break;
    case 2:
        switch (obj->unkB9B) {
        case 1:
        default:
            row = 3;
            break;
        case 2:
            row = 4;
            break;
        case 3:
            row = 5;
            break;
        }
        break;
    case 3:
        switch (obj->unkB9B) {
        case 1:
        default:
            row = 6;
            break;
        case 2:
            row = 1;
            break;
        case 3:
            row = 2;
            break;
        }
        break;
    case 0x1A:
        row = 7;
        break;
    case 0x22:
        row = 8;
        break;
    case 0x23:
        row = 9;
        break;
    case 0x24:
        row = 0xA;
        break;
    case 0x27:
        row = 0xB;
        break;
    case 0x31:
        row = 0xC;
        break;
    case 0x2E:
        row = 0xD;
        break;
    case 0x2F:
        row = 0xE;
        break;
    default:
        row = 0;
        break;
    }
    speed = D_00839280[row][obj->unkB98];
    if (D_0030659C[0] != 0) {
        t = d / speed / 2.0f;
    } else {
        t = d / speed;
    }
    return t;
}
#endif

f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s32 collect_matching_region_objects_candidate(f32 r, DrawObjFull *obj, f32 *pos, Zone **out);

/* collect_matching_region_objects_candidate at a point by the partner (by its action: where it stands, or ahead). */
s32 collect_actor_current_or_forward_region_candidates_candidate(DrawObjFull *obj, Zone **a) {
    s32 r;
    f32 v[3];
    u8 m;

    switch (obj->unk54F) {
    default:
        m = 1;
        break;
    case 0x1A:
        m = 0;
        break;
    }
    switch (m) {
    case 0:
        v[0] = obj->unk38[0];
        v[1] = obj->unk38[1];
        v[2] = obj->unk38[2];
        r = collect_matching_region_objects_candidate(50.0f, obj, v, a);
        break;
    case 1:
        v[0] = obj->unk38[0] + (46.0f + obj->unk1B4[0]) * func_003400C0(obj->unk92);
        v[2] = obj->unk38[2] + (46.0f + obj->unk1B4[0]) * func_00340100(obj->unk92);
        v[1] = obj->unk38[1];
        r = collect_matching_region_objects_candidate(50.0f, obj, v, a);
        break;
    case 2:
        v[0] = obj->unk38[0] + 46.0f * func_003400C0(obj->unk92);
        v[2] = obj->unk38[2] + 46.0f * func_00340100(obj->unk92);
        v[1] = obj->unk38[1];
        break;
    case 3:
        v[0] = obj->unk38[0] + obj->unk1B4[0] * func_003400C0(obj->unk92);
        v[2] = obj->unk38[2] + obj->unk1B4[0] * func_00340100(obj->unk92);
        v[1] = obj->unk38[1];
        r = collect_matching_region_objects_candidate(60.0f, obj, v, a);
        break;
    }
    return r;
}

s32 func_00340DB0(Zone *z, s32 *p, s32 n, f32 r);
s32 func_00340940(Zone *z, s32 *p, s32 n);

/* The zones (on, and not unk3D) at pos (kind 0x85: at the partner; 0x80/0x81 within r) whose
   top is near pos's height, into out by priority (unk32); how many. */
#ifdef NON_MATCHING   /* the original keeps &q[1] in s3 across the loop; registers shift */
s32 collect_matching_region_objects_candidate(f32 r, DrawObjFull *obj, f32 *pos, Zone **out) {
    s32 ok;
    Zone *z;
    s32 n = 0;
    s32 p[2];
    s32 q[2];
    f32 y;
    f32 top;
    s32 i;
    s32 j;
    Zone *a;
    Zone *b;

    z = D_0023BD90;
    p[0] = pos[0];
    p[1] = pos[2];
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
        } else if (z->unk3D != 0) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0x80:
            case 0x81:
                if (func_00340DB0(z, p, 4, r) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            case 0x85:
                q[0] = obj->unk38[0];
                q[1] = obj->unk38[2];
                if (func_00340940(z, q, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            default:
                if (func_00340940(z, p, 4) == 0) {
                    z = z->next;
                    continue;
                }
                break;
            }
            top = z->top;
            y = pos[1];
            ok = 0;
            if (!(top <= y)) {
                if (top <= 200.0f + y) {
                    ok = 1;
                }
            } else if (top < y) {
                if (!((f32)z->bottom < y)) {
                    ok = 1;
                }
            } else {
                ok = 1;
            }
            if (ok != 0) {
                out[n++] = z;
            }
            z = z->next;
        }
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n - 1; j++) {
            a = out[i];
            b = out[j];
            if (a->unk32 > b->unk32) {
                out[i] = b;
                out[j] = a;
            }
        }
    }
    return n;
}
#endif

/* Whether the partner is busy (in an action outside the free ones, held, or 0xBA0 & 0x200). */
s32 test_single_actor_busy_state_candidate(DrawObjFull *obj) {
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2  /* File 2: action 4 is busy, and the status bit is 0x400 */
    case 4:
#endif
    case 5:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x3B:
        break;
    default:
        return 1;
    }
    if (obj->unkBA4 & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->unkBA0 & 0x400) != 0;
#else
    return (obj->unkBA0 & 0x200) != 0;
#endif
}



/* The place (of the room's, for id unk1E2) at pos: by mode 2, 1 or (0) as the partner's state
   says. */
#ifdef NON_MATCHING   /* mode 1 and 2: the original copies the compare's register into m (two delay slots) */
#pragma push
#pragma opt_common_subs off
s32 select_single_actor_position_node_query_mode_candidate(DrawObjFull *obj, f32 *pos, s32 mode) {
    s32 m = 0;
#ifdef VERSION_F2
    s32 how = obj->unk54F == 0x1A;
#define PLACE_HOW , how
#else
#define PLACE_HOW
#endif
    s32 r;

    switch (mode) {
    default:
        if (obj->unk105B == 0) {
            if (test_single_actor_busy_state_candidate(obj)) {
                m = 1;
            }
        } else {
            m = 1;
        }
        break;
    case 1:
        m = 1;
        break;
    case 2:
        m = 2;
        break;
    }
    switch (m) {
    default:
        r = (s8)find_group_zero_node_with_segment_filter_candidate(pos, obj->unk1E2 PLACE_HOW);
        if (r < 0) {
            r = (s8)find_nearest_group_zero_room_node_candidate(pos, obj->unk1E2 PLACE_HOW);
        }
        break;
    case 1:
        r = (s8)find_nearest_group_zero_room_node_candidate(pos, obj->unk1E2 PLACE_HOW);
        if (r < 0) {
            obj->unk100C = find_group_zero_node_with_segment_filter_candidate(pos, obj->unk1E2 PLACE_HOW);
        }
        break;
    case 2:
        r = (s8)find_group_zero_node_with_segment_filter_candidate(pos, obj->unk1E2 PLACE_HOW);
        break;
    }
    return r;
}
#undef PLACE_HOW
#pragma pop
#endif

void publish_single_actor_control_byte_candidate(DrawObjFull *obj, s8 v) {
    u8 b[4];

    b[0] = v;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    enqueue_four_byte_entity_payload_for_matching_registry_owner(0, obj->kind, b, -1);
}

void relocate_single_actor_to_admitted_plain_node_candidate(DrawObjFull *obj);
void clear_single_actor_substates_and_snap_to_node_candidate(DrawObjFull *obj);
void route_actor_surface_or_requested_substate_to_numeric_action_one_family_candidate(DrawObjFull *obj, u8 a);
void func_006CCDA0(DrawObjFull *obj);

#ifdef VERSION_F2
#define STATUS_HELD 0x40    /* the status bit skipping relocate_single_actor_to_admitted_plain_node_candidate (File 1: 0x20) */
#define STATUS_KEEP 0xD7FFE7FF
void func_00635950(DrawObjFull *obj);
#else
#define STATUS_HELD 0x20
#define STATUS_KEEP 0xDBD7FFFF
#endif
/* A partner entering (in our scenario's room) or leaving the room; mode 1 also resets its AI
   (func_006CCDA0). */
void refresh_single_actor_active_room_transition_candidate(DrawObjFull *obj, s32 mode) {
#ifdef VERSION_F2   /* File 2 also calls func_00635950 at the end, and tests other status bits */
    /* match: the saved flag held as u16 (passed on unwidened) and the room read first */
    u16 old = obj->unk105B;
    u16 room = obj->unk1E2;

    if (room != D_00306590.unk1C) {
#else
    u8 old = obj->unk105B;

    if (obj->unk1E2 != D_00306590.unk1C) {
#endif
        obj->unk105B = 1;
        if ((u8)old == 0) {
            obj->unk1060 = 0x1C2;
            if (!(obj->unkBA0 & STATUS_HELD)) {
                relocate_single_actor_to_admitted_plain_node_candidate(obj);
            }
            clear_single_actor_substates_and_snap_to_node_candidate(obj);
        }
    } else {
        obj->unk105B = 0;
        if ((u8)old == 1) {
            if (mode == 0) {
                if (!(obj->unkBA0 & STATUS_HELD)) {
                    relocate_single_actor_to_admitted_plain_node_candidate(obj);
                }
                route_actor_surface_or_requested_substate_to_numeric_action_one_family_candidate(obj, obj->unk54F);
            } else {
                clear_single_actor_action_substates(obj, old);
            }
        }
    }
    if (mode == 1) {
        func_006CCDA0(obj);
        if (obj->unk105A == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
    }
    obj->unk1064 = 1;
    obj->unk103A = 0;
    obj->unkBD0 = 0;
    obj->unkBA0 &= STATUS_KEEP;
    obj->unk548 &= ~1;
    obj->unkB90 = 0.0f;
    obj->unk520 = 0;
#ifdef VERSION_F2
    func_00635950(obj);
#endif
}

extern ItemSlot D_003967D0[];
extern f32 D_006E6EE4[];        /* the share of the maximum health below which danger means healing */

/* Which item the partner obj (a medic, 7) would use on player: its own healing item (slot 0x1C,
   item 0x131) when the player is in danger with health under that share; with the player's
   0xBA0 bit 0 set, the first of slots 0xA-0x12 holding item 0x12D. 1 with *item set, or 0. */
s8 select_single_character_seven_item_for_other_actor_candidate(DrawObjFull *obj, DrawObjFull *player, u8 *item) {
    u8 *slots;
    f32 lim;
    u8 k;
    s32 i;
    u8 sel;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 0x100 */
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 0x100) {
        return 0;
    }
#endif
    if (obj->unkB98 != 7) {
        return 0;
    }
    slots = obj->unkC88;
    lim = player->unk546 * D_006E6EE4[0] / 100.0f;
    if (!(player->unkBA0 & 8) && player->unkB9B == 2 && player->unk544 > 0 &&
        player->unk544 < lim) {
        k = slots[0x1C];
        if (k != 0 && D_003967D0[k].active != 0 && D_003967D0[k].unk6 == 0x131) {
            *item = k;
            return 1;
        }
    }
    if (player->unkBA0 & 1) {
        sel = 0;
        for (i = 0; i < 9; i++) {
            k = slots[0xA + i];
            if (k != 0 && D_003967D0[k].active != 0 && D_003967D0[k].unk6 == 0x12D) {
                sel = k;
                break;
            }
        }
        if (sel != 0 && D_003967D0[sel].unk6 == 0x12D) {
            *item = sel;
            return 1;
        }
    }
    return 0;
}

/* Empty. */
void single_actor_goal_support_no_op(void) {
}

/* An empty thinking step. */
void single_actor_idle_action_noop(DrawObjFull *obj) {
}

/* Unless it holds a loaded weapon that needs loading and the watched character is within reach: when the partner
   stands more than 50 above that character, thinking step 2 for 200 frames. */
void select_single_vertical_target_fallback_task_candidate(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;
    s32 item = obj->unkC7C;

    if (item != 0 && (D_006E5940[(u16)obj->unkCA8].flags & 0x10) && D_003967D0[(u8)item].unk24 != 0 &&
        single_target_within_descriptor_reach_candidate(obj)) {
        return;
    }
    if (obj->unk38[1] > 50.0f + t->unk38[1]) {
        obj->unk103B = 2;
        obj->unkFFC[1] = 0xC8;
    }
}

/* The partners' thinking steps, moving steps and item handling (0x822EC0-0x836C40), in address order. A thinking
   step keeps its state in unkFFC[1..2], a sub-step in unkFFC[3] or unk1008; a sub-step returns 1 once it is done. */

extern s8 D_0023B908[8];
extern s8 D_0023B910[8];
extern f32 D_00239E34;
extern f32 D_00239D80;
extern u16 D_00838D80[];
s32 func_008327C0(DrawObjFull *obj, s32 kind);
s32 start_single_route_to_first_unvisited_room_link_candidate(DrawObjFull *obj, s32 v);
s32 dispatch_single_reason_two_behavior_by_id_candidate(DrawObjFull *obj, s32 k);
s32 dispatch_single_reason_three_behavior_by_id_candidate(DrawObjFull *obj, s32 k);
s32 wait_single_actor_within_selected_waypoint_radius_candidate(DrawObjFull *obj);
extern s32 (*jtbl_00839CC0[])(DrawObjFull *obj, s32 k);
extern s32 (*jtbl_00839CF0[])(DrawObjFull *obj, s32 k);
u8 get_single_item_priority_without_actor_or_ff(u8 item);
s8 get_single_item_signed_policy_score_candidate(u8 item);
extern s32 D_00839AF0[];
extern s32 D_00839B00[];
extern s32 D_00839B10[];
extern s32 D_00839B14[];
extern u32 D_00839B20[][4];
extern u32 D_00839B24[][4];
extern u32 D_00839B28[][4];
s32 test_actor_current_player_target_score_against_class_threshold_candidate(DrawObjFull *obj, DrawObjFull *t);
s32 run_single_nested_target_relation_conditions_candidate(DrawObjFull *obj);
s32 run_single_nested_descriptor_random_task_mix_candidate(DrawObjFull *obj);
s32 run_single_nested_descriptor_random_task_mix_variant_candidate(DrawObjFull *obj);
s32 Char_IsInFrontOf(DrawObjFull *t, DrawObjFull *obj, s32 mode);
void change_single_actor_current_item_candidate(DrawObjFull *obj, u8 item);
s32 apply_single_current_item_partner_operation_candidate(DrawObjFull *obj, u8 item);
s32 apply_immediate_resource_pair_recipe_or_start_actor_combination_action_candidate(DrawObjFull *obj, u8 item, u8 at);
void admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(DrawObjFull *obj, u8 a);
void admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate(DrawObjFull *obj, DrawObjFull *other, u8 item);
s8 single_current_item_partner_action_should_stop_candidate(DrawObjFull *obj);
s32 apply_owned_resource_quantity_pair_operation_candidate(u8 a, u8 b, s32 c);
s32 func_00581A00(u8 item, DrawObjFull *obj);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void ItemSlot_ShowInHand(u8 i);
s32 collect_sorted_single_cross_room_links_as_bytes_candidate(DrawObjFull *obj, s32 id, s32 variant, s32 place, u8 *idx, s8 *na, s8 *nb, F3 *pa,
                  F3 *pb, u8 *used, s32 reverse, s32 noPaths);

/* Rolls a percent chance: unless mine, the character's D_0023B908 (scaled down when either is in danger);
   else D_0023B910, once per room (unk107C), 1 when it succeeds. */
s32 func_00822EC0(DrawObjFull *obj, DrawObjFull *other, s32 mine) {
    f32 chance;
    s32 hit;
    s32 pct;
    s32 pct2;
    u16 r;

    if (!mine) {
        chance = D_0023B908[obj->unkB98];
        if (other->unk1077) {
            chance *= D_00239E34;
        }
        if (obj->unk1077) {
            chance *= D_00239D80;
        }
        pct = chance;
        if (pct >= 100) {
            return 1;
        }
        if (chance <= 0.0f) {
            return 0;
        }
        r = func_001ADEF0(1);
        if (r == 0) {
            return 0;
        }
        hit = !(r % 100 > pct);
        return hit;
    }
    hit = 0;
    if (obj->unk1E2 == obj->unk107C) {
        hit = 1;
    } else if (obj->unk107E) {
        hit = 1;
    }
    if (hit) {
        return 0;
    }
    chance = D_0023B910[obj->unkB98];
    pct2 = chance;
    hit = 0;
    if (pct2 >= 100) {
        hit = 1;
    } else if (chance <= 0.0f) {
        /* match: without this assignment the original's branch over the roll is not made. */
        hit = 0;
    } else {
        r = func_001ADEF0(1);
        if (r != 0 && r % 100 <= pct2) {
            hit = 1;
        }
    }
    if (hit) {
        return 1;
    }
    obj->unk107C = obj->unk1E2;
    return 0;
}

/* 1 while the other character is in one of the listed actions or states (unk54F, status bits). */
s32 test_other_single_actor_busy_state_candidate(s32 unused, DrawObjFull *other) {
    switch (other->unk54F) {
    case 0x6:
    case 0x7:
    case 0xA:
    case 0xB:
#ifndef VERSION_F2
    case 0xC:
#endif
    case 0xD:
    case 0x10:
    case 0x1A:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
#ifndef VERSION_F2
    case 0x2A:
#endif
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x30:
    case 0x31:
    case 0x32:
#ifdef VERSION_F2
    case 0x33:
#endif
    case 0x39:
    case 0x3A:
#ifdef VERSION_F2
    case 0x40:
    case 0x44:
    case 0x45:
    case 0x46:
#endif
        return 1;
    }
    if (other->unkBA4 & 0x4030000) {
        return 1;
    }
#ifdef VERSION_F2
    return (other->unkBA0 & 0x400) != 0;
#else
    return (other->unkBA0 & 0x200) != 0;
#endif
}

/* Thinking step: wait, walk to another of the room's places (not unk100C), and repeat until the step's time
   (unk1000[1]) is used up or something calls for attention (test_single_actor_goal_interruption_mask_candidate). */
s32 run_single_actor_timed_local_wander_goal_candidate(DrawObjFull *obj) {
    F3 pos;
    s8 place;

    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unk1000[0] = 450;
        obj->unk1000[1] = D_00838D80[obj->unkB98];
        obj->unk1070 = 150;
        set_single_actor_action_and_clear_substates(obj, 1);
        break;
    case 1:
        if (obj->unk1000[0] != 0) {
            obj->unk1000[0]--;
            break;
        }
        obj->unkFFC[0]++;
#ifdef VERSION_F2
        if (obj->unk10D0[0] >= 0xFA) {   /* (0x10F8) */
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
#endif
    case 2:
        place = choose_weighted_admitted_room_node_candidate(obj, obj->unk100C, obj->unk1E2, 1);
        if (place == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        copy_single_room_node_xyz(pos.v, obj->unk1E2, place);
        if (set_single_actor_navigation_destination_candidate(obj, pos.v, obj->unk1E2) == -1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        set_single_actor_action_and_clear_substates(obj, 2);
        obj->unk1070 = 90;
        obj->unkFFC[0]++;
        break;
    case 3:
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (obj->unkFF8 == 0) {
            if (obj->unk105A == 1) {
                if (obj->unk1000[1] != 0) {
                    obj->unkFFC[0] = 1;
                    obj->unk1000[0] = make_single_actor_random_counter_multiple_of_thirty_candidate(1, 4);
                    set_single_actor_action_and_clear_substates(obj, 1);
                } else {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                }
            } else {
                obj->unk1000[0] = make_single_actor_random_counter_multiple_of_thirty_candidate(1, 4);
                set_single_actor_action_and_clear_substates(obj, 1);
            }
        }
        break;
    }
    if (obj->unk1000[1] != 0) {
        obj->unk1000[1]--;
    }
    if (!(obj->unk1034 & 1)) {
        obj->unkFF2[0] = 0;
    }
    if (test_single_actor_goal_interruption_mask_candidate(obj, 0xFFF)) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* Thinking step: back to step 0. */
s32 single_actor_goal_six_reset_adapter(DrawObjFull *obj) {
    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    return 0;
}

/* A player's byte for link i (the link buffers). */
u8 get_single_cross_room_adjacency_byte(s32 i, s32 player) {
    return D_0084E2A0.unk8[i + player * D_0084E2A0.size];
}

/* The place after place's first way on, along its kind 12 way; -1 when there is none. */
s32 find_chained_action_twelve_neighbor_candidate(DrawObjFull *obj, s32 room, s32 place) {
    SglPlace *places = D_0084E2B0[room].places;
    SglPlace *p = &places[place];
    s32 r;
    s32 i;
    s32 next;

    if (p->n <= 0) {
        return -1;
    }
    next = p->next[0];
    r = -1;
    if (next == -1) {
        return -1;
    }
    p = &places[next];
    if (p->n <= 0) {
        return -1;
    }
    for (i = 0; i < p->n; i++) {
        if ((u8)p->kind[i] == 0xC) {
            r = p->next[i];
        }
    }
    return r;
}

/* The place the partner heads for: its own in this room, else the link's (unk10AA). */
s32 get_single_actor_effective_destination_node_candidate(DrawObjFull *obj) {
    if (obj->unk1E2 == obj->unk1058) {
        return obj->unk100D;
    }
    /* match: the address as integers keeps the original's operand order. */
    return ((SglLink *)((s32)D_0084E2A0.links + obj->unk10AA * (s32)sizeof(SglLink)))->place;
}

/* That place's position. */
void copy_single_actor_effective_destination_xyz_candidate(f32 *out, DrawObjFull *obj) {
    copy_single_room_node_xyz(out, obj->unk1E2, get_single_actor_effective_destination_node_candidate(obj));
}

/* While in our room (not action 0x3B): turns until it faces away enough from player 0. */
void turn_actor_toward_reference_actor_candidate(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];
    u16 a;

    if (obj->unk1E2 == D_00476DD0[0].unk1E2 && obj->unk54F != 0x3B) {
        switch (obj->unk1008[0]) {
        case 0:
            a = func_00340140(obj->unk38, me->unk38);
            if ((u16)((u16)((u16)obj->unk92 - a) + 0x4000) > 0x8000) {
                obj->unk1008[0]++;
                obj->unk1038 = a;
            } else {
                set_single_actor_action_and_clear_substates(obj, 0);
            }
            break;
        case 1:
            if ((u16)((u16)((u16)obj->unk92 - obj->unk1038) + 0x300) < 0x600) {
                set_single_actor_action_and_clear_substates(obj, 0);
            } else {
                apply_single_actor_steering_control_flags_candidate(obj, 2);
            }
            break;
        }
    }
}

/* Moving step: takes the zone of way unk1054's high byte and moves by it; gives up when there is none. */
void run_single_waypoint_condition_action_five_candidate(DrawObjFull *obj) {
    Zone *z = find_global_region_object_for_actor_condition_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
    s32 r;

    if (z == NULL) {
        set_single_actor_action_and_clear_substates(obj, 0);
        return;
    }
    /* match: a switch with default first leaves the original's unfilled delay slots; if/else fills them. */
    switch (z->unk31) {
    default:
        r = derive_single_actor_condition_steering_mode_candidate(obj, -1);
        break;
    case 0:
        r = derive_single_actor_condition_steering_mode_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
        if (r == -1) {
            obj->unkFF2[1] = 1;
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, r);
}

/* Moving step through a zone with action 0x27 (turning to face unk101C once in it). */
void run_single_waypoint_actions_six_seven_candidate(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk103A = 1;
    case 1:
        if (obj->unk54F == 0x27) {
            obj->unk1008[0]++;
        } else {
            how = derive_single_actor_condition_steering_mode_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
            if (how == -1) {
                obj->unkFF2[1] = 1;
            }
            break;
        }
    case 2:
        if (obj->unk54F == 0x27) {
            if ((u16)((u16)obj->unk92 - func_00340140(obj->unk38, obj->unk101C)) > 0x8000) {
                obj->unk1038 = 0;
            } else {
                obj->unk1038 = 1;
            }
            obj->unkFF2[0] = 0;
            how = 3;
        } else if (obj->unk105A == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        } else {
            obj->unk103A = 0;
            obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
            how = 0;
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, how);
}

/* Moving step through a zone, ending when the way is direct. */
void run_single_waypoint_action_ten_candidate(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
    case 1:
        how = derive_single_actor_condition_steering_mode_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
        if (how == -1) {
            obj->unkFF2[1] = 1;
        }
        if (obj->unk105A == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, how);
}

/* Moving step through a zone. */
void run_single_waypoint_actions_eleven_twelve_candidate(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
    case 1:
        how = derive_single_actor_condition_steering_mode_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
        if (how == -1) {
            obj->unkFF2[1] = 1;
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, how);
}

/* run_single_waypoint_actions_six_seven_candidate with action 0x31. */
void run_single_waypoint_action_thirteen_candidate(DrawObjFull *obj) {
    s32 how = -1;

    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk103A = 1;
    case 1:
        if (obj->unk54F == 0x31) {
            obj->unk1008[0]++;
        } else {
            how = derive_single_actor_condition_steering_mode_candidate(obj, (obj->unk1054 >> 8) & 0xFF);
            if (how == -1) {
                obj->unkFF2[1] = 1;
            }
            break;
        }
    case 2:
        if (obj->unk54F == 0x31) {
            if ((u16)((u16)obj->unk92 - func_00340140(obj->unk38, obj->unk101C)) > 0x8000) {
                obj->unk1038 = 0;
            } else {
                obj->unk1038 = 1;
            }
            obj->unkFF2[0] = 0;
            how = 3;
        } else if (obj->unk105A == 1) {
            set_single_actor_action_and_clear_substates(obj, 0);
        } else {
            obj->unk103A = 0;
            obj->unk1038 = func_00340140(obj->unk38, obj->unk101C);
            how = 0;
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, how);
}

/* Moving step: uses item unk1090 (action 0x1C), pressing button 0x10 once single_current_item_partner_action_should_stop_candidate agrees. */
void run_single_actor_request_6690e0_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        if (apply_immediate_resource_pair_recipe_or_start_actor_combination_action_candidate(obj, obj->unk1090, obj->unk1094)) {
            set_single_actor_action_and_clear_substates(obj, 0);
        } else if (obj->unk54F == 0x1C) {
            obj->unk1008[0]++;
        }
        break;
    case 1:
        if (obj->unk54F != 0x1C) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        if (single_current_item_partner_action_should_stop_candidate(obj)) {
            obj->ctrl.pressed |= 0x10;
            obj->ctrl.prev[0] &= ~0x10;
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
}

/* Moving step: admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate (action 0x15) facing player 0. */
void run_single_reference_facing_request_669270_candidate(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];

    obj->unkFF2[0] = 0;
    switch (obj->unk1008[0]) {
    case 0:
        admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(obj, obj->unk108C[0]);
        if (obj->unk54F == 0x15) {
            obj->unk1008[0]++;
        }
        obj->unk1038 = func_00340140(obj->unk38, me->unk38);
    case 1:
        break;
    case 2:
        obj->unkFF2[0] = 1;
        if (obj->unk54F != 0x15) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, -1);
}

/* Moving step: admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate on player 0 (action 0x12) with queue_single_actor_reaction_from_policy_candidate 0xC. */
void run_single_reference_request_6694c0_candidate(DrawObjFull *obj) {
    DrawObjFull *me = &D_00476DD0[0];

    obj->unkFF2[0] = 0;
    switch (obj->unk1008[0]) {
    case 0:
        admit_target_actor_resource_use_set_turn_delta_and_apply_effect_candidate(obj, me, obj->unk1090);
        if (obj->unk54F == 0x12) {
            obj->unk1008[0]++;
            queue_single_actor_reaction_from_policy_candidate(obj, 0xC);
        }
        obj->unk1038 = func_00340140(obj->unk38, me->unk38);
    case 1:
        break;
    }
    apply_single_actor_steering_control_flags_candidate(obj, -1);
}

/* Ends the moving step: clears its state and, unless flag 0x20, puts the partner at its place. */
void clear_single_actor_substates_and_snap_to_node_candidate(DrawObjFull *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        obj->unk1008[i] = 0;
    }
    obj->unk103A = 0;
#ifdef VERSION_F2
    if (!(obj->unkBA0 & 0x40)) {
#else
    if (!(obj->unkBA0 & 0x20)) {
#endif
        copy_single_room_node_xyz(obj->unk38, obj->unk1E2, obj->unk100C);
    }
}

/* Back to moving step 0. */
void reset_single_actor_action_to_zero(DrawObjFull *obj) {
    set_single_actor_action_and_clear_substates(obj, 0);
}

u32 estimate_actor_travel_units_from_distance_candidate(DrawObjFull *obj, s32 motion, const f32 *from, const f32 *to);
s32 query_or_execute_single_cross_room_action_candidate(DrawObjFull *obj, s32 how);
void apply_single_actor_room_transition_side_effects_candidate(void *p, s32 room, s32 here);

/* Goes through the way's door or passage; through stays set when there is none (the original has the
   code once per kind of way). */
#define GO_THROUGH() \
    do { \
        through = 1; \
        if ((at = query_or_execute_single_cross_room_action_candidate(obj, 0)) != -1) { \
            through = 0; \
            apply_single_actor_room_transition_side_effects_candidate(obj, room, at); \
            if (obj->unk544 != 0) { \
                query_or_execute_single_cross_room_action_candidate(obj, 1); \
                if (obj->unk105A == 0 && obj->unk1E2 == obj->unk1058) { \
                    obj->unk105A = 1; \
                    obj->unk1054 = 0; \
                } \
            } else { \
                relocate_single_actor_to_admitted_plain_node_candidate(obj); \
                obj->unk105A = 1; \
            } \
        } \
    } while (0)

/* The moving step: waits the move's frames (estimate_actor_travel_units_from_distance_candidate) out, arrives on unk101C's point at unk100E,
   and for a door (unk1054 4, 5, 8, 9, 11, 12) goes through it (query_or_execute_single_cross_room_action_candidate), then takes the way on's
   kind. */
void advance_single_actor_off_room_waypoint_countdown_candidate(DrawObjFull *obj) {
    s32 room;
    s32 through = 0;
    s32 at;
    SglPlace *pl;
    s32 i;

    if (obj->unk1008[0] == 0) {
        *(s32 *)obj->unk105C = estimate_actor_travel_units_from_distance_candidate(obj, obj->unk54F, obj->unk38, obj->unk101C);
        obj->unk1008[0]++;
    }
    if (*(s32 *)obj->unk105C <= 0) {
        obj->unk1008[0] = 0;
        *(F3 *)obj->unk38 = *(F3 *)obj->unk101C;
        obj->unk100C = obj->unk100E;
        if (obj->unk1E2 == obj->unk1058 && obj->unk100C == obj->unk100D) {
            obj->unk105A = 1;
        }
        room = obj->unk1E2;
        switch ((u8)obj->unk1054) {
        case 4:
        case 5:
        case 8:
        case 9:
            GO_THROUGH();
            break;
        case 11:
        case 12:
            GO_THROUGH();
            break;
        }
        if (obj->unk105A != 1) {
            pl = &D_0084E2B0[obj->unk1E2].places[obj->unk100C];
            for (i = 0; i < pl->n; i++) {
                if (pl->next[i] == obj->unk100F) {
                    obj->unk1054 = pl->kind[i];
                    break;
                }
            }
        }
    } else {
        (*(s32 *)obj->unk105C)--;
    }
    if (obj->unk105A == 1 && !through) {
        set_single_actor_action_and_clear_substates(obj, 0);
    }
}

/* Sets the action that goes with moving step 2 (by unk1054's low byte). */
void synthesize_single_actor_off_room_state_code_candidate(DrawObjFull *obj) {
    if (obj->unkFF8 != 2) {
        obj->unk54F = 0;
        return;
    }
    switch ((u8)obj->unk1054) {
    default:
        if ((s8)obj->unkFF2[0] == 0) {
            obj->unk54F = 1;
        } else {
            obj->unk54F = 3;
        }
        break;
    case 1:
    case 2:
    case 8:
    case 9:
        obj->unk54F = 0x1A;
        break;
    case 6:
    case 7:
        obj->unk54F = 0x27;
        break;
    case 13:
        obj->unk54F = 0x31;
        break;
    }
}

/* Moving step: execute_single_inventory_admission_result_candidate with the found item, then step 0. */
void run_single_off_room_request_824120_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        execute_single_inventory_admission_result_candidate(obj, obj->unk1090, obj->unk1094, obj->unk1095);
        break;
    case 1:
        set_single_actor_action_and_clear_substates(obj, 0);
        break;
    }
}

/* Moving step: takes unk1090 in hand, then step 0. */
void run_single_off_room_request_825940_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        change_single_actor_current_item_candidate(obj, obj->unk1090);
        break;
    case 1:
        set_single_actor_action_and_clear_substates(obj, 0);
        break;
    }
}

/* Moving step: apply_single_current_item_partner_operation_candidate with unk1090, then step 0. */
void run_single_off_room_request_825c40_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
#ifdef VERSION_F2
        apply_single_current_item_partner_operation_candidate(obj, obj->unk1094);
#else
        apply_single_current_item_partner_operation_candidate(obj, obj->unk1090);
#endif
        break;
    case 1:
        set_single_actor_action_and_clear_substates(obj, 0);
        break;
    }
}

void copy_single_room_node_xyz(f32 *pos, s32 id, s32 place);
s32 admit_single_inventory_item_candidate(DrawObjFull *obj, u8 item, u8 *at);

/* Looks for a free item of the room lying where the partner stands (within 50 across, from 20 above
   the item's height to 180 below it) and notes it with where it is. */
void select_nearby_unclaimed_room_record_candidate(DrawObjFull *obj) {
    Vec3 pos;
    Vec3 stand;
    Vec3 at;
    f32 dy;
    s32 i;
    ItemSlot *s = D_003967D0;

    copy_single_room_node_xyz(&pos.x, obj->unk1E2, obj->unk100C);
    stand = pos;
    stand.y = 0;
    obj->unk1095 = 0;
    for (i = 0; i < 0x100; i++, s++) {
        if (s->active != 0 && (u8)s->unk1 == obj->unk1E2 && (s->flags & 1) && (u16)s->owner == 0) {
            at = *(Vec3 *)s->pos;
            at.y = 0;
            if (flvecCalcDistance(&stand.x, &at.x) <= 50.0f) {
                dy = 20.0f + (pos.y - s->pos[1]);
                if (dy <= 200.0f && dy >= 0.0f) {
                    obj->unk1090 = s->index;
                    obj->unk1095 = admit_single_inventory_item_candidate(obj, (u8)obj->unk1090, &obj->unk1094);
                    break;
                }
            }
        }
    }
}

s32 lookup_single_keyed_six_byte_policy_value_candidate(s32 key, s32 a, s32 b, s32 col);
extern u16 D_003065AA[];
extern u8 D_0048C01A[];
extern s8 D_0023B978[4];         /* by unk10A8: the step gate_actor_health_adjustment_and_refresh_remote_class_candidate counts */
s8 repeat_single_current_item_operation_bounded_candidate(DrawObjFull *obj, s32 n);
void service_single_inventory_automatic_actions_candidate(DrawObjFull *obj);
s32 select_single_current_inventory_item_candidate(DrawObjFull *obj, u8 *item);
void change_single_actor_current_item_candidate(DrawObjFull *obj, u8 item);
s32 select_single_current_item_compatible_partner_action_candidate(DrawObjFull *obj, u8 *item, u8 *at);
s32 apply_single_current_item_partner_operation_candidate(DrawObjFull *obj, u8 item);
#ifdef VERSION_F2
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, s16 dmg, s32 a);
#else
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
#endif

/* A random number below n (0 when n is). */
static inline s32 RandBelow(s32 n) {
    if (n != 0) {
        s32 r = func_001ADEF0(1) & 0xFFFF;

        if (r != 0) {
            n = r % n;
        } else {
            n = 0;
        }
    }
    return n;
}

/* The partner on entering room (unless it is the room we're in and unk1060 holds it): takes a random
   few of its things there, loses a random amount of health, and sorts out the item in its hand. */
/* match: the object taken from a void * and declared second, which gives it s0 and the count s1. */
void apply_single_actor_room_transition_side_effects_candidate(void *p, s32 room, s32 here) {
    s32 n;
    DrawObjFull *obj = p;
    s32 v;
    s32 step;

    if (D_003065AC[0] == here && obj->unk1060 != 0) {
        return;
    }
    n = lookup_single_keyed_six_byte_policy_value_candidate(D_003065AA[0], room, D_0048AEB0[room], D_0048C01A[0]) * 2 + 1;
    if ((v = RandBelow(n)) > 1) {
        repeat_single_current_item_operation_bounded_candidate(obj, v - 1);
    }
    step = D_0023B978[(u8)obj->unk10A8];
    if ((n = RandBelow(n)) > 1) {
        gate_actor_health_adjustment_and_refresh_remote_class_candidate(obj, (n - 1) * step, 0);
    }
    service_single_inventory_automatic_actions_candidate(obj);
    if ((s8)select_single_current_inventory_item_candidate(obj, (u8 *)&obj->unk1090)) {
        change_single_actor_current_item_candidate(obj, (u8)obj->unk1090);
    }
    if ((s8)select_single_current_item_compatible_partner_action_candidate(obj, &obj->unkC7C, &obj->unk1094)) {
        apply_single_current_item_partner_operation_candidate(obj, obj->unk1094);
    }
}

#pragma optimization_level 4

/* Sends the partner to the nearest other place without a switch that it can reach, and starts it
   walking there; not from a place whose own mark (unk3C) holds it. */
void relocate_single_actor_to_admitted_plain_node_candidate(DrawObjFull *obj) {
    SglPlace *pl;
    s32 i;
    s32 j;
    s32 count;
    s8 first;
    s8 second;
    s16 link;
    f32 d;
    F3 posA;
    F3 posB;
    s8 ids[0x80];
    f32 cost[0x80];

    pl = &D_0084E2B0[obj->unk1E2].places[obj->unk100C];
    if (pl->sw == -1) {
        switch (*(s32 *)pl->unk3C) {
        case 3:
        case 4:
        case 0x81:
            break;
        default:
            switch (*(s32 *)pl->unk3C) {
            case 0:
            case 1:
            case 2:
            case 0x80:
                return;
            }
            break;
        }
    }
    count = 0;
    for (i = 0; i < D_0084E2B0[obj->unk1E2].nplaces; i++) {
        if (i != obj->unk100C && D_0084E2B0[obj->unk1E2].places[i].sw == -1) {
            if (dispatch_single_room_route_policy_candidate(obj, obj->unk1E2, obj->unk100C, i, &first, &second, (f32 *)&posA, (f32 *)&posB,
                              &d, &link, 1) != -1) {
                ids[count] = i;
                cost[count] = d;
                count++;
            }
        }
    }
    if (count == 0) {
        return;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (cost[i] > cost[j]) {
                first = ids[i];
                d = cost[i];
                ids[i] = ids[j];
                cost[i] = cost[j];
                ids[j] = first;
                cost[j] = d;
            }
        }
    }
    obj->unk100C = ids[0];
    copy_single_room_node_xyz(obj->unk38, obj->unk1E2, obj->unk100C);
    set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    set_single_actor_action_and_clear_substates(obj, 0);
    obj->unk54F = 0;
}

#pragma optimization_level reset

extern u8 D_00839AB0[];
extern void (*D_00839BA0[])(DrawObjFull *obj);
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *obj);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);
void snapshot_single_actor_policy_item_status_candidate(DrawObjFull *obj);
s32 score_single_actor_policy_status_candidate(DrawObjFull *obj);
s32 bucket_single_policy_score_by_actor_thresholds(DrawObjFull *obj, u32 n);
#ifdef VERSION_F2
void func_007E2270(DrawObjFull *o);
s32 func_007E3A20(DrawObjFull *o);
s32 dispatch_single_policy_condition_by_id_candidate(DrawObjFull *obj, s32 k);
#else
void mark_single_policy_target_identity_change_candidate(DrawObjFull *obj);
#endif

/* Moving step: in our room, goes to the nearest enemy-watching place (choose_weighted_admitted_room_node_candidate), draws
   (movement 0xE), then picks the thinking step D_00839BA0[unk103E] by its character and
   score_single_actor_policy_status_candidate's count. Outside it, gives up when unk1044 runs out. 1 when service_single_actor_inventory_event_mask_candidate
   takes over. */
s32 run_single_actor_target_policy_cycle_candidate(DrawObjFull *obj) {
    f32 pos[4];
    DrawObjFull *p;
    s32 place;
    s32 n;

    if (obj->unk1E2 != D_003065AC[0]) {
        if (obj->unk1044 != 0) {
            obj->unk1044--;
            obj->unkFFC[0] = 0xFF;
            return 0;
        }
        obj->unkFFC[0] = 0;
        obj->unk103B = 0;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        return 0;
    }
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unkFFC[0]++;
        obj->unkFFC[1] = 0;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
        obj->unk103E = 0;
        obj->unk103F = 0;
        set_single_actor_action_and_clear_substates(obj, 0);
        obj->unk1048 = 0;
        *(u32 *)obj->unk104C = 0;
        place = choose_weighted_admitted_room_node_candidate(obj, obj->unk100C, obj->unk1E2, 0);
        if (place == -1) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        if (obj->unk100C == place) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        copy_single_room_node_xyz(pos, obj->unk1E2, place);
        if (set_single_actor_navigation_destination_candidate(obj, pos, obj->unk1E2) == -1) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        if ((u8)obj->unk106E == 0xFF) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
#ifdef VERSION_F2   /* File 2's things are 0xDB0 bytes (thing.h gives File 1's) */
        obj->unk1068 = (DrawObjFull *)((u8 *)D_003FFCA0 + (u8)obj->unk106E * 0xDB0);
#else
        obj->unk1068 = (DrawObjFull *)&D_003FFCA0[(u8)obj->unk106E];
#endif
        obj->unk104C[4] = obj->unk106C;
        /* fallthrough */
    case 1:
        obj->unkFFC[0]++;
        obj->unk1096 = 0xE;
        if (service_single_actor_inventory_event_mask_candidate(obj)) {
            obj->unk1048 |= 8;
            break;
        }
        /* fallthrough */
    case 2:
        obj->unkFFC[0]++;
        p = obj->unk1068;
        snapshot_single_actor_policy_item_status_candidate(obj);
#ifdef VERSION_F2
        if (func_007E3A20(obj)) {
            obj->unkFFC[0] = 4;
            break;
        }
#endif
        n = score_single_actor_policy_status_candidate(obj);
        obj->unk103C[0] = D_00839AB0[p->kind];
        obj->unk103C[1] = bucket_single_policy_score_by_actor_thresholds(obj, n);
        obj->unk103E = obj->unk103C[0] * 4 + obj->unk103C[1];
        break;
    case 3:
#ifdef VERSION_F2
        func_007E2270(obj);
#else
        mark_single_policy_target_identity_change_candidate(obj);
#endif
        if (obj->unk1068 == NULL) {
            obj->unkFFC[0] = 0xFF;
            break;
        }
        D_00839BA0[obj->unk103E](obj);
        break;
#ifdef VERSION_F2   /* File 2: after finding something by func_007E3A20, wait a random time and quit */
    case 4:
        func_007E2270(obj);
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x17)) {
            FIELD(obj, u16, 0x106E) = D_00306590.unkC ? (s32)((func_001ADEF0(1) & 0xFFFF) % 420 + 180) / 2
                                                      : (func_001ADEF0(1) & 0xFFFF) % 420 + 180;
            obj->unkFFC[0] = 0xFF;
            obj->unkFFC[1] = obj->unkFFC[2] = obj->unkFFC[3] = 0;
        }
        break;
#endif
    default:
        obj->unkFFC[0] = 0xFF;
        break;
    }
    if (obj->unk1048 & 8) {
        obj->unk1048 &= ~8;
        obj->unk103B = 0;
        return 1;
    }
    if (obj->unkFFC[0] == 0xFF) {
        obj->unkFFC[0] = 0;
        obj->unk103B = 0;
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
#ifdef VERSION_F2   /* File 2's source returns here too */
        return 0;
#endif
    }
    return 0;
}

/* As run_single_target_policy_category_zero_bucket_one_candidate, but by the weapon in hand (unkCA8): step 0xC8 unless it is one of the weapons flagged
   0x10 whose item still has some left. */
void run_single_target_policy_category_zero_bucket_zero_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 0)) {
            if (!(D_006E5940[(u16)obj->unkCA8].flags & 0x10)) {
                obj->unk103B = 2;
                obj->unkFFC[1] = 0xC8;
            } else if (D_003967D0[obj->unkC7C].unk24 == 0) {
                obj->unk103B = 2;
                obj->unkFFC[1] = 0xC8;
            }
        }
        break;
    case 0x32:
        if (run_single_nested_condition_one_mask_0ef01004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
    case 0x96:
    case 0xA0:
        if (run_single_nested_alternate_task_two_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: idle until something starts it; when free and empty handed, step 0xC8. */
void run_single_target_policy_category_zero_bucket_one_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 0) &&
            obj->unkC7C == 0) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 0xC8;
        }
        break;
    case 0x32:
        if (run_single_nested_condition_one_mask_0ef01004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
    case 0x96:
    case 0xA0:
        if (run_single_nested_alternate_task_two_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* The same as run_single_target_policy_category_zero_bucket_one_candidate. */
void run_single_target_policy_category_zero_bucket_two_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 0) &&
            obj->unkC7C == 0) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 0xC8;
        }
        break;
    case 0x32:
        if (run_single_nested_condition_one_mask_0ef01004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
    case 0x96:
    case 0xA0:
        if (run_single_nested_alternate_task_two_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: idle (select_single_policy_task_from_random_thresholds_candidate mode 1), then the sub-steps by state. */
void run_single_target_policy_category_one_bucket_zero_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj)) {
            select_single_policy_task_from_random_thresholds_candidate(obj, 1);
        }
        break;
    case 0x32:
        if (run_single_nested_condition_six_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_single_nested_condition_six_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_single_nested_condition_two_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* The same with another state 0x32. */
void run_single_target_policy_category_one_bucket_one_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj)) {
            select_single_policy_task_from_random_thresholds_candidate(obj, 1);
        }
        break;
    case 0x32:
        if (run_single_nested_condition_six_mask_0efff004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_single_nested_condition_six_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_single_nested_condition_two_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* The same, timed: states 0x32/0x96/0xA0 pick 0x33 or 0x34 at random. */
void run_single_target_policy_randomized_category_one_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj)) {
            select_single_policy_task_from_random_thresholds_candidate(obj, 1);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if ((func_001ADEF0(1) & 0xFFFF) % 3 == 0) {
            obj->unkFFC[1] = 0x33;
        } else {
            obj->unkFFC[1] = 0x34;
        }
        break;
    case 0x33:
        if (run_single_nested_condition_six_mask_0efff004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x34:
        if (run_single_nested_condition_ten_mask_0ef31004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: timed; goes straight to step 0xC8 when select_single_reference_state_five_task_candidate lets it. */
void run_single_target_policy_fallback_bucket_three_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_reference_state_five_task_candidate(obj)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 0xC8;
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: when test_actor_current_player_target_score_against_class_threshold_candidate lets it at the watched character, step 0xC8. */
void run_single_target_policy_category_two_bucket_one_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 1) &&
            test_actor_current_player_target_score_against_class_threshold_candidate(obj, obj->unk1068) && obj->unk104C[4] == 0) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 0xC8;
        }
        break;
    case 0x32:
        if (run_single_nested_condition_six_mask_0efff004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_single_nested_condition_six_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_single_nested_condition_two_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: idle (mode 0), state 0x32 by run_single_nested_randomized_condition_twelve_or_sixteen_candidate. */
void run_single_target_policy_category_three_bucket_zero_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj)) {
            select_single_policy_task_from_random_thresholds_candidate(obj, 0);
        }
        break;
    case 0x32:
        if (run_single_nested_randomized_condition_twelve_or_sixteen_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x96:
        if (run_single_nested_condition_six_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xA0:
        if (run_single_nested_condition_two_mask_0ef3d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: idle (mode 0), the attack states by run_single_nested_target_relation_conditions_candidate. */
void run_single_target_policy_category_five_bucket_zero_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj)) {
            select_single_policy_task_from_random_thresholds_candidate(obj, 0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_single_nested_target_relation_conditions_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* The same as run_single_target_policy_category_five_bucket_zero_candidate. */
void run_single_target_policy_category_five_bucket_one_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj)) {
            select_single_policy_task_from_random_thresholds_candidate(obj, 0);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_single_nested_target_relation_conditions_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: timed; picks the attack state by unk104C[4], reach and chance. */
void run_single_target_policy_category_five_bucket_two_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 0)) {
            if (obj->unk104C[4] < 2) {
                if (single_target_within_descriptor_reach_candidate(obj)) {
                    if ((func_001ADEF0(1) & 0xFFFF) % 2 == 0) {
                        obj->unkFFC[1] = 0x32;
                    } else {
                        obj->unkFFC[1] = 0x33;
                    }
                } else if ((func_001ADEF0(1) & 0xFFFF) % 4 == 0) {
                    obj->unkFFC[1] = 0x34;
                } else {
                    obj->unkFFC[1] = 0x33;
                }
            } else if (single_target_within_descriptor_reach_candidate(obj)) {
                obj->unkFFC[1] = 0x34;
            } else {
                obj->unkFFC[1] = 0x35;
            }
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_single_nested_descriptor_condition_three_or_one_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x33:
        if (run_single_nested_condition_ten_mask_0ef31004_variant_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x34:
        if (run_single_nested_condition_twenty_one_mask_0ef0d004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x35:
        if (run_single_nested_condition_ten_mask_0ef31004_second_variant_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Thinking step: idle, else select_single_vertical_target_fallback_task_candidate; the attack states by run_single_nested_descriptor_random_task_mix_candidate. */
void run_single_target_policy_category_six_bucket_zero_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 0)) {
            select_single_vertical_target_fallback_task_candidate(obj);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_single_nested_descriptor_random_task_mix_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* The same with run_single_nested_descriptor_random_task_mix_variant_candidate. */
void run_single_target_policy_category_six_bucket_one_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_target_flag_sensitive_policy_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 0)) {
            select_single_vertical_target_fallback_task_candidate(obj);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_single_nested_descriptor_random_task_mix_variant_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* run_single_target_policy_category_six_bucket_zero_candidate, timed. */
void run_single_target_policy_category_six_bucket_two_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[1]) {
    case 0:
        obj->unkFFC[1]++;
        obj->unkFFC[2] = 0;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x7FFF : 0xFFFF;
    case 1:
        if (!select_single_empty_record_fallback_task_candidate(obj) && !select_single_reference_state_five_task_candidate(obj) && !select_single_policy_task_from_random_thresholds_candidate(obj, 0)) {
            select_single_vertical_target_fallback_task_candidate(obj);
        }
        break;
    case 0x32:
    case 0x96:
    case 0xA0:
        if (run_single_nested_descriptor_random_task_mix_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x3C:
        if (run_single_nested_condition_twenty_two_mask_0efbd004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0x64:
        if (run_single_nested_condition_thirteen_mask_0feee004_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    case 0xC8:
    case 0xD2:
        if (run_single_nested_alternate_task_one_with_random_flag_candidate(obj)) {
            obj->unkFFC[1] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[1] = 0xFF;
        break;
    }
    if (obj->unkFFC[1] == 0xFF) {
        obj->unkFFC[0] = 0xFF;
        obj->unkFFC[1] = 0;
    }
}

/* Attack step: picks sub-step 1-4 by reach, the watched character and unk104C[4]; 1 when done. */
s32 run_single_nested_target_relation_conditions_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x1C2 : 0x384;
        obj->unk1044 = 0;
        if (single_target_within_descriptor_reach_candidate(obj)) {
            if (!Char_IsInFrontOf(obj->unk1068, obj, 1)) {
                obj->unkFFC[2] = 1;
            } else if (obj->unk104C[4] >= 2) {
                obj->unkFFC[2] = 1;
            } else {
                obj->unkFFC[2] = 2;
            }
        } else if (!Char_IsInFrontOf(obj->unk1068, obj, 1)) {
            obj->unkFFC[2] = 3;
        } else if (obj->unk104C[4] >= 2) {
            obj->unkFFC[2] = 3;
        } else {
            obj->unkFFC[2] = 4;
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 2)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 10)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x14)) {
            return 1;
        }
        break;
    case 4:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 11)) {
            return 1;
        }
        break;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEF3D06C)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Attack step: picks sub-step 1-5 by the weapon (flag 0x10), unk104C[4] and chance; 1 when done. */
s32 run_single_nested_descriptor_random_task_mix_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        if (D_006E5940[(u16)obj->unkCA8].flags & 0x10) {
            if (obj->unk104C[4] == 0) {
                obj->unkFFC[2] = 1;
            } else if ((func_001ADEF0(1) & 0xFFFF) % 100 < 90) {
                obj->unkFFC[2] = 2;
            } else {
                obj->unkFFC[2] = 3;
            }
        } else {
            switch (obj->unk104C[4]) {
            case 0:
                obj->unkFFC[2] = 4;
                break;
            case 1:
                if ((func_001ADEF0(1) & 0xFFFF) % 100 < 30) {
                    obj->unkFFC[2] = 3;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            case 2:
            default:
                if ((func_001ADEF0(1) & 0xFFFF) % 100 < 30) {
                    obj->unkFFC[2] = 5;
                    obj->unk1042 = D_00306590.unkC ? 0x5A : 0xB4;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            }
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 9)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x14)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 10)) {
            return 1;
        }
        break;
    case 4:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 20)) {
            obj->unkFFC[2] = 3;
        }
        break;
    case 5:
        if (obj->unk1042 != 0) {
            obj->unk1042--;
            break;
        }
        return 1;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEFFDF04)) {
                return 1;
            }
        }
    }
    return 0;
}

/* The same with other odds. */
s32 run_single_nested_descriptor_random_task_mix_variant_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[2]) {
    case 0:
        obj->unkFFC[2]++;
        obj->unkFFC[3] = 0;
        obj->unk1070 = D_00306590.unkC ? 0x5A : 0xB4;
        obj->unk1040 = D_00306590.unkC ? 0x384 : 0x708;
        obj->unk1044 = 0;
        if (D_006E5940[(u16)obj->unkCA8].flags & 0x10) {
            if (obj->unk104C[4] == 0) {
                obj->unkFFC[2] = 1;
            } else if ((func_001ADEF0(1) & 0xFFFF) % 100 < 70) {
                obj->unkFFC[2] = 2;
            } else {
                obj->unkFFC[2] = 3;
            }
        } else {
            switch (obj->unk104C[4]) {
            case 0:
                obj->unkFFC[2] = 4;
                break;
            case 1:
                if ((func_001ADEF0(1) & 0xFFFF) % 100 < 50) {
                    obj->unkFFC[2] = 3;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            case 2:
            default:
                if ((func_001ADEF0(1) & 0xFFFF) % 100 < 50) {
                    obj->unkFFC[2] = 5;
                    obj->unk1042 = D_00306590.unkC ? 0x5A : 0xB4;
                } else {
                    obj->unkFFC[2] = 4;
                }
                break;
            }
        }
        break;
    case 1:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 9)) {
            return 1;
        }
        break;
    case 2:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 0x14)) {
            return 1;
        }
        break;
    case 3:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 10)) {
            return 1;
        }
        break;
    case 4:
        if (dispatch_single_policy_condition_by_id_candidate(obj, 15)) {
            obj->unkFFC[2] = 3;
        }
        break;
    case 5:
        if (obj->unk1042 != 0) {
            obj->unk1042--;
            break;
        }
        return 1;
    default:
        return 1;
    }
    if (obj->unkFFC[2] > 0) {
        if (single_actor_ready_for_policy_action_candidate(obj, 0)) {
            if (single_policy_optional_gate_always_false(obj, 2)) {
                return 0;
            }
            if (evaluate_single_policy_interruption_mask_candidate(obj, 0xEFFDF04)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Nothing to do: done. */
s32 single_task_step_immediate_complete(void) {
    return 1;
}

/* Sub-step: one attack (five with a weapon of flag 8) through step 4. */
s32 single_task_step_action_four_one_or_five_units_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (D_006E5940[(u16)obj->unkCA8].flags & 8) ? 5 : 1;
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same with one to three attacks (times five with flag 8). */
s32 single_task_step_action_four_random_units_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (func_001ADEF0(1) & 0xFFFF) % 3 + 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same with three. */
s32 single_task_step_action_four_three_or_fifteen_units_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = 3;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

#ifdef VERSION_F2   /* File 2 keeps a thing's def 0x18 higher (thing.h gives File 1's layout) */
#define THING_DEF(t) (*(u16 *)((u8 *)(t) + 0xBD2))
#else
#define THING_DEF(t) ((t)->def)
#endif

/* Sub-step: attacks the watched thing 0x14 times (enemy type 0x2B with def 0), else 0x100. */
s32 single_task_step_action_four_target_dependent_units_candidate(DrawObjFull *obj) {
    Thing *t = (Thing *)obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        if (t->kind == 0x2B && THING_DEF(t) == 0) {
            obj->unk1042 = 0x14;
        } else {
            obj->unk1042 = 0x100;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    case 2:
        break;
    case 100:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 3);
        break;
    case 101:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: func_008327C0 kind 2 (when it takes over: step 2 for 200 frames), then wait for poll_single_navigation_with_completion_status_candidate. */
s32 single_task_step_route_request_mode_two_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (func_008327C0(obj, 2)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            obj->unkFFC[2] = 0;
            obj->unkFFC[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (poll_single_navigation_with_completion_status_candidate(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same with the caller's kind. */
s32 eft01_set(DrawObjFull *obj, s32 kind) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (func_008327C0(obj, kind)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            obj->unkFFC[2] = 0;
            obj->unkFFC[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (poll_single_navigation_with_completion_status_candidate(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* eft01_set kind 0. */
s32 single_task_step_route_mode_zero_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 0);
}

/* eft01_set kind 1. */
s32 single_task_step_route_mode_one_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 1);
}

#ifdef VERSION_F2
/* eft01_set kind 2. */
s32 func_007E0410(DrawObjFull *obj) {
    return eft01_set(obj, 2);
}
#endif

/* Sub-step: start_single_route_to_first_unvisited_room_link_candidate, then wait for poll_single_navigation_with_completion_status_candidate. */
s32 single_task_step_request_823040_and_wait_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (start_single_route_to_first_unvisited_room_link_candidate(obj, 1)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    case 1:
        if (poll_single_navigation_with_completion_status_candidate(obj, 1)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: watch the nearest thing and attack it (step 6) once, or five times with flag 8. */
s32 single_task_step_reference_target_action_six_candidate(DrawObjFull *obj) {
    u8 n;

    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        n = D_003840E0[D_00476DD0[0].kind][0];
        if (n == 0xFF) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
#ifdef VERSION_F2   /* File 2's things are 0xDB0 bytes (thing.h gives File 1's) */
        obj->unk1068 = (DrawObjFull *)((u8 *)D_003FFCA0 + n * 0xDB0);
#else
        obj->unk1068 = (DrawObjFull *)&D_003FFCA0[n];
#endif
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (D_006E5940[(u16)obj->unkCA8].flags & 8) ? 5 : 1;
        start_single_actor_action_three_behavior(obj, 6);
        break;
    case 2:
        break;
    case 100:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 3);
        break;
    case 101:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: one attack (five with flag 8) through step 4. */
s32 single_task_step_action_four_one_or_five_units_variant_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 4);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same on the thing already watched, while it is there. */
s32 single_task_step_active_target_action_six_candidate(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        if (!t->active) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (D_006E5940[(u16)obj->unkCA8].flags & 8) ? 5 : 1;
        start_single_actor_action_three_behavior(obj, 6);
        break;
    case 2:
        break;
    case 100:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 3);
        break;
    case 101:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* single_task_step_route_request_mode_two_candidate with kind 3. */
s32 single_task_step_route_request_mode_three_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        obj->unk103B = 3;
        if (func_008327C0(obj, 3)) {
            obj->unk103B = 2;
            obj->unkFFC[1] = 200;
            obj->unkFFC[2] = 0;
            obj->unkFFC[3] = 0;
            return 0;
        }
        break;
    case 1:
        if (poll_single_navigation_with_completion_status_candidate(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* eft01_set kind 5. */
s32 single_task_step_route_mode_five_first_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 5);
}

/* eft01_set kind 5. */
s32 single_task_step_route_mode_five_second_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 5);
}

/* eft01_set kind 6. */
s32 single_task_step_route_mode_six_thunk(DrawObjFull *obj) {
    return eft01_set(obj, 6);
}

/* Sub-step: one to three attacks (times five with flag 8) on the watched thing (step 6). */
s32 single_task_step_active_target_random_action_six_candidate(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        if (!t->active) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (func_001ADEF0(1) & 0xFFFF) % 3 + 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        start_single_actor_action_three_behavior(obj, 6);
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: step 5 on the watched thing, until its sub-step ends (flag 4). */
s32 single_task_step_active_target_action_five_candidate(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;

    switch (obj->unkFFC[3]) {
    case 0:
        if (!t->active) {
            obj->unkFFC[3] = 0xFF;
            break;
        }
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        start_single_actor_action_three_behavior(obj, 5);
        break;
    case 2:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: one to three shots (times five with flag 8) through step 7, with a time limit by the room. */
s32 single_task_step_action_seven_random_repeat_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
    case 1:
        obj->unkFFC[3]++;
        obj->unk1042 = (func_001ADEF0(1) & 0xFFFF) % 3 + 1;
        if (D_006E5940[(u16)obj->unkCA8].flags & 8) {
            obj->unk1042 *= 5;
        }
        *(u16 *)obj->unk1046 = D_00306590.unkC ? 0x5A : 0xB4;
        start_single_actor_action_three_behavior(obj, 7);
        break;
    case 2:
        if (obj->unk1048 & 4) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    }
    if (obj->unkFFC[3] == 0xFF || obj->unkFF8 == 0) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* Nothing to do: done. */
s32 single_alternate_task_immediate_complete(void) {
    return 1;
}

/* Sub-step: moving step 2 until poll_single_navigation_with_completion_status_candidate gives a result. */
s32 single_alternate_task_resume_waypoint_action_first_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        if (poll_single_navigation_with_completion_status_candidate(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same. */
s32 single_alternate_task_resume_waypoint_action_second_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        if (poll_single_navigation_with_completion_status_candidate(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The same. */
s32 single_alternate_task_resume_waypoint_action_third_candidate(DrawObjFull *obj) {
    switch (obj->unkFFC[3]) {
    case 0:
        obj->unkFFC[3]++;
        set_single_actor_action_and_clear_substates(obj, 2);
        break;
    case 1:
        if (poll_single_navigation_with_completion_status_candidate(obj, 0)) {
            obj->unkFFC[3] = 0xFF;
        }
        break;
    default:
        obj->unkFFC[3] = 0xFF;
        break;
    }
    if (obj->unkFFC[3] == 0xFF) {
        obj->unkFFC[3] = 0;
        return 1;
    }
    return 0;
}

/* The moving step: runs the table entry for the thinking step's next state (unk103B), then ends it (flag 4). */
void run_single_actor_action_three_behavior_dispatch_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[0]) {
    case 0:
        obj->unk1008[0]++;
        obj->unk1008[1] = 0;
        obj->unk1008[2] = 0;
        obj->unk1008[3] = 0;
    case 1:
        switch (obj->unk103B) {
        case 1:
        case 4:
        case 5:
        case 6:
            if (dispatch_single_control_primitive_by_id(obj, obj->unk103F)) {
                obj->unk1008[0] = 0xFF;
            }
            break;
        case 2:
            if (dispatch_single_reason_two_behavior_by_id_candidate(obj, obj->unk103F)) {
                obj->unk1008[0] = 0xFF;
            }
            break;
        case 3:
            if (dispatch_single_reason_three_behavior_by_id_candidate(obj, obj->unk103F)) {
                obj->unk1008[0] = 0xFF;
            }
            break;
        default:
            obj->unk1008[0] = 0xFF;
            break;
        }
        break;
    default:
        obj->unk1008[0] = 0xFF;
        break;
    }
    if (obj->unk1008[0] == 0xFF) {
        obj->unk1048 |= 4;
        obj->unk103B = 0;
        set_single_actor_action_and_clear_substates(obj, 0);
        obj->unk1008[0] = 0;
    }
}

/* Not done. */
s32 single_control_primitive_zero_pending_stub(void) {
    return 0;
}

/* Sub-step: holds button 0x400 until action 0x80, then until the second action step or a weapon without
   flag 2. */
s32 hold_single_control_mask_400_until_state_transition_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80) {
            obj->unk1008[2]++;
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        if (obj->act[1] == 1) {
            obj->unk1008[2] = 0xFF;
        }
        if (!(D_006E5940[(u16)obj->unkCA8].flags & 2)) {
            obj->unk1008[2] = 0xFF;
        }
        break;
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    if (obj->unk1008[2] == 0xFF) {
        obj->ctrl.cur |= 0x400;
        obj->unk1008[2] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: waits for action 0. */
s32 wait_single_actor_dynamic_state_zero_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        if (obj->unk54F != 0) {
            break;
        }
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    if (obj->unk1008[2] == 0xFF) {
        obj->unk1008[2] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: table entries 1, then 2 unk1042 times, then 3. */
s32 sequence_single_control_prepare_repeat_finish_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        if (dispatch_single_control_primitive_by_id(obj, 1)) {
            obj->unk1008[1]++;
        }
        break;
    case 2:
        if (obj->unk1042 == 0) {
            obj->unk1008[1]++;
            break;
        }
        if (dispatch_single_control_primitive_by_id(obj, 2)) {
            if (obj->unk1042 == 0) {
                obj->unk1008[1]++;
                break;
            }
            obj->unk1042--;
        }
        break;
    case 3:
        if (dispatch_single_control_primitive_by_id(obj, 3)) {
            obj->unk1008[1]++;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    if (obj->unk1008[1] == 0xFF) {
        obj->unk1008[1] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: walks up to the watched character (backing off when it is behind); 2 when it is within reach. */
s32 approach_single_target_until_near_or_admitted_candidate(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;
    f32 dx;
    f32 dz;
    s16 a;

    if (t == NULL) {
        return 2;
    }
    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        if (single_target_within_descriptor_reach_candidate(obj)) {
            obj->unk1008[2] = 0xFF;
            break;
        }
        dx = t->unk38[0] - obj->unk38[0];
        dz = t->unk38[2] - obj->unk38[2];
        if (dx * dx + dz * dz < 100.0f) {
            return 2;
        }
        if (obj->unk54F != 5) {
            a = func_00346C50(obj->unk38, t->unk38);
            if ((u16)(a - obj->unk92 + 0x4000) >= 0x8000) {
                obj->ctrl.prev[0] = 0;
                obj->ctrl.cur = 0x12;
                obj->ctrl.pressed = 0x12;
            } else {
                obj->ctrl.cur |= 0x11;
                obj->unk92 = a;
            }
        }
        break;
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    if (obj->unk1008[2] == 0xFF) {
        obj->unk1008[2] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: table entry 5 (2: give up the whole step), entry 1, entry 2 unk1042 times, entry 3. */
s32 sequence_single_target_approach_and_repeated_control_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        switch (dispatch_single_control_primitive_by_id(obj, 5)) {
        case 0:
            break;
        case 1:
            obj->unk1008[1]++;
            break;
        case 2:
        default:
            obj->unk1008[0] = 0xFF;
            obj->unk1008[1] = 0xFF;
            break;
        }
        break;
    case 2:
        if (dispatch_single_control_primitive_by_id(obj, 1)) {
            obj->unk1008[1]++;
        }
        break;
    case 3:
        if (obj->unk1042 == 0) {
            obj->unk1008[1]++;
            break;
        }
        if (dispatch_single_control_primitive_by_id(obj, 2)) {
            if (obj->unk1042 == 0) {
                obj->unk1008[1]++;
                break;
            }
            obj->unk1042--;
        }
        break;
    case 4:
        if (dispatch_single_control_primitive_by_id(obj, 3)) {
            obj->unk1008[1] = 0xFF;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    if (obj->unk1008[1] == 0xFF) {
        obj->unk1008[1] = 0;
        return 1;
    }
    return 0;
}

/* Sub-step: entry 1, hold the aim until in reach (single_target_within_descriptor_reach_candidate) or the time limit (unk1046) ends, entry 2
   unk1042 times, entry 3. */
s32 sequence_single_timed_control_then_repeat_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        if (dispatch_single_control_primitive_by_id(obj, 1)) {
            obj->unk1008[1]++;
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        obj->ctrl.pressed |= 0x800;
        if (single_target_within_descriptor_reach_candidate(obj)) {
            obj->unk1008[1]++;
            break;
        }
        if (*(u16 *)obj->unk1046 == 0) {
            obj->unk1008[1] = 4;
            break;
        }
        (*(u16 *)obj->unk1046)--;
        break;
    case 3:
        if (obj->unk1042 == 0) {
            obj->unk1008[1]++;
            break;
        }
        if (dispatch_single_control_primitive_by_id(obj, 2)) {
            if (obj->unk1042 == 0) {
                obj->unk1008[1]++;
                break;
            }
            obj->unk1042--;
        }
        break;
    case 4:
        if (dispatch_single_control_primitive_by_id(obj, 3)) {
            obj->unk1008[1]++;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    if (obj->unk1008[1] == 0xFF) {
        obj->unk1008[1] = 0;
        return 1;
    }
    return 0;
}

/* Not done. */
s32 single_reason_three_behavior_pending_stub(void) {
    return 0;
}

/* Sub-step: runs away from the watched thing while it is within 1000. */
s32 move_single_actor_away_from_target_candidate(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;

    if (t == NULL) {
        obj->unk1008[1] = 0xFF;
    }
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
        obj->unk92 = func_00346C50(obj->unk38, t->unk38) + 0x8000;
    case 1:
        if (D_00385490[obj->kind][t->unk6].dist > 1000.0f) {
            obj->unk1008[1] = 0xFF;
        } else {
            obj->ctrl.cur |= 0x11;
            obj->unk92 = func_00346C50(obj->unk38, t->unk38) + 0x8000;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    if (obj->unk1008[1] == 0xFF) {
        obj->unk1008[1] = 0;
        return 1;
    }
    return 0;
}

/* Nothing to do: done. */
s32 single_reason_three_behavior_two_immediate_complete(void) {
    return 1;
}

/* Nothing to do: done. */
s32 single_reason_three_behavior_three_immediate_complete(void) {
    return 1;
}

/* Nothing to do: done. */
s32 single_reason_three_behavior_four_immediate_complete(void) {
    return 1;
}

/* Not done. */
s32 single_reason_two_behavior_pending_stub(void) {
    return 0;
}

/* wait_single_actor_within_selected_waypoint_radius_candidate. */
s32 single_reason_two_behavior_one_arrival_thunk(DrawObjFull *obj) {
    return wait_single_actor_within_selected_waypoint_radius_candidate(obj);
}

/* Sub-step: until within 50 of unk101C. */
s32 wait_single_actor_within_selected_waypoint_radius_candidate(DrawObjFull *obj) {
    switch (obj->unk1008[1]) {
    case 0:
        obj->unk1008[1]++;
    case 1:
        if (!positions_not_strictly_within_radius(50.0f, obj->unk38, obj->unk101C)) {
            obj->unk1008[1] = 0xFF;
        }
        break;
    default:
        obj->unk1008[1] = 0xFF;
        break;
    }
    if (obj->unk1008[1] == 0xFF) {
        obj->unk1008[1] = 0;
        return 1;
    }
    return 0;
}

/* Runs entry k of the table at 0x839CC0. */
s32 dispatch_single_reason_two_behavior_by_id_candidate(DrawObjFull *obj, s32 k) {
    return jtbl_00839CC0[k](obj, k);
}

/* Runs entry k of the table at 0x839CF0. */
s32 dispatch_single_reason_three_behavior_by_id_candidate(DrawObjFull *obj, s32 k) {
    return jtbl_00839CF0[k](obj, k);
}

/* Clears the step's flags (1 with an item in hand) and keeps get_single_item_priority_without_actor_or_ff of it. */
void snapshot_single_actor_policy_item_status_candidate(DrawObjFull *obj) {
    obj->unk1048 = 0;
    *(u32 *)obj->unk104C = 0;
    if (obj->unkC7C != 0) {
        obj->unk1048 |= 1;
    }
    obj->unk104C[5] = get_single_item_priority_without_actor_or_ff(obj->unkC7C);
}

/* Sets flag 2 when the watched thing isn't the one it chose (unk106E). */
void mark_single_policy_target_identity_change_candidate(DrawObjFull *obj) {
    if ((u8)obj->unk106E == 0xFF) {
        obj->unk1048 |= 2;
    }
    if (&D_003FFCA0[(u8)obj->unk106E] != (Thing *)obj->unk1068) {
        obj->unk1048 |= 2;
    }
}

/* The partner's score: by Player_GetHealthLevel and Player_GetVirusLevel, its status bits 1 and 2 and the item in hand. */
s32 score_single_actor_policy_status_candidate(DrawObjFull *obj) {
    s32 v = 0;

    v += D_00839AF0[Player_GetHealthLevel(obj->kind)];
    v += D_00839B00[Player_GetVirusLevel(obj->kind)];
    if (obj->unkBA0 & 2) {
        v += D_00839B10[0];
    }
    if (obj->unkBA0 & 1) {
        v += D_00839B14[0];
    }
    if (obj->unkC7C != 0) {
        v += get_single_item_signed_policy_score_candidate(obj->unkC7C);
    }
    return v;
}

/* Which of the character's three thresholds n reaches (3, 0, 1; else 2). */
s32 bucket_single_policy_score_by_actor_thresholds(DrawObjFull *obj, u32 n) {
    s32 r;

    if (n >= D_00839B20[obj->unkB98][0]) {
        r = 3;
    } else if (n >= D_00839B24[obj->unkB98][0]) {
        r = 0;
    } else if (n >= D_00839B28[obj->unkB98][0]) {
        r = 1;
    } else {
        r = 2;
    }
    return r;
}

/* Asks collect_sorted_single_cross_room_links_as_bytes_candidate for a way from the nearest place; moves to the link it gives (1: no way). */
s32 start_single_route_to_first_unvisited_room_link_candidate(DrawObjFull *obj, s32 unused) {
    F3 pos;
    u8 link[16];
#ifdef VERSION_F2
    s8 place = find_group_zero_node_with_segment_filter_candidate(obj->unk38, obj->unk1E2, 0);
#else
    s8 place = find_group_zero_node_with_segment_filter_candidate(obj->unk38, obj->unk1E2);
#endif
    u8 *buf = get_single_actor_cross_room_visit_mask(obj->kind);
    SglLink *l;

    if (!collect_sorted_single_cross_room_links_as_bytes_candidate(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], place, link, 0, 0, 0, 0, buf, 0, 1)) {
        return 1;
    }
    l = &D_0084E2A0.links[link[0]];
    copy_single_room_node_xyz(pos.v, l->room, l->place);
    if (set_single_actor_navigation_destination_candidate(obj, pos.v, l->room) == -1) {
        return 1;
    }
    set_single_actor_action_and_clear_substates(obj, 2);
    return 0;
}

/* 1 for type other than 0, or with nothing in hand while the next state is 6. */
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *obj) {
    if (obj->type != 0) {
        return 1;
    }
    if (obj->unkC7C == 0 && obj->unk103B == 6) {
        return 1;
    }
    return 0;
}

/* Whether the partner can take room item `item` (ours or free, in reach of Item_CanTake): classify_single_item_capacity_or_combination_candidate's
   result (2: then plan_single_inventory_keep_or_replace_candidate's); at gets where it goes. */
s32 admit_single_inventory_item_candidate(DrawObjFull *obj, u8 item, u8 *at) {
    ItemSlot *it;
    s32 r;

    *at = 0;
#ifdef VERSION_F2
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 1) {
        return 0;
    }
#endif
    if (item == 0) {
        return 0;
    }
    it = &D_003967D0[item];
    if (!it->active || !(it->flags & 1)) {
        return 0;
    }
    if ((u16)it->owner == 0) {
        if ((u8)it->unk1 != (u8)obj->unk1E2) {
            return 0;
        }
        if (((u8 *)ItemSlot_GetInfo(item))[0x16] != 0) {
            return 0;
        }
    } else if (obj->unk1E2 != D_00306590.unk1C) {
        return 0;
    }
    if (!Item_CanTake(obj->kind, item)) {
        return 0;
    }
    r = (s8)classify_single_item_capacity_or_combination_candidate(obj, item, at);
    if (r != 0 && r == 2) {
        r = (s8)plan_single_inventory_keep_or_replace_candidate(obj, item, at);
    }
    return r;
}

/* Takes item in hand: puts the old one back, makes the new one ours and loads its weapon. */
void change_single_actor_current_item_candidate(DrawObjFull *obj, u8 item) {
    u8 old = obj->unkC7C;

#ifdef VERSION_F2   /* File 2: nothing changes hands with flag 0x2000000 */
    if (obj->unkBA4 & 0x2000000) {
        return;
    }
#endif
    obj->unkC7F = item;
    if (obj->unkC7C != 0) {
        ItemSlot_PutAway(obj->unkC7C);
        obj->unkC7C = 0;
        obj->unkCA8 = 0;
    }
    if (item != 0 && old != item) {
        obj->unkC7C = obj->unkC7F;
        D_003967D0[obj->unkC7C].owner = obj->type == 0 ? obj->kind + 1 : obj->unkBB4 + 5;
        ItemSlot_ShowInHand(obj->unkC7C);
        obj->unkCA8 = Char_GetHeldWeaponKind(obj);
    }
}

/* Whether to switch weapons: nothing usable in hand, or the enemy within the character's range. */
s8 single_current_item_partner_action_should_stop_candidate(DrawObjFull *obj) {
    s32 far;

#ifdef VERSION_F2
    if (obj->unkBA4 & 0x2000000) {
        return 1;
    }
#endif
    if (obj->unkC7C == 0) {
        return 1;
    }
    /* match: the original masks the u8 result again */
    if (!(u8)(s32)find_single_carried_compatible_partner_id_candidate(obj, obj->unkC7C)) {
        return 1;
    }
    if ((u8)obj->unk106E == 0xFF) {
        return 0;
    }
    far = 1;
    if (D_00385490[obj->kind][(u8)obj->unk106E].dist <= D_0083A1F0[obj->unkB98]) {
        far = 0;
    }
    return far ^ 1;
}

/* apply_owned_resource_quantity_pair_operation_candidate of the item in hand with item; 3 also runs remove_actor_inventory_reference_and_detach_selected_instances_candidate. 1 when it did something. */
s32 apply_single_current_item_partner_operation_candidate(DrawObjFull *obj, u8 item) {
    s8 r;

#ifdef VERSION_F2
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
#endif
    if (obj->unkC7C == 0 || item == 0) {
        return 0;
    }
    r = apply_owned_resource_quantity_pair_operation_candidate(obj->unkC7C, item, 0xFF);
    if (r == 3) {
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, item);
    }
    return r != 0;
}

/* match: done = 1 written plainly loads the constant into done's register; the original extends the
   switch's compare constant as an s8 */
static inline s8 DoneVal(s8 v) {
    return v;
}

/* Runs func_00581A00 on the item in hand up to n times (2: the item is used up); 1 when it did anything.
   File 2: nothing while flag 0x2000000 is set, and a finished item of kind 0x1C2 is dropped. */
s8 repeat_single_current_item_operation_bounded_candidate(DrawObjFull *obj, s32 n) {
    s8 done = 0;
    s32 r;
    s32 i;

#ifdef VERSION_F2
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
#endif
    if (obj->unkC7C == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        r = (s8)func_00581A00(obj->unkC7C, obj);
        switch (r) {
        case 0:
            break;
        case 1:
            done = DoneVal(1);
            break;
        case 2:
            done = 1;
            Char_TakeOutItem(obj, obj->unkC7C);
            obj->unkC7C = 0;
            obj->unkCA8 = Char_GetHeldWeaponKind(obj);
            Char_TidyItems(obj);
            break;
        case 3:
            done = 1;
#ifdef VERSION_F2
            if (D_003967D0[obj->unkC7C].unk6 == 0x1C2) {
                ItemSlot_PutAway(obj->unkC7C);
                obj->unkC7C = 0;
                obj->unkCA8 = Char_GetHeldWeaponKind(obj);
                Char_TidyItems(obj);
            }
#endif
            break;
        }
        if ((s8)r != 1) {
            break;
        }
    }
    return done;
}

/* The bonus for the item in hand: by its class (ItemSlot_TestFlags 0xF000) and count; 5 with nothing. */
s8 get_single_item_signed_policy_score_candidate(u8 item) {
    s8 r = 0;
    ItemSlot *it;
    s32 i;
    WeaponRank *t;

    if (item == 0) {
        return 5;
    }
    it = &D_003967D0[item];
    if (it == NULL || !it->active) {
        return 0;
    }
    switch (ItemSlot_TestFlags(item, 0xF000)) {
    case 0x1000:
        t = D_00839D50;
        break;
    case 0x2000:
        t = D_00839DF0;
        break;
    case 0x4000:
        t = D_00839ED0;
        break;
    case 0x8000:
        t = D_00839FD0;
        break;
    default:
        return 0;
    }
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (it->unk6 == t[i].id && it->unk24 >= (s16)t[i].min && it->unk24 <= (s16)t[i].max) {
            r = t[i].unk5;
            break;
        }
    }
    return r;
}

/* get_single_inventory_priority_byte_candidate's score of weapon item (0xFF: none or no weapon). */
u8 get_single_item_priority_without_actor_or_ff(u8 item) {
    u8 score = 0xFF;

    if (item == 0) {
        return 0xFF;
    }
    if (ItemSlot_TestFlags(item, 1)) {
        score = get_single_inventory_priority_byte_candidate(NULL, item);
    }
    return score;
}

/* The rounds the partner carries that go with item (Item_GetCombineKind 1 or 12). */
s16 sum_single_carried_compatible_item_quantities_candidate(DrawObjFull *obj, u8 item) {
    u8 slots[8];
    s32 i;
    s32 n;
    s16 sum;
    s16 k;

    sum = 0;
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif

    for (i = 0; i < n; i++) {
        if (slots[i] != 0 && slots[i] != item) {
            k = Item_GetCombineKind(item, slots[i]);
            if (k == 1 || k == 0xC) {
                sum += D_003967D0[slots[i]].unk24;
            }
        }
    }
    return sum;
}

/* The best weapon among items (not 0x135, 0x20): those with weapon flag 0x10 first; -1 when none. */
s8 select_single_candidate_index_by_compatible_priority_candidate(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 k;
    s8 shot = -1;
    s8 other = -1;
    u8 bestOther = 0xFF;
    u8 bestShot = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = D_003967D0[items[i]].unk6;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                k = func_00584800(items[i]);
                if (k != 0) {
                    score = get_single_inventory_priority_byte_candidate(obj, items[i]);
                    if (D_006E5940[k].flags & 0x10) {
                        if (score < bestShot) {
                            bestShot = score;
                            shot = i;
                        }
                    } else if (score < bestOther) {
                        bestOther = score;
                        other = i;
                    }
                }
            }
        }
    }
    if (shot < 0) {
        if (other >= 0) {
            shot = other;
        }
    }
    return shot;
}

/* The best weapon among items (not 0x135, 0x20) by get_single_inventory_priority_byte_candidate; -1 when none. */
s8 select_single_mask_one_candidate_index_by_priority_candidate(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = D_003967D0[items[i]].unk6;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                score = get_single_inventory_priority_byte_candidate(obj, items[i]);
                if (score < best) {
                    best = score;
                    found = i;
                }
            }
        }
    }
    return found;
}

/* The best of items with flag 4 by get_single_inventory_priority_byte_candidate; -1 when none. */
s8 select_single_mask_four_candidate_index_by_priority_candidate(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 4)) {
            score = get_single_inventory_priority_byte_candidate(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* The best loaded one of items with flags 0xC02. */
s8 select_single_nonempty_mask_c02_candidate_index_candidate(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && D_003967D0[items[i]].unk24 != 0 && ItemSlot_TestFlags(items[i], 0xC02)) {
            score = get_single_inventory_priority_byte_candidate(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* The best of items with flags 0x218. */
s8 select_single_mask_218_candidate_index_by_priority_candidate(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 0x218)) {
            score = get_single_inventory_priority_byte_candidate(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* Per key (a room and variant): rows of (a, b) with four values, ending with a == 0xFF. */
typedef struct {
    u8 a;
    u8 b;
#ifdef VERSION_F2
    u8 f2_unk2;
#endif
    u8 val[4];
} WayRow;

typedef struct {
    s32 key;            /* -1 ends */
    WayRow *rows;
} WayTable;

extern WayTable D_008391A0[];

/* The value in column col of the first row from r that is for (a, b); 0 when there is none. */
/* match: kept apart as an inline; written in one body, 0xFF isn't loaded once before the loop */
static inline s32 WayValue(WayRow *r, s32 a, s32 b, s32 col) {
    while (r->a != 0xFF) {
        if (r->a == a && r->b == b) {
            return r->val[col];
        }
        r++;
    }
    return 0;
}

/* The value in column col for (a, b) under key; 0 when there is none. */
s32 lookup_single_keyed_six_byte_policy_value_candidate(s32 key, s32 a, s32 b, s32 col) {
    WayTable *t;
    WayRow *r = NULL;

    for (t = D_008391A0; t->key != -1; t++) {
        if (t->key == key) {
            r = t->rows;
            break;
        }
    }
    if (r == NULL) {
        return 0;
    }
    return WayValue(r, a, b, col);
}

/* What the way into place of room is: 4, 5, 8, 9 or 11 from the ways of the places it leads to, else by its
   switch; -1 when nothing. */
#ifdef NON_MATCHING   /* registers differ */
s32 classify_single_node_reverse_edge_action_candidate(s32 room, s32 place) {
    SglPlace *p = &D_0084E2B0[room].places[place];
    SglPlace *q;
    SglSwitch *sw;
    s32 r = -1;
    s32 i;
    s32 j;

    if (p->n <= 0) {
        return -1;
    }
    for (i = 0; i < p->n && r == -1; i++) {
        q = &D_0084E2B0[room].places[p->next[i]];
        for (j = 0; j < q->n; j++) {
            if (q->next[j] == place) {
                switch ((u8)q->kind[j]) {
                case 4:
                case 5:
                case 8:
                case 9:
                    r = q->kind[j];
                    break;
                case 11:
                case 12:
                    return 11;
                }
            }
        }
    }
    if (r == -1 && p->sw != -1) {
        sw = &D_0084E2B0[room].sw[p->sw];
        switch (sw->kind) {
        case 0:
            return 4;
        case 1:
            return 5;
        case 6:
            switch (sw->id2) {
            case 4:
                return 8;
            case 5:
                r = 9;
                break;
            }
            break;
        }
    }
    return r;
}
#endif

#ifdef NON_MATCHING   /* the first switch's shape and registers differ */
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void initialize_actor_room_and_dispatch_matching_scene_placement_candidate(DrawObjFull *obj, u16 room, u8 id, u8 kind);
void Player_RoomStartOwn(DrawObjFull *obj);
void func_006CCDA0(DrawObjFull *obj);
s32 find_chained_action_twelve_neighbor_candidate(DrawObjFull *obj, s32 room, s32 place);
s32 get_single_actor_effective_destination_node_candidate(DrawObjFull *obj);

/* Takes the way from the partner's place by what it is (classify_single_node_reverse_edge_action_candidate: 4 and 5 doors, 8 and 9 passages,
   11 a pair of places): how 1 goes through it into the other room, how 0 only asks. The room it leads to,
   -1 when it can't. */
s32 query_or_execute_single_cross_room_action_candidate(DrawObjFull *obj, s32 how) {
    s32 room;
    s32 id;
    s32 at;
    s32 type;
    SglLink *l;

    if (obj->unkBA0 & 8) {
        return -1;
    }
    if (obj->unkBA0 & PARTNER_NO_LINKS) {
        return -1;
    }
#ifdef VERSION_F2
    switch ((u8)classify_single_node_reverse_edge_action_candidate(obj->unk1E2, find_nearest_group_zero_room_node_candidate(obj->unk38, obj->unk1E2, 0))) {
#else
    switch ((u8)classify_single_node_reverse_edge_action_candidate(obj->unk1E2, find_nearest_group_zero_room_node_candidate(obj->unk38, obj->unk1E2))) {
#endif
    case 8:
        l = find_admitted_single_cross_room_link_candidate(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        type = 4;
        room = l->toRoom;
        at = l->toPlace;
        id = l->unk8 | 0x80;
        break;
    case 9:
        l = find_admitted_single_cross_room_link_candidate(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        type = 4;
        break;
    case 4:
        l = find_admitted_single_cross_room_link_candidate(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        if (room == D_003065AC[0]) {
            switch (classify_interaction_status_from_room_masks_and_scene_slot_state_candidate((u16)id)) {
            case 2:
            case 3:
            case 5:
                return -1;
            case 1:
            case 4:
                type = 1;
                break;
            case 6:
                type = 5;
                break;
            }
        }
        break;
    case 5:
        l = find_admitted_single_cross_room_link_candidate(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], obj->unk100C);
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = l->toPlace;
        type = 2;
        break;
    case 11:
        l = find_admitted_single_cross_room_link_candidate(obj, obj->unk1E2, D_0048AEB0[obj->unk1E2], get_single_actor_effective_destination_node_candidate(obj));
        if (l == NULL) {
            return -1;
        }
        room = l->toRoom;
        id = l->unk8;
        at = find_chained_action_twelve_neighbor_candidate(obj, room, l->toPlace);
        type = 6;
        break;
    default:
        return -1;
    }
    switch (how) {
    default:
        return room;
    case 0:
        break;
    case 1:
        obj->unk100C = at;
        initialize_actor_room_and_dispatch_matching_scene_placement_candidate(obj, room, id, type);
        if (type == 6 && obj->unk1E2 == obj->unk1058) {
            obj->unk105A = 1;
        }
        if (obj->unk1E2 == D_003065AC[0]) {
            Player_RoomStartOwn(obj);
        } else {
            copy_single_room_node_xyz(obj->unk38, obj->unk1E2, obj->unk100C);
        }
        func_006CCDA0(obj);
        obj->unk1054 = 0;
        break;
    }
    return room;
}
#endif

/* Table entries that only pass on to a step (0x823DA0-0x833130). */

s32 run_single_actor_target_policy_cycle_candidate(DrawObjFull *obj);
void run_single_target_policy_category_one_bucket_zero_candidate(DrawObjFull *obj);
void run_single_target_policy_randomized_category_one_candidate(DrawObjFull *obj);
void run_single_target_policy_category_two_bucket_one_candidate(DrawObjFull *obj);
void single_target_policy_category_two_bucket_two_thunk(DrawObjFull *obj);
void run_single_target_policy_category_three_bucket_zero_candidate(DrawObjFull *obj);

/* Not done. */
s32 single_actor_goal_zero_returns_zero(void) {
    return 0;
}

/* Moving step 0x82C8C0. */
void single_actor_goal_five_target_policy_adapter(DrawObjFull *obj) {
    run_single_actor_target_policy_cycle_candidate(obj);
}

/* Thinking step 0x82D030. */
void single_target_policy_category_two_bucket_zero_thunk(DrawObjFull *obj) {
    run_single_target_policy_category_one_bucket_zero_candidate(obj);
}

/* Thinking step 0x82D350. */
void single_target_policy_category_two_bucket_two_thunk(DrawObjFull *obj) {
    run_single_target_policy_randomized_category_one_candidate(obj);
}

/* Thinking step 0x82D860. */
void single_target_policy_category_three_bucket_one_thunk(DrawObjFull *obj) {
    run_single_target_policy_category_three_bucket_zero_candidate(obj);
}

/* The same. */
void single_target_policy_category_three_bucket_two_thunk(DrawObjFull *obj) {
    run_single_target_policy_category_three_bucket_zero_candidate(obj);
}

/* Thinking step 0x82D030. */
void single_target_policy_category_four_bucket_zero_thunk(DrawObjFull *obj) {
    run_single_target_policy_category_one_bucket_zero_candidate(obj);
}

/* Thinking step 0x82D690. */
void single_target_policy_category_four_bucket_one_thunk(DrawObjFull *obj) {
    run_single_target_policy_category_two_bucket_one_candidate(obj);
}

/* Thinking step 0x82D850. */
void single_target_policy_category_four_bucket_two_thunk(DrawObjFull *obj) {
    single_target_policy_category_two_bucket_two_thunk(obj);
}

/* 1 in actions above 5, with flags 0x30000 or status 0x200. */
s32 single_actor_dynamic_state_busy_candidate(DrawObjFull *obj) {
    switch (obj->unk54F) {
    case 0:
    case 1:
    case 2:
    case 3:
#ifndef VERSION_F2
    case 4:
#endif
    case 5:
        break;
    default:
        return 1;
    }
    if (obj->unkBA4 & 0x30000) {
        return 1;
    }
#ifdef VERSION_F2
    return (obj->unkBA0 & 0x400) != 0;
#else
    return (obj->unkBA0 & 0x200) != 0;
#endif
}

s32 apply_active_resource_pair_recipe_types_three_four_candidate(u8 a, u8 b);

/* The one with two hands for items (unkB98 6) takes item into its second set; its owner (if any) gives it up. */
s32 acquire_single_character_six_extra_inventory_item_candidate(DrawObjFull *obj, u8 item, u8 at) {
    s32 r = 0;
    u16 own;
    DrawObjFull *p;
    s32 kind;

    if (obj->unkB98 != 6) {
        return 0;
    }
    own = D_003967D0[item].owner;
    /* match: the character kind is read into a local before the call, and `own` is reused for unkB98 in the last
       call; without them the two argument loads of that call are scheduled the other way round. */
    kind = obj->kind;
    if ((s8)ItemSlot_PickUp(item, kind) == 1) {
        Char_AddExtraItem(obj, item);
        if (own != 0) {
            p = &D_00476DD0[own - 1];
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(p, item);
            Char_TidyItems(p);
            obj->unkD92 |= 1;
            obj->unkDA2 = item;
            obj->unkDA3 = own;
            if (is_locally_controlled_actor_candidate(p) == 1) {
                D_0038968E[0]++;
#ifdef VERSION_F2   /* File 2 notes the character and model */
                func_0034B7D0(10, D_003967D0[item].unk6, (u16)((obj->unkB98 & 0xF) << 12 | (obj->unkBB4 & 0xFFF)));
#else
                own = obj->unkB98;
                func_0034B7D0(10, D_003967D0[item].unk6, own);
#endif
            }
        }
        r = 1;
    }
    return r;
}

/* Combines item with at (apply_active_resource_pair_recipe_types_three_four_candidate; 2: its owner gives it up first); 1 when it did, noted in unkD92. */
s32 combine_single_inventory_item_with_partner_candidate(DrawObjFull *obj, u8 item, u8 at) {
    s32 r = 0;
    u16 own;
    DrawObjFull *p;
    s32 k;

    if (at == 0) {
        return 0;
    }
    own = D_003967D0[item].owner;
    k = (s8)apply_active_resource_pair_recipe_types_three_four_candidate(at, item);
    if (k != 0) {
        if (k == 2 && own > 0) {
            p = &D_00476DD0[own - 1];
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(p, item);
            Char_TidyItems(p);
            if (is_locally_controlled_actor_candidate(p) == 1) {
                D_0038968E[0]++;
#ifdef VERSION_F2   /* File 2 notes the character and model */
                func_0034B7D0(10, D_003967D0[item].unk6, (u16)((obj->unkB98 & 0xF) << 12 | (obj->unkBB4 & 0xFFF)));
#else
                func_0034B7D0(10, D_003967D0[item].unk6, obj->unkB98);
#endif
            }
        }
        r = 1;
        obj->unkD92 |= 0x100;
        obj->unkDA2 = item;
        obj->unkDA3 = at;
        obj->unkDA4 = own;
    }
    return r;
}

/* Thinking step while down (action 0x3B): every 180 frames (first after 10) queue_single_actor_reaction_from_policy_candidate 2, then 3. */
s32 run_single_actor_state_3b_periodic_reaction_goal_candidate(DrawObjFull *obj) {
    if (obj->unk54F != 0x3B) {
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        set_single_actor_action_and_clear_substates(obj, 0);
        return 0;
    } else {
#ifdef VERSION_F2
        if (obj->f2_unk10BA & 0x400) {
            obj->ctrl.pressed = 0x10;
            obj->ctrl.cur = 0x10;
        }
#endif
        if (obj->unkFFC[0] == 0) {
            obj->unkFFC[0]++;
            obj->unk1000[0] = 10;
            obj->unk1000[1] = 180;
        }
        if (obj->unk1000[0] != 0) {
            obj->unk1000[0]--;
        } else {
            obj->unk1000[0] = obj->unk1000[1];
            if (obj->unkFFC[1] == 0) {
                obj->unkFFC[1]++;
                queue_single_actor_reaction_from_policy_candidate(obj, 2);
                return 0;
            } else {
                queue_single_actor_reaction_from_policy_candidate(obj, 3);
            }
        }
    }
    return 0;
}

s32 test_single_actor_goal_interruption_mask_candidate(DrawObjFull *obj, s32 mask);
s32 test_other_single_actor_busy_state_candidate(s32 obj, DrawObjFull *other);
s32 service_single_actor_inventory_event_mask_candidate(DrawObjFull *obj);
s32 test_single_actor_busy_state_candidate(DrawObjFull *obj);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *obj, u16 v);
s32 advance_single_actor_navigation_candidate(DrawObjFull *obj);
s32 set_single_actor_navigation_destination_candidate(DrawObjFull *obj, f32 *pos, s32 room);

/* The partner's step following the player: walks to it while it can (select_single_character_seven_item_for_other_actor_candidate), waits near it (within
   80) for 300 frames and gives up; 1 while service_single_actor_inventory_event_mask_candidate takes over. */
s32 run_single_actor_character_specific_reference_item_goal_candidate(DrawObjFull *obj) {
    s32 quit = 0;
    DrawObjFull *p = &D_00476DD0[0];
    f32 dist = D_00386110[obj->kind][D_00476DD0[0].kind].dist;
    F3 pos;
    u8 item;

    if (test_single_actor_goal_interruption_mask_candidate(obj, 0xF86)) {
        quit = 1;
    }
    if (test_other_single_actor_busy_state_candidate((s32)obj, p)) {
        quit = 1;
    }
    if (p->unk1E2 != obj->unk1E2) {
        quit = 1;
    }
    if (quit) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        return 0;
    }
    quit = 0;
    switch (obj->unkFFC[0]) {
    case 0:
        obj->unk1000[0] = 300;
        if (dist <= 80.0f) {
            obj->unkFFC[0] = 2;
            set_single_actor_action_and_clear_substates(obj, 0xA);
        } else {
            obj->unkFFC[0]++;
            pos = *(F3 *)p->unk38;
            if (set_single_actor_navigation_destination_candidate(obj, pos.v, p->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(obj, 2);
        }
        break;
    case 1:
        if (select_single_character_seven_item_for_other_actor_candidate(obj, p, &item) == 0) {
            quit = 1;
            break;
        }
        obj->unk105A = advance_single_actor_navigation_candidate(obj);
        if (obj->unk105A < 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
            return 0;
        }
        if (dist <= 80.0f) {
            if (!test_single_actor_busy_state_candidate(obj)) {
                obj->unkFFC[0]++;
                set_single_actor_action_and_clear_substates(obj, 0xA);
            }
        } else if (obj->unk105A == 1 && obj->unkFF8 == 0) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
        }
        break;
    case 2:
        if (obj->unk1000[0] == 0) {
            obj->unkFFC[0]++;
            obj->unk1008[0]++;
        } else {
            obj->unk1000[0]--;
        }
        /* fallthrough */
    case 3:
        if (obj->unk54F != 0x12) {
            obj->unk1096 = 0xF;
            if (service_single_actor_inventory_event_mask_candidate(obj)) {
                return 1;
            }
            quit = 1;
        }
        break;
    }
    if (quit) {
        set_single_actor_action_and_clear_substates(obj, 0);
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}
