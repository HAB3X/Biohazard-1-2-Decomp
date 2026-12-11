/* Item lookups by slot. */

#include "common.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "gamedecl.h"

extern ItemInfo D_00717580;     /* (for no type) */
extern u8 *D_0023BDB8;
extern u8 D_0048AC10[];
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void *memset(void *p, s32 c, u32 n);

s32 transform_resource_to_template_half(DrawObjFull *o, u8 slot);
void route_resource_operation_state_message_candidate(u8 slot, s32 player, s32 value);
void rebind_resource_instance_content_and_indexed_blocks_candidate(void *obj, u16 id);
s16 ItemSlot_GetFullCount(u8 i);
s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *p);

/* The flags of item slot i's type that are in mask; 0 for an empty slot. */
s32 ItemSlot_TestFlags(u8 i, s32 mask) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return mask & D_00716980[e->type].flags;
}

/* The weapon kind of item slot i's type; -1 for an empty slot. */
s8 func_00584790(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    return D_00716980[e->type].weapon;
}

/* Byte 0xF of item slot i's type; 0 for an empty slot. */
s8 func_00584800(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return D_00716980[e->type].unkF;
}

/* By item id (ids from 10000 are id % 100 + 500). */
s8 Item_TypeOfId(s16 id) {
    if (id >= 10000) {
        id = id % 100 + 500;
    }
    if (id < 0 || id >= 600) {
        return 0;
    }
    return D_00716510[id];
}

/* The type info of the item in slot i. */
ItemInfo *ItemSlot_GetInfo(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0 || e->type == 0xFF) {
        return &D_00717580;
    }
    return &D_00716980[e->type];
}

/* (Room 0x29) the timed items (id 0x3717) o has on it count down (0xC84; 0xC88 too for
   character 6); one at 0 that transform_resource_to_template_half takes goes through route_resource_operation_state_message_candidate. 1 when one did. */
