/* BOTH GAMES | include > game_enemies_common_update_file_types.h */
#ifndef GAME_ENEMIES_COMMON_UPDATE_FILE_TYPES_H
#define GAME_ENEMIES_COMMON_UPDATE_FILE_TYPES_H

#include "common.h"

/* The short message record at gNetMsg: its four action bytes at 4 and two halfwords at 8. */
typedef struct {
    u8 pad00[4];
    u8 act[4]; /* 0x04 */
    s16 half[2]; /* 0x08 */
} ShortMsgD;

/* An object whose first byte says it is in use. */
typedef struct {
    s8 active;
    u8 unk1[0x1EF];
} Actor1F0View;

/* The same, for a pool of smaller objects. */
typedef struct {
    s8 active;
    u8 unk1[0xBF];
} ActorC0View;

#endif
