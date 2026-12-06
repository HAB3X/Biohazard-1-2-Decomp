/* GAME.BIN: tasks that request a sound and delete themselves, and an actor record flag initialiser. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* An entry of D_003614F0 (0x78 bytes): the room entity registry. */
typedef struct {
    u8 unk0[0x22];
    u16 flags;
    u8 unk24[0x78 - 0x24];
} EntityRecord;

extern EntityRecord D_003614F0[];

void initialize_actor_6ed9c0_record_flags_and_command_one_candidate(Thing *t) {
    EntityRecord *r = &D_003614F0[FIELD(t, u8, VER(0xFB5, 0xFD1))];

    r->flags |= 9;
    FIELD(t, u8, VER(0xFD3, 0xFEF)) = 0;
    FIELD(t, u8, VER(0xFD2, 0xFEE)) = 0;
    FIELD(t, u8, VER(0xFD1, 0xFED)) = 0;
    FIELD(t, u8, VER(0xFD0, 0xFEC)) = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    FIELD(t, u8, VER(0xFB8, 0xFD4)) = 0;
    FIELD(t, u8, VER(0xFB7, 0xFD3)) = 0;
    FIELD(t, u8, VER(0xFCF, 0xFEB)) = 1;
}
