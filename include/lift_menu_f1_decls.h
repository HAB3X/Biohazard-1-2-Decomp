/* FILE 1 ONLY | include > lift_menu_f1_decls.h */
#ifndef LIFT_MENU_F1_DECLS_H
#define LIFT_MENU_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "world_state.h"
#include "zone.h"

typedef struct {
    u8 pad0[0x5C];
    Vec3 pos;           /* 0x5C */
    s32 yaw;            /* 0x68 */
    u8 pad6C[4];
    s32 scale;          /* 0x70 */
} ProxyZone;

typedef struct {
    u16 room;           /* 0x00 */
    u16 proxyId;        /* 0x02: its kind-1 zone */
    u16 model;          /* 0x04: its first room model */
} RoomProxyEntry;

typedef struct {
    u8 pad0[3];
    u8 unk3;            /* 0x03 */
    s8 step;            /* 0x04 */
    s8 next;            /* 0x05: the step that step 2 goes to */
    u8 pad6[6];
    s16 cursor;         /* 0x0C: the cursor, and the frames the first message has been up */
    s16 count;          /* 0x0E: how many rooms are offered (the cursor's last place is cancel) */
    u8 pad10[0x60 - 0x10];
    s32 args[3];        /* 0x60 */
    u8 pad6C[0x74 - 0x6C];
    u8 rooms[6];        /* 0x74: the offered entries of D_006D5390 */
    u8 pad7A[0x100 - 0x7A];
    u8 player;          /* 0x100 */
} LiftMenuJob;

extern DrawObjFull gPlayers[];
extern u8 D_0048C019[];
extern u16 gOptionsRoom[];
extern RoomProxyEntry D_006D5390[];
extern u8 D_23A7B8[6];
extern u8 gGamePlayerNo[];
extern u32 gMenuPadHeld[];
extern volatile u32 gMenuPadRepeat[];
extern s32 D_0048C020[];
extern char D_00709640[];
extern s16 gForcedCameraTime[];
void close_status_menu(void);
Zone *Zone_FindKind1ById(u8 id);
void set_actor_xyz_and_clear_delta(DrawObjFull *o, Vec3 *pos);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void Camera_ForceRoomCamera(u8 n, u16 v);
void Room_ResetModelStyles(void);
void set_remapped_model_slot_style_word(u8 i, s32 v);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);
char *get_interaction_prompt_string(s32 id);
void play_bank_sound_default(s32 id, s32 bank);
int sprintf(char *, const char *, ...);
int strlen();
void Prompt_DrawLines(char **lines, u16 color, u8 n, s32 x, s32 y);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Zone_RunKindCallback(void *proxy);
void request_bank2_sound_remapped(f32 *pos, s32 id);
void Char_ClearLiftChoiceBit(DrawObjFull *o);
void EvFlag_Set(u32 n);
void Job_Clear(void *j);

/* Whether stop n of the lift is open: a flag of the players' (from 0x10 on). */
#define LIFT_FLAG(n) ((1 << ((n) & 0x1F)) & gWorldState.flags[(n) >> 5])
#endif
