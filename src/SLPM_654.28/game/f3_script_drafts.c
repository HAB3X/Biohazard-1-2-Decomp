/* GAME.BIN (File 1 only): script ops that behave like the original but do not rebuild its bytes yet. Build with
   -DNON_MATCHING to compile them. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

#ifdef NON_MATCHING
extern DrawObjFull D_00476DD0[];
extern u16 D_00472F90[0x80][0x18];
extern u32 D_0048AD90[];
void Job_Clear(Job *j);
void EvFlag_PutAsOurs(s32 id, u8 arg);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* 2 words off: the delay slot of the compare against the callback stays empty in the original (the next block's first
   instruction is not moved into it). */
/* Whether bit n of a flag array is set. */
static inline s32 FlagSet(u32 *a, u32 n) {
    u32 *w = &a[n >> 5];

    return *w & (1 << (n & 0x1F));
}

void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, s32 code);
extern void (*D_006D67AC[])(Job *j);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void create_actor_bound_callback_task(DrawObjFull *o, u8 a, u8 b);
void claim_timed_slot(s32 a, s32 b, s32 c, u8 player);

/* Op 0x95: once room counter args[2] is used up and flag args[4] is not set, ends the player's job in slot args[3]
   (when it is the mode 6 callback), starts the actor bound callback task args[0] (mode 6 when args[1] is set) and
   sets the flag. */
s32 script_op_start_actor_callback(u32 *args) {
    s32 table = args[0];
    s32 sel = args[1];
    s32 col = args[2];
    s32 slot = args[3];
    u32 flag = args[4];
    s32 free = 0;
    Job *j;
    u8 *rec;
    s32 id;

    if ((s16)D_00472F90[*(u16 *)0x3065AC][col] <= 0) {
        free = 1;
    }
    if (free != 0 && !FlagSet(D_0048AD90, flag)) {
        j = &D_00387670[D_0048BF60.unk1D][slot];
        if (j->active != 0 && j->fn == D_006D67AC[0] && j->step == 6) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
            publish_actor_pending_interaction_code_candidate(&D_00476DD0[D_0048BF60.unk1D], 0x1C);
            rec = (u8 *)j->args[1];
            if (*(s32 *)(rec + 0x58) == 2) {
                PlayerFlag_Put(*(s32 *)(rec + 0x5C), 0, D_0048BF60.unk1D);
            }
            if ((s8)j->unk7[1] != 0) {
                claim_timed_slot(j->args[0], 0, 0, D_0048BF60.unk1D);
            }
            Job_Clear(j);
        }
        id = (*(u8 **)((*(u8 **)0x3065F4) + 0x8004))[table];
        if (sel != 0) {
            sel = 6;
        }
        create_actor_bound_callback_task(&D_00476DD0[D_0048BF60.unk1D], id, sel);
        EvFlag_PutAsOurs(flag, 1);
    }
    return 0;
}
#endif
