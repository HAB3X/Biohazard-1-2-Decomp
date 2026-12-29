/* BOTH GAMES | include > player_4_decls.h */
#ifndef PLAYER_4_DECLS_H
#define PLAYER_4_DECLS_H

#include "common.h"
#include "npc.h"
#include "enemy.h"
#include "world_state.h"
#include "shared_types.h"

extern u8 D_006D5820[];
extern u8 D_006D5920[];
extern u8 D_006DC328[];
void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
extern u8 gClaimHolders[0x10]; /* holder, 0xFF none */
extern s16 gClaimTimes[8];
extern s16 gClaimCounts[8];
extern DrawObjFull gPlayers[8];
extern u8 D_0048BFF8[]; /* our effects as last seen */
extern u8 D_0048BFFC[];
extern Vec3 D_006D59C0[];
extern Npc *gNpcList;
void Session_SendMessage(s32 to, void *m, s32 kind, s32 a3);
/* match: send_descriptor_type_8_message passes its loop counter unmasked, as if the callee took an int. */
void queue_actor_message_with_zero_payload();
s32 is_player_in_session(s32 i);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void *Zone_FindDoor(u8 id);
s32 get_first_room_owner(s32 room);
void func_1AF000(s32 type, void *msg, s32 a, s32 b);
void show_item_notice_lines(s32 itemId, u8 slot, u8 isGuest);
#ifdef VERSION_F2
/* File 2's own room counter decrease (it is longer than File 1's). */
void Door_TakeDamage(u8 room, u8 slot, s32 amount);
#endif
typedef struct {
    u8 used;
    u8 type;            /* 0x01: what it stands for: 0 a player, 1 an NPC, 2 an enemy set */
    u8 waited;          /* 0x02: a new mark's first frame has passed (Mark_SendChanges) */
    u8 owner;           /* 0x03: the player whose machine runs it, plus 1; 0xFF none */
    s16 id;             /* 0x04: that player's, NPC's or enemy set's number */
    u8 state;
    u8 operation;
    s8 targetRoom;
    u8 delaySeconds;
    u8 padA[0x10 - 0xA];
    u16 placeIndex;     /* 0x10: (NPCs walking round) which of the seven fixed places */
    s16 waitFrames;     /* 0x12: frames before it moves on */
    s16 waitTime;       /* 0x14: (leechmen) frames before it moves to another room */
    s16 refreshTime;    /* 0x16: (leechmen) frames before the item that drew it is taken away */
    u8 unk18[4];
} Mark;

/* The start of a message about the marks (message 0xA); its data follows. RoomMark_ReadMessage reads it. */
typedef struct {
    u8 kind;            /* 0x00: 0 one mark's news, 1 a list of new owners */
    u8 len;             /* 0x01: bytes in all, these four included */
    u8 sender;          /* 0x02 */
    u8 unk3;
} MarkMsgHeader;

/* One change of owner in that list. */
typedef struct {
    u8 mark;            /* 0x00: its place in marks */
    u8 owner;           /* 0x01 */
} MarkOwnerChange;

/* The queued messages about the marks, and the marks after them. */
typedef struct {
    s32 n;              /* 0x00: how many of msg are queued */
    s32 changes;        /* 0x04: how many of ownerChanges are filled */
    union {
        u8 msg[64][5];  /* 0x08: one mark's news each: the mark and four numbers */
        struct {
            MarkMsgHeader header;
            MarkOwnerChange ownerChanges[158];
        };              /* built here once the news has gone */
    };
    Mark marks[64];     /* 0x148 */
} MarkQueue;

void Mark_Update(Mark *m);
u8 Mark_FindOwner(Mark *m);
void NpcMark_InitTimers(Mark *m);
void EnemySetMark_InitTimers(Mark *m);
void Mark_RestartTimers(Mark *m);

typedef struct {
    u8 unk0[VER(0x4700, 0x4F00)];
    s16 sw[VER(0x18, 0x20)];
} RoomSwitches;
typedef struct {
    u8 unk0;
    u8 room;
    u8 unk2[0x78 - 2];
} Rec3614F0;
typedef struct {
    u8 unk0;
    u8 room;
    u8 unk2[2];
    u16 model;
    u8 unk6[2];
    Vec3 pos;
    union { u16 unk14; u16 heading; };  /* 0x14 */
    union { u16 unk16; u16 hp; };  /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 unk1E;
    u8 unk1F;
    union { u8 unk20; u8 condition; };  /* 0x20 */
    union { u8 unk21; u8 nextRoom; };  /* 0x21: the next room on its route */
    u8 unk22[2];
    s8 unk24;
    s8 unk25;
    u8 unk26[2];
    union { s32 unk28; s32 phase; };  /* 0x28: how far its script is */
    u8 unk2C[4];
    union { s32 unk30; s32 state; };  /* 0x30 */
    u8 unk34[0x78 - 0x34];
} ActorRec;

/* An NPC's message: its header, then what each kind carries. */
typedef struct {
    u16 model;          /* 0x04 */
    u8 b6;              /* 0x06 */
    u8 b7;              /* 0x07 */
    union {
        struct {
            s32 state;
            s32 w;
            u16 hp;
        } k0;
        struct {
            s32 state;
            f32 pos[3];
            s32 w;
            u16 dir;
        } k1;
        struct {
            s32 state;
            f32 pos[3];
            u16 dir;
            u16 hp;
            s32 w;
            s32 b;
        } k6;
        struct {
            f32 pos[3];
            u16 dir;
        } k7;
    } u;
    u8 unk2C[4];
} NpcBody;

typedef struct {
    u8 kind;            /* 0x00 */
    u8 size;            /* 0x01 */
    u8 from;            /* 0x02: the sender's player number */
    u8 unk3;
    NpcBody b;          /* 0x04 */
} NpcMsg;               /* 0x30 */

extern Mark gRoomEntityRegistry[0x40];
extern RoomSwitches D_00470090;
extern Rec3614F0 gNpcRecords[];

extern u16 gRoomCounters[0x80][0x18];

extern u8 D_004747CB[];

#endif
