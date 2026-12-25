/* BOTH GAMES | game > effects > effect_sample_part_channel11.c */
/* Effects: starting a spinning particle, freeing an effect, reading a piece's size channel, and the effect a
   character's motion starts on it.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "effect_pool.h"
#include "game_effects_pool_decls.h"
#include "enemy_ai.h"
#include "game_effects_decls.h"
#include "effect_sample_part_channel11_decls.h"

/* A spinning particle, as its start sets it up (an Obj250L). */
typedef struct {
    u8 pad0[1];
    u8 visible;         /* 0x001 */
    u8 pad2[2];
    u8 kind;            /* 0x004 */
    u8 variant;         /* 0x005 */
    u8 pad6[2];
    u8 state;           /* 0x008 */
    u8 flag9;           /* 0x009 */
    u8 padA[2];
    s16 timer;          /* 0x00C */
    u8 padE[0x32 - 0xE];
    u8 mode;            /* 0x032 */
    u8 pad33[0x38 - 0x33];
    Vec3 pos;           /* 0x038 */
    Vec3 base;          /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    f32 off[3];         /* 0x0D8 */
    u8 padE4[0xF0 - 0xE4];
    f32 fade;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 opacity;        /* 0x214 */
    u8 pad218[0x234 - 0x218];
    s32 spin;           /* 0x234 */
} SpinFx;

/* One channel of a piece: where its keys are, how many and what it drives. */
typedef struct {
    s32 keys;           /* 0x0 */
    s16 unk4;           /* 0x4 */
    s16 type;           /* 0x6 */
} PieceChannel;

typedef struct {
    u8 unk0[4];
    s32 count;          /* 0x4 */
    s32 channel[1];     /* 0x8 */
} PieceChannelList;

typedef struct {
    u8 unk0[0x808];
    u8 *lists;          /* 0x808 */
} PieceSetA;

typedef struct {
    u8 unk0[4];
    s32 channelBase;    /* 0x4 */
} PieceSetB;

typedef struct {
    u8 unk0[0x18];
    u8 *a;              /* 0x18 */
    u8 *b;              /* 0x1C */
} PieceSets;

typedef struct {
    u8 unk0[0x10];
    s16 frame;          /* 0x10 */
    u8 unk12[0x1E2];
    PieceSets *sets;    /* 0x1F4 */
} PieceOwner;

typedef struct {
    u8 unk0[1];
    u8 row;             /* 0x1 */
    u16 block;          /* 0x2 */
    u8 unk4[0x4C];
    f32 scale[1];       /* 0x50 */
} PieceState;

extern f32 D_00239D20;
extern u8 Effect_DrawQueuedPart[];

f32 Key_Interpolate(void *keys, s16 frame, s16 n, void *channel);
void build_matrix_from_rotation_and_position(SpinFx *e);
Obj250L *Effect_AllocForId(s16 id);
void Effect_RunOwnerEffectStep(Thing *t);
void Effect_InitParts(Obj250L *p, void *def, void *parts, s32 mask);
void Effect_ReleaseParts(Obj250L *p);
void Effect_FindDefinition(Obj250L *p, void **out, u16 n);


/* Starts a spinning particle (action 0 of its update): shown, with random spin speeds, 5 frames before it fades, and
   a drift: variant 0 sideways 5 game units a frame (left or right at random), others backwards and up a little at
   random, unless mode is 5. It sits in an effect's action table, so nothing in the C calls it by name.
   Name: worked out from what it does.
   How the games differ: File 2 drifts only for modes below 5, and reads its own copy of the fade constant.
   Games: Both games.
   Versions: Japanese. */
void Effect_InitSpinningParticle(SpinFx *e) {
    f32 t;

    e->visible = 1; /* drawn */
    e->state = 1;
    e->flag9 = 0;
    build_matrix_from_rotation_and_position(e);
    e->base = e->pos;
    if (e->kind < 2) {
        e->rotVel[1] = random_number(1);
    } else {
        e->rotVel[1] = 0;
    }
    e->rotVel[0] = random_number(1);
    e->rotVel[2] = random_number(1);
    e->timer = 5;
    e->fade = VER(D_00239DA4, D_00239D24); /* File 2 reads its copy of the constant */
    e->acc[0] = 0.0f;
    e->acc[1] = D_00239D20;
    e->acc[2] = 0;
    e->vel[1] = 5.0f;
    if (e->variant == 0) {
        e->vel[0] = 5.0f;
        e->vel[2] = 0.0f;
        if (random_number(1) & 1) {
            e->acc[0] = -e->acc[0];
            e->vel[0] = -e->vel[0];
        }
#ifdef VERSION_F2
    } else if (e->mode < 5) { /* File 2: modes below 5 */
#else
    } else if (e->mode != 5) {
#endif
        t = random_number(1) & 3;
        e->vel[2] = -3.0f - t;
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: one variable carries
           the value through all three steps. */
        t -= 1.5f;
        e->vel[1] += t;
        t /= 10.0f;
        e->vel[0] = t;
    }
}

#ifdef VERSION_F1

