/* BOTH GAMES | include > places_and_zones_decls.h */
#ifndef PLACES_AND_ZONES_DECLS_H
#define PLACES_AND_ZONES_DECLS_H

#include "common.h"
#include "sgl.h"

extern f32 D_00839280[][8]; /* by the partner's motion row and its character: how far it gets a frame */
typedef struct {
    SglPlace *places;
    u8 unk4[0xA4 - 4];
} SglRoomPlaces;
extern SglRoomPlaces D_0084E2BC[];

#endif
