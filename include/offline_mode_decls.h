/* BOTH GAMES | include > offline_mode_decls.h */
#ifndef OFFLINE_MODE_DECLS_H
#define OFFLINE_MODE_DECLS_H

#include "common.h"
#include "object.h"

void clear_single_room_navigation_banks(void);
s32 func_00821C30(s32 p);
s32 func_00821C80(s32 p);
void func_00825E30(s32 mode);
void func_008263B0(void);
s32 get_single_resource_variant_or_minus_one(s32 a, s32 b);
void send_item_request_reply(s32 to, s32 r, s32 req);

s32 func_68B700(u8 item, u16 n, u8 who);    /* claims a room object's secondary direction */
void func_68B880(u8 item, u8 who);          /* clears that claim */
s32 func_68AAE0(u8 item, u8 who);           /* whether the object's counter is below its capacity */
void func_68AA40(u8 item, u8 who);          /* counts it up */
void func_68AA90(u8 item, u8 who);          /* counts it down */
extern u8 D_0083BD60[0x80][4];   /* by room: the four players in it (0xFF: empty); the first is the room's owner */
extern u8 D_0083BB60[0x80][4];   /* the same, as sent last */
extern u8 D_0083B960[0x80][4];
extern u8 *D_00838800[10];
extern u8 *D_00838830[10];
extern u8 D_0083B780[4][0x6C];
extern s32 gSingleLargestFrameSize;
extern f32 gSingleFrameCounter;
void decrement_remote_claim_timers(void);
void service_disconnected_timed_claim_owners(void);
extern char D_0083B188[];
void Script_StartPartnerThread(DrawObjFull *players);
extern char gSingleStarsMsg[];
extern char D_0083B0C0[];       /* "RS %d" */
extern s8 D_0084E045[];
extern s32 D_0084E048[];
extern u8 D_0023BB28;
void Item_SetRequestReply(s32 to, s32 r, s32 req);
void RoomMark_ReadMessage(u8 channel, void *data, s32 unused);
void decode_inbound_actor_snapshot_events_and_apply_resolved_entity_updates_candidate(s32 n, u8 *m, s32 a);
extern char D_0083B118[];

#endif
