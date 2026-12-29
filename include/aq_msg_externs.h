/* BOTH GAMES | include > aq_msg_externs.h */
#ifndef AQ_MSG_EXTERNS_H
#define AQ_MSG_EXTERNS_H

#include "common.h"

typedef struct VEC3 {
    f32 x, y, z;
} VEC3;

extern u8 D_00825410[][4];
extern u8 D_00825610[][4];
int read_vblank_counter(void);
int get_session_mode_byte(void);
void send_peer_action_result_message(); /* no prototype: its values pass unmasked */
extern u8 D_0023C270;
extern u8 D_0023C290;
extern u8 gOptionsSessionReady[];
extern s8 D_0048C029[];
extern u8 aqwork[][0x28];
extern char *D_00824580[];
typedef struct {
s16 channel;
s16 size;
u8 *top;
u8 *cur;
} AQPENDING;
typedef struct {
u8 mode;
u8 unk_0x1;
u8 unk_0x2;
s8 unk_0x3;
u8 unk_0x4[4];
s32 unk_0x8;
u32 time;
u8 unk_0x10[4];
s32 ip[4];
s32 unk_0x24;
s32 unk_0x28;
u8 unk_0x2C[0x10];
s32 unk_0x3C;
s32 unk_0x40;
s32 unk_0x44;
s32 unk_0x48;
s32 unk_0x4C;
s32 unk_0x50;
s32 unk_0x54;
s32 unk_0x58;
s32 unk_0x5C;
} AQSTATE;
extern AQPENDING D_00825CC0[];
extern AQSTATE gAqState;
#ifndef VERSION_F2
void Grid_IncrementCount(u8);
void Grid_DecrementCount(u8);
#endif
#ifndef VERSION_F2
void Grid_ClearSecondaryClaim(u8);
#endif

#endif
