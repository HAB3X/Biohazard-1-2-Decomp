/* BOTH GAMES | game > not sorted yet > item_use_and_interaction_jobs.c */
/* Using an item, the interaction and pose jobs, enemy sync messages and a few effects. A catch-all file whose subjects
 * are not split yet.
 *
 * How a character uses an item (action 2). act[1] is the step; Char_RunItemActionStep calls one function per step:
 *   step 0 Char_ItemStepReady; steps 2 and 14 and 17 Char_ItemStepRepeatUseBroad / Char_ItemStepRepeatUseNarrow;
 *   step 7 Char_ItemStepLeaveOnControl;
 *   steps 8 and 12 Char_ItemStep8ZoneCheck / Char_ItemStep12ZoneCheck; the rest are in other files.
 *   Char_StartOwnSpecialStep starts each character's own special action;
 *   Char_EndItemUse ends the use;
 *   Char_TooBusyToUseItem says when it may not start.
 *
 * Jobs (a character's interaction with a room part, one job step table each): the interaction job runs one
 * step function a frame, is started by InteractionJob_Start and ended by one that also has a version for a single
 player
 * (InteractionJob_FinishForPlayer), waiting on its claim in InteractionJob_WaitForClaim and resumed or cancelled by
 * InteractionJob_ResumeOrCancel. The pose job is Job_FinishPose,
 * PoseJob_FinishForPlayer and PoseJob_ResumeOrCancel. Other jobs: Job_SpawnPoseShot, Job_SpawnListedEffects,
 * Job_SpawnEffectsOnPlayer, Job_SetPlayerFlagAfterRandomDelay, Job_ForceRoomCameraUntilReleased, CameraJob_Finish,
 * Job_SetStepOfOwnJob.
 *
 * Enemy sets told to the other players (online): EnemySet_MoveAndTell, write_record_position_flag,
 * EnemySet_SetPoseResetAndTell, write_record_pose, write_record_position_flags, EnemySet_MoveToRoomAndTell. Effects:
 * tick_surface_mark, JointEffect_FadeOutWhenOwnerGone, Effect_SpawnFloorBurst and others. Pools: Shot_Free,
 * ShotPool2_Release. The four-digit code lock's editing is CodeInput_EditDigits. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "batch_gameplay_step.h"
#include "item.h"
#include "vu0.h"
#include "game.h"
#include "zonerec.h"
#include "job.h"
#include "relation.h"
#include "talkcond.h"
#include "savedtarget.h"
#include "options.h"
#include "enemy.h"
#include "map_state.h"
#include "actor_motion_step.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "npc_script_f1.h"
#include "game_setup.h"
#include "engine_sound_decls.h"
#include "game_effects_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "shared_decls.h"
#include "sliding_model.h"
#include "menus_inventory_map_and_files_decls.h"
#include "motionm.h"
#include "room_model_turn.h"
#include "game_enemies_decls.h"
#include "game_player_f2_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "player_41_f2_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "game_player_decls.h"
#include "item_use_and_interaction_jobs_decls.h"
#include "enums/enemy_type.h"
#include "enums/character.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"
#include "enums/scenario.h"
#include "ctrl.h"

/* What an effect's unk1F4 points at. */
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} RenderWorkView;


typedef struct {
    u8 pad0[2];
    u8 unk2;
} ProxyInfo;

typedef struct {
    s32 box[10];
    u8 pad28[0x34 - 0x28];
    ProxyInfo *info;
    u8 pad38[0x3C - 0x38];
    u8 unk3C;
    u8 pad3D[0x44 - 0x3D];
    s32 unk44;
} CollisionProxy;

/* The members of the phase counters' task and of the actor it belongs to that object.h does not name yet. */
typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[0xD24 - 0x2C];
    f32 unkD24;
    f32 unkD28;
} PhaseView;
extern Vec3 D_006D5F38;

Obj250L *Effect_SpawnStandard();
void Sound_StartFromBank(DrawObjFull *o, s32 a, s32 b);
void request_bank2_sound_remapped(f32 *pos, s32 a);

typedef struct {
    s16 v[8];
} Delays16;
extern void (*jtbl_006D4EC0[])(Obj250L *e);
extern void (*jtbl_006D53B8[])(Obj250L *e);
extern void (*jtbl_006D5DB0[])(Job *j);
extern u16 gOptionsRoom[];
extern u8 D_0048C019[];
extern Delays16 D_006D66E0;
s32 Zone_Contains(void *z, f32 *p);
void Job_End(Job *r, DrawObjFull *o);
void Job_FinishPose(Job *j, void *a);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_00547AA0(Obj250L *e);
void Camera_ForceRoomCamera(u8 id, u16 duration);
void Licker_AlignAndMove(void *a);
#ifdef VERSION_F2
void Actor_DrawByKind(void *obj);
#endif
void Char_ShowHeldItem(u8 *t);
u16 random_number(s32 n);
extern EnemySet gEnemySets[];

typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;
extern ActionWeaponRow gWeapons[];
extern u8 gEffectMasks[];
extern u8 gMaterials[];
extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
extern u8 gRoomCameraUse[][0x198];
extern Thing *gEnemyList;
s32 Char_StepReadyWeapon(DrawObjFull *o);
void Effect_SpawnThreeAtSpot(f32 *pos, s32 yaw, s32 a);
s32 Char_ItemStepReady(DrawObjFull *o);
s32 Char_ItemStepRepeatUseBroad(DrawObjFull *o);
s32 Char_ItemStepRepeatUseNarrow(DrawObjFull *o);
s32 Char_ItemStepLeaveOnControl(DrawObjFull *o);
s32 actor_action_two_default_zero_stub(DrawObjFull *o);
s32 Char_MayBreakOffActionNarrow(DrawObjFull *o);
s32 Item_SelectUseAction(DrawObjFull *o);
s32 Char_StartOwnSpecialStep(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *m);
void Enemy_SendChangedMessage(Thing *t, s32 a);

/* A record of the pool Shot_Free gives back to. */
typedef struct PoolRecA {
    u8 active;          /* 0x00 */
    u8 unk1[0x1C - 1];
    struct PoolRecA *next; /* 0x1C */
    struct PoolRecA *prev; /* 0x20 */
} PoolRecA;

/* A record of the pool ShotPool2_Release gives back to. */
typedef struct PoolRecB {
    struct PoolRecB *next; /* 0x00 */
    struct PoolRecB *prev; /* 0x04 */
    u8 unk8[4];
    u8 active;          /* 0x0C */
} PoolRecB;

extern PoolRecA *gShotLast;
extern PoolRecA *gShotFirst;
extern PoolRecA *gFreeShotStack[];
extern s16 D_0023BD98;
extern PoolRecB *D_0023BD9C;
extern PoolRecB *D_0023BDA0;
extern PoolRecB *D_00386750[];
void Shot_CreateFromItem(s32 a, f32 *m, Vec3 *pos, s32 b);
void Shot_HideAndFree(void *w);

void EnemySet_ApplyToEnemy();
#ifdef VERSION_F2
void EnemySet_ApplyToEnemy();
#endif

extern u8 gEnemyPool[][VER(0xD90, 0xDB0)];
extern u8 D_0071A006[];
extern u8 gNetMsg[];
extern u16 D_0071A00C[];
extern u8 D_0071A00E[];

