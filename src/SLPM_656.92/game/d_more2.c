/* GAME.BIN, File 2: actor handlers between 0x5C0000 and 0x640000, part 10 (files that read the shared globals in another width than part 9). */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"

extern u8 D_003E8230[][0x1180];
extern ActorD D_00476DD0[];
extern Vec3 D_0071C3B0[];
extern u8 D_00737A90[];
extern s16 D_249AC8[4];
extern s16 D_24AFCC;
extern f32 D_24B130;
extern f32 D_24B134;
extern f32 D_24B13C;
extern u8 D_24B144;
extern u8 D_24B148;
extern u8 D_24B1D0;

s32 Char_IsOutOfGame(ActorD *p, s32 a);
f32 Thing_MeasureNpcDistance(ActorD *t, s8 n);
void func_006050D0();

/* Finds which of the four fixed points is closest to any visible actor, moves the actor to that point, gives it the point's yaw, stores the distance in `distOut` when it is
   not NULL and returns the point's number (-1 when there was none). */
s32 snap_actor_to_nearest_point(ActorD *a, f32 *distOut) {
    s16 i;
    s16 j;
    s16 bestIdx = -1;
    f32 *epos;
    f32 best = 1000.0f;
    f32 d;

    for (i = 0; i < D_24AFCC; i++) {
        if (D_00476DD0[i].active != 0 && D_00476DD0[i].visible != 0) {
            epos = D_00476DD0[i].pos;
            for (j = 0; j < 4; j++) {
                d = flvecCalcDistance(epos, (f32 *)&D_0071C3B0[j]);
                if (!(best <= d)) {
                    best = d;
                    bestIdx = j;
                }
            }
        }
    }
    if (bestIdx >= 0) {
        *(Vec3 *)a->pos = D_0071C3B0[bestIdx];
        a->rot[1] = D_249AC8[bestIdx];
        if (distOut != NULL) {
            *distOut = best;
        }
    }
    return bestIdx;
}

/* When the slot's flag 0x20 is set, clears it and, for a kind that has a speed entry, sets the actor's two countdowns (scaled by D_24B1D0), marks it, picks its target from the
   actor table by the owner number at 0xC43 and records 0x1FFF for it at 0xC00. Returns 1 when it did. */
s32 start_actor_follow(ActorD *a) {
    u8 *flags = &D_0071A075[a->unkBB0 * 0x60];
    s16 speed;
    ActorD *owner;

    if (!(*flags & 0x20)) {
        return 0;
    }
    *flags &= ~0x20;
    speed = D_00737A90[a->kind];
    if (speed == 0) {
        return 0;
    }
    func_006050D0(a, flags);
    a->unkC4E = speed * (s16)(0x3C / D_24B1D0);
    a->unkC50 = 0x12C / D_24B1D0;
    a->unkCB0 |= 0x20;
    owner = &D_00476DD0[a->unkC43];
    if (owner->type == 0) {
        a->target = &D_00476DD0[owner->unk6];
        a->unkC42 = 0;
    } else {
        a->target = D_003E8230[owner->unk6];
        a->unkC42 = 1;
    }
    a->unkC00[a->unkC42][a->unkC43] = 0x1FFF;
    return 1;
}

/* Looks at each of the ten NPCs that are in the game and in reach (their number is above `limit` in the actor's table at 0xC14) and keeps the closest one in the shared choice
   (number D_24B148, distance D_24B130); a farther candidate wins when the actor has flag 0x40 or is within 170 units in height. */
void update_nearest_npc_choice(ActorD *a, s16 limit) {
    ActorD *npc;
    s16 j;
    f32 dist;

    for (j = 0; j < 10; j++) {
        npc = (ActorD *)D_003E8230[j];
        if (Char_IsOutOfGame(npc, 0) == 0) {
            if (limit < a->unkC00[1][j]) {
                D_24B134 = Thing_MeasureNpcDistance(a, j);
                if (D_24B148 == 0x7F) {
                    D_24B148 = j;
                    D_24B144 = 1;
                    D_24B130 = D_24B134;
                } else {
                    dist = D_24B134;
                    if (!(D_24B130 <= dist)) {
                        D_24B13C = npc->pos[1] - a->pos[1];
                        if (D_24B13C < 0.0f) {
                            D_24B13C = D_24B13C * -1.0f;
                        }
                        if ((a->unkCB0 & 0x40) || D_24B13C < 170.0f) {
                            D_24B148 = j;
                            D_24B130 = dist;
                            D_24B144 = 1;
                        }
                    }
                }
            }
        }
    }
}
