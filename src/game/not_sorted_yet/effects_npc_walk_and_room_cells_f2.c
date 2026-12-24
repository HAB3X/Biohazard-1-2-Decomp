// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > not sorted yet > effects_npc_walk_and_room_cells_f2.c */
/* File 2 code that has no folder of its own yet. It holds effect updates and starters, the door zone's touch
 * (DoorZone_TouchPrompt), the sweep of a contact point against the actors and the room and the room's difficulty cell
 * fill. */

#include "common.h"
#include "world_state.h"
#include "contact_basis.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "game.h"
#include "enemy.h"
#include "gamedecl.h"
#include "model.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "game_effects_pool_decls.h"
#include "game_player_motion_events_decls.h"
#include "game_not_sorted_yet_types.h"
#include "game_types.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "alpha_hunter_actions.h"
#include "game_not_sorted_yet_decls.h"
#include "enums/scenario.h"
#include "enums/actor_type.h"

/* The effect's child records: their ids, then their parts. */

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    f32 base[3];        /* 0x044 */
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

typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x008 */
    u8 pad9[0x24 - 9];
    Thing *target;      /* 0x024 */
    void *owner;        /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} PoseFx;

extern f32 D_00239CCC;
void Effect_ReleaseParts(Obj250L *e);
void Effect_PushPartTowardCamera(f32 dist, Obj250L *e, void *part);
s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d,
    u8 *kind);
void play_bank_12_sound_when_tagged(Thing *t, s32 a, f32 *pos);
Obj250L *Effect_SpawnSurfaceEffect(Thing *t, s32 kind, f32 *pos);
void build_matrix_from_rotation_and_position(SpinFx *e);
void Sound_StartFromBank(Thing *t, s32 id, u8 flag);
void func_00548520(void *owner, void *fx, s32 a, s32 b, s32 c);
void Actor_AddRotatedVelocity(Obj250L *t);
void Shot_HideAndFree(void *w);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: Identity_U32 is an identity
   inline; it makes the model pointer load after the node shift. File 2 only.
   Games: File 2 only.
   Versions: Japanese. */
static inline u32 Identity_U32(u32 v) {
    return v;
}

/* A thing in the room's pool: 0xDB0 bytes, 4 more than Thing has for File 2. */
typedef struct {
    s8 active;          /* 0x000 */
    u8 pad1[2];
    u8 kind;            /* 0x003 */
    u8 pad4[8];
    s16 delay;          /* 0x00C */
    u8 padE[0xDB0 - 0xE];
} DelaySlot;

typedef struct {
    u8 pad0[8];
    u16 fill;           /* 0x08 */
    u8 pad0A[0x20 - 0x0A];
} FillRow;

extern struct {
    u8 pad0[0x2F00];
    u16 cell[0x80][0x20];   /* 0x2F00 */
} D_00470090;
extern FillRow D_007253B0[];
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 index;          /* 0x00C */
    s16 wait;           /* 0x00E */
    u8 pad10[0x115 - 0x10];
    u8 flags;           /* 0x115 */
} FlagFx;
extern DelaySlot gEnemyPool[];


typedef struct {
    void *anim;
    u8 *unk4;           /* 0x04: the root bone */
    u8 unk8[0x54 - 8];
    u8 *unk54;          /* 0x54: the head bone */
    u8 unk58[8];
    u8 *unk60;
    u8 unk64[4];
    u8 *unk68;
} ModelBones;
typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} NpcModelScale;
extern NpcModelScale gNpcModelTable[];
extern f32 D_00239E8C;
extern f32 D_00239E90;

typedef struct {
    u8 pad0[0x40];
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C */
    u8 pad50[8];
    s32 dir;            /* 0x58 */
    u8 pad5C[0x6A - 0x5C];
    u16 callArg;        /* 0x6A */
    u8 pad6C[0x73 - 0x6C];
    s8 call;            /* 0x73 */
} DoorEntry;

typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x40 - 0x38];
    DoorEntry *door;    /* 0x40 */
    u8 pad44[0x54 - 0x44];
    s32 type;           /* 0x54 */
} DoorTouch;

void set_missing_session_flag(s32 a, s32 b);



