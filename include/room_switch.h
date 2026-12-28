/* BOTH GAMES | include > room_switch.h */
/* The room's switches (doors and lifts that move on a curve): their records, zones, curves and tables. */
#ifndef ROOM_SWITCH_H
#define ROOM_SWITCH_H

#include "common.h"
#include "ver.h"
#include "vu0.h"
#include "room_model_task.h"

/* The room's switches: 16 records of 0x60 bytes in the room's work area (D_00470090), each worked by the door zone
   of the same number (zone kind 0 or 2). */

/* The door zone's fields a switch reads. Kinds 0 and 2 keep the same things at different places. */
typedef struct {
    u8 unk0[0x30];
    u8 kind;            /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;             /* 0x40 */
    u8 model2;          /* 0x44: (kind 2) */
    u8 unk45[3];
    s32 base2;          /* 0x48: (kind 2) D_0023A8F0 entry */
    u8 model0;          /* 0x4C: (kind 0) */
    u8 unk4D[0x54 - 0x4D];
    s32 base0;          /* 0x54: (kind 0) */
    u8 type2;           /* 0x58: (kind 2) */
    u8 unk59[0x60 - 0x59];
    u8 type0;           /* 0x60: (kind 0) */
    u8 unk61[0x71 - 0x61];
    u8 dir;             /* 0x71: (script op Scr_SetZoneSwitchValue) */
} SwitchZone;

/* Switch i's record. */
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + VER(0x4730, 0x4F40)))

/* A curve's key, SwitchKey (room_model_task.h): the value (an angle or a distance) the switch reaches at frame t. A
   list ends at t = -1. */

/* A curve's timed sound: sound a plays once the curve passes frame t. A list ends at t = -1. */
typedef struct {
    u16 a;
    s32 t;
} SwitchEv;

/* Room model k's resting place and turn (a 4x4 matrix: a grid of 16 numbers that places a model). */
#define RPART(k) ((Mat44 *)(r + (k) * 0x40 + 0xB20))

/* The room's work area: its models' places, switches, door slots and more. */
extern u8 D_00470090[0x6D40];
extern u8 *D_006ED840[];        /* the switch programs: a move kind, then curve numbers */
extern u8 D_006ED780[][2];      /* per curve number: two bytes a switch keeps (RoomSwitch.unk1) */
extern SwitchKey *D_006ED8D0[]; /* per curve: its keys */
extern SwitchEv *D_006EDD70[];  /* per curve: its timed sounds (NULL: none) */
void *Zone_FindDoor(u8 id);
void set_door_slot_pose_from_first_key(RoomSwitch *e, u8 *anim);

#endif
