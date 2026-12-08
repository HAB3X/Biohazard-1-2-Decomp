/* GAME.BIN: grid object type reads and the saved actor records */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 phase;
    u8 pad2C[0x78 - 0x2C];
} SavedRec;

extern SavedRec D_003614F0[];

/* Saves the actor's position, facing, room and phase into its slot of the saved record table. */
void save_actor_6d6de0_transform_and_sequence(Thing *t) {
    SavedRec *r = &D_003614F0[FIELD(t, u8, VER(0xFB5, 0xFD1))];

    r->pos = *(Vec3 *)&t->pos[0];
    r->yaw = t->rot[1];
    r->room = t->scenario;
    r->phase = FIELD(t, s32, VER(0x1150, 0x1168));
}