s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, f32 *prev, f32 *cur, f32 *hit,
    f32 *nrm, u32 mask, s32 b, u32 *flags);

extern u8 gDoorOpen[];
extern s16 D_004776E0[][32];

/* Returns its argument unchanged; keeps the compiler from folding the value away.
   File 2 only. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

/* Returns its argument unchanged; keeps the compiler from folding the value away.
   File 2 only. */
static inline f32 Identity_F32(f32 v) {
    return v;
}

/* Plays the effect's start sound once, then casts a short segment downward. On the first hit it marks the effect as
   landed and starts a splash effect there.
   File 2 only. */
void Effect_StartSplashOnFloorHit(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->timer2 == 0 && e->timer3 != 0) {
        play_bank_12_sound_when_tagged(actor, e->timer3, pos);
    }
    if (e->act[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->mtxCopy);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (Grid_FirstTriangleHit(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->act[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            Effect_SpawnStandard(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->act[2] = 1;
        }
    }
}

/* Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's
   speed and its acceleration; once its delay has run out it fades out and ends.
   File 2 only. */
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
    e->pos[0] = e->base[0] + rotated[0];
    e->pos[1] = e->base[1] + rotated[1];
    e->pos[2] = e->base[2] + rotated[2];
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

/* Updates an effect that has several parts: the first frame takes the owner's value; each frame it samples every
   part, pushes the ones that were sampled toward the camera, and frees the effect when its lifetime runs out.
   File 2 only. */
void update_camera_adjusted_effect(Obj250L *e) {
    PartList *list;
    s32 i;

    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1; /* drawn */
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        /* fall through */
    case 1:
        e->timer1 -= 2;
        list = (PartList *)e->partIds;
        if (e->timer1 < 0) {
            if (e->flags & 0x2000) {
                Effect_ReleaseParts(e);
            }
            Effect_Free(e);
            return;
        }
        for (i = 0; i < e->nparts; i++) {
            void *part = list->part[i];
            u8 sampled = Effect_SamplePartPose(e, part, list->id[i]);

            e->unkF4[i] = sampled;
            if (sampled != 0) {
                Effect_PushPartTowardCamera(15.0f, e, part);
            }
        }
        e->timer2 += 2;
        break;
    case 2:
        break;
    }
}

/* Keeps the enemy from being hit and counts its timer down. When the timer has passed zero it raises event flag
   0x2C as ours, unless that flag is up already.
   File 2 only. */
void Enemy_RaiseEventFlagWhenTimeUp(Thing *t) {
    s32 left;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    left = t->timer2;
    left--;
    t->timer2 = left;
    if ((s16)left < 0 && !(gWorldState.flagBanks[6][1] & 0x1000)) {
        EvFlag_PutAsOurs(0x2C, 1);
    }
}

/* Resets the delay of every active enemy of type 0xB or 0xE in the room's pool to one second.
   File 2 only. */
void Enemy_ResetKindBAndEDelays(void) {
    s32 i;
    DelaySlot *t = gEnemyPool;

    for (i = 0; i < 50; i++, t++) {
        if (t->active != 0 && (t->kind == 0xB || t->kind == 0xE)) {
            t->delay = 60 / gFrameStep;
        }
    }
}

/* An effect that is thrown in an arc toward the chosen target. Once it reaches the floor it plays a sound, makes
   four shots and ends.
   File 2 only. */
void Pose_LaunchArc(PoseFx *e) {
    u8 kind;
    s16 angle[4];
    f32 m[16];
    s16 i;

    flmatInit(m);
    switch (e->state) {
    case 0:
        e->state++;
        e->vel[0] = 0;
        e->vel[1] = 15.0f;
        e->vel[2] = -9.0f;
        e->acc[0] = 0;
        e->acc[1] = D_00239D5C;
        e->acc[2] = D_00239CCC;
        Geom_PitchAndHeadingTo(angle, D_00476E08, e->pos);
        e->rot[1] = angle[1];
        e->rot[0] = 0;
        e->rot[2] = 0;
        Sound_StartFromBank((Thing *)e, 0x1B, 1);
        func_00548520(e->owner, e, 0, 0, 0);
        func_00548520(e->owner, e, 1, 0, 0);
        break;
    case 1:
        Actor_AddRotatedVelocity((Obj250L *)e);
        e->vel[1] += e->acc[1];
        e->vel[2] += e->acc[2];
        if (e->vel[2] > 0.0f) {
            e->vel[2] = 0.0f;
            e->acc[2] = 0.0f;
        }
        e->floor = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        if (e->pos[1] <= e->floor) {
            e->state++;
            e->pos[1] = e->floor;
            request_spatial_actor_sound_bank12(e->owner, 7, 0);
            for (i = 0; i < 4; i++) {
                Shot_Create(e->target, e->mtx, e->pos, e->rot, 3, (u8)i);
            }
            e->flags |= 1;
            Shot_HideAndFree(e);
        }
        break;
    }
}

/* A task that waits a number of frames and then ends as soon as its event flag is set.
   File 2 only. */
void func_005542A0(FlagFx *e) {
    switch (e->state) {
    case 0:
        e->state++;
        e->visible = 1; /* drawn */
        break;
    default:
        break;
    }
    if (e->wait != 0) {
        e->wait--;
        return;
    }
    if (gWorldState.flags[e->index >> 5] & (1 << (e->index & 0x1F))) {
        e->flags |= 1;
        Shot_HideAndFree(e);
    }
}

/* Tells whether an enemy type may appear: its bit is set in the allowed table. In the three showdown scenarios only
   types 0x29 and 0x2B count.
   File 2 only. */
s8 Enemy_IsTypeAllowed(s32 id) {
    if (gOptions.scenario >= SCENARIO_SHOWDOWN_1 && gOptions.scenario < 0x18) {
        if (id == 0x29 || id == 0x2B) {
            return 1;
        }
        return 0;
    }
    return ((1 << (id & 0x1F)) & D_00718200[id >> 5]) != 0;
}

/* A character stands on a door's zone. By its type the character gets the door's prompt (message, heading and walk-
   on distance); for the player we control the zone also starts the room change and marks the door as seen. A door
   with a call flag reports it once to the session.
   File 2 only. */
void DoorZone_TouchPrompt(DoorTouch *z) {
    DoorEntry *door = z->door;
    DrawObjFull *who = z->who;

    switch (who->type) {
    case ACTOR_TYPE_PLAYER:
        if (who->kind != gGame.playerNo) {
            return;
        }
        if (is_locally_controlled_actor(who) != 0) {
            gOptions.unk20 = gOptions.scenario;
            gOptions.nextRoom = door->room2;
            gGame.unk35 = door->id2;
            gGame.unk37 = 5;
            gWorldState.rooms[gOptions.room][1] |= (u16)(1 << door->id);
        }
        who->walkOn = 140.0f;
        who->doorAction = D_0023A8F0[z->type] + 0x1F;
        who->doorPending = 1;
        who->atDoor = 1;
        who->doorId = door->id;
        who->unkAD1 = 0xFF;
        break;
    case ACTOR_TYPE_NPC:
        return;
    case ACTOR_TYPE_ENEMY:
        who->doorAction = 7;
        who->doorPending = 1;
        who->walkOn = 168.0f;
        who->unkAD1 = 0xFF;
        break;
    }
    who->standHeading = (door->dir - 0x8000) & 0xFFFF;
    who->doorModel = door->model;
    if (who->type == ACTOR_TYPE_PLAYER && who->kind == gGame.playerNo && door->call == 1) {
        door->call = -1;
        set_missing_session_flag((door->callArg & 0xF000) >> 12, door->callArg & 0x1FF);
    }
}

/* While the head bone is higher above the feet than a limit, lowers the model's root bone by the excess, scaled by
   the character's size, so that tall poses stay on the floor.
   File 2 only. */
void Model_AdjustRootY(DrawObjFull *o) {
    ModelBones *b;
    f32 h;
    f32 s;
    f32 v;

    if (gGame.msgPlaying && o->unkB40 == 1) {
        return;
    }
    b = (ModelBones *)&o->model->unk0[0x820];
    h = FIELD(b->unk54, f32, 0x34) - o->pos[1] - D_00239E8C;
    if (h <= 0.0f) {
        return;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        s = o->gravity * (o->scale[1] / (o->npcModel ? gNpcModelTable[o->npcModel - 1].scale
                : gCharacterScales[o->character][0]));
        break;
    case ACTOR_TYPE_ENEMY:
        s = o->gravity;
        break;
    default:
        s = 0.0f;
        break;
    }
    v = h * s / D_00239E90;
    if (v < s) {
        v = s;
    }
    FIELD(b->unk4, f32, 0x74) = v;
}

/* Clears a 12-byte local buffer that nothing reads afterwards, so it does nothing the game can see.
   File 2 only. */
void Room_ClearUnusedScratch(void) {
    u8 buf[12];
    u8 *p = buf;
    u32 n = 12;

    if (p != NULL) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}

/* Fills the 128 by 32 cells of the room work area with the value the difficulty table gives for the current
   difficulty.
   File 2 only. */
void Room_FillCellsByDifficulty(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 128; i++) {
        for (j = 31; j >= 0; j--) {
            D_00470090.cell[i][j] = D_007253B0[gGame.difficulty].fill;
        }
    }
}

