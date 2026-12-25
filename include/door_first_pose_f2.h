/* FILE 2 ONLY | include > door_first_pose_f2.h */
#ifndef DOOR_FIRST_POSE_F2_H
#define DOOR_FIRST_POSE_F2_H

#include "common.h"
#include "vu0.h"
#include "row_views_f2.h"

/* A key: which value at which frame. */
typedef struct {
    f32 value;
    s32 frame;
} DoorKey;

/* The task of a door that opens. */
typedef struct {
    u8 unk0[6];
    u8 slot;            /* 0x06 */
    u8 unk7[2];
    u8 curve;           /* 0x09 */
    u8 kind;            /* 0x0A */
    u8 pB;              /* 0x0B */
    s16 frame;          /* 0x0C */
    u8 unkE[0x12];
    f32 mat[16];        /* 0x20 */
} DoorTask;

/* A matrix that is copied at once. */
typedef struct {
    f32 v[16];
} MatrixCopy;

extern MatrixCopy D_00470BB0[];
extern RoomModelMats D_00470090;
extern DoorKey *D_006ED8D0[];

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void flmatInit(void *);
void flmatMul33(void *, const void *, const void *);
void flvecApplyMat33(void *, const void *, const void *);

void set_door_slot_pose_from_first_key(DoorTask *t);

#endif
