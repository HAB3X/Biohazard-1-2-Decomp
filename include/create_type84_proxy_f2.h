/* FILE 2 ONLY | include > create_type84_proxy_f2.h */
#ifndef CREATE_TYPE84_PROXY_F2_H
#define CREATE_TYPE84_PROXY_F2_H

#include "trigger_zones_decls.h"
#include "common.h"
#include "vu0.h"

/* A zone that belongs to a model of the room. */
typedef struct {
    s32 corner[4][2];
    s32 unk20[2];
    u8 unk28[8];
    u8 type;
    u8 unk31;
    u8 unk32;
    u8 unk33[9];
    u8 on;
    u8 unk3D;
    u8 unk3E[2];
    union {
        s32 w[32];
        void *owner;
    } p;
} ModelZone;

/* The place and turn of a room's model. */
typedef struct {
    f32 m[16];
} RoomMatrix;

/* The room, as far as where its models are. */
typedef struct {
    u8 unk0[0xB20];
    RoomMatrix mats[1];
} RoomMatrices;

/* A point of a zone. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ZonePoint;

extern RoomMatrices D_00470090;

Aot *Zone_Alloc();
f32 flAbs(f32);

ModelZone *create_type84_proxy(ModelZone *a);

#endif
