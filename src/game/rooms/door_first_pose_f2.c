// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > door_first_pose_f2.c */
/* Where File 2's doors begin. */

#include "common.h"
#include "door_first_pose_f2.h"

/* The sum, the first one first.
   File 2 only. */
static inline f32 F32_Sum(f32 a, f32 b) {
    return a + b;
}

/* Puts the model of a door where the first two keys of its curve have it, turned, moved along either side, or raised.
   File 2 only. */
void set_door_slot_pose_from_first_key(DoorTask *t) {
    RoomModelMats *room = &D_00470090;
    DoorKey *key;
    f32 y;
    Mat44 m;
    f32 v[3];
    f32 out[3];

    *(MatrixCopy *)t->mat = D_00470BB0[t->slot];
    key = D_006ED8D0[t->curve];
    y = (key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame);
    y += key[0].value;
    switch (t->kind) {
    case 0:
        Mtx_SetAngles(0, (u16)flConvertRtoS(y), 0, &m);
        flmatInit(t->mat);
        flmatMul33(t->mat, &m, &room->at[t->slot]);
        t->mat[12] = ((Mat44 *)room->at)[t->slot].m[3][0];
        t->mat[13] = ((Mat44 *)room->at)[t->slot].m[3][1];
        t->mat[14] = ((Mat44 *)room->at)[t->slot].m[3][2];
        t->mat[15] = ((Mat44 *)room->at)[t->slot].m[3][3];
        break;
    case 1:
        *(MatrixCopy *)t->mat = ((MatrixCopy *)room->at)[t->slot];
        v[0] = y;
        v[1] = v[2] = 0.0f;
        flvecApplyMat33(out, v, t->mat);
        t->mat[12] = F32_Sum(((Mat44 *)room->at)[t->slot].m[3][0], out[0]);
        t->mat[14] = F32_Sum(((Mat44 *)room->at)[t->slot].m[3][2], out[2]);
        break;
    case 2:
        *(MatrixCopy *)t->mat = ((MatrixCopy *)room->at)[t->slot];
        t->mat[13] = F32_Sum(((Mat44 *)room->at)[t->slot].m[3][1], y);
        break;
    case 3:
        *(MatrixCopy *)t->mat = ((MatrixCopy *)room->at)[t->slot];
        v[2] = y;
        v[0] = v[1] = 0.0f;
        flvecApplyMat33(out, v, t->mat);
        t->mat[12] = F32_Sum(((Mat44 *)room->at)[t->slot].m[3][0], out[0]);
        t->mat[14] = F32_Sum(((Mat44 *)room->at)[t->slot].m[3][2], out[2]);
        break;
    }
}