#ifdef VERSION_F2
s32 tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(void) {
#else
s32 tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(DrawObjFull *o) {
    s32 i;
    s32 r = 0;
    ItemSlot *it;
    u8 *p;
    u8 s;

    if (o == NULL) {
#endif
        return 0;
    }
#ifndef VERSION_F2
    if (D_00306590.unk1A != 0x29) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        p = &o->unkC84[i];
        if (*p != 0) {
            it = &D_003967D0[*p];
            if (it->unk6 == 0x3717) {
                if (it->unk24 >= 0) {
                    it->unk24--;
                }
                if (it->unk24 == 0) {
                    s = *p;
                    if ((s8)transform_resource_to_template_half(o, s)) {
                        route_resource_operation_state_message_candidate(s, o->kind, 5);
                        r = 1;
                    }
                }
            }
        }
    }
    if (o->unkB98 == 6) {
        for (i = 0; i < 0x20; i++) {
            p = &o->unkC88[i];
            if (*p != 0) {
                it = &D_003967D0[*p];
                if (it->unk6 == 0x3717) {
                    if (it->unk24 >= 0) {
                        it->unk24--;
                    }
                    if (it->unk24 == 0) {
                        s = *p;
                        if ((s8)transform_resource_to_template_half(o, s)) {
                            route_resource_operation_state_message_candidate(s, o->kind, 5);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}
#endif

/* Slot e now holds item id: its type, and its thing in the room's look. */
void ItemSlot_SetItem(ItemSlot *e, s16 id) {
    e->unk6 = id;
    e->type = Item_TypeOfId(id);
    if (e->obj != NULL) {
        rebind_resource_instance_content_and_indexed_blocks_candidate(e->obj, id);
    }
}

/* Turns the carried item in slot i into item id (with its count, ItemSlot_GetFullCount); 1 if done. */
s32 ItemSlot_ChangeItem(u8 i, s16 id) {
    ItemSlot *e = &D_003967D0[i];
    s32 r = 0;

    if (e->active == 0) {
        return 0;
    }
    if (e->unk6 == id) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        ItemSlot_SetItem(e, id);
        e->unk24 = ItemSlot_GetFullCount(i);
        r = 1;
    }
    return r;
}

#ifdef VERSION_F2
typedef struct {
    s16 max;
    u8 pad[0x16];
} ItemMaxView;
extern ItemMaxView D_0075D108[];
#endif
/* A full stack of the item in slot i (item 0x3717: 1200, or 600 with option unkC). */
s16 ItemSlot_GetFullCount(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
#ifdef VERSION_F2
    return D_0075D108[e->type].max;
#else
    if (e->unk6 == 0x3717) {
        return D_00306590.unkC != 0 ? 0x258 : 0x4B0;
#endif
    }
#ifndef VERSION_F2
    return D_00716980[e->type].max;
}
#endif

/* Online: sends message 9/8 (item slot, player, value) to the others with func_001AF000 5. */

/* The nearest pickup (kind 0x3200, active, its item present) to pos within 100 in height: its
   place into out and its item slot returned; 0 when none. */
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    f32 best = 10000;
    u8 r = 0;
    u8 *p;
    u8 *hit = NULL;
    f32 d;

    p = D_0023BDB8;
    goto test;
loop:
#ifdef VERSION_F2
    if ((s8)p[0] != 0 && (s8)p[1] != 0 && FIELD(p, u16, 0x36) == 0x2B01 && *(s8 *)&D_003967D0[p[0x240]] != 0 &&
        flAbs(pos[1] - FIELD(p, f32, 0x204)) < 200.0f) {
#else
    if ((s8)p[0] != 0 && (s8)p[1] != 0 && FIELD(p, u16, 0x36) == 0x3200 && *(s8 *)&D_003967D0[p[0x240]] != 0 &&
        flAbs(pos[1] - FIELD(p, f32, 0x204)) < 100.0f) {
#endif
        d = flvecCalcDistance(pos, (f32 *)(p + 0x200));
        if (d < best) {
            best = d;
            hit = p;
        }
    }
    p = FIELD(p, u8 *, 0x1C);
test:
    if (p != NULL) {
        goto loop;
    }
    if (hit != NULL) {
        *(Vec3 *)out = *(Vec3 *)(hit + 0x200);
        r = hit[0x240];
    }
    return r;
}

#ifdef NON_MATCHING   /* the original's jump table is indexed with addi, ours with addiu */

/* After combining (kind, giving item arg), the file notes it unlocks for o's character
   (func_0034B7D0): character 3's (kinds 15/16) and 4's (17-19), anyone's 0x19. */
void record_local_actor_resource_recipe(s16 kind, s16 arg, s16 x, DrawObjFull *o) {
    u8 c;

    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    c = o->unkB98;
    if (c == 3 && (kind == 15 || kind == 16)) {
        switch (arg) {
        case 0x136:
            func_0034B7D0(0x13, (u16)x, 0);
            return;
        case 0x13A:
            func_0034B7D0(0x14, (u16)x, 0);
            return;
        case 0x137:
            func_0034B7D0(0x15, (u16)x, 0);
            return;
        case 0x13B:
            func_0034B7D0(0x16, (u16)x, 0);
            return;
        case 0x13C:
            func_0034B7D0(0x17, (u16)x, 0);
            return;
        case 0x13D:
            func_0034B7D0(0x18, (u16)x, 0);
            return;
        }
        return;
    }
    if (c == 4 && ((u32)(kind - 0x11) < 2 || kind == 0x13)) {
        switch (arg) {
        case 0x71:
            func_0034B7D0(0x1A, 0, 0);
            return;
        case 0x1D:
            func_0034B7D0(0x1B, 0, 0);
            return;
        case 0x73:
            func_0034B7D0(0x1C, 0, 0);
            return;
        case 1:
        case 0:
            func_0034B7D0(0x1D, 0, 0);
            return;
        case 0xB:
            func_0034B7D0(0x1E, 0, 0);
            return;
        }
        return;
    }
    if ((kind == 9 || kind == 10) && arg == 0x72) {
        func_0034B7D0(0x19, 0, 0);
    }
}
#endif

/* Sets (on 0) or clears the top flag of item slot i's room object. */
void set_resource_instance_high_flag(u8 i, s8 on) {
    ItemSlot *e = &D_003967D0[i];
    ItemObj *o;

    if (e->active == 0) {
        return;
    }
    o = e->obj;
    if (o == NULL) {
        return;
    }
    if (on == 0) {
        o->flags |= 0x80000000;
    } else {
        o->flags &= 0x7FFFFFFF;
    }
}

/* The first item slot in use with flag 1 that holds item id and has an owner; out gets the
   owner's number. NULL when there is none. */
ItemSlot *ItemSlot_FindOwned(s16 id, s16 *out) {
    ItemSlot *e = D_003967D0;
    s32 i;

    for (i = 0; i < 0x100; i++, e++) {
        if (e->active != 0 && (e->flags & 1) && e->unk6 == id && (u16)e->owner > 0) {
            *out = (u16)e->owner - 1;
            return e;
        }
    }
    return NULL;
}

/* Uses one of item slot's count for o; at 0 the item leaves o's inventory and its slot. */
void ItemSlot_UseOne(DrawObjFull *o, s32 slot) {
    ItemSlot *e;

    if (o != NULL) {
        e = &D_003967D0[(u16)slot];
        if (e->active != 0) {
            e->unk24--;
            if (e->unk24 <= 0) {
                remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, slot);
                Char_TidyItems(o);
                ItemSlot_UseUp(slot);
            }
        }
    }
}

/* The byte at 0xA of item slot i's type when the type has flag 0x10; -1 otherwise. */
s8 get_resource_template_signed_byte(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (ItemSlot_TestFlags(i, 0x10) == 0) {
        return -1;
    }
    return (s8)D_00716980[e->type].unkA[0];
}

/* The class of item slot i by its type's flags: 1 (flag 4), 2 (flag 1), 3 (flag 2), else 4; 0
   for an empty slot. */
s32 ItemSlot_GetClass(u8 i) {
    ItemSlot *e = &D_003967D0[i];
    u32 flags;
    s32 r;

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    flags = D_00716980[e->type].flags;
    if (flags & 4) {
        r = 1;
    } else if (flags & 1) {
        r = 2;
    } else if (flags & 2) {
        r = 3;
    } else {
        r = 4;
    }
    return r;
}

/* Takes id out of bank's list of 8 resource ids and regroups the rest by kind (4 kinds, at most 12 kept). 1 when id was in the list. */
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 bank, u8 id);
#ifdef NON_MATCHING   /* about 60 words differ: the original keeps the loop index and slot id in a-registers across the ItemSlot_TypeInfo call (frame 0x60, only s0/s1 saved); here they land in s registers (frame 0x70), and the later loops follow */
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 bank, u8 id) {
    struct {
        s32 n[4];
        u8 l[4][8];
    } g;
    s8 found = 0;
    s32 i, j, k;
    u8 *list;
    u8 s;
    u8 k8;

    memset(&g, 0, sizeof(g.n));
    list = D_0048AC10 + bank * 8 + 0x11D2;
    for (i = 0; i < 8; i++) {
        s = list[i];
        if (s != 0) {
            if (s == id) {
                found = 1;
            } else if (D_003967D0[s].active != 0) {
                k8 = ItemSlot_TypeInfo(&D_003967D0[s])->unk15[0];
                g.l[k8][g.n[k8]] = s;
                g.n[k8]++;
            }
        }
    }
    if (found == 0) {
        return 0;
    }
    memset(list, 0, 8);
    k = 0;
    for (i = 3; i >= 0; i--) {
        for (j = 0; j < g.n[i] && k < 0xC; j++) {
            list[k++] = g.l[i][j];
        }
    }
    return found;
}
#endif
