/* GAME.BIN (File 2): a task that mirrors an item thing while its owner stays in the same action step. */

#include "common.h"
#include "object.h"
#include "item.h"

/* The task as this reads it. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 kind;            /* 0x02 */
    u8 slot;            /* 0x03: the item slot it mirrors */
    u8 pad4[4];
    u8 state;           /* 0x08 */
    u8 pad9[2];
    u8 step;            /* 0x0B: the owner's step it was made in */
    u8 padC[6];
    s16 life;           /* 0x12 */
    u8 pad14[0x28 - 0x14];
    DrawObjFull *owner; /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    Mat44 mat;          /* 0x50 */
    u8 pad90[0x115 - 0x90];
    u8 flags;           /* 0x115 */
} MirrorTask;

/* Follows the item thing in the task's slot (its position and matrix) while the item has a thing and the owner is still in
   action 2 at the step the task started in; otherwise ends the task and clears the owner's flag bit 0. */
void func_00552730(MirrorTask *t) {
    DrawObjFull *owner = t->owner;
    ItemObj *item;

    switch (t->state) {
    case 0:
        t->state++;
        t->visible = 0;
        t->step = owner->act[1];
    case 1:
        if (FIELD(t, u8, 0x13F) != 0 || (item = D_003967D0[t->slot].obj) == NULL || (FIELD(owner, u8, 0x115) & 1) ||
            owner->act[0] != 2 || owner->act[1] != t->step) {
            t->state++;
            t->flags |= 1;
            t->life = 1;
            FIELD(owner, u8, 0x115) &= 0xFE;
        } else {
            *(Vec3 *)t->pos = *(Vec3 *)item->pos;
            t->mat = *(Mat44 *)((u8 *)D_003967D0[t->slot].obj + 0x1C0);
        }
        break;
    }
}
