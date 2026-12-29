/* FILE 1 ONLY | include > scissortail_f1_decls.h */
#ifndef SCISSORTAIL_F1_DECLS_H
#define SCISSORTAIL_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* The scissortail's own part of its record, for the walls it walks on. Up to tilt it is a SurfaceWalker's. */
typedef struct {
    u8 enemy[ENM(0xD00)];
    f32 normal[3];      /* 0xD00: the way the surface it holds on to faces */
    f32 hit[3];         /* 0xD0C: the point on it */
    f32 tilt[4];        /* 0xD18: the quaternion that turns it to stand on it */
    f32 floorY;         /* 0xD28: the height of the floor under it */
} ScissortailWalker;

#endif