/* The code being typed. */
typedef struct CodeInput {
    u8 pad0[4];
    s8 step;                    /* 0x04: of the screen that asked for it */
    u8 pad5[0x12 - 5];
    s16 cursor;                 /* 0x12: the digit being changed */
    s16 digit[4];               /* 0x14 */
} CodeInput;

extern u32 gMenuPadRepeat[];        /* directions pressed, repeating while held */
extern s32 D_0048C020[];        /* buttons pressed this frame */
extern u8 *D_0070E2A4[];        /* the line showing the code */

void CodeEntry_WriteCellsWithLetters(CodeInput *e);
void Prompt_ShowMessage(s32 msg, u16 color);
void Prompt_DrawLines(u8 **lines, u16 color, u8 n, s32 x, s32 y);
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);
s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d,
                                                                u8 *kind);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

void Actor_PlaceFromScenarioRecord(Thing *t, void *rec);
void Partner_EnterOrLeaveRoom(Thing *t, s32 a);

/* Appends the packet that draws one sprite of the map texture and returns where the next one goes.
   Both games. */
#ifdef NON_MATCHING /* register allocation: the sprite's corner and texture corner are computed into other registers */
u8 *Map_AddTileSprite(MapState *st, u8 *p) {
    s32 ofx = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    s32 ofy = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    f32 scale = (f32)D_00281DBC[0] / 640.0f;
    s32 x = ofx + (s32)(16.0f * (st->spriteX * scale));
    s32 y = st->spriteY << 4;
    u32 w = 16.0f * (st->spriteW * scale);
    u32 h = st->spriteH << 4;
    u32 u = st->u << 4;
    u32 v = st->v << 4;
    u32 uw = st->uw << 4;
    u32 vh = st->vh << 4;
    u32 u1;
    u32 v1;
    u64 *q = (u64 *)p;

    if (D_00281DB4[0] == 0) {
        y >>= 1;
        h >>= 1;
        vh >>= 1;
    }
    y += ofy;
    u1 = u + uw;
    v1 = v + vh;
    if (u >= 8) {
        u -= 8;
    }
    if (u1 >= 8) {
        u1 -= 8;
    }
    if (v >= 8) {
        v -= 8;
    }
    if (v1 >= 8) {
        v1 -= 8;
    }
    ((u32 *)p)[0] = 0x10000008;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0x51000008;
    q[2] = 3 | ((u64)0x10000000 << 32);
    q[3] = 0xE;
    q[4] = 0;
    q[5] = 0x3F;
    q[6] = (u64)(u32)st->tbp | ((u64)(st->width >> 6) << 14) | (0x14 << 20) | ((u64)st->tw << 26) | ((u64)st->th
            << 30) |
           ((u64)1 << 34) | ((u64)(u32)(st->tbp2 + st->palette) << 37) | ((u64)1 << 61);
    q[7] = 6;
    q[8] = 0x60;
    q[9] = 0x14;
    q[10] = 0x8001 | ((u64)0x64000000 << 32);
    q[11] = 0x535310;
    q[12] = 0x156;
    q[13] = st->rgba;
    q[14] = (u64)(u + 8) | ((u64)(v + 8) << 16);
    q[15] = ((u64)st->spriteZ << 32) | ((s64)x | ((s64)y << 16));
    q[16] = (u64)(u1 + 8) | ((u64)(v1 + 8) << 16);
    q[17] = ((u64)st->spriteZ << 32) | ((s64)(s32)(x + w) | ((s64)(s32)(y + h) << 16));
    return p + 0x90;
}
#endif

/* Keeps an effect for 240 frames (150 in File 2), lowers its fade value to zero over the next 60 frames, then frees
   it.
   Both games. */
void tick_surface_mark(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1; /* drawn */
        e->unk1F8 = ((RenderWorkView *)e->unk1F4)->unk18;
        e->timer0 = VER(0xF0, 0x96);
    case 1:
        if (--e->timer0 < 0) {
            e->act[0]++;
            e->timer0 = 0x3C;
            e->unkF0 = *(f32 *)&e->unk208[0x214 - 0x208] / 60.0f;
        }
        break;
    case 2:
        *(f32 *)&e->unk208[0x214 - 0x208] -= e->unkF0;
        if (--e->timer0 > 0) {
            break;
        }
        *(f32 *)&e->unk208[0x214 - 0x208] = 0;
    default:
        Effect_Free(e);
        break;
    }
}

/* Runs an effect's current step; when the effect has no target, or its target is in another room, it first goes to
   step 2 and clears a flag byte on the target.
   File 1 only. */
void Effect_RunStepOrEndIfTargetGone(Obj250L *e) {
    DrawObjFull *p = e->target;

    if (p == NULL || gOptionsRoom[0] != p->room) {
        e->act[0] = 2;
        if (p != NULL) {
            p->unkD33[0] = 0;
        }
    }
    jtbl_006D4EC0[e->act[0]](e);
}

/* Shows an effect, starts its step 1 and runs it.
   File 1 only. */
void Effect_ShowAndRunStep1(Obj250L *e) {
    e->act[0] = 1;
    e->visible = 1; /* drawn */
    func_005426E0(e);
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a
   table.
   File 1 only. */
void *resolve_scenario_callback_pointer(u8 idx) {
    switch (gOptionsScenario[0]) {
    case 1:
        return D_006DA3A0[idx];
    case 2:
        return D_006D4F20[idx];
    case 0x1C:
        return D_006FD7C0[idx];
    case 0x23:
        return D_006FD720[idx];
    case 0x29:
        return D_00707F30[idx];
    }
    return NULL;
}

/* Flips a material's texture through a run of pictures, holding each picture for a set number of frames.
   Both games. */
void Material_AnimateFrames(DrawObjFull *o) {
    u8 *a;
    u8 *row;
    s32 v;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->timer0 = o->timer1 = D_0023A7C0[o->hitStop];
        /* @bug: overwrites the time just taken from the table, which is then never used. */
        o->timer0 = o->timer1 = o->hitStop;
    case 1:
        if (--*(s16 *)o->unk10 <= 0) {
            o->act[0]++;
            *(s16 *)o->unk10 = 0;
        } else {
            break;
        }
    case 2:
        if (o->timer0 <= 0) {
            o->timer0 = o->timer1;
            a = &o->hitPending;
            ++*a;
            if (o->hitPending > o->hitMotion) {
                *a = FIELD(o, u8, 0x13D);
            }
            row = gMaterials + D_0038E77C[FIELD(o, u8, 0x13B)] * 0x4C;
            v = rescache_lookup_current((gRoomAssetBank << 7) + 0x1800 + *a);
            if (v != 0) {
                FIELD(row, s32, 0x44) = v;
            }
        }
        o->timer0--;
        break;
    }
}

/* Runs an effect's current step from the table for its type.
   Both games. */
void Effect_RunStepByType(Obj250L *e) {
    jtbl_006D53B8[e->act[0]](e);
}

/* Shows an effect, clears its movement, loads its time from its data and runs step 1.
   Both games. */
void Effect_StartWithNoMotion(Obj250L *e) {
    e->visible = 1; /* drawn */
    e->act[0] = 1;
    e->act[2] = 0;
    e->act[3] = 0;
    e->unk1F8 = FIELD(e->unk1F4, s32, 0x18);
    FIELD(e, s32, 0xC8) = 0;
    FIELD(e, s32, 0xC4) = 0;
    FIELD(e, s32, 0xC0) = 0;
    func_00547AA0(e);
}

