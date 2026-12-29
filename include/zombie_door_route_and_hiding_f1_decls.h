/* FILE 1 ONLY | include > zombie_door_route_and_hiding_f1_decls.h */
#ifndef ZOMBIE_DOOR_ROUTE_AND_HIDING_F1_DECLS_H
#define ZOMBIE_DOOR_ROUTE_AND_HIDING_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "game_enemies_types.h"

typedef struct {
    u8 pad0[ENM(0xD7C)];
    u8 slopeStep;       /* 0xD7C: 0 flat, 1 uphill, 2 downhill */
} HiddenInclineView;



typedef struct {
    u8 pad0[ENM(0xD7A)];
    u8 cameThrough;     /* 0xD7A */
} DoorEntryView;

s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
extern s16 gZombieWaitTimes[]; /* frames a zombie waits or walks in, by its room record's row */
#endif
