/* NETAQ.BIN: in-game messages of the AQ session layer. */
#include "common.h"
#include "mh1/types.h"

typedef struct { f32 x, y, z; } VEC3;

/* a player's work in the game overlay: 0x10E0 bytes each, from 0x476DD0 */
typedef struct {
    u8 unk_0x0;
    u8 unk_0x1;             /* 0x01 */
    u8 unk_0x2[0x36];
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
    s16 unk_0x12;           /* 0x12 */
    s16 player;             /* 0x14 */
} AQMSG_POS;

extern u8 D_00825810[][4];
/* Takes the player (0-3) out of the list D_00825810 gives for the player's state unk_0x1E2: later entries move
 * up and the last becomes 0xFF. */
void func_008215D0(s32 player) {
    s32 i;
    s32 j;
    u8 *e;
    u8 *p;
    u16 v;

    if (player < 4) {
        v = D_00476DD0[player].unk_0x1E2;
        if (v < 0x80) {
            e = D_00825810[v];
            for (i = 0; i < 4; i++, e++) {
                if (*e == (u8)player) {
                    for (j = i, p = e; j < 3; j++, p++) {
                        p[0] = p[1];
                    }
                    *p = 0xFF;
                }
            }
        }
    }
}

/* Sends message 2 (0x18 bytes): this console's player's position and unk_0x92, with v. */
void func_00821850(s16 v) {
    AQMSG_POS m;
    u8 me = D_0048BF7D[0];
    AQPLAYER *p;

    m.size = 0x18;
    m.unk_0x2 = 0;
    m.type = 2;
    m.unk_0x3 = 2;
    p = &D_00476DD0[me];
    m.pos = p->pos;
    m.unk_0x10 = p->unk_0x92;
    m.unk_0x12 = v;
    m.player = me;
    func_00822800(7, (u8 *)&m, 0, 1);
}

/* message 4 (8 bytes): byte 0 type, 1 size, 2 sender, 3 type again, 4 1, 5 player, 6 its state (unk_0x1E2), 7 0 */
void func_00821400(int player, int a1, int a2) {
    u8 m[16];

    if (player < 4 && a2 == 0) {
        u16 v = D_00476DD0[player].unk_0x1E2;

        if (v < 0x80) {
            m[1] = 8;
            m[4] = 1;
            m[6] = v;
            m[0] = 4;
            m[5] = player;
            m[3] = 4;
            m[7] = 0;
            m[2] = D_0048BF7D[0];
            func_00822800(7, m, 0, 4);
        }
    }
}

extern s8 D_00825D24[];
/* Message 2 for this console: places the player it names. */
void func_008218F0(AQMSG_POS *m) {
    if (m->unk_0x12 == D_0048BF7D[0]) {
        AQPLAYER *p = &D_00476DD0[m->player];

        p->pos = m->pos;
        p->unk_0x92 = m->unk_0x10;
        D_00825D24[m->player] = 0;
        D_00476DD0[m->player].unk_0x1 |= 0x80;
    }
}