/* Creates a burst effect at a point, then drops the point down to the floor and emits a short delayed burst there.
   Both games. */
void Effect_SpawnFloorBurst(void *owner, f32 *pos, s32 count) {
    Obj250L *e;
    Vec3 burst;
    u8 kind;

    e = Effect_SpawnStandard(NULL, pos, 0, 0x7A, 0, 0x1A193);
    if (e != NULL) {
        e->timer0 = count;
        burst = *(Vec3 *)pos;
        burst.y = Coll_GetFloorHeight(pos, &kind, 0xFF);
        Eff_SpawnJitterBurst7B(owner, (f32 *)&burst, count, 1);
    }
}


/* Fills in an effect of type 13 from a parameter block: its scale, then an optional new tint and size.
   Both games. */
void Effect_InitScaledAndTinted(Obj250L *e, u8 type, s16 id, f32 *params) {
    if (e != NULL) {
        e->kind = 0xD;
        e->unk4 = type;
        e->timer0 = id;
        if (params[0] != 1.0f) {
            e->unk23E = 4;
            e->velocity[0] = e->velocity[1] = e->velocity[2] = params[0];
        } else {
            e->unk23E = 0;
        }
        if (params[1] != 0.0f) {
            Effect_SetTint(e, params[2], params[3], params[4]);
            e->scale = params[5];
            e->unk23E |= 0x100;
        }
    }
}

/* Returns the data of the newest zone of kind 12 with this key when the point is inside it, else NULL.
   File 1 only. */
u8 *Zone_FindContainingPoint(s32 key, f32 *pos) {
    ZoneRec *z;

    if (gFreeZoneCount == 0x80) {
        return NULL;
    }
    for (z = gZoneList; z != NULL; z = z->prev) {
        if (z->kind == 0xC && z->id == 1 && z->at44.id2 == key) {
            if (Zone_Contains(z, pos) == 1) {
                return (u8 *)z + 0x48;
            }
            break;
        }
    }
    return NULL;
}

/* Gives a shot back to its pool of 64 and unlinks it from the active list; returns 0 when the pool is already full.
   Both games. */
