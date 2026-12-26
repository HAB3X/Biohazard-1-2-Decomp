/* FILE 2 ONLY | include > mark_room_seen_f2.h */
#ifndef MARK_ROOM_SEEN_F2_H
#define MARK_ROOM_SEEN_F2_H

#include "common.h"

/* Something on the map. */
typedef struct {
    s16 id;             /* 0x00 */
    u8 unk2[4];
    u8 marked;          /* 0x06 */
    u8 unk7;
} MapMark;

/* What belongs to a part of the map. */
typedef struct {
    s32 count;
    MapMark e[1];
} MapMarkGroup;

/* What is on the map, and which rooms were seen. */
typedef struct {
    s32 loaded;         /* 0x00 */
    MapMarkGroup *end;           /* 0x04 */
    MapMarkGroup *groups;        /* 0x08 */
    u8 unkC[12];
    u8 *admitted;       /* 0x18 */
} MapMarks;

extern MapMarks gMapData;

void reload_map_if_loaded(void);
void list_room_map_parts(s32, s32 *);

void mark_room_seen(s32 room);

#endif
