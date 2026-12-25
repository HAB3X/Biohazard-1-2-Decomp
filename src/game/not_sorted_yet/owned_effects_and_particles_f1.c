/* FILE 1 ONLY | game > not sorted yet > owned_effects_and_particles_f1.c */
/* File 1's effects owned by a character: spinning and coloured particles, a flying effect started by a motion, the
   gun's muzzle effects and their followers, the leech man's leeches and particle bursts, three effects at a spot,
   and four copies of the step that frees an effect (Effect_ReleaseParts, then Effect_Free).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "effect_pool.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "enums/actor_type.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
#include "effect.h"

void Effect_ReleaseParts(Obj250L *p);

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

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void build_matrix_from_rotation_and_position(SpinFx *e);
u16 random_number(s32 n);

/* Moves a spinning particle on by one frame: it turns, its offset from its base point turns with the spin angle and
   moves by its speed, and the speed grows by its pull. Once its wait (frames, 30 a second) has run out it fades a
   little each frame and ends when it has faded away. It is step 1 of the effect step table jtbl_006D53C8 in both
   games' tables.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Effect_UpdateSpinParticle(SpinFx *e) {
    f32 m[16];
    f32 rotated[3];
    s32 left;

    e->rot[0] += e->rotVel[0];
    e->rot[1] += e->rotVel[1];
    e->rot[2] += e->rotVel[2];
    flmatInit(m);
    Mtx_SetAngles(0, e->spin, 0, (Mat44 *)m);
    flvecApplyMat33(rotated, e->off, m);
    e->pos.x = e->base.x + rotated[0];
    e->pos.y = e->base.y + rotated[1];
    e->pos.z = e->base.z + rotated[2];
    e->off[0] += e->vel[0];
    e->off[1] += e->vel[1];
    e->off[2] += e->vel[2];
    e->vel[0] += e->acc[0];
    e->vel[1] += e->acc[1];
    e->vel[2] += e->acc[2];
    build_matrix_from_rotation_and_position(e);
    left = e->timer - 1;
    e->timer = left;
    if ((s16)left < 0) {
        e->opacity -= e->fade;
        if (e->opacity < 0.0f) {
            e->opacity = 0.0f;
            e->state = 2;
            e->visible = 0; /* not drawn */
        }
    }
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back
   (Effect_Free). It is one of four identical copies; this one is step 2 of the effect step table jtbl_006D4EC0,
   which the effect runs once when it is over.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotB(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back
   (Effect_Free). It is one of four identical copies; this one is step 2 of the effect step table jtbl_006D53B8,
   which the effect runs once when it is over.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotA(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back
   (Effect_Free). It is one of four identical copies; this one is step 2 of the effect step table jtbl_006D53C8,
   which the effect runs once when it is over.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotC(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* An effect's last step: lets go of its parts (Effect_ReleaseParts) and gives its place in the effect pool back
   (Effect_Free). It is one of four identical copies; this one is step 3 of the effect step table jtbl_006D5480,
   which the effect runs once when it is over.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotD(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

#include "game.h"
#include "item.h"
#include "batch_gameplay_step.h"
#include "npc_script_f1.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"

extern u8 *D_006D4F00[];
extern s8 D_0023A790[8];
u16 random_number(s32 n);
void func_00542D00(Thing*);

/* Starts one small particle on a character (effect 0xB9): its colour is picked at random from 16 in the colour list
   of its kind (D_006D4F00; flag 0x80 adds 5 to the colour number), it starts 5 game units above the character's
   feet, and it waits the kind's delay (D_0023A790) plus 0 to 15 frames (30 a second) before it shows. Answers the
   effect, or NULL when the pool is full. Effect_RunOwnerParticleBursts calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
Obj250L *Effect_SpawnRandomColourParticle(DrawObjFull *parent, s32 kind, u8 flags) {
    f32 ofs[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;
    u8 colour;
    s32 i = kind & 0xFF;

    colour = D_006D4F00[i][random_number(1) & 0xF];
    if (flags & 0x80) {
        colour += 5;
    }
    fx = Effect_Spawn(NULL, ofs, 0, 0xB9, 0, 0x1A193, func_00542D00);
    if (fx != NULL) {
        fx->kind = 0xB;
        fx->unk4 = 0x80;
        fx->unk5 = kind;
        fx->visible = 0; /* not drawn */
        fx->unkE8 = 5.0f + parent->pos[1];
        fx->unk32[0] = colour;
        fx->timer0 = D_0023A790[i] + (random_number(1) & 0xF);
        fx->target = parent;
        fx->owner = parent;
        fx->unk9C = random_number(1);
    }
    return fx;
}
Obj250L *Effect_AllocForId();
void Effect_FindDefinition(Obj250L *p, void **out, u16 n);
void Effect_InitParts();

extern u8 D_006D5B20[];
extern u8 D_006D5A98[];
extern f32 D_006D5AB0[][3];
extern u8 D_363950[];
extern u8 D_341EB0[];
extern u8 integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound[];
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Mat_GetHeading(f32 *m);

void Effect_StartLocalFlight(void *owner, f32 *m, s32 style);
/* Starts a flying effect (kind 7) for an owner: the style picks a row of D_006D5B20, which gives the effect
   (D_006D5A98) and an offset (D_006D5AB0). The effect starts at the matrix's position plus that offset turned the
   same way, facing where the matrix faces. A style with no row (0xFF) starts nothing. Character motion events call
   it (MotEvent_Effect), and so does the code at 0x0062CF10.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_StartLocalFlight(void *owner, f32 *m, s32 style) {
    f32 pos[3];
    f32 rot[3];
    Obj250L *p;
    u8 idx = D_006D5B20[style];
    u8 *res;
    s32 i;

    if (idx != 0xFF) {
        i = idx & 0xFF;
        res = &D_006D5A98[i];
        if ((p = Effect_AllocForId(*res)) != NULL) {
            p->active = 1;
            p->unk2 = 6;
            p->timer0 = 0;
            p->timer1 = 0;
            p->timer2 = 0;
            p->unk30 = 0;
            p->id = *res;
            p->unk23A = Effect_FindModelIndex(p->id);
            p->unk1F4 = D_363950;
            p->kind = 7;
            p->update = integrate_type7_local_displacement_apply_two_contact_queries_and_throttle_sound;
            p->unk4 = idx;
            p->draw = D_341EB0;
            p->target = owner;
            flmatInit((f32 *)&p->mtxCopy);
            flmatGetTrans(pos, m);
            flvecApplyMat33(rot, D_006D5AB0[i], m);
            Vec3_Add(pos, pos, rot);
            Mtx_RotAngles(0, 0x10000 - Mat_GetHeading(m), 0, (f32 *)&p->mtxCopy);
            flmatSetTrans((f32 *)&p->mtxCopy, pos[0], pos[1], pos[2]);
            p->mtx = &p->mtxCopy;
            p->flags = 0x8193;
            p->unk5 = 0;
        }
    }
}

void request_bank2_sound_remapped(f32 *pos, s32 a);

/* 4 extra words: delay slot copies left on the fall-through, and the work pointer is in s1, not s3 */
#ifdef NON_MATCHING
#include "src/engine/memory_cards/save_work.h"

#endif

extern ItemActorRef D_003967EC[];
extern u8 gWeapons[][0x44];
extern f32 D_00239E94;

/* Moves an effect to the muzzle of the weapon its holder has in hand: the weapon's muzzle offset (gWeapons, bytes
   0x38 on) is turned by the gun model's matrix and added to the gun's position, and the effect takes the gun's
   matrix with two fixed turns (D_00239E94 and D_00239CDC). Effect_RunOwnedBurst calls it every 5 frames.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_PlaceAtWeaponMuzzle(Obj250L *p) {
    u8 *holder = p->target;
    u8 *item = D_003967EC[holder[0xC7C]].obj;
    Vec3 pos;
    f32 m[16];

    flvecApplyMat33((f32 *)&pos, (f32 *)(gWeapons[*(u16 *)(holder + 0xCA8)] + 0x38), (f32 *)(item + 0x1C0));
    pos.x += *(f32 *)(item + 0x200);
    pos.y += *(f32 *)(item + 0x204);
    pos.z += *(f32 *)(item + 0x208);
    flmatInit(m);
    flmatRotY33(m, D_00239E94);
    flmatRotX33(m, D_00239CDC);
    flmatMul33_2(m, (f32 *)(item + 0x1C0));
    flmatCopy((f32 *)&p->mtxCopy, m);
    *(Vec3 *)p->ofs = pos;
}

extern u8 Effect_DrawQueuedPart[];

/* Puts the leeches on a leech man in The Hive (SCENARIO_THE_HIVE, 0x1C) only: one particle controller (effect 0xB9,
   run by Effect_RunOwnerParticleBursts) and 25 leech effects from D_006D4D10, 27 for its form 8, each riding on its
   bone of the model at its offset. It counts each set it gives in unkD33. Only for a leech man (kind 0x1B) that is
   an enemy or a player. Leechman_Init, Leechman_EmergeAtSpawnPoint and Leechman_EnterAtPlace call it when a leech
   man appears.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_SpawnLeechEffects(Thing *t) {
    Obj250L *e;
    LeechPartRow *row;
    void *first;
    s32 count;
    s32 i;
    void *second;
    void *def[2];
    void **parts;

    if (gOptionsScenario[0] != 0x1C) {
        return;
    }
    if (t == NULL) {
        return;
    }
    switch (t->kind) {
    case 0x1B:
        break;
    default:
        return;
    }
    t->unkD33++;
    count = 0x19;
    if (t->type == ACTOR_TYPE_ENEMY) {
        if (t->def == 8) {
            count += 2;
        }
    } else if (t->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    /* the particle controller */
    if ((e = Effect_AllocForId(0xB9)) != NULL) {
        e->visible = 0; /* not drawn */
        e->unk4 = 0x80;
        e->update = Effect_RunOwnerParticleBursts;
        e->kind = 0xB;
        e->unk4 = 0x80;
        e->draw = Effect_DrawQueuedPart;
        e->target = t;
        e->timer0 = 0;
    }
    /* the leeches, each on its bone */
    for (i = 0, parts = &def[1]; i < count; i++) {
        row = &D_006D4D10[i];
        if ((e = Effect_AllocForId(row->id)) != NULL) {
            Effect_SelectVariant(e, row->id, 0);
            Effect_FindDefinition(e, def, e->unk206);
            first = def[0];
            second = *parts;
            e->update = Effect_RunStepOrEndIfTargetGone;
            e->kind = 0xB;
            e->unk4 = i;
            e->draw = Effect_DrawQueuedPart;
            e->mtx = *(Mat44 **)&t->model->blockTable[row->bone * 4];
            flmatCopy((f32 *)&e->mtxCopy, e->mtx);
            *(Vec3 *)e->boneOfs = *(Vec3 *)row->at;
            e->flags = 0x1A193;
            Effect_InitParts(e, first, second, 0);
            e->target = t;
            e->owner = (DrawObjFull *)t;
        }
    }
}
#include "item.h"
#include "model.h"
#include "motionm.h"
#include "effect_pool.h"
#include "src/engine/memory_cards/save_work.h"
#include "game_setup.h"
#include "shot_pose.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "enemy_ai.h"
#include "game_not_sorted_yet_decls.h"
extern u8 gEffectMasks[];
void Effect_RunOwnedBurst(Obj250L *p);
void Effect_ReleaseParts(Obj250L *p);
void Effect_CreateOwnedByMode(void *owner, f32 *m, f32 *ofs, s32 mode, u32 sel);

/* An effect's parts: their ids, then the parts. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} EffectPartSet;

/* The every-frame update of an effect made by Effect_CreateOwnedByMode. A leader (unk5 0) stays at its holder's
   weapon muzzle and every 5 frames (one sixth of a second) makes a follower of the next of four variants there; it
   ends once its holder leaves action 2 step 2 (the byte at 0x1E0 remembers that). A follower (unk5 1) only lives out
   timer1 (frames). Each frame its parts are posed and timer2 goes up by 2 (60ths of a second).
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the declaration order
   (holder, parts, index) gives the original's registers.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_RunOwnedBurst(Obj250L *p) {
    u8 *t = p->target;
    EffectPartSet *ps;
    s32 i;

    switch (p->act[0]) {
    /* first frame: show it and start the 5-frame clock (falls through) */
    case 0:
        p->act[0]++;
        p->visible = 1; /* drawn */
        p->unk1F8 = ((s32 *)p->unk1F4)[6];
        p->timer3 = 5;
        p->unk174[0x1E0 - 0x174] = 0;
    case 1:
        if (p->unk174[0x1E0 - 0x174] == 0) {
            if (t[8] != 2 || t[9] != 2) {
                p->unk174[0x1E0 - 0x174] = 1;
            }
        }
        switch (p->act[1]) {
        case 0:
            p->visible = 1; /* drawn */
            p->act[1]++;
            p->pos = *(Vec3 *)p->ofs;
        case 1:
            break;
        default:
            goto end;
        }
        /* a leader: end with its holder, else make a follower every 5 frames */
        if (p->unk5 == 0) {
            if (p->visible && --p->timer1 < 0) {
                p->visible = 0; /* not drawn */
            }
            if (p->unk174[0x1E0 - 0x174] != 0) {
                p->act[0]++;
                p->act[1] = 0;
                p->visible = 0; /* not drawn */
                return;
            }
            if (--p->timer3 <= 0) {
                p->timer3 = 5;
                p->timer0++;
                if (p->timer0 >= 4) {
                    p->timer0 = 0;
                }
                Effect_PlaceAtWeaponMuzzle(p);
                Effect_CreateOwnedByMode(t, (f32 *)p->mtx, p->ofs, p->unk4, p->timer0 | 0x80000000);
            }
        /* a follower: end when its time is up */
        } else if (--p->timer1 < 0) {
            p->act[0]++;
            p->act[1] = 0;
            p->visible = 0; /* not drawn */
            return;
        }
        /* pose the parts for this frame */
        ps = (EffectPartSet *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            p->unkF4[i] = Effect_SamplePartPose(p, ps->parts[i], ps->ids[i]);
        }
        p->timer2 += 2;
        break;
    /* over: free it */
    case 2:
        Effect_ReleaseParts(p);
        Effect_Free(p);
        break;
    }
