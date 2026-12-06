/* GAME.BIN: tasks that request a sound and delete themselves, and an actor record flag initialiser. */

#include "common.h"
#include "thing.h"

/* An entry of D_003614F0 (0x78 bytes): the room entity registry. */
typedef struct {
    u8 unk0[0x22];
    u16 flags;
    u8 unk24[0x78 - 0x24];
} EntityRecord;

extern EntityRecord D_003614F0[];

void initialize_actor_6ed9c0_record_flags_and_command_one_candidate(Thing *t) {
    EntityRecord *r = &D_003614F0[FIELD(t, u8, 0xFB5)];

    r->flags |= 9;
    FIELD(t, u8, 0xFD3) = 0;
    FIELD(t, u8, 0xFD2) = 0;
    FIELD(t, u8, 0xFD1) = 0;
    FIELD(t, u8, 0xFD0) = 0;
    t->act[0] = 0;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    FIELD(t, u8, 0xFB8) = 0;
    FIELD(t, u8, 0xFB7) = 0;
    FIELD(t, u8, 0xFCF) = 1;
}