/* Sweeps a point on an actor's skeleton from where the contact record last saw it to where it is now, against the
   other actors and then the room. A hit is stored in the record; a hit on a type 9 actor tells it the position and
   normal. Returns 1 or 2 for hits on actors that the caller reacts to, otherwise 0.
   File 2 only. */
s32 Contact_SweepTrackedPoint(ContactRec *rec, DrawObjFull *a,
        SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == ACTOR_TYPE_ENEMY && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, (f32 *)a->unk50);
        cur.x += Identity_F32(a->pos[0]);
        cur.y += a->pos[1];
        cur.z += a->pos[2];
    } else {
        m = *(f32 **)((s32)a->model + Identity_S32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += Identity_F32(m[12]);
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (func_0054A860((f32)(u32)p->radius, rec, &prev.x, &cur.x) == 0) {
        if (rec->flags & 0x50) {
            found = 0;
            if (!(rec->info[22] & 8)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius,
                        &prev.x, &cur.x, rec->hitPos, nrm, (u16)(rec->flags & 0x40 ? 0x4000 : 0x4002) + 0x20000, 0,
                        &flags) == 1) {
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (gDoorOpen[*out * 0x60] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (flags & 0x4000) {
                            if (D_004776E0[gOptions.room][*out] != 0) {
                                a->unkF4[0x11B - 0xF4] |= 1;
                            }
                        }
                    }
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            if (!(found & 0xFF)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius,
                    &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, &flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0 && (rec->flags & 0x20)) {
            if (Grid_FirstTriangleHit(&prev.x, &cur.x, pa, pb, 0, 0, &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        a->inWater = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            if (!(rec->info[22] & (1 << rec->hit))) {
                Eff_SpawnPlayerHitByFloor((ContactBasisHit *)rec, pa, nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->unk28++;
    }
    return ret;
}

/* Spawns the surface effect of an actor at a bone of its model, if the floor under that point is of kind 0x81 (or
   any kind in mode 1). A matrix, when given, turns the bone's offset first, and the scale is copied into the
   effect's speed.
   File 2 only. */
void Effect_SpawnSurfaceEffectAtBone(Actor *t, s32 node, f32 *mat, f32 *scale, s32 kind, s32 mode) {
    Vec3 pos;
    Vec3 rot;
    u8 surface;
    Obj250L *e;
    f32 **slot = (f32 **)((node << 2) + Identity_U32((s32)t->model) + 0x820);

    pos.x = (*slot)[12];
    pos.y = (*slot)[13];
    pos.z = (*slot)[14];
    if (mat != NULL) {
        flvecApplyMat33(&rot.x, *slot, mat);
        pos.x += rot.x;
        pos.y += rot.y;
        pos.z += rot.z;
    }
    if (mode == 0) {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0x81);
    } else {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0xFF);
    }
    if (surface == 0x81 || (mode == 1 && surface != 0xFF)) {
        e = Effect_SpawnSurfaceEffect(NULL, kind, &pos.x);
        if (scale != NULL) {
            *(Vec3 *)e->velocity = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}
