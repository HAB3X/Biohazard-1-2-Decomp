/* GAME.BIN: script ops that turn the mapped actors' matrices and move the room's grid objects. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    f32 rot[3];
    f32 off[3];
} MatrixAdjust;

extern MatrixAdjust D_006E3530[];
extern u8 D_00470090[];

u8 resolve_resource_byte_id_table32(u8 model);
/* match: the original caller leaves the table and the index in a1 and a2 for flmatInit, so they are passed on. */
void flmatInit(f32 *m, MatrixAdjust *table, s32 index);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void flmatRotXYZ33(f32 rx, f32 ry, f32 rz, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flmatCopy33(Mat44 *dst, Mat44 *src);

/* Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset. */
s32 script_op_adjust_actor_matrix(u8 *args) {
    f32 shift[3] = {0.0f, 0.0f, 0.0f};
    f32 rot[16];
    MatrixAdjust *adjust;
    f32 *actorMat;
    s32 index;

    actorMat = (f32 *)(D_00470090 + (resolve_resource_byte_id_table32(args[0]) << 6) + 0xB20);
    index = *(s32 *)(args + 4);
    adjust = &D_006E3530[index];
    flmatInit(rot, D_006E3530, index);
    flvecApplyMat33(shift, adjust->off, actorMat);
    flmatRotXYZ33(adjust->rot[0], adjust->rot[1], adjust->rot[2], rot);
    flmatMul33_2(rot, actorMat);
    flmatCopy33((Mat44 *)actorMat, (Mat44 *)rot);
    actorMat[12] += shift[0];
    actorMat[13] += shift[1];
    actorMat[14] += shift[2];
    return 0;
}

typedef struct {
    s8 used;
    u8 pad1;
    u8 id;
    u8 slot;
    u8 pad4[0x18 - 4];
    u8 x;
    u8 y;
    u8 pad1A[0x3C - 0x1A];
} GridObjectSlot;

extern GridObjectSlot D_00395720[];
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];

void publish_room_grid_object_center_for_masked_slot_adapter_candidate(u8 slot);

/* Script op: moves the grid object with the given id to a cell inside the room and republishes its center. */
s32 script_op_set_grid_object_pos(u32 *args) {
    s16 i;
    u8 x;
    GridObjectSlot *obj;
    u8 id;
    u8 y;

    x = args[1];
    y = args[2];
    id = args[0];
    if (id < 0 || id >= 0x20) {
        return 0;
    }
    if (x < 0 || x >= D_00395EAC[0]) {
        return 0;
    }
    if (y < 0 || y >= D_00395EAE[0]) {
        return 0;
    }
    obj = D_00395720;
    for (i = 0; i < 0x20; i++, obj++) {
        if (obj->used != 0 && obj->id == id) {
            obj->x = x;
            obj->y = y;
            publish_room_grid_object_center_for_masked_slot_adapter_candidate(obj->slot);
            break;
        }
    }
    return 0;
}