s32 Shot_Free(PoolRecA *n) {
    if (gFreeShotCount == 0x40) {
        return 0;
    }
    n->active = 0;
    gFreeShotStack[gFreeShotCount] = n;
    gFreeShotCount++;
    if (gShotFirst == n) {
        if (n->next == NULL) {
            gShotLast = NULL;
            gShotFirst = NULL;
        } else {
            n->next->prev = NULL;
            gShotFirst = n->next;
        }
        return 1;
    }
    if (gShotLast == n) {
        if (n->prev == NULL) {
            gShotLast = NULL;
            gShotFirst = NULL;
        } else {
            n->prev->next = NULL;
            gShotLast = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* Waits until a shot has finished its work, then marks it done and gives it back to its pool.
   File 1 only. */
void Shot_FreeWhenHit(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1; /* drawn */
    case 1:
        if (o->hitPending != 0) {
            o->act[0]++;
            o->contactFlags |= 1;
            Shot_HideAndFree(o);
        }
        break;
    }
}

/* Starts a 30-frame fade of an effect on a joint of a model when its owner is gone, dead or no longer the one it
   was made for.
   @bug: the owner's enemy set is read before the test that there is an owner.
   Both games. */
void JointEffect_FadeOutWhenOwnerGone(Obj250L *e) {
    Thing *owner = e->target;
    u8 id = owner->set;
    s32 flags = gEnemySets[id].dead & 8;

    if (e->unk32[0] == 0 && e->unk4 != 3) {
        if (flags == 0 || owner == NULL || owner->active == 0 || e->unk32[1] != id) {
            e->unk32[0] = 1;
            e->act[1] = 1;
            e->timer3 = 0x1E;
        }
    }
}

/* Runs the step of a character's action 2 (using an item) that its current step number names, unless a motion
   change is waiting.
   File 1 only. */
s32 Char_RunItemActionStep(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4;
        return r;
    }
    switch (o->act[1]) {
    case 0:
        return Char_ItemStepReady(o);
    case 1:
        return Char_StepReadyWeapon(o);
    case 2:
        return Char_ItemStepRepeatUseBroad(o);
    case 3:
        return Char_ItemStepRepeatUseNarrow(o);
    case 4:
        return Char_MayBreakOffAction(o);
    case 5:
        return Char_StepAimCheck(o);
    case 6:
        return Npc_BreakOffAction4(o);
    case 7:
        return Char_ItemStepLeaveOnControl(o);
    case 8:
        return Char_ItemStep8ZoneCheck(o);
    case 9:
        return Char_StartAction2Step1OnControl(o);
    case 10:
        return actor_action_two_default_zero_stub(o);
    case 11:
        return Char_MayBreakOffActionNarrow(o);
    case 12:
        return Char_ItemStep12ZoneCheck(o);
    case 13:
        return Char_PickFollowUpOrInterrupt(o);
    case 14:
        return Char_ItemStepRepeatUseNarrow(o);
    case 15:
        return Char_CanBreakOffAction(o);
    case 16:
        return Char_CanBreakOffAction(o);
    case 17:
        return Char_ItemStepRepeatUseNarrow(o);
    case 18:
        return actor_action_two_default_zero_stub(o);
    case 19:
        return actor_action_two_default_zero_stub(o);
    case 20:
        return Kevin_CheckSpecialAction(o);
    case 21:
        return Mark_CheckSpecialAction(o);
    case 22:
        return Jim_CheckSpecialAction(o);
    case 23:
        return step_held_release_to_five_or_action_2f(o);
    case 24:
        return David_CheckSpecialAction(o);
    case 25:
        return Alyssa_CheckSpecialAction(o);
    case 26:
        return Yoko_CheckSpecialAction(o);
    case 27:
        return Cindy_CheckSpecialAction(o);
    default:
        return actor_action_two_default_zero_stub(o);
    }
}

/* Step 0 of action 2: reads the kind of the held weapon, then uses it on the use control or starts the character's
   own action on the other. Returns 1 when the step is over.
   Both games. */
s32 Char_ItemStepReady(DrawObjFull *o) {
    o->weaponKind = Char_GetHeldWeaponKind(o);
    o->flags &= ~0x800;
    if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
        return 1;
    }
    if (o->ctrl.pressed & CTRL_CONFIRM) {
        if (!(gWeapons[(u16)o->weaponKind].flags & 2)) {
            Player_UpdateGunElevation(o, 0);
            if (Item_SelectUseAction(o)) {
                return 1;
            }
        }
    }
    if (o->ctrl.pressed & CTRL_RUN) {
        if (Char_StartOwnSpecialStep(o)) {
            o->flags &= ~0x800;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Stops a weapon that is used repeatedly (such as automatic fire) by going to step 8 when its control is let go or
   its item runs out; otherwise any of a wide set of controls interrupts it once the motion allows.
   File 1 only. */
s32 Char_ItemStepRepeatUseBroad(DrawObjFull *o) {
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (gWeapons[(u16)o->weaponKind].flags & 8) {
        f = o->ctrl.cur;
        if (!(f & CTRL_CONFIRM)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        if (!(f & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        if (gRoomItems[o->handItem].count == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
    }
    if ((o->motionPassed & 0x80) != 0) {
        if ((o->ctrl.cur & 0xB3F) != 0) {
            if (Char_StepReadyWeapon(o) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* The same as Char_ItemStepRepeatUseBroad, but only the use controls interrupt.
   Both games. */
s32 Char_ItemStepRepeatUseNarrow(DrawObjFull *o) {
    u32 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (gWeapons[(u16)o->weaponKind].flags & 8) {
        f = o->ctrl.cur;
        if (!(f & CTRL_CONFIRM)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        if (!(f & CTRL_AIM_ANY)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        if (gRoomItems[o->handItem].count == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
    }
    if ((o->motionPassed & 0x80) != 0) {
        if ((o->ctrl.cur & CTRL_AIM_ANY) == 0) {
            return 0;
        }
        if (Char_StepReadyWeapon(o) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Lets a character leave using an item: a zone action or a reload ends the step, and a held movement control sends
   the character back to action 1, step 0.
   File 1 only. */
s32 Char_ItemStepLeaveOnControl(DrawObjFull *o) {
    u8 f;

    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && Char_CheckReload(o) != 0) {
        return 1;
    }
    f = o->motionPassed;
    if ((f & 0x80) != 0) {
        if ((o->ctrl.cur & 0xF3F) != 0) {
            o->motionPassed = f | 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* Starts the character's own special action of action 2, one step for each character (steps 20 to 27 in File 1, 30
   to 37 in File 2). Character 4 needs the wrench for it.
   Both games. */
s32 Char_StartOwnSpecialStep(DrawObjFull *o) {
    switch (o->character) {
    case CHARACTER_KEVIN:
        o->act[0] = 2;
        o->act[1] = VER(0x14, 0x1E);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    case CHARACTER_MARK:
        o->act[0] = 2;
        o->act[1] = VER(0x15, 0x1F);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    case CHARACTER_JIM:
        o->act[0] = 2;
        o->act[1] = VER(0x16, 0x20);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    case CHARACTER_GEORGE:
        o->act[0] = 2;
        o->act[1] = VER(0x17, 0x21);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    case CHARACTER_DAVID:
        if (Char_HasItem198(o)) {
            o->act[0] = 2;
            o->act[1] = VER(0x18, 0x22);
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        break;
    case CHARACTER_ALYSSA:
        o->act[0] = 2;
        o->act[1] = VER(0x19, 0x23);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    case CHARACTER_YOKO:
        o->act[0] = 2;
        o->act[1] = VER(0x1A, 0x24);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
#ifdef VERSION_F2
        o->act[3] = 0;
#endif
        return 1;
    case CHARACTER_CINDY:
        o->act[0] = 2;
        o->act[1] = VER(0x1B, 0x25);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* Ends using an item: the character of this machine's player (and partners) goes to action 2 step 1, or to step 9
   when the weapon has flag 2; other players' characters go to step 7.
   File 1 only. */
void Char_EndItemUse(DrawObjFull *o) {
    if (o->kind == gGame.playerNo || o->type == ACTOR_TYPE_NPC) {
        if (!(gWeapons[(u16)o->weaponKind].flags & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            Player_UpdateGunElevation(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 7;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Runs the step of a character's interaction job; ends the wait when the character has the end flag, and records
   whether the character is a real player or a partner.
   File 1 only. */
void InteractionJob_Run(Job *a) {
    DrawObjFull *p = &gPlayers[a->player];

    if (p->status & 0x20000) {
        a->step = 4;
        FIELD(a, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    } else {
        D_0048C019[0] = 2;
    }
    jtbl_006D5DB0[a->step](a);
}

/* Starts an interaction job at step 1, with step 5 to go back to, and starts reaction 5 for the character.
   File 1 only. */
void InteractionJob_Start(Job *a, void *b) {
    a->step = 1;
    a->unk5 = 0;
    a->count = 0;
    a->unk7[0] = 0;
    a->unk7[1] = 0;
    a->unk3 = 5;
    Actor_QueueReaction(b, 5);
}

/* NOT USED BY FILE 2: its own is in game/player/player_39_f2.c. */
/* Completes an interaction job. With a count, the character is sent to a fixed place when another player is in the
   same kind of step, otherwise a real player sees a text; the job then ends. Without a count it releases its claim
   slot and goes to step 4.
   File 1 only. */
void Job_End(Job *r, DrawObjFull *o) {
    if ((s8)r->unk7[0] == 0) {
        Actor_QueueReaction(o, 0);
    }
    if (r->count != 0) {
        if (Job_IsOtherPlayerInStepC5OrC8(r, o) == 1) {
            o->standPos[0] = D_00239DAC;
            o->standPos[1] = 1800.0f;
            o->standPos[2] = (f32)0x34E4;
            o->standHeading = 0xC000;
            Actor_QueueReaction(o, 0x15);
        } else if (o->isNpc == 0) {
            TimedText_ShowMode0WithPriority(0x7B, 0x3C, 0);
        }
        PlayerFlag_Put(r->args[1], 0, r->player);
        Job_Clear(r);
    } else {
        if ((s8)r->unk7[1] != 0) {
            Claim_RequestOrRelease(r->args[2], 0, 0);
            r->unk7[1] = 0;
            FIELD(r, s16, 0xC) = 0x12C;
        }
        r->step = 4;
    }
}

/* Waits for an interaction job's timed claim to resolve, then clears its flag and ends the job; while it waits it
   asks again every 300 frames.
   Both games. */
void InteractionJob_WaitForClaim(Job *j) {
    s16 t;

    if (classify_timed_claim_slot_against_local(j->args[2]) == 1) {
        PlayerFlag_Put(j->args[1], 0, j->player);
        Job_Clear(j);
        return;
    }
    t = *(s16 *)&j->unk7[0xC - 7] - 1;
    *(s16 *)&j->unk7[0xC - 7] = t;
    if (t < 0) {
        Claim_RequestOrRelease(j->args[2], 0, 0);
        *(s16 *)&j->unk7[0xC - 7] = 300;
    }
}

/* Ends an interaction job: clears its flag, releases its claim and clears the job.
   Both games. */
static inline void InteractionJob_Cancel(Job *j) {
    PlayerFlag_Put(j->args[1], 0, j->player);
    if ((s8)j->unk7[1] != 0) {
        Claim_RequestOrRelease(j->args[2], 0, 0);
        j->unk7[1] = 0;
    }
    Job_Clear(j);
}

/* Moves an interaction job on to its saved step while the character is still valid; otherwise clears its flag,
   releases its claim and ends the job (in File 2's End of the Road, always for a non-player character).
   Both games. */
void InteractionJob_ResumeOrCancel(Job *j, DrawObjFull *a) {
#ifdef VERSION_F2
    if (gOptions.scenario == SCENARIO_END_OF_THE_ROAD && a->isNpc != 0) {
        InteractionJob_Cancel(j);
        return;
    }
#endif
    if ((a->isNpc == 0 || a->room == gOptions.nextRoom) && D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 5;
        return;
    }
    InteractionJob_Cancel(j);
}

/* Finishes this player's interaction job when it is the one of kind 6 in the third job slot, marking it as
   answered.
   File 1 only. */
void InteractionJob_FinishForPlayer(DrawObjFull *o) {
    Job *r;

    if (is_session_offline() == 1) {
        r = &gJobs[o->kind][2];
    } else {
        r = &gJobs[0][2];
    }
    if (o->kind == r->player && r->active != 0 && r->slot == 2 && r->kind == 6) {
        r->unk7[0] = 1;
        Job_End(r, o);
    }
}

/* Creates a pose shot at a fixed place and ends the job.
   File 1 only. */
void Job_SpawnPoseShot(Job *j) {
    f32 m[16];
    Vec3 pos = gPoseShotPosition;

    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives the
       original's branch over the return. */
    switch (j->step) {
    case 0:
        flmatInit(m);
        Shot_CreateFromItem(0, m, &pos, 0);
        Job_Clear(j);
        break;
    }
}

/* Makes the effects that the job's five numbers name (0: none) from three tables, then ends the job.
   File 1 only. */
void Job_SpawnListedEffects(Job *job) {
    s32 i;
    s32 id;
    s32 k;

    for (i = 0; i < 5; i++) {
        id = job->args[i];
        if (id != 0) {
            k = id - 1;
            Effect_SpawnThreeAtSpot(D_006D5E00[k], D_006D5E40[k], D_006D5E50[k]);
        }
    }
    Job_Clear(job);
}

/* Ends a pose job: starts reaction 0 for the character when needed, clears the job's two player flags and frees the
   job.
   Both games. */
void Job_FinishPose(Job *j, void *a) {
    if (j->count == 0) {
        Actor_QueueReaction(a, 0);
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Finishes this player's pose job when it is the one of kind 12 in the first job slot, marking it as answered.
   File 1 only. */
void PoseJob_FinishForPlayer(DrawObjFull *o) {
    Job *r;

    if (is_session_offline() == 1) {
        r = gJobs[o->kind];
    } else {
        r = gJobs[0];
    }
    if (o->kind == r->player && r->active != 0 && r->slot == 0 && r->kind == 0xC) {
        r->unk7[0] = 1;
        Job_FinishPose(r, o);
    }
}

/* Moves a pose job on to its saved step while the character is still valid; otherwise clears the job's two flags
   and ends it.
   File 1 only. */
void PoseJob_ResumeOrCancel(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->room == D_003065B2[0]) && D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Ends a job that forced a room camera: releases the camera when it is the job's own, clears the reaction of this
   machine's player and the job's player flag.
   File 1 only. */
void CameraJob_Finish(Job *job) {
    s32 id = job->args[3];

    if (id != 0xFF) {
        if (gRoomCamerasCurrent[0] == id) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]][0] = 0;
        }
    }
    Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
    PlayerFlag_Put(job->args[0], 0, job->player);
    Job_Clear(job);
}

/* Shows the first n (one or two) lines of tbl as text, for msg frames.
   Both games. */
void str_play_sub(s32 *tbl, u16 msg, u8 n, s32 a) {
    if (n--) {
        create_text_message_unless_suppressed(a, 0x50, 0x17C, msg, 0x18, tbl[0]);
        if (n) {
            create_text_message_unless_suppressed(a, 0x50, 0x198, msg, 0x18, tbl[1]);
        }
    }
}

/* Action 1 of the sliding model (sliding_model_f1.c): waits until the room's switch starts it, then starts a slide.

   What the player sees: once bit 0 of D_0048ADDC is set (by the room's script; which switch that is is not known
   yet), the sliding piece of the room starts to move, with three looping sounds and sound 0x7A.
   When the game runs it: once a frame while the sliding model is in action 1.
   In: o, the sliding model. Out: nothing; when it starts, the model is in action 2 (slide).

   Games: File 1 only.
   Versions: Japanese. */
void start_sliding(DrawObjFull *o) {
    SlidingModel *s = (SlidingModel *)o; /* the same object, as the sliding model's own type */

    if (D_0048ADDC[0] & 1) {
        o->act[0] = 2; /* action 2: slide */
        o->act[1] = 0;
        o->act[3] = 0;
        s->contactFlags &= 0xFE; /* contact flag 1 off: it takes part in hits and collision again */
        Sound_StartFromBank(o, 0x20, 1); /* three sounds from its sound bank */
        Sound_StartFromBank(o, 0x21, 1);
        Sound_StartFromBank(o, 0x22, 1);
        s->bound->unk54 = 0;
        s->bound->unk50 = 0;
        s->bound->unk4C = 0;
        s->bound->unk58 = D_006D5F38;
        request_bank2_sound_remapped(o->pos, 0x7A);
    }
}

/* Sends the first enemy of type 52 into action 2, step 3 for 45 frames when this machine runs it, and tells the
   other players.
   File 1 only. */
void Enemy_StartKind34Action(void) {
    Thing *p;

    for (p = gEnemyList; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x34) {
            if (Enemy_IsRunByThisMachine(p)) {
                p->act[0] = 2;
                p->act[1] = 3;
                p->act[2] = 0;
                *(s16 *)p->unkC = 0x2D;
                p->contactFlags |= 1;
                p->unkC37 = 1;
                Enemy_SendChangedMessage(p, 0x14);
            }
            return;
        }
    }
}

/* Stores a new position in an enemy set; in an online game it also tells the other players (event 0x35), unless the
   enemy set is scripted.
   Both games. */
void EnemySet_MoveAndTell(EnemySet *rec, f32 *pos) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x35;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk39 = 0;
}

/* The same for the position and the enemy set's hidden step, with event 0x4C.
   File 1 only. */
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4C;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = value;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hiddenStep = value;
}

/* The same for the position, health and two flag bytes, with event 0x4D; for enemy type 1 with its flag set it also
   clears the enemy set's wait byte.
   Both games. */
void EnemySet_SetPoseResetAndTell(EnemySet *rec, f32 *pos, s16 hp, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4D;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = hp;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hp = hp;
    rec->dead = b;
    rec->unk3B[5] = c;
    if (rec->type == ENEMY_ZOMBIE && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
}

/* The same for the position, health and two flag bytes, with event 0x4E.
   Both games. */
void write_record_pose(EnemySet *rec, f32 *pos, s16 hp, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4E;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = hp;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hp = hp;
    rec->dead = b;
    rec->unk3B[5] = c;
}

/* The same for the position and two flag bytes, with event 0x4F.
   Both games. */
void write_record_position_flags(EnemySet *rec, f32 *pos, u8 a, u8 b) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4F;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = a;
        *(u8 *)D_0071A00C = b;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hiddenStep = a;
    rec->unk3B[5] = b;
}

/* In an online game, stores a position, room and flag in an enemy set that this machine runs, tells the other
   players (event 0x33) and brings the live enemy up to date when it has one.
   Both games. */
void EnemySet_MoveToRoomAndTell(EnemySet *rec, s32 room, f32 *pos, s32 value) {
    s8 end;

    if (is_session_submode_1_or_2() != 0 && rec->scripted != 1) {
        gNetMsg[0] = 0x33;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->index;
        end = 0;
        D_0071A004[0] = room;
        D_0071A005[0] = value;
        encode_float_xyz(pos, D_0071A006, 0, &end);
        Session_SendMessage(8, gNetMsg, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = value;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
#ifdef VERSION_F2
            /* File 2 has its own version of EnemySet_ApplyToEnemy. */
            EnemySet_ApplyToEnemy(gEnemyPool[rec->obj], rec);
#else
            EnemySet_ApplyToEnemy(gEnemyPool[rec->obj], rec);
#endif
        }
    }
}

/* Sets an enemy upright on the floor below it and moves it, by a function of its own type (the licker, giant bee,
   giant spider and two more).
   File 1 only. */
void Enemy_AlignToFloorByType(Thing *t) {
    switch (t->kind) {
    case 0:
        Licker_AlignAndMove(t);
        break;
    case 6:
        GiantBee_ApplyTiltAndMove(t);
        break;
    case 7:
        GiantSpider_AlignAndMove(t);
        break;
    case 0x12:
        align_actor_up_and_build_matrix(t);
        break;
    case 0x24:
        Scissortail_AlignToSurfaceAndMove(t);
        break;
    }
}
/* 73 words: the four clamps branch the other way round (beqz/blez here, bnez on slt in the original) */
#ifdef NON_MATCHING

/* Lets the player edit a four-digit code: up and down change the digit under the cursor (0 up to a limit,
   wrapping), left and right move the cursor, confirm moves on and cancel goes back to a step; then draws the code
   under a message.
   Runs when Job_RunLetterLock calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void CodeInput_EditDigits(CodeInput *e, s16 max, s8 back, s32 msg) {
    if ((gMenuPadRepeat[0] & 3) || (gMenuPad.pressed & 0xC)) {
        play_bank_sound_default(0xB, 0);
    }
    if (gMenuPadRepeat[0] & 1) {
        e->digit[e->cursor] = e->digit[e->cursor] < max ? e->digit[e->cursor] + 1 : 0;
    } else if (gMenuPadRepeat[0] & 2) {
        e->digit[e->cursor] = e->digit[e->cursor] > 0 ? e->digit[e->cursor] - 1 : max;
    } else if (gMenuPad.pressed & 4) {
        e->cursor = e->cursor > 0 ? e->cursor - 1 : 0;
    } else if (gMenuPad.pressed & 8) {
        e->cursor = e->cursor < 3 ? e->cursor + 1 : 3;
    } else if (D_0048C020[0] & 0x20) {
        e->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        e->step = back;
    }
    CodeEntry_WriteCellsWithLetters(e);
    Prompt_ShowMessage(msg, 1);
    Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
}
#endif

/* Spawns a group of contact effects at a fixed place on the selected player's character and ends the job.
   File 1 only. */
void Job_SpawnEffectsOnPlayer(Job *j) {
    f32 m[16];
    Vec3 pos = D_006D66D0;

    flmatInit(m);
    *(s32 *)m = 0;
    spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
        &gPlayers[gGame.playerNo], m, &pos, 1);
    Job_Clear(j);
}

/* 21 words off: only the saved registers differ (the original keeps the loop index in s5, the job in s1 and the
   matrix, then the effect, in s4) */
#ifdef NON_MATCHING
u16 random_number(s32 n);

/* For each player in this room (unk1E2 the room's id) not flagged 0x160, counts its timer in the job (unkC, one
   s16 a player) down; past 0 it spawns effect 0x1F at (0, -10, 20) turned by the player's model matrix and
   following the player, and sets the timer again to half the effect's unk240 plus 0 to 15 frames.
   Runs as entry 3 of the table that ScenarioTask_RunTypeHandlerB reads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Job_SpawnEffectOnRoomPlayers(Job *j) {
    Vec3 at;
    f32 *py = &at.y;
    f32 *pz = &at.z;
    s32 i;
    DrawObjFull *p;
    f32 *m;
    Obj250L *e;
    s16 *t;

    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (p->room != *(u16 *)VER(0x3065AC, 0x3137BC)) {
            continue;
        }
        if (FIELD(p, u32, 0xBA0) & 0x160) {
            continue;
        }
        t = &(&j->unkC)[i];
        if (--*t >= 0) {
            continue;
        }
        m = FIELD(FIELD(p, u8 *, 0x34), f32 *, 0x874);
        at.x = 0.0f;
        *py = -10.0f;
        *pz = 20.0f;
        flvecApplyMat33_2(&at, m);
        at.x += m[12];
        *py += m[13];
        *pz += m[14];
        if ((e = Effect_SpawnStandard(0, &at, 0, 0x1F, 0, 0x1A193)) != NULL) {
            e->visible = 0; /* not drawn */
            e->target = p;
            e->kind = 0x16;
            e->unk4 = 0;
            *t = e->unk240 / 2 + (random_number(1) & 0xF);
        }
    }
}

/* Waits for one of eight random times and then sets a player flag; a time of 0 ends the job without the flag.
   File 1 only. */
#endif

/* Waits for one of eight random times and then sets a player flag; a time of 0 ends the job without the flag.
   File 1 only. */
void Job_SetPlayerFlagAfterRandomDelay(Job *j) {
    Delays16 t = D_006D66E0;
    s16 n;

    if (j->step == 0) {
        *(s16 *)&j->unk7[5] = t.v[random_number(1) & 7];
        if (*(s16 *)&j->unk7[5] == 0) {
            Job_Clear(j);
            return;
        }
        j->step = 1;
    }
    n = *(s16 *)&j->unk7[5] - 1;
    *(s16 *)&j->unk7[5] = n;
    if (n < 0) {
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
    }
}

/* Sets the step of this machine's player's first active job of a kind that still runs that kind's own function.
   Both games. */
void Job_SetStepOfOwnJob(DrawObjFull *o, s32 cat,
                                                                                              u8 phase) {
    Job *j;
    s32 i;

    if (is_session_offline() == 1) {
        j = gJobs[o->kind];
    } else {
        j = gJobs[0];
    }
    if (o->kind == gGamePlayerNo[0]) {
        for (i = 0; i < 10; j++, i++) {
            if (j->active == 1 && j->kind == cat && (u32)j->fn == D_006D67A0[cat]) {
                j->step = phase;
                break;
            }
        }
    }
}

/* Forces a room camera (the job's first argument) and holds it until another part of the game clears a flag, then
   releases it and ends the job.
   File 1 only. */
void Job_ForceRoomCameraUntilReleased(Job *j) {
    u8 *id = (u8 *)&j->args[0];

    switch (j->step) {
    case 0:
        Camera_ForceRoomCamera(*id, 0xFFFF);
        j->step = 1;
        break;
    case 1:
        D_0048C027[0] = 1;
        j->step = 2;
    case 2:
        if (D_0048C027[0] == 0) {
            RoomCamera_ReleaseForced();
            Job_Clear(j);
        }
        break;
    }
}

/* A zone's function: marks the zone as used and, for this machine's player, records it in the room's flags and
   flags the character.
   Both games. */
void Zone_MarkUsedAndFlagPlayer(u8 *p) {
    u8 *z = *(u8 **)(p + 0x40);
    DrawObjFull *a = *(DrawObjFull **)(p + 0x34);

    switch (a->type) {
    case ACTOR_TYPE_PLAYER:
        if (is_locally_controlled_actor(a)) {
            gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << *(s32 *)(z + 0x40));
            a->flags |= 0x20000;
        }
        if (is_session_offline() == 1) {
            a->flags |= 0x20000;
        }
        break;
    case ACTOR_TYPE_NPC:
    case ACTOR_TYPE_ENEMY:
        break;
    }
    D_004747C2[*(s32 *)(z + 0x40) * 0x60] = 1;
}

/* Plays a zone's sound at the middle of its box and clears the zone's flag, when its information says it is a sound
   zone.
   Both games. */
void Zone_PlayCenterSound(CollisionProxy *p) {
    f32 pos[3];

    if (p->info->unk2 == 0) {
        pos[0] = (f32)(p->box[0] + p->box[2] + p->box[4] + p->box[6]) / 4.0f;
        pos[2] = (f32)(p->box[1] + p->box[3] + p->box[5] + p->box[7]) / 4.0f;
        pos[1] = (f32)(p->box[8] + p->box[9]) / 2.0f;
        request_bank2_sound_remapped(pos, p->unk44);
        p->unk3C = 0;
    }
}

/* Moves a character's render matrix up by the first or second of two stored heights.
   File 1 only. */
void Char_SetRenderOffset(DrawObjFull *o, s32 which) {
    PhaseView *v = (PhaseView *)o;
    Mat44 m;

    switch (which) {
    case 1:
        flmatMakeTrans((f32 *)&m, 0.0f, v->unkD24, 0.0f);
        flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
        flSetRenderState(0x19, (u32)&m);
        break;
    case 2:
        flmatMakeTrans((f32 *)&m, 0.0f, v->unkD28, 0.0f);
        flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
        flSetRenderState(0x19, (u32)&m);
        break;
    }
}

/* Replaces the standing and walking motions by one motion and the running and turning ones by another. Returns
   whether the motion id was one of them.
   File 1 only. */
s32 Char_StartOverrideMotion(DrawObjFull *o, s16 id) {
    switch (id) {
    case 0x2050:
    case 0x2002:
    case 0x2051:
        if (o->unk1F2 != D_006DC3CE[0]) {
            Char_StartMotionRef(o, D_006DC3C8);
        }
        return 1;
    case 0x2003:
    case 0x2005:
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        if (o->unk1F2 != D_006DC3D6[0]) {
            Char_StartMotionRef(o, D_006DC3D0);
        }
        return 1;
    }
    return 0;
}

/* Keeps an item shown in the hand of its owner while the timer runs and the owner stays in one of four steps of
   action 1; then frees the item and the task.
   Both games. */
void Task_KeepItemInHand(u8 *t) {
    DrawObjFull *owner = *(DrawObjFull **)(t + 0x28);
    s16 n;

    n = *(s16 *)(t + 0xC) - 1;
    *(s16 *)(t + 0xC) = n;
    if (n < 0) {
        t[8] = 0xFF;
    }
    if (owner->act[0] != 1 || (owner->act[1] != 0x3E && owner->act[1] != 0x3F && owner->act[1] != 0x38 &&
                               owner->act[1] != 0x40)) {
        t[8] = 0xFF;
    } else {
        Char_ShowHeldItem(t);
    }
    if (t[8] == 0xFF) {
        if (*(void **)(t + 0x2C) != NULL) {
            ItemActor_Free(*(void **)(t + 0x2C));
        }
        Task_Free(t);
    }
}

/* Gives a sound slot back to its pool of 64 and unlinks it from the active list; returns 0 when the pool is already
   full.
   Both games. */
s32 ShotPool2_Release(PoolRecB *n) {
    if (D_0023BD98 == 0x40) {
        return 0;
    }
    n->active = 0;
    D_00386750[D_0023BD98] = n;
    D_0023BD98++;
    if (D_0023BDA0 == n) {
        if (n->next == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BDA0 = n->next;
        }
        return 1;
    }
    if (D_0023BD9C == n) {
        if (n->prev == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BD9C = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* Traces the segment through the first collision grid and then, up to that hit, the second one. hit gets the nearest
   contact and basis a rotation facing the surface there (not for a first-grid surface with flag 2). Returns 0 for no
   contact, 1 or 2 for the grid that was hit.
   Both games. */
u8 trace_contact_surface(f32 *from, f32 *to, f32 *hit, Mat44 *basis) {
    u8 kindB;
    s32 kindA;
    f32 normalA[3];
    f32 normalB[3];
    f32 start[3];
    f32 dir[3];
    f32 up[3];
    u8 result;
    s32 mask;

    result = 0;
    mask = 0x2FFFF;
    *(Vec3 *)start = *(Vec3 *)to;
    if (Grid_ShortenSegment(
            from, start, hit, normalA, mask, 0, &kindA) == 1) {
        result = 1;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    if (Grid_FirstTriangleHit(from, start, hit, normalB, 0, 0, &kindB) == 1) {
        result = 2;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    switch (result) {
    case 1:
        if (!(kindA & 2)) {
            Vec3_Add(dir, hit, normalA);
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            flmatMakeLookAt(basis, dir, hit, up);
            basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        }
        break;
    case 2:
        Vec3_Add(dir, hit, normalB);
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        flmatMakeLookAt(basis, dir, hit, up);
        basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        break;
    }
    return result;
}

#ifdef VERSION_F1
/* Makes the contact effect of a kind (1 to 12; none for 0, 9 or above 12) at pos, following m: plain effects 0, 0x84
   or 0x2A, effect 0x66 or (at a random size of 1 to 1.5) 0x73 that last 15, effect 0x78 at a random size, the
   delayed sample effect, o's effect group for the weapon that hit it, the bursts of 0x72 to 0x75, the 0x8F cloud, or
   three effects 0 within 16 of pos.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the pointers to p.y and p.z
   are set before the loop of kind 12. File 1 only.
   Runs when Effect_HitOnRandomBodyPart, Effect_StartContactEffect0, Enemy_ShowHitEffect and 1 more call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnContactByKind(DrawObjFull *o, Mat44 *m, f32 *pos, s32 kind) {
    Vec3 p;
    s32 i;
    f32 *py;
    f32 *pz;
    Obj250L *e;
    f32 s;

    switch (kind) {
    case 0:
        break;
    case 1:
        Effect_SpawnStandard(m, pos, 0, 0, -1, 0x1A193);
        return;
    case 2:
        if ((e = Effect_Spawn(m, pos, 0, 0x66, 0, 0x1A193, Effect_UpdateSimple)) != NULL) {
            e->unk23E = 0x20;
            e->unkEC = 15.0f;
        }
        break;
    case 3:
        create_delayed_sample_effect(m, pos, 0);
        break;
    case 4:
        Effect_SpawnStandard(m, pos, 0, 0x84, 0, 0x1A193);
        break;
    case 5:
        Effect_Spawn(m, pos, 0, 0x78, 0, 0x1A193, Effect_UpdateWithRandomScale);
        break;
    case 6:
        if (o != NULL) {
            spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(o, (f32 *)m,
                (Vec3 *)pos, o->hitWeapon);
        }
        break;
    case 7:
        Effect_SpawnBurst72To75(o, m, pos);
        break;
    case 8:
        e = Effect_Spawn(m, pos, 0, 0x73, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            s = (f32)(random_number(1) % 6 + 10) / 10.0f;
            e->velocity[2] = s;
            e->velocity[1] = s;
            e->velocity[0] = s;
            e->unk23E = 0x24;
            e->unkEC = 15.0f;
        }
        break;
    case 9:
        break;
    case 10:
        spawn_category_selected_effect8f_and_seeded90_cloud_candidate(o, m, pos);
        break;
    case 12:
        i = 0;
        py = &p.y;
        pz = &p.z;
        for (; i < 3; i++) {
            p.x = (pos[0] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            *py = (pos[1] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            *pz = (pos[2] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            Effect_SpawnStandard(m, &p.x, 0, 0, -1, 0x1A193);
        }
        break;
    case 11:
        Effect_SpawnStandard(m, pos, 0, 0x2A, -1, 0x1A193);
        break;
    }
}
#endif

/* Makes one hidden effect of kind 23 for each player's character.
   Both games. */
void Effect_NewHiddenPerPlayer(void) {
    Obj250L *e;
    u32 i;

    for (i = 0; i < gCharacterCount; i++) {
        e = Effect_Alloc(NULL, 0, 1);
        if (e != NULL) {
            e->active = 1;
            e->visible = 0; /* not drawn */
            e->update = func_005B9E50;
#ifdef VERSION_F2
            e->draw = Actor_DrawByKind;
#else
            e->draw = D_00341EB0;
#endif
            e->kind = 0x17;
            e->unk4 = i;
            e->target = &gPlayers[i];
        }
    }
}

#ifdef VERSION_F1
/* The debris an alpha hunter brings down as it drops into the room: effect 0x7D 100 units above it after a delay,
   and 8 pieces of 0x7E, each 120 units above it give or take 32, that wait 30 to 37 frames, then tumble out and
   fall (Effect_UpdateTumblingFragment).
   File 1 only. */
void Effect_SpawnCeilingDebris(DrawObjFull *o) {
    Obj250L *e;
    s32 n;
    f32 at[3];

    at[0] = o->pos[0];
    at[1] = 100.0f + o->pos[1];
    at[2] = o->pos[2];
    if ((e = Effect_Spawn(NULL, at, 0xC, 0x7D, 0, 0x1A193, Effect_UpdateDelayed)) != NULL) {
        e->timer0 = 0;
        e->unkF0 = 80.0f;
    }
    n = 8;
    do {
        if ((e = Effect_AllocForId(0x7E)) != NULL) {
            PieceView *v = (PieceView *)e;

            Effect_SelectVariant(e, 0x7E, 0);
            e->active = 1;
            e->visible = 0; /* not drawn */
            e->update = Effect_UpdateTumblingFragment;
            e->draw = D_00341EB0;
            e->kind = 0x24;
            e->mtx = NULL;
            e->flags = 0x8193;
            e->unk1F4 = &D_00363950;
            e->unk30 = 0;
            e->pos.x = o->pos[0] + (f32)(random_number(1) & 0x3F) - 32.0f;
            e->pos.y = 120.0f + (o->pos[1] + (f32)(random_number(1) & 0x3F) - 32.0f);
            e->pos.z = o->pos[2] + (f32)(random_number(1) & 0x3F) - 32.0f;
            v->vel[1] = 3.0f + (f32)(random_number(1) & 3);
            v->vel[2] = (f32)(random_number(1) & 0x3F) / 10.0f;
            v->acc[1] = D_00239D20;
            e->timer0 = (random_number(1) & 7) + 0x1E;
            e->timer3 = 3;
            e->unkF0 = D_00239E40;
        }
    } while (--n != 0 && e != NULL);
}
#endif

#ifdef VERSION_F1
/* A door breaking: on the room model's matrix, effect 0x54 at D_006D7DE0 (turned with it), effect 0x52 100 up with
   its sound 0xBC there, and ten pieces of effect 0x53 at random places in front of it, each starting at a random
   time.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the pointers to at.y and
   at.z, and the locals in this order, give the original's registers. File 1 only.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SpawnDoorBreak(u8 model) {
    Vec3 at = D_006D7DE0;
    Mat44 *pose;
    Obj250L *e;
    s32 i;
    f32 *py;
    f32 *pz;

    pose = &D_00470090.partMtx[model];
    flvecApplyMat33_2(&at.x, pose->m[0]);
    Effect_Spawn(pose, &at.x, 0, 0x54, 0, 0x1A193, Eff_StepFacingParts);
    py = &at.y;
    *py = 100.0f;
    Effect_SpawnStandard(pose, &at.x, 1, 0x52, 0, 0x1A193);
    pz = &at.z;
    at.x += pose->m[3][0];
    *py += pose->m[3][1];
    *pz += pose->m[3][2];
    request_bank2_sound_remapped(&at.x, 0xBC);
    for (i = 0; i < 10; i++) {
        at.x = random_number(1) % 100;
        *py = random_number(1) % 200;
        *pz = random_number(1) % 100 - 30;
        flvecApplyMat33_2(&at.x, pose->m[0]);
        e = Effect_SpawnStandard(pose, &at.x, 0, 0x53, 0, 0x1A193);
        if (e != NULL) {
            e->timer0 = random_number(1) & 0xF;
        }
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Makes effect number id on a matrix at an offset (or at its middle) and sets its counter.
   File 1 only. */
Obj250L *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs,
                                        s32 counter) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *p;

    if (ofs == NULL) {
        ofs = zero;
    }
    p = Effect_SpawnStandard(m, ofs, gEffectMasks[id], id, 0, 0x1A193);
    if (p != NULL) {
        p->timer0 = counter;
    }
    return p;
}

/* Tells whether a character is too busy to use an item: not in action 1, or in one of ten steps; a partner in an
   offline game is free in steps 0 to 11.
   File 1 only. */
s32 Char_TooBusyToUseItem(DrawObjFull *o) {
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc != 0) {
        switch (o->act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
            return 0;
        default:
            return 1;
        }
    }
    switch (o->act[1]) {
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
    case 0xCD:
        return 1;
    }
    return 0;
}

/* When the room matches, places the actor from the room data of the given kind, then stores the room id and
   refreshes the actor's room.
   Both games. */
void Actor_PlaceFromRoomData(Thing *t, s16 id, void *rec, s32 kind) {
    if (*(u16 *)VER(0x3065AC, 0x3137BC) == (u16)id) {
        switch ((u8)kind) {
        case 1:
        case 5:
            Char_PlaceAtDoor(t, rec, kind);
            break;
        case 2:
            Actor_PlaceFromScenarioRecord(t, rec);
            break;
        case 4:
            Zone_PlaceActorAtSide(t, rec);
            break;
        case 6:
            Actor_PlaceFromScenarioRecord(t, rec);
            break;
        }
    }
    FIELD(t, s16, 0x1E2) = id;
    Partner_EnterOrLeaveRoom(t, 1);
}

#ifndef VERSION_F2
/* Picks one of 22 8-flag scenario presets (0x1F2..0x1F9), sets player flag 0x5E, and sets one of 0x20..0x23.
   File 1 only. */
void Job_RandomizeEightFlags(Job *j) {
    s32 *args = j->args;
    s16 pick;
    s16 pick4;

    pick = random_number(0) % 22;
    args[0] = 0x1F2;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[0]);
    args[0] = 0x1F3;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[1]);
    args[0] = 0x1F4;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[2]);
    args[0] = 0x1F5;
    EvFlag_PutAsOurs(args[0], D_006D5E80[pick].b[3]);
    args[0] = 0x1F6;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[0]);
    args[0] = 0x1F7;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[1]);
    args[0] = 0x1F8;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[2]);
    args[0] = 0x1F9;
    EvFlag_PutAsOurs(args[0], D_006D5EC0[pick].b[3]);
    args[0] = 0x5E;
    PlayerFlag_Put(args[0], 1, j->player);
    pick4 = (random_number(0) >> 6) % 4;
    if (pick4 == 0) {
        PlayerFlag_Put(0x20, 1, j->player);
    }
    if (pick4 == 1) {
        PlayerFlag_Put(0x21, 1, j->player);
    }
    if (pick4 == 2) {
        PlayerFlag_Put(0x22, 1, j->player);
    }
    if (pick4 == 3) {
        PlayerFlag_Put(0x23, 1, j->player);
    }
    Job_Clear(j);
}
#endif