end:;
}

/* Starts an effect owned by a character (kind 9): the mode plus the variant number in sel picks a row of D_006D4D00
   (the effect and its form). Bit 0x80000000 of sel marks it a follower. It starts at ofs, turned by m when m is
   given, and runs Effect_RunOwnedBurst. Effect_SpawnContactStyle and Effect_RunOwnedBurst call it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_CreateOwnedByMode(void *owner, f32 *m, f32 *ofs, s32 mode, u32 sel) {
    Obj250L *p;
    s32 id;
    s32 k;
    u32 idx;
    void *second;
    void *first;
    void *def[2];

    idx = sel & 0x7FFFFFFF;
    k = (mode + idx) * 2;
    id = D_006D4D00[k];
    if ((p = Effect_AllocForId(id)) != NULL) {
        p->kind = 9;
        p->unk5 = (sel & 0x80000000) != 0;
        Effect_SelectVariant(p, id, D_006D4D00[k + 1]);
        Effect_FindDefinition(p, def, p->unk206);
        first = def[0];
        second = def[1];
        p->update = Effect_RunOwnedBurst;
        p->unk4 = mode;
        p->draw = Effect_DrawQueuedPart;
        p->timer0 = idx;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy((f32 *)&p->mtxCopy, m);
            p->mtx = &p->mtxCopy;
        }
        p->target = owner;
        p->flags = 0x1A193;
        Effect_InitParts(p, first, second, gEffectMasks[id]);
    }
}

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
Obj250L *Effect_SpawnStandard();
/* Starts three effects at a spot: 0x3C and 0x3D there, turned by yaw (0x10000 a full turn), and 0x3E on the floor
   below an offset from it (D_006D7D98, turned the same way), which waits 10 frames, stays 900 frames (30 seconds)
   and then fades. Plays bank-2 sound arg there unless arg is -1. Room jobs that start listed effects call it
   (Job_SpawnListedEffects, Job_SpawnEffectTripleList, Job_SpawnShotAndEffectsFromTables).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnThreeAtSpot(Vec3 *pos, s32 yaw, s32 arg) {
    Mat44 m;
    Vec3 ofs;
    u8 kind;
    Obj250L *fx;

    ofs = D_006D7D98;
    flmatInit((f32 *)&m);
    Mtx_SetAngles(0, (s16)yaw, 0, (Mat44 *)&m);
    Effect_SpawnStandard(&m, pos, -1, 0x3C, 0, 0x1A193);
    Effect_SpawnStandard(&m, pos, -1, 0x3D, 0, 0x1A193);
    flvecApplyMat33_2((f32 *)&ofs, (f32 *)&m);
    ofs.x += pos->x;
    ofs.y = pos->y;
    ofs.z += pos->z;
    ofs.y = 1.0f + Coll_GetFloorHeight((f32 *)&ofs, &kind, 0xFF);
    fx = Effect_Spawn(&m, (f32 *)&ofs, -1, 0x3E, 0, 0x1A193, Effect_UpdateThenFadeOut);
    if (fx != NULL) {
        fx->timer0 = 10;
        fx->timer3 = 0x384;
        fx->unkF0 = D_00239CCC;
    }
    if (arg != -1)
        request_bank2_sound_remapped((f32 *)pos, arg);
}

typedef struct {
    u8 pad0[0x1E2];
    u16 room;           /* 0x1E2 */
    u8 pad1E4[0xC37 - 0x1E4];
    u8 burstFlags;      /* 0xC37 */
    u8 padC38[0xD33 - 0xC38];
    s8 flagD33;         /* 0xD33 */
} BurstOwner;

