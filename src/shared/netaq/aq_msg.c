/* In-game messages of the AQ session layer (netaq), decompiled by hand. */
#include "mh1/types.h"

typedef struct { f32 x, y, z; } VEC3;

/* a player's work in the game overlay: 0x10E0 bytes each, from 0x476DD0 */
typedef struct {
    u8 unk_0x0[0x38];
    VEC3 pos;               /* 0x38 */
    u8 unk_0x44[0x92 - 0x44];
    s16 unk_0x92;           /* 0x92 */
    u8 unk_0x94[0x1E2 - 0x94];
    u16 unk_0x1E2;          /* 0x1E2 */
    u8 unk_0x1E4[0x10E0 - 0x1E4];
} AQPLAYER;
extern AQPLAYER D_00476DD0[];
extern u8 D_0048BF7D[];     /* this console's player */

/* sends a message on a channel (1-9); the packet is a 12-byte header (channel, sequence, size, time, to, type,
   flag) and the message (map/online.md) */
void func_00822800(int chan, u8 *msg, int mode, u8 seq);

typedef struct {
    u8 type;
    u8 size;
    u8 unk_0x2;
    u8 unk_0x3;
    VEC3 pos;
    s16 unk_0x10;
    s16 unk_0x12;
    s16 player;
} AQMSG_POS;

#ifdef NON_MATCHING   /* registers and instruction order: the player's base is in another register */
/* message 2 (0x18 bytes): this console's player's position and its unk_0x92 */
void func_00821850(s16 v) {
    AQMSG_POS m;
    AQPLAYER *p = D_00476DD0;
    int me = D_0048BF7D[0];

    m.size = 0x18;
    m.unk_0x2 = 0;
    m.type = 2;
    m.unk_0x3 = 2;
    p += me;
    m.pos = p->pos;
    m.unk_0x12 = v;
    m.unk_0x10 = p->unk_0x92;
    m.player = me;
    func_00822800(7, (u8 *)&m, 0, 1);
}
#endif

#ifdef NON_MATCHING   /* the message sits 8 bytes higher on the stack, and two argument loads swap */
/* message 4 (8 bytes): byte 0 type, 1 size, 2 sender, 3 type again, 4 1, 5 player, 6 its state (unk_0x1E2), 7 0 */
void func_00821400(int player, int a1, int a2) {
    u8 m[8];

    if (player < 4 && a2 == 0) {
        u16 v = D_00476DD0[player].unk_0x1E2;

        if (v < 0x80) {
            m[1] = 8;
            m[5] = player;
            m[4] = 1;
            m[6] = v;
            m[0] = 4;
            m[3] = 4;
            m[7] = 0;
            m[2] = D_0048BF7D[0];
            func_00822800(7, m, 0, 4);
        }
    }
}
#endif
