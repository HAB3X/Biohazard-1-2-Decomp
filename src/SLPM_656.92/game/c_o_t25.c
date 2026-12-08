#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_006E5940[][0x44];
void serialize_actor_state_message_candidate(Thing *t, s32 a);

/* Publishes a state message for the actor when it is the current player's matching actor and its flag is set, then
   clears the flag. */
void func_00631CE0(Thing *t) {
    if (t->type == 0 && t->kind == (*(u8 *)0x4912BD) && (*(u32 *)D_006E5940[FIELD(t, u16, 0xCB8)] & 8) && FIELD(t, u8, 0xFCA) != 0) {
        serialize_actor_state_message_candidate(t, 6);
        (*(u8 *)((s32)t + 0xFCA)) = 0;
    }
}
