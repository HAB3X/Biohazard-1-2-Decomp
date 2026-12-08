// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* GAME.BIN (File 2): drafts that behave like the original but do not match yet (second batch). Each carries the reason,
   the words still different, and the next idea; they are compiled only with NON_MATCHING. */

#ifdef NON_MATCHING

#include "common.h"
#include "object.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"

void func_005657C0(void);
void func_00565CF0(u16 scene);
void func_00565B10(void);
void func_00565E60(u16 scene);
void func_00566280(void);
s32 ItemSlot_TestFlags(u8 slot, s32 flags);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void ItemSlot_SetItem(void *slot, s32 item);
void ItemSlot_UseUp(u8 i);
void func_0057CB50(Thing *t, s16 id, f32 start, f32 blend);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
u8 Char_FindItemSlot(DrawObjFull *obj, u16 a);
void func_00589360(u8 slot, DrawObjFull *who);
extern u8 D_0023BF7C;

/* The condition record of a script check: which test to run, and its two arguments. */
typedef struct {
    u8 pad0[0x10];
    s32 mode;           /* 0x10 */
    s32 value;          /* 0x14 */
    s32 expect;         /* 0x18 */
} CheckRec;

/* DELAY-SLOT, 1 word: the original fills the delay slot of the branch over the else arm with the argument load. */
/* The per-frame pass over the room items of the current scene state: runs the idle or the session pass, and (when
   bit 0 of the flag byte at 0x491366 is set) arms the timer of each live actor, other than kind 0x20, whose item slot
   has the 1 and 0x6000 flags. */
void func_00565A20(void) {
    u16 scene = *(u16 *)0x3137BA;
    s32 i;
    ItemSlot *a;

    func_005657C0();
    if (is_idle() == 1) {
        func_00565CF0(scene);
    } else {
        func_00565B10();
    }
    func_00565E60(scene);
    if (*(u8 *)0x491366 & 1) {
        a = D_003967D0;
        for (i = 0; i < 256; i++, a++) {
            if (a->active != 0 && a->unk6 != 0x20 && ItemSlot_TestFlags(i, 1) != 0 && ItemSlot_TestFlags(i, 0x6000) != 0 &&
                a->unk24 <= 0) {
                a->unk24 = 1;
            }
        }
    }
    func_00566280();
}

/* DELAY-SLOT, 2 words: the original leaves a nop in the delay slot of the branch past the 0xA0 case. */
/* A room item of kind 0x19A being tended: sets the item (c) on b, gives b its timer (kind 0x17 clears it; 0xA0 sets 300
   or 600 by the byte at 0x3137AC), arms it when bit 0 of 0x491366 is set, and counts a's own timer down: 1 while it
   runs, 2 when it ends. 0 when not a 0x19A actor or no item. */
s32 func_00587DC0(ItemSlot *a, ItemSlot *b, s32 c) {
    s32 r = 0;
    s16 item;

    switch (a->unk6) {
    case 0x19A:
        item = c;
        if (item >= 0) {
            ItemSlot_SetItem(b, c);
            r = 1;
            if (item == 0x17) {
                b->unk24 = 0;
            } else if (item == 0xA0) {
                *(s16 *)b->unk26 = *(u8 *)0x3137AC != 0 ? 0x12C : 0x258;
            }
            if (*(u8 *)0x491366 & 1) {
                if (b->unk24 <= 0) {
                    b->unk24 = 1;
                }
            }
            a->unk24--;
            if (a->unk24 <= 0) {
                ItemSlot_UseUp(a->index);
                r = 2;
            }
        }
        break;
    }
    return r;
}

/* REG-ONLY, scheduling: the original sets v0 to 1 in the delay slot of the case 0 branch (62 against 60 words). */
/* Runs a script condition against a character: mode 1 and 2 compare its kind or character number with the value (the
   result must equal expect), mode 3 is true for a remote character in a session, mode 4 for a local one. */
s32 f2_func_0059B090(DrawObjFull *o, CheckRec *rec) {
    switch (rec->mode) {
    case 0:
        return 1;
    case 1:
        if (rec->expect != (o->kind != rec->value)) {
            return 0;
        }
        break;
    case 2:
        if (rec->expect != (o->unkB98 != rec->value)) {
            return 0;
        }
        break;
    case 3:
        if (is_idle() == 0) {
            return 0;
        }
        if (is_locally_controlled_actor_candidate(o) != 0) {
            return 0;
        }
        break;
    case 4:
        if (is_locally_controlled_actor_candidate(o) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

/* OTHER, 4 words: the original sets a dead v0 = 5 on the path for any action but 0 and 1 (52 against 56 words); no source form tried kept it. */
/* Starts motion id on a thing unless it is already the current one; the blend is 0 in action 0, and in action 1 5 (or
   -5 for step 0xB) frames scaled by the game speed byte. */
void func_005B9FC0(Thing *t, s32 id, f32 start) {
    f32 blend = 0.0f;

    if (t->unk520 != id) {
        if (t->act[0] != 0) {
            if (t->act[0] == 1) {
                if (t->act[1] == 0xB) {
                    blend = -5.0f * (u32)D_0023BF7C;
                } else {
                    blend = 5.0f * (u32)D_0023BF7C;
                }
            }
        }
        func_0057CB50(t, id, start, blend);
    }
}

/* OTHER, 2 words: the compiler turns the last two flag tests into a conditional move where the original branches. */

/* How a room item is dealt with this frame: 2 (nothing) while bit 0 of 0x491366 is set; otherwise its count drops by 2
   (4 without item 0x1A3) for types with flag 0x2000000, and at a count under 2 a type with flag 0x80000 is used up
   (3). 1 for types with flag 0x1000000 or 0x100000, else 2. */
s32 func_00586CC0(ItemSlot *a, DrawObjFull *who) {
    u32 flags = ItemSlot_TypeInfo(a)->flags;

    if (*(u8 *)0x491366 & 1) {
        return 2;
    }
    if (flags & 0x2000000) {
        if (Char_FindItemSlot(who, 0x1A3) != 0) {
            a->unk24 -= 2;
        } else {
            a->unk24 -= 4;
        }
        if (a->unk24 <= 0) {
            a->unk24 = 1;
        }
    }
    if (a->unk24 < 2) {
        if (flags & 0x80000) {
            a->unk24 = 0;
            func_00589360(a->index, who);
            return 3;
        }
    }
    if (flags & 0x1000000) {
        return 1;
    }
    if (flags & 0x100000) {
        return 1;
    }
    return 2;
}

#endif
