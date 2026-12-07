/* GAME.BIN: the timed claim slots of the players. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

/* The slot update message: the slot, whether it is set, and how often it was set. */
typedef struct {
    s8 kind;
    s8 size;
    s8 pad2;
    s8 type;
    s8 slot;
    s8 set;
    s16 count;
    u8 tail[0x28];
} ClaimMsg;

extern u8 D_0048AE20[];
extern s16 D_0048AE30[];
extern s16 D_0048AE70[];
extern u8 D_0048BF7D[];
s32 is_session_submode_1_or_2(void);
s32 is_idle(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);

/* Claims or releases a player's timed slot and, in a running session, sends the new state to the other players. */
void claim_timed_slot(s32 slot, s32 set, s16 time, u8 owner) {
    ClaimMsg msg;
    u8 *claimed;
    u8 held;

    if (is_session_submode_1_or_2() == 1 && is_idle() == 0) {
        if (set != 0) {
            held = D_0048AE20[slot];
            if (held != 0xFF && held != D_0048BF7D[0]) {
                D_0048AE30[slot] = 0;
            }
            D_0048AE30[slot] = time;
            D_0048AE70[slot]++;
        } else {
            D_0048AE30[slot] = time;
        }
        msg.slot = slot;
        msg.kind = 2;
        msg.size = 8;
        msg.type = 3;
        msg.set = set;
        msg.count = D_0048AE70[slot];
        func_001AF000(5, &msg, 1, 4);
        return;
    }
    if (set != 0) {
        claimed = &D_0048AE20[slot];
        held = *claimed;
        if (held != 0xFF && held != owner) {
            D_0048AE30[slot] = 0;
            return;
        }
        *claimed = owner;
        return;
    }
    D_0048AE20[slot] = 0xFF;
}