/* Frees an effect's parts and gives the effect back to the pool when it ends (an effect's last action). The game
   has three copies of the same code at three addresses (Effect_Release, Effect_ReleaseCopyB and
   Effect_ReleaseCopyC), so all three are kept.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void Effect_Release(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

/* Frees an effect's parts and gives the effect back to the pool when it ends (an effect's last action). The game
   has three copies of the same code at three addresses (Effect_Release, Effect_ReleaseCopyB and
   Effect_ReleaseCopyC), so all three are kept.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void Effect_ReleaseCopyB(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

/* Frees an effect's parts and gives the effect back to the pool when it ends (an effect's last action). The game
   has three copies of the same code at three addresses (Effect_Release, Effect_ReleaseCopyB and
   Effect_ReleaseCopyC), so all three are kept.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
void Effect_ReleaseCopyC(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}
#endif

/* Reads every type-11 channel of an effect piece at the owner's frame and keeps one minus its value over 16, times
   scale, as the piece's size. Eff_SampleChildTrack calls it for each part, once a frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_SamplePartChannel11(PieceOwner *o, PieceState *st, f32 scale) {
    PieceSets *sets = o->sets;
    u8 *b = sets->b;
    PieceSetA *a = (PieceSetA *)sets->a;
    u32 i = 0;
    s32 off = ((s16 (*)[16])((u8 *)a + 0x1024))[st->block][st->row] * 0x98;

    for (; i < ((PieceChannelList *)(off + (s32)a->lists))->count; i++) {
        PieceChannelList *l = (PieceChannelList *)(off + (s32)a->lists);
        PieceChannel *c;
        void *keys;
        c = (PieceChannel *)(b + ((PieceSetB *)b)->channelBase);
        c += l->channel[i];
        keys = b + c->keys;
        if (c->type == 11) {
            f32 *out = &st->scale[i];
            *out = 1.0f - Key_Interpolate(keys, o->frame, c->unk4, c) / 16.0f;
            *out = *out * scale;
        }
    }
}

#ifdef VERSION_F1
/* Starts effect 0x23 on a character when its motion's effect event says so (MotEvent_Effect). Mode bit 0x40 starts
   nothing. With bit 0x80 the effect's unk5 is 0 and its step 5 for mode 0x81, else 8; otherwise unk5 is 1 and the
   step 8 (the test for 0x41 there can never be true, as bit 0x40 has already returned). In File 1 it starts only
   while event flag 0x40000 of bank 7 is clear and the room has a height listed in D_006D8190.
   Name: worked out from what it does.
   How the games differ: File 2 has no flag or room test, and its update is func_005BD7D0 (File 1:
   Effect_RunOwnerEffectStep).
   Games: File 1 only.
   Versions: Japanese. */
void Effect_StartOwnerEffect(void *owner, s32 mode) {
    Obj250L *fx;
    void *out[2];
    f32 gate = D_006D8190[gOptionsRoom[0]];

    if (!(mode & 0x40) && !(gWorldState.flagBanks[7][0] & 0x40000) && gate != 0.0f && owner != NULL) {
        if ((fx = Effect_AllocForId(0x23)) != NULL) {
            if (mode & 0x80) {
                fx->unk5 = 0;
                mode = (u8)((mode == 0x81) ? 5 : 8);
            } else {
                fx->unk5 = 1;
                mode = (u8)((mode == 0x41) ? 5 : 8);
            }
            fx->kind = 0x10;
            fx->visible = 0; /* not drawn */
            fx->update = Effect_RunOwnerEffectStep;
            fx->draw = Effect_DrawQueuedPart;
            fx->unk4 = mode;
            fx->mtx = &fx->mtxCopy;
            fx->flags = 0x1A593;
            fx->target = owner;
            Effect_SelectVariant(fx, 0x23, 0);
            Effect_FindDefinition(fx, out, fx->unk206);
            Effect_InitParts(fx, out[0], out[1], -1);
        }
    }
}
#else
/* File 2's copy of Effect_StartOwnerEffect (see the opening above the #ifdef).
   Games: File 2 only.
   Versions: Japanese. */
void Effect_StartOwnerEffect(void *owner, s32 mode) {
    Obj250L *fx;
    void *out[2];

    if (!(mode & 0x40) && owner != NULL) {
        if ((fx = Effect_AllocForId(0x23)) != NULL) {
            if (mode & 0x80) {
                fx->unk5 = 0;
                mode = (u8)((mode == 0x81) ? 5 : 8);
            } else {
                fx->unk5 = 1;
                mode = (u8)((mode == 0x41) ? 5 : 8);
            }
            fx->kind = 0x10;
            fx->visible = 0; /* not drawn */
            fx->update = func_005BD7D0;
            fx->draw = Effect_DrawQueuedPart;
            fx->unk4 = mode;
            fx->mtx = &fx->mtxCopy;
            fx->flags = 0x1A593;
            fx->target = owner;
            Effect_SelectVariant(fx, 0x23, 0);
            Effect_FindDefinition(fx, out, fx->unk206);
            Effect_InitParts(fx, out[0], out[1], -1);
        }
    }
}
#endif
