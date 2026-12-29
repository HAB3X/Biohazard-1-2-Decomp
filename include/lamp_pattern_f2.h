/* FILE 2 ONLY | include > lamp_pattern_f2.h */
#ifndef LAMP_PATTERN_F2_H
#define LAMP_PATTERN_F2_H

#include "common.h"

/* Arguments to select_single_resource_variant. A negative room ends the list. */
typedef struct {
    s8 room;
    s8 entry;
    s8 variant;
} RoomVariant;

/* One step of a pattern of lamps (Job_SetLampPattern). */
typedef struct RoomVariantStep {
    s16 delay;          /* 0x00: frames until the next step, below 0 after the last */
    s8 *lamps;          /* 0x04: the lamps that are on, ended by a number below 0 */
    RoomVariant *changes; /* 0x08: the rooms it changes */
} RoomVariantStep;

#endif
