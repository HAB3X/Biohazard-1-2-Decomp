/* FILE 1 ONLY | include > zone_show_message_on_entry_f1_decls.h */
#ifndef ZONE_SHOW_MESSAGE_ON_ENTRY_F1_DECLS_H
#define ZONE_SHOW_MESSAGE_ON_ENTRY_F1_DECLS_H

#include "common.h"
#include "thing.h"

/* A message zone, as far as what it shows, by what flag, and how often. */
typedef struct {
    u8 unk0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[4];
    u8 on;              /* 0x3C */
    u8 unk3D[0x50 - 0x3D];
    u16 msg;            /* 0x50 */
    u16 flag;           /* 0x52: 0xFFFF none; 0x8000 | flag, 0x4000 | item, or an event flag */
    u16 msg2;           /* 0x54: when the flag is set */
    u16 cameraTime;     /* 0x56: how long camera shows (frames) */
    u8 camera;          /* 0x58: the room camera to show, 0xFF none */
    u8 mask;            /* 0x59: characters with their own message */
    u16 msgBy[8];       /* 0x5A */
    s16 max;            /* 0x6A: messages that follow on each time (0: one) */
    s16 count;          /* 0x6C */
    u8 once;            /* 0x6E */
    u8 unk6F;
    s32 endFlag;        /* 0x70: the flag set once the run of messages has ended */
    s32 endFlagType;    /* 0x74: -1 none, 0 an event flag, 1 a player flag */
} ZoneMsg;

extern DrawObjFull gPlayers[];
extern void (*D_006D67C0[])(Job *j);
extern void (*gZoneKind3Jobs[])(Job *j);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Map_ShowLevel(s32 n);
void install_job(u8 slot, u8 kind, void (*fn)(Job *j), u8 player);
s32 FlagBank_Test(u16 id);
void FlagBank_Set(u16 id);
void EvFlag_PutAsOurs(s32 id, s32 arg);
void PlayerFlag_Put(s32 id, s32 arg, s32 arg2);
void TimedText_ShowMode0WithPriority(u16 msg, s32 a, s32 b);
void Camera_ForceRoomCamera(u8 a, u16 b);
#endif
