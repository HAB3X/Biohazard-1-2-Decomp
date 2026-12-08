/* GAME.BIN: the scripted actor's up alignment and the aux descriptor position message. */

#include "common.h"
#include "thing.h"

void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);

/* A type 7 message: 4 header bytes, a position and a heading. */
typedef struct {
    u8 type;
    u8 size;
    u8 unk2;
    u8 unk3;
    u8 pad[4];
    f32 pos[3];
    u16 yaw;
    u8 unk26[0x10];
} PosHeadingMessage;

/* Sends the position and heading of an auxiliary descriptor to the other players. */
void route_auxiliary_descriptor_position(u8 *d) {
    PosHeadingMessage m;

    m.type = 7;
    m.unk3 = 0;
    m.unk2 = 0;
    m.size = 0x18;
    m.pos[0] = *(f32 *)(d + 8);
    m.pos[1] = *(f32 *)(d + 0xC);
    m.pos[2] = *(f32 *)(d + 0x10);
    m.yaw = *(u16 *)(d + 0x14);
    func_001AF000(9, (u8 *)&m, 0, 4);
}
