#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s32 func_00638BB0(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 a);
s32 Char_IsOutOfGame(Thing *t, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(Thing *t);
extern Thing *D_24B264;
extern void (*D_24A290[2])(Thing *);
void func_006C4410(Thing *t);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
extern void (*D_0074C890[])(Thing *);

void func_00638EE0(Thing *t) {
    if ((*(s8 *)0x4912C8) == 0) {
        if ((*(u8 *)0x4912D3) % 30 == 0) {
            if (t->kind == (*(u8 *)0x4912BD)) {
                if (func_00638BB0(t) != 0) {
                    serialize_actor_state_message_candidate(t, 2);
                }
            }
        }
    }
}

u8 func_006B3500(Thing *t) {
    if (FIELD(t, u32, 0xBB8) & 0x400) {
        return 0;
    }
    if (Char_IsOutOfGame(t, 0)) {
        return 0;
    }
    if ((*(u32 *)((s32)t + 0xBB8)) & 8) {
        return 0;
    }
    return !test_actor_category_two_substate_forty_one_candidate(t);
}

void func_006D2760(Thing *t) {
    Thing *tg = (Thing *)t->target;

    D_24B264 = tg;
    if (tg == NULL) {
        func_006C4410(t);
        return;
    }
    D_24A290[t->act[1]](t);
    if ((*(u16 *)0x3137BA) < 0x15 || (*(u16 *)0x3137BA) > 0x17) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}

/* Runs the handler for the actor's current substate and sets a player flag unless a scene range (0x15 to 0x17) is
   active. */
void func_006D0E20(Thing *t) {
    D_0074C890[t->act[1]](t);
    if ((*(u16 *)0x3137BA) < 0x15 || (*(u16 *)0x3137BA) > 0x17) {
        PlayerFlag_Put(0x50, 1, 0);
    }
}
