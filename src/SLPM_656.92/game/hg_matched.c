// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): functions finished from earlier near-miss drafts. */
#include "common.h"
#include "game.h"
#include "item.h"
#include "actorf2.h"
#include "gamedecl.h"

void configure_resource_instance_use_vectors(s32 slot, void *vecA, void *vecB);

/* Uses up one charge of the item in a slot: 0 when the slot is empty, 2 while charges are left (or the start byte
   has bit 0, which keeps them), 1 when the last one is gone. Passes the two vectors on to the use setup. */
s32 use_up_item_charge(s32 i, void *vecA, void *vecB) {
    ItemSlot *e = &D_003967D0[i & 0xFF];

    if (e->active == 0) {
        return 0;
    }
    if (D_0048BF60.unkC6 & 1) {
        configure_resource_instance_use_vectors(i, vecA, vecB);
        return 2;
    }
    e->unk24--;
    configure_resource_instance_use_vectors(i, vecA, vecB);
    if (e->unk24 <= 0) {   /* match: this spelling of the test keeps the original's branch order */
        return 1;
    }
    return 2;
}

extern void *volatile D_24B264;
extern void (*D_24A288[1])(ActorF2 *a);
extern u16 D_003137BA[];
void func_006C4410(void);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Keeps an actor on its target: copies the target's position to the actor's vector at 0xC60 while the byte at
   0xD84 is clear, runs the handler for the current step, and sets player flag 0x50 outside scenarios 0x15 to 0x17. */
void tick_actor_follow_target(ActorF2 *a) {
    void *target = a->target;

    D_24B264 = target;   /* match: volatile, so the target is read back from the global */
    if (target == NULL) {
        func_006C4410();
        return;
    }
    if (a->unkD84 == 0) {
        *(Vec3 *)a->unkC60 = *(Vec3 *)((ActorF2 *)D_24B264)->pos;
    }
    D_24A288[a->act[1]](a);
    if (D_003137BA[0] < 0x15 || D_003137BA[0] > 0x17) {   /* match: this spelling of the range test */
        PlayerFlag_Put(0x50, 1, 0);
    }
}

extern s8 D_24B1A8;
extern f32 D_00397210[];
extern f32 D_00397218[];
extern s16 D_0039721C[];
extern s16 D_0039721E[];

/* Turns a world position into a cell of the grid (50 units wide, from the origin D_00397210, D_00397218), stores
   the cell in out when given, and returns 1 when the cell lies inside the grid; 0 when there is no position, no grid
   or the cell is outside. */
s32 world_position_to_grid_cell(s32 *out, f32 *pos) {
    f32 col;
    f32 row;

    if (pos == NULL) {
        return 0;
    }
    if (D_24B1A8 == 0) {
        return 0;
    }
    col = (pos[0] - D_00397210[0]) / 50.0f;
    row = (pos[2] - D_00397218[0]) / 50.0f;
    if (out != NULL) {
        out[0] = col;
        out[1] = row;
    }
    if (col < 0.0f || col >= D_0039721C[0] || row < 0.0f || row >= D_0039721E[0]) {
        return 0;
    }
    return 1;
}

typedef struct {
    void (*fn[3])(ActorF2 *a, ActorF2 *target, u32 slot);
} CallTable;

/* A row of the actor's table at 0xC00: ten halfword values per slot. */
typedef struct {
    s16 value[10];
} SlotRow;

extern CallTable D_00720248;
void func_00658A80(ActorF2 *a);
s32 func_00659200();

/* Hands the actor over to its target: saves its state, clears its steps and runs the handler its byte at 5 selects;
   with a low value in the table at 0xC00 it calls func_00658A80 instead. */
void hand_actor_over_to_target(ActorF2 *a) {
    CallTable table;
    ActorF2 *target;
    u8 slot;

    table = D_00720248;
    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        slot = a->unkC42;
        if (((SlotRow *)((u8 *)a + 0xC00))[slot].value[a->unkC43] < 0xFA) {
            func_00658A80(a);
            return;
        }
        table.fn[a->unk5](a, target, slot);
        func_00659200(a);
        a->unkC54 = 1;
    }
}
