#include "common.h"
#include "object.h"

typedef struct {
    u8 pad0[0x74];
    u8 room[4];
    s32 wait[4];
    f32 x[4];
    f32 y[4];
    f32 z[4];
} FarPlayers;
extern FarPlayers *D_24B228;
extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
void func_006BCE70(s32 p);

/* Stores another player's room and position in the table of remembered positions with a 90-frame wait. */
void func_006BCE70(s32 p) {
    DrawObjFull *o;

    if (p != D_0048BF7D[0] && D_24B228 != NULL) {
        o = &D_00476DD0[p];
        D_24B228->room[p] = o->unk1E2;
        D_24B228->x[p] = o->unk38[0];
        D_24B228->y[p] = o->unk38[1];
        D_24B228->z[p] = o->unk38[2];
        D_24B228->wait[p] = 0x5A;
    }
}
