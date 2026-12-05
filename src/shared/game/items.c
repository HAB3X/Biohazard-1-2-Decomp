#include "common.h"
#include "item.h"

/* Item lookups by slot. */

s32 func_00583EA0(u8 i, s32 mask) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    return mask & D_00716980[e->type].flags;
}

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

extern s8 D_00716510[600];

/* By item id (ids from 10000 are id % 100 + 500). */
s8 func_00583D60(s16 id) {
    if (id >= 10000) {
        id = id % 100 + 500;
    }
    if (id < 0 || id >= 600) {
        return 0;
    }
    return D_00716510[id];
}

extern ItemInfo D_00717580;     /* (for no type) */

/* The type info of the item in slot i. */
ItemInfo *func_00583E30(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0 || e->type == 0xFF) {
        return &D_00717580;
    }
    return &D_00716980[e->type];
}

#include "object.h"
#include "options.h"

s32 func_00584440(DrawObjFull *o, u8 slot);
void func_00585370(u8 slot, s32 player, s32 a);

/* (Room 0x29) the timed items (id 0x3717) o has on it count down (0xC84; 0xC88 too for
   character 6); one at 0 that func_00584440 takes goes through func_00585370. 1 when one did. */
s32 func_00585EF0(DrawObjFull *o) {
    s32 i;
    s32 r = 0;
    ItemSlot *it;
    u8 *p;
    u8 s;

    if (o == NULL) {
        return 0;
    }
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
                    if ((s8)func_00584440(o, s)) {
                        func_00585370(s, o->kind, 5);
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
                        if ((s8)func_00584440(o, s)) {
                            func_00585370(s, o->kind, 5);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}

void func_00561160(void *obj, u16 id);
s16 func_00584910(u8 i);

/* Slot e now holds item id: its type, and its thing in the room's look. */
void func_00584740(ItemSlot *e, s16 id) {
    e->unk6 = id;
    e->type = func_00583D60(id);
    if (e->obj != NULL) {
        func_00561160(e->obj, id);
    }
}

/* Turns the carried item in slot i into item id (with its count, func_00584910); 1 if done. */
s32 func_005846A0(u8 i, s16 id) {
    ItemSlot *e = &D_003967D0[i];
    s32 r = 0;

    if (e->active == 0) {
        return 0;
    }
    if (e->unk6 == id) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        func_00584740(e, id);
        e->unk24 = func_00584910(i);
        r = 1;
    }
    return r;
}

/* A full stack of the item in slot i (item 0x3717: 1200, or 600 with option unkC). */
s16 func_00584910(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return 0;
    }
    if (e->type == 0xFF) {
        return 0;
    }
    if (e->unk6 == 0x3717) {
        return D_00306590.unkC != 0 ? 0x258 : 0x4B0;
    }
    return D_00716980[e->type].max;
}
s32 func_001AF510(void);
void func_001AF000(s32 cmd, u8 *data, s32 a, s32 size);

/* Online: sends message 9/8 (a, b, c) with func_001AF000 5. */
void func_00585370(u8 a, s32 b, s32 c);
#ifdef NON_MATCHING   /* 9 off: the original stores slot unmasked (callers see a u8 parameter, the body an int) */
void func_00585370(u8 a, s32 b, s32 c) {
    u8 m[0x30];

    if (func_001AF510()) {
        m[0] = 9;
        m[1] = 8;
        *(s16 *)&m[4] = a;
        m[6] = b;
        m[7] = c;
        func_001AF000(5, m, 0, 4);
    }
}
#endif
extern u8 *D_0023BDB8;
f32 flAbs(f32 x);
f32 flvecCalcDistance(const f32 *a, const f32 *b);

/* The nearest pickup (kind 0x3200, active, its item present) to pos within 100 in height: its
   place into out and its item slot returned; 0 when none. */
u8 func_00585620(f32 *pos, f32 *out);
u8 func_00585620(f32 *pos, f32 *out) {
    /* match: the loop is written with gotos because that form compiles to the original. */
    f32 best = 10000;
    u8 r = 0;
    u8 *p;
    u8 *hit = NULL;
    f32 d;

    p = D_0023BDB8;
    goto test;
loop:
    if ((s8)p[0] != 0 && (s8)p[1] != 0 && FIELD(p, u16, 0x36) == 0x3200 && *(s8 *)&D_003967D0[p[0x240]] != 0
        && flAbs(pos[1] - FIELD(p, f32, 0x204)) < 100.0f) {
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





s32 func_001AF540(DrawObjFull *o);
void func_0034B7D0(s32 a, s32 b, s32 c);

#ifdef NON_MATCHING   /* the original's jump table is indexed with addi */
/* After combining (kind, giving item arg), the file notes it unlocks for o's character
   (func_0034B7D0): character 3's (kinds 15/16) and 4's (17-19), anyone's 0x19. */
void func_005861E0(s16 kind, s16 arg, s16 x, DrawObjFull *o) {
    u8 c;

    if (func_001AF540(o) == 0) {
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
void func_00585300(u8 i, s8 on) {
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
ItemSlot *func_00584500(s16 id, s16 *out) {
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

#include "object.h"

s32 func_005C1430(DrawObjFull *o, u8 slot);
void func_005C15E0(DrawObjFull *p);
void func_005815C0(u8 slot);

/* Uses one of item slot's count for o; at 0 the item leaves o's inventory and its slot. */
void func_00584000(DrawObjFull *o, s32 slot) {
    ItemSlot *e;

    if (o != NULL) {
        e = &D_003967D0[(u16)slot];
        if (e->active != 0) {
            e->unk24--;
            if (e->unk24 <= 0) {
                func_005C1430(o, slot);
                func_005C15E0(o);
                func_005815C0(slot);
            }
        }
    }
}

/* The byte at 0xA of item slot i's type when the type has flag 0x10; -1 otherwise. */
s8 func_00584870(u8 i) {
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (func_00583EA0(i, 0x10) == 0) {
        return -1;
    }
    return (s8)D_00716980[e->type].unkA[0];
}

/* The class of item slot i by its type's flags: 1 (flag 4), 2 (flag 1), 3 (flag 2), else 4; 0
   for an empty slot. */
s32 func_00584C40(u8 i) {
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