/* The every-frame update of a leech man's particle controller (Leechman_SpawnLeechEffects starts it). As its owner's
   flags (byte 0xC37) ask: bit 1 makes one particle every 15 to 30 frames (half a second to a second); bits 2 or 4
   make six every frame, bits 8 or 0x10 ten every frame (4 and 0x10 use the second colours). It ends when the owner
   is gone or in another room.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_RunOwnerParticleBursts(Obj250L *p) {
    BurstOwner *o = p->target;
    s32 i;
    s32 left;

    if (o == NULL || gOptionsRoom[0] != o->room) {
        if (o != NULL) {
            o->flagD33 = 0;
        }
        Effect_ReleaseParts(p);
        Effect_Free(p);
        return;
    }
    if (o->burstFlags & 1) {
        left = p->timer0 - 1;
        p->timer0 = left;
        if ((s16)left < 0) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 0, 0);
            p->timer0 = (random_number(1) & 0xF) + 0xF;
        }
    }
    if (o->burstFlags & 2) {
        for (i = 0; i < 6; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 1, i);
        }
    } else if (o->burstFlags & 4) {
        for (i = 0; i < 6; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 1, i | 0x80);
        }
    }
    if (o->burstFlags & 8) {
        for (i = 0; i < 10; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 2, i);
        }
    } else if (o->burstFlags & 0x10) {
        for (i = 0; i < 10; i++) {
            Effect_SpawnRandomColourParticle((DrawObjFull *)o, 2, i | 0x80);
        }
    }
}
