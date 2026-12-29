// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > effect_spawn_burst_around_f2.c */
/* A handful of pieces that fly from about a spot in File 2. */

#include "common.h"
#include "effect_spawn_burst_around_f2.h"

/* Throws a handful of pieces from about a spot; they all fly the same way, turning, and fall
   (Effect_UpdateScatteredFragment). The burst (0 to 3) says how many pieces, how they look and how far from the spot
   they start. dir is kept in the piece, but the steps of a piece do not read it. The two groups of switched lamps use
   bursts 0 and 1 (switched_lamps_jobs_f2.c).
   File 2 only. */
void Effect_SpawnBurstAround(Vec3 *at, s32 dir, s32 burst) {
    f32 side;
    f32 up;
    Obj250L *e;
    s32 id;
    s32 kind;
    s32 n;
    AroundBurst *row;

    row = &gBurstsAround[burst];
    id = row->effect;
    /* match: the counts are read through the table again; read through row, the function is 7 instructions short. */
    n = random_number(1);
    n = gBurstsAround[burst].count + (n & gBurstsAround[burst].more);
    /* match: the masked number is worked out here, before the loop; in the call it swaps two registers. */
    kind = (u16)id;
    do {
        if ((e = Effect_AllocForId(kind)) != NULL) {
            Effect_SelectVariant(e, id, 0);
            e->active = 1;
            e->visible = 0;
            e->kind = 0x19; /* match: the original sets this twice; once is one instruction short */
            e->update = Effect_RunFragmentStep;
            e->draw = Actor_DrawByKind;
            e->kind = 0x19;
            e->unk5 = 2;
            e->flags = 0x8193;
            e->unk1F4 = gEffectData;
            *(Vec3 *)e->boneOfs = *at;
            e->mtx = NULL;
            e->unk32[0] = 0xFF; /* 5 or more: the piece keeps the speed given here (Effect_InitSpinningParticle) */
            e->unk234 = (s16)dir;
            e->speed.x = 0.0f;
            e->speed.z = -5.0f;
            switch (burst) {
            case 0:
                up = (f32)(random_number(1) % 21) - 10.0f;
                side = (f32)(random_number(1) % 201) - 100.0f;
                break;
            case 1:
                up = (f32)(random_number(1) % 21) - 10.0f;
                side = (f32)(random_number(1) % 101) - 50.0f;
                break;
            case 2:
            case 3:
                up = (f32)(random_number(1) % 161) - 80.0f;
                side = (f32)(random_number(1) % 101) - 50.0f;
                break;
            }
            e->pos.x = e->boneOfs[0] + side;
            e->pos.y = e->boneOfs[1] + up;
            e->pos.z = e->boneOfs[2];
            e->unk30 = e->unk4 = row->looks[random_number(1) & 7];
        }
    } while (--n != 0);
}
