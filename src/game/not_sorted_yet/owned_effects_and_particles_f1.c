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

/* Moves one spinning piece of the burst an enemy gives off when it is hit (Effect_SpawnBurst72To75) on by one frame.
   The piece turns; its distance from the point it flies out of (its "offset") turns with its spin and grows by its
   speed; and its speed grows each frame, as if pulled. Once its wait runs out (frames, 30 a second) it fades a little
   each frame and ends when it can no longer be seen. Runs every frame as step 1 of that burst's list of steps
   (jtbl_006D53C8). File 2 has its own copy in effects_npc_walk_and_room_cells_f2.c.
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
/* Ends one of the leeches on a leech man: lets go of its parts (Effect_ReleaseParts) and gives its place back to the
   list of effects the game can show at once (Effect_Free). It is step 2 of the leeches' list of steps (jtbl_006D4EC0,
   run by Effect_RunStepOrEndIfTargetGone), which runs once when the leech man is gone. One of four identical copies.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotB(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* Ends an effect: lets go of its parts (Effect_ReleaseParts) and gives its place back to the list of effects the game
   can show at once (Effect_Free). It is step 2 of the list of steps jtbl_006D53B8 (run by Effect_RunStepByType), used
   by the drops of blood (effect 0x69) that Enemy_DripBlood lets fall from a hurt enemy; it runs once when a drop is
   over. One of four identical copies.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotA(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* Ends one piece of the burst an enemy gives off when it is hit (Effect_SpawnBurst72To75): lets go of its parts
   (Effect_ReleaseParts) and gives its place back to the list of effects the game can show at once (Effect_Free). It is
   step 2 of that burst's list of steps (jtbl_006D53C8), run once when the piece has faded. One of four identical
   copies.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_FreePartsAndSlotC(Obj250L *p) {
    Effect_ReleaseParts(p);
    Effect_Free(p);
}

// src: DECOMPME 27Fn0.c func_01F6E490_hospital_b_02 (decomp.me/scratch/27Fn0)
/* Ends an effect: lets go of its parts (Effect_ReleaseParts) and gives its place back to the list of effects the game
   can show at once (Effect_Free). It is step 3 of the list of steps jtbl_006D5480 (run by func_005488B0, which nothing
   in our C names yet), run once when the effect is over. One of four identical copies.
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

/* Starts one small coloured speck on a leech man, so the player sees specks drift off its body. kind (0, 1 or 2) picks
   one of three lists of 16 colours (D_006D4F00) and a random colour from it; a flags value with 0x80 added takes a
   colour 5 further on. The speck starts 5 game units above the leech man's feet and waits the kind's delay (D_0023A790)
   plus 0 to 15 frames (up to half a second) before it shows. Out: the speck, or nothing (NULL) when every place in the
   list of effects the game can show at once is taken. Effect_RunOwnerParticleBursts calls it.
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
    /* Start effect 0xB9 (the speck) with no turn, at no offset yet. */
    fx = Effect_Spawn(NULL, ofs, 0, 0xB9, 0, 0x1A193, func_00542D00);
    if (fx != NULL) {
        /* Set it up: two values whose use is not known yet (0x80 and, below, a random number), hidden until its wait
           ends, its height, colour, wait and the leech man it belongs to. */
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
/* Starts a flying effect (kind 7) from a character, at a moment its motion names. style picks a row of D_006D5B20
   (0xFF: no effect for this style), which gives the effect (D_006D5A98) and where it starts as a distance from the
   character's hand or body part (D_006D5AB0). That distance is turned the way the part faces (its matrix: the grid of
   numbers that holds a model part's place and turn) and added to the part's place; the effect faces where the part
   faces. Character motions call it through MotEvent_Effect, and the item-use step func_0062CF10 (still in assembly)
   calls it too.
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
            /* Set the new effect up: in use, its step and timers at 0, its model, the step that flies it each frame
               (integrate_type7_...) and how it is drawn, with flags 0x8193 (its draw settings; not all named yet). */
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
            /* Work out where it starts and which way it faces. */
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

/* Puts an effect at the end of the barrel of the gun its holder has in hand, so a gun's flash or flame comes out of the
   barrel. The barrel's end, as a distance from the gun (gWeapons, from byte 0x38 of the weapon's row), is turned the
   way the gun model faces and added to the gun's place. The effect also faces the way the gun faces, turned by two set
   angles (D_00239E94 about the upright line and D_00239CDC about the side line; their values are in the data, not known
   in degrees yet). Effect_RunOwnedBurst calls it every 5 frames (6 times a second).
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

/* Puts the leeches on a leech man (enemy kind 0x1B), only in The Hive (scenario 0x1C), so the player sees leeches
   crawling on its body. It makes one speck maker (effect 0xB9, run each frame by Effect_RunOwnerParticleBursts) and 25
   leeches from the list D_006D4D10 (27 for a leech man made from its enemy file's form 8). Each leech rides on its own
   joint (a "bone" of the model's skeleton) at the place the list gives. It first adds one to a count on the leech man
   (byte 0xD33), before it checks the actor, so the count also goes up when nothing is given (a leech man that is
   neither an enemy nor a player). Leechman_Init, Leechman_EmergeAtSpawnPoint and Leechman_EnterAtPlace call it when a
   leech man appears.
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

/* The every-frame step of an effect started by Effect_CreateOwnedByMode, coming out of the end of a gun's barrel. A
   leader (byte unk5 is 0) stays at its holder's barrel and every 5 frames (6 times a second) starts a follower with the
   next of four looks there. It hides once its own time (timer1) runs out, and ends as soon as its holder stops what it
   was doing at the start (action 2, step 2; the byte at 0x1E0 notes that it stopped). A follower (unk5 1) lives until
   its timer1 runs out (frames, 30 a second). Each frame its parts take their pose and timer2 goes up by 2 (60ths of a
   second).
   Name: worked out from what it does.
   match: (kept this way to rebuild the original exactly) the local variables are listed in the original's order.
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

/* Starts an effect that belongs to a character (kind 9) and runs Effect_RunOwnedBurst each frame. mode and the look
   number in sel together pick a row of D_006D4D00 (the effect and its look). When the top bit of sel is set
   (0x80000000) the effect is a follower, not a leader. ofs is where it starts; when the matrix m (the grid of numbers
   that holds a place and a turn) is given, the effect is turned the way m faces. Effect_SpawnContactStyle (still in
   assembly) and Effect_RunOwnedBurst call it.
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
/* Starts three effects at a spot (what each looks like is not known yet): effects 0x3C and 0x3D there, turned by yaw
   (0x10000 is a full turn), and effect 0x3E at a place a set distance from the spot (D_006D7D98, turned the same way),
   1 game unit above the floor there. 0x3E waits 10 frames, stays 900 frames (30 seconds) and then fades. It also plays
   sound number arg from sound table 2 at the spot, unless arg is -1 (no sound). Room jobs that start effects from a
   list call it (Job_SpawnListedEffects, Job_SpawnEffectTripleList, Job_SpawnShotAndEffectsFromTables).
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

/* The every-frame step of a leech man's speck maker (Leechman_SpawnLeechEffects starts it). The leech man's own code
   sets bits in its byte 0xC37 to ask for specks (which of its moves set them is not known yet): bit 1 makes one speck
   every 15 to 30 frames (half a second to a second); bit 2 or bit 4 makes six specks every frame, bit 8 or bit 0x10 ten
   every frame (bits 4 and 0x10 take the other colours, see Effect_SpawnRandomColourParticle). When the leech man is
   gone or in another room it ends, and clears the leech man's count of leech sets (byte 0xD33) so they can be given
   again.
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
