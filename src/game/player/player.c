// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player.c */
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "face_bones.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "hit_shapes.h"
#include "hurt_terminal_step.h"
#include "game_setup.h"
#include "room_change_decls.h"
#include "game_items_decls.h"
#include "game_items_inventory_decls.h"
#include "game_items_item_actions_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "batch_gameplay_step.h"
#include "motionm.h"
#include "movement_2_decls.h"
#include "script_node_angle.h"
#include "game_partner_ai_decls.h"
#include "game_player_push_and_scripted_decls.h"
#include "player_push_and_scripted_f1_decls.h"
#include "game_player_commands_decls.h"
#include "game_enemies_type_30_decls.h"
#include "game_player_decls.h"
#include "player_decls.h"

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is. */
#define ACTOR_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))

/* An angle in radians as the game's (0x10000 a turn), rounded. */
#define ANG(r) ((s16)(0.5f + 65536.0f * (r) / kTwoPi) & 0xFFFF)

/* An eye (or a pair of them) of a face: a chain of bones turned to look at a point ahead. */

/* A capsule (a segment and its radius), as hit_cap_pk builds a matrix for. */
typedef struct {
    f32 p0[3];
    f32 p1[3];
    f32 r;
} Capsule;

/* A capsule ready for tests: the segment, its radius, direction and middle, and a sphere about
   the middle that holds it all. */
typedef struct {
    f32 p0[3];          /* 0x00 */
    f32 p1[3];          /* 0x0C */
    f32 r;              /* 0x18 */
    f32 dir[3];         /* 0x1C: p1 - p0 */
    f32 mid[3];         /* 0x28 */
    f32 bound;          /* 0x34: the sphere's radius */
} CapsuleInfo;

/* The step that moves o to to in frames frames (none when it's further than 500: it is put
   there). */
typedef struct {
    f32 v[3];
} MoveVec;

/* Action 1's step tables (0x20 bytes per set, by Char_CheckWalk's a). */
typedef struct {
    u16 s[VER(16, 12)];          /* 1, 2 turning (left, right); 3 forward; 4, 5 turning on the spot (or
                           walking: 8 and 4); 6 running; 9 backing away (5: while aiming); 7, 8,
                           10, 11, 13, 14 turning in the other motions */
} StepSet;

typedef struct {
    s16 v[4];
} Rot4;

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[0xA];
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;

/* An enemy set slot as Char_Get sees it (0x60 bytes). */

/* unkCDD read signed: the low 7 bits a count, bit 7 doubles what Player_ReduceMashCount takes. */
#define CDD(o) (*(s8 *)&(o)->unkCDD)

/* A character's step, by its action (act[0]) and then the action's kind (act[1]): tables of
   handlers, each reached by a tail call. */
typedef void (*CharStep)(DrawObjFull *o);

typedef struct {
    s32 w[8];
} MotTrack32;

/* The motion layers as Char_StepWalkTrack sees them (cf. objmot_f2.c ActorMotionTrack at 0x1E4). */
typedef struct {
    u8 unk0[0x1E4];
    f32 frame0;         /* 0x1E4: the first layer's frame */
    f32 len0;           /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0;          /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame;          /* 0x364: the extra layer's frame */
    f32 len;            /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3];        /* 0x4FC */
} MotLayers;

/* Back to standing after picking up. */
#define TAKE_ITEM_DONE(o) \
    (o)->motionKind = 0; \
    (o)->actionFlags &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f); \
    Actor_SetTrackRestartMarks(o)

/* The task that hides the item being taken in hand (Char_StepTakeInHand) for timer frames. */

/* Adds the motion's root moves into unkC40 and moves the model's bones by them (unscaled). */
#define DOOR_ROOT(o) \
    do { \
        f32 d[3]; \
        f32 *r; \
        (o)->moveSum[0] += *(f32 *)&(o)->unk4E4[0]; \
        (o)->moveSum[1] += *(f32 *)&(o)->unk4E4[1]; \
        (o)->moveSum[2] += *(f32 *)&(o)->unk4E4[2]; \
        d[0] = (o)->moveSum[0] * (1.0f / (o)->scale[1]); \
        d[1] = (o)->moveSum[1] * (1.0f / (o)->scale[1]); \
        d[2] = (o)->moveSum[2] * (1.0f / (o)->scale[1]); \
        r = (f32 *)(o)->model->unk828; \
        r[0x11C / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x120 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x124 / 4] += d[2]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x70 / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x74 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x78 / 4] += d[2]; \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

typedef struct {
    s16 v[4];
} CmMotRef;

typedef struct {
    u8 unk0[8];
    s16 frame1;         /* 0x8 */
    s16 frame0;         /* 0xA */
} CmMotInfo;

extern StepSet gWalkStepSets[];   /* [0] on ordinary floors, [1] on kind 3 */
extern void (*D_006DEC90[])(DrawObjFull *o);
extern void (*D_006DDA80[])(DrawObjFull *o);    /* the reactions */
extern void (*gActionOneStepChecks[])(DrawObjFull *o);    /* action 1's steps */
extern WeaponInfo gWeapons[];
extern void (*jtbl_006DEC90[])(DrawObjFull *o);    /* per action: its step */
extern void (*jtbl_006DECD0[])(DrawObjFull *o);    /* per action: after the step */
extern CharStep jtbl_006DECD0[];
extern CharStep jtbl_006DED10[];

extern f32 D_006E76F0[][4][6];  /* pick-up motions' frame to take the item (shared motions, condition,
                                   height) */

void Mtx_SetAngles(s16 rx, s16 ry, s16 rz, Mat44 *m);
void Char_TurnHead(DrawObjFull *o, s16 *ang);
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode);
void Char_FadeColourUp(DrawObjFull *o, s32 flags);
void Char_FadeColourDown(DrawObjFull *o, s32 flags);
void Char_SaveStart(DrawObjFull *o);
void Face_UpdateEyes(DrawObjFull *o, u8 n);
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r);
void Char_UpdateHangingBones(DrawObjFull *o);
void Char_UpdateFace(DrawObjFull *o);
void Char_GetStepTo(Person *o, f32 *to, f32 *step, u32 frames);
void Char_GetTurnStepTo(Person *o, s16 *to, s16 *step, u32 frames);
s32 Char_TiltToGround(DrawObjFull *o);
s32 Char_ChangeHealthIfOurs(DrawObjFull *o, u16 dmg, s32 a);
void Char_Recover(DrawObjFull *o, s32 cond);
#ifdef VERSION_F2
#else
#endif
s32 Player_UpdateVirus(DrawObjFull *o);
s32 Char_TickTimedItems(DrawObjFull *o);
s32 Char_TooBusyToUseItem(DrawObjFull *o, u16 item);
s32 Char_StartPickUp(DrawObjFull *o, u8 item);
f32 Angle_Cos16(s16 a);

void Char_TakePendingHit(DrawObjFull *o);
void Char_PickEndAction(DrawObjFull *o, s32 a);
f32 Angle_Sin16(s16 a);
s8 Player_MashReductionThisFrame(DrawObjFull *o);
void Char_SetStopStatus(DrawObjFull *o);
s32 Char_StepNetPush(DrawObjFull *o);
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
u16 Char_GetNetId(DrawObjFull *o);
void Char_RunSecondaryAction(DrawObjFull *o);
void Item_RemoveFromRoomForActor(DrawObjFull *o, s32 a, u8 b);
void Char_GuardBlockFrontHit(DrawObjFull *o);
void *Char_Get(u8 type, u8 n);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_RunKindStep(DrawObjFull *o);
void func_005E91A0(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);

void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
f32 Char_GetMotionLoopFrame(DrawObjFull *o, u16 motion, s32 a);

/* What o holds on to (0xC66: a player, or with 0x8000 a thing; 0xFFFF: nothing). */

void Model_CopyPartParameters(DrawObjFull *o, s32 a);
void Char_StartWalkMotion(DrawObjFull *o, u8 n);
void Char_StepWalkTrack(DrawObjFull *o);
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
s8 Actor_AdvanceTrackFrame(void *l, f32 speed);
void Anim_PoseLayer(f32 frame, s32 a, s32 b);
#ifdef VERSION_F2
#else
#endif
void Char_StepPickUp(DrawObjFull *o);
void Char_StepTakeInHand(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
void Char_StepDoor(DrawObjFull *o);
s32 Char_SlideToDoorSpot(DrawObjFull *o);
CmMotRef *Char_GetMotionRef(DrawObjFull *o, u16 motion);
void Char_UnpackMotionRef(DrawObjFull *o, CmMotInfo *info, CmMotRef *m);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

/* Gives where one bone of a character's skeleton is in the room (its position, when it has no skeleton yet). The head
   look and the crow's peck use it.
   In: o, the character; b, the bone number (0x14 the neck, 0x15 the head); out, three numbers for the place. Out: the
   place, in out.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out) {
    FlBone **bones = ACTOR_BONES(o);
    Vec3 *p;

    if (bones[0] != NULL) {
        p = (Vec3 *)bones[b]->world[3];
    } else {
        p = (Vec3 *)o->pos;
    }
    *(Vec3 *)out = *p;
}

/* match: with opt_common_subs off the head bone is read again after the angles are stored, as the original does; x
   and y then hold the new turn, and the neck bone is read once through a local. */
#pragma push
#pragma opt_common_subs off
/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* Turns the character's head a step towards a set turn, then poses the head bone. The turn is spread over the frames
   left in lookTime, so the head moves smoothly; it stops at 0x17FF up or down and 0x1FFF to each side (about a tenth
   and an eighth of a full turn: 34 and 45 degrees; 0x10000 is a full turn).
   When the game runs it: once a frame while the head looks somewhere (Char_UpdateHeadLook).
   In: o, the character; ang, the turn wanted (up-down, side to side). Out: nothing; the head's turn (headAngle) and
   its matrix (headMtx, the numbers that place the bone) are updated.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_TurnHead(DrawObjFull *o, s16 *ang) {
    FlBone **bones = ACTOR_BONES(o);
    FlBone *neck;
    s16 x;
    s16 y = ang[1];

    x = ang[0];

    /* keep the turn within its limits */
    if (y >= 0x2000) {
        y = 0x1FFF;
    }
    if (y < -0x1FFF) {
        y = -0x1FFF;
    }
    if (x >= 0x1800) {
        x = 0x17FF;
    }
    if (x < -0x17FF) {
        x = -0x17FF;
    }
    /* one step of the turn: what is left, shared out over the frames left */
    if (o->lookTime == 0) {
        o->lookTime = 1;
    }
    o->lookStep[0] = (x - o->headAngle[0]) / o->lookTime;
    o->lookStep[1] = (y - o->headAngle[1]) / o->lookTime;
    o->lookTime--;
    o->headAngle[0] += o->lookStep[0];
    o->headAngle[1] += o->lookStep[1];
    /* pose the head bone at the new turn and place it on the neck */
    x = o->headAngle[0];
    y = o->headAngle[1];
    Mtx_SetAngles(o->headAngleSet[0] = x, o->headAngleSet[1] = y, ANG(bones[0x15]->cur[1][2]),
            (Mat44 *)bones[0x15]->local);
    neck = bones[0x14];
    flCalcTransSISub(bones[0x15], neck->world[0], neck->cur[0][0], neck->cur[0][1], neck->cur[0][2]);
    flmatCopy(o->headMtx, bones[0x15]->local[0]);
}
#pragma pop

/* Takes the head's turn from where the animation has put the head bone, and forgets any target the head was looking
   at. The head look then starts again from there.
   When the game runs it: when a look ends (Char_UpdateHeadLook) and after each frame's update (Players_AfterUpdate).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_ReadHeadTurn(DrawObjFull *o) {
    u8 *m = (u8 *)o->model;

    o->headAngle[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / kTwoPi;
    o->headAngle[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / kTwoPi;
    o->lookStep[1] = 0;
    o->lookStep[0] = 0;
    o->lookMode = 0;
    o->lookTime = 0;
    o->lookWait = 0;
    o->lookAt = NULL;
}

/* A turn in radians, and ANG with it written out: Char_UpdateHeadLook divides by the plain number, not by kTwoPi (the
   linker keeps one copy of both). */
#define TWO_PI 6.2831855f
#define ANG_LITERAL(r) ((s16)(0.5f + 65536.0f * (r) / TWO_PI) & 0xFFFF)

/* NOT USED BY FILE 2: its own is in game/player/player_head_look_f2.c. */
/* Decides where a character's head looks this frame and turns it there.

   What the player sees: characters glance at the nearest person or monster in front of them, look at a point the room
   sets, or follow a script's target; the player's own character can look about with the left stick.
   When the game runs it: once a frame for each character in our room (Players_AfterUpdate and others).
   In: o, the character; mode, where to look. Out: nothing. Modes:
     0  back to the animation's own head turn (over 10 frames, or lookFrames)
     1  at the nearest character in view within 1000 game units, in front (less than a quarter turn to either side);
        after a wait of a random number of frames, another one
     2  along the room's look point (gRoomLookPoint), 170 units up
     4  at a script's target (lookAtPos, or a character's body) for lookFrames frames
     5  by the left stick
     6  at the room's middle (0, 0, 0), 170 units up
   The head does not look while hurt or knocked (status 0x8000 or 0x38), and an animation that turns the head itself
   (its flags 0x18) wins. Frames: 30 a second; lookFrames and the waits are given in sixtieths and halved
   under gOptions.halfRate.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode) {
    f32 m[4][4];
    s16 ang[3];
    Vec3 from;
    Vec3 tgt;
    Vec3 tmp;
    Vec3 d;
    Vec3 eye;
    Vec3 to;
    s32 dir;
    FlBone **bones;
    DrawObjFull *t;
    DrawObjFull *near;
    DrawObjFull *at;
    f32 dist;
    f32 a;
    s16 hx;
    s16 hy;
    u32 div;
    f32 rate = gOptions.halfRate ? 6 : 12;

    /* No head looks at all when one game-wide setting is 1 (D_0023BB98; charload_decls.h calls it the debug checks)
       while the event-scene flag is off (D_0048BF88; the message scenes clear it when they end) */
    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        return;
    }
    bones = ACTOR_BONES(o);
    /* hurt or knocked: back to the animation's own turn */
    if (o->status & 0x8000) {
        mode = 0;
    }
    if (o->status & 0x38) {
        mode = 0;
    }
    /* the animation turns the head itself */
    if ((((s8 *)o->unk204)[0xD] & 0x18) && mode != 0) {
        mode = 0;
        o->lookMode = 1;
    }
    t = o->lookAt;
    hx = ANG_LITERAL(bones[0x15]->cur[1][0]);
    hy = ANG_LITERAL(bones[0x15]->cur[1][1]);
    /* forget a target that is gone */
    if (t != NULL && (t->active == 0 || t->model == NULL)) {
        o->lookAt = NULL;
    }
    switch (mode) {
    case 0: /* back to the animation's own turn */
        if (o->lookMode != 0) {
            o->lookMode = 0;
            if (D_0048BF88[0] != 0) {
                if (o->lookFrames > 0) {
                    o->lookTime = o->lookFrames;
                    o->lookTime = (gOptions.halfRate ? o->lookTime / 2 : o->lookTime) + 1;
                } else {
                    o->lookTime = 10;
                }
            } else {
                o->lookTime = 10;
            }
        }
        if (o->lookMode == 0 && o->lookTime != 0) {
            ang[0] = 0.5f + 65536.0f * bones[0x15]->cur[1][0] / TWO_PI;
            ang[1] = 0.5f + 65536.0f * bones[0x15]->cur[1][1] / TWO_PI;
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / TWO_PI;
            Char_TurnHead(o, ang);
            if (o->lookTime == 0) {
                Char_ReadHeadTurn(o);
            }
        }
        break;
    case 1: /* the nearest character in view */
        near = (DrawObjFull *)Char_FindEnemyInView(o, 1, -0x8000, 0, 1000.0f);
        if (o->lookMode == 0) {
            if (o->lookTime != 0) {
                Char_UpdateHeadLook(o, 0);
                break;
            }
            if (o->lookWait == 0) {
                if (o->lookAt == NULL && near == NULL) {
                    break;
                }
                o->lookAt = near;
                o->lookTime = 1;
                div = gOptions.halfRate ? 2 : 1;
                /* a random wait before the next glance: one second and up to four more (30 frames and up to 120 more,
                   two fixed numbers in face_links_f1.c, halved at 30 frames a second by div) */
                o->lookWait = (D_0023ACC4 + (random_number(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->lookWait--;
                break;
            }
        }
        at = o->lookAt;
        if (at != NULL) {
            eye = *(Vec3 *)ACTOR_BONES(o)[0x14]->world[3];
            if (ACTOR_BONES(at)[0] != NULL) {
                to = *(Vec3 *)ACTOR_BONES(at)[at->lookBone]->world[3];
            } else {
                to = *(Vec3 *)at->pos;
            }
            d.x = to.x - eye.x;
            d.y = to.y - eye.y;
            d.z = to.z - eye.z;
            dir = Geom_HeadingTo(&eye.x, &to.x);
            dist = flvecCalcLength(&d.x);
            /* behind (more than a quarter turn off its heading) or further than 1000: stop looking */
            a = flAbs((s16)((s16)dir - o->rot[1]));
            if (a > flAbs(16384.0f)) {
                o->lookTime = 0;
                o->lookWait = 0;
            }
            if (dist > 1000.0f) {
                o->lookTime = 0;
                o->lookWait = 0;
            }
        }
        /* time for another glance: pick someone other than the one it looked at */
        if (o->lookTime == 0) {
            if (o->lookWait == 0) {
                near = (DrawObjFull *)Char_FindEnemyInView(o, 1, -0x8000, 1, 1000.0f);
                if (near == o->lookAt) {
                    near = (DrawObjFull *)Char_FindEnemyInView(o, 1, -0x8000, 0, 1000.0f);
                } else if (near == NULL) {
                    near = (DrawObjFull *)Char_FindEnemyInView(o, 1, -0x8000, 0, 1000.0f);
                }
                o->lookMode = 0;
                o->lookAt = near;
                div = gOptions.halfRate ? 2 : 1;
                o->lookWait = (D_0023ACC4 + (random_number(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->lookWait--;
            }
        }
        t = o->lookAt;
        if (t == NULL) {
            o->lookMode = 1;
            Char_UpdateHeadLook(o, 0);
            break;
        }
        /* the turn from the head to the target's look bone, seen from the neck */
        Char_GetBonePos(t, t->lookBone, &tgt.x);
        flmatInvert(m[0], bones[0x14]->world[0]);
        from.x = bones[0x15]->cur[2][0];
        from.y = bones[0x15]->cur[2][1];
        from.z = bones[0x15]->cur[2][2];
        flvecApplyMat33_2(&tgt.x, m[0]);
        tgt.x += ((Vec3 *)m[3])->x;
        tgt.y += ((Vec3 *)m[3])->y;
        tgt.z += ((Vec3 *)m[3])->z;
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - ANG_LITERAL(bones[0x15]->cur[1][1]);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / TWO_PI;
        /* a new look: frames for the turn, by the larger of its two parts */
        if (o->lookMode != 1) {
            if (flAbs(ang[0] - o->headAngle[0]) > flAbs(ang[1] - o->headAngle[1])) {
                o->lookTime = 1.0f + flAbs(ang[0] - o->headAngle[0]) / (6144.0f / rate);
            } else {
                o->lookTime = 1.0f + flAbs(ang[1] - o->headAngle[1]) / (8192.0f / rate);
            }
        }
        o->lookMode = 1;
        Char_TurnHead(o, ang);
        break;
    case 2: /* along the room's look point */
        if (o->lookMode == 2 && o->lookTime != 0) {
            o->lookTime--;
            o->headAngle[0] += o->lookStep[0];
            o->headAngle[1] += o->lookStep[1];
            ang[0] = o->headAngle[0];
            ang[1] = o->headAngle[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
            Model_SetBoneAngles(&o->actor, 0x15, ang);
            break;
        }
        tgt = *(Vec3 *)gRoomLookPoint;
        tgt.y += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - o->rot[1];
        o->lookMode = 2;
        break;
    case 4: /* a script's target, for lookFrames frames */
        if (o->lookFrames > 0) {
            o->lookTime = o->lookFrames;
            o->lookTime = (gOptions.halfRate ? o->lookTime / 2 : o->lookTime) + 1;
            o->lookMode = 4;
        }
        if (o->lookFrames != 0) {
            switch (o->lookAtKind) {
            case 0:
                tgt = *(Vec3 *)o->lookAtPos;
                break;
            case 1:
                Char_GetBonePos(o->lookAtChar, 0, &tmp.x);
                Char_GetBonePos(o->lookAtChar, 2, &tgt.x);
                tgt.y = tmp.y + o->unkB50;
                break;
            }
            Char_GetBonePos(o, 0x15, &from.x);
            flmatInvert(m[0], bones[0x14]->world[0]);
            flvecApplyMat33_2(&from.x, m[0]);
            from.x += ((Vec3 *)m[3])->x;
            from.y += ((Vec3 *)m[3])->y;
            from.z += ((Vec3 *)m[3])->z;
            flvecApplyMat33_2(&tgt.x, m[0]);
            tgt.x += ((Vec3 *)m[3])->x;
            tgt.y += ((Vec3 *)m[3])->y;
            tgt.z += ((Vec3 *)m[3])->z;
            Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
            ang[0] = -ang[0];
            ang[1] = ang[1] - ANG_LITERAL(bones[0x15]->cur[1][1]);
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / TWO_PI;
            Char_TurnHead(o, ang);
            break;
        }
        Char_UpdateHeadLook(o, 0);
        break;
    case 5: /* by the left stick (lx, ly: -127 to 127) */
        if (o->lookMode != 5) {
            o->lookMode = 5;
            o->lookTime = 1;
            o->headAngle[0] = hx;
            o->headAngle[1] = hy;
        }
        ang[0] = hx + (s16)((f32)(o->ctrl.ly * 0x1800) / 127.0f);
        ang[1] = hy - (s16)((f32)(o->ctrl.lx << 13) / 127.0f);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
        Char_TurnHead(o, ang);
        break;
    case 6: /* the room's middle, 170 units up */
        if (o->lookMode == 6 && o->lookTime != 0) {
            o->lookTime--;
            o->headAngle[0] += o->lookStep[0];
            o->headAngle[1] += o->lookStep[1];
            ang[0] = o->headAngle[0];
            ang[1] = o->headAngle[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
            Char_TurnHead(o, ang);
            break;
        }
        tgt.y = 0.0f;
        tgt.x = 0.0f;
        tgt.z = 0.0f;
        /* The room's middle (0, 0, 0), 170 game units up. match: (kept this way to rebuild the original exactly) the
           height is added by its place in the point. */
        ((f32 *)&tgt)[1] += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - o->rot[1];
        if (o->lookMode != 6) {
            if (flAbs(ang[0]) > flAbs(ang[1])) {
                o->lookTime = 1.0f + flAbs(ang[0] - o->headAngle[0]) / (6144.0f / rate);
            } else {
                o->lookTime = 1.0f + flAbs(ang[1] - o->headAngle[1]) / (8192.0f / rate);
            }
        }
        o->lookMode = 6;
        Char_TurnHead(o, ang);
        break;
    }
}

/* Moves a character's colour fade on by a frame: fading in (its flag 0x4000) or fading out (its flag 0x8000), if either
   runs. The player sees the character grow solid or melt away, as at a door.
   When the game runs it: once a frame for each player character (Players_Update). In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_UpdateColourFade(DrawObjFull *o) {
    s32 f = o->flags;

    if (f & 0x4000) {
        Char_FadeColourUp(o, f);
        return;
    }
    if (f & 0x8000) {
        Char_FadeColourDown(o, f);
        return;
    }
}

#ifdef VERSION_F2
typedef struct {
    u8 pad0[0x148];
    u8 attackerKind;    /* 0x148 */
    u8 attackerSlot;    /* 0x149 */
    u8 attackerKind2;   /* 0x14A */
    u8 attackerSlot2;   /* 0x14B */
    u8 pad14C[0xB3C - 0x14C];
    DrawObjFull *target; /* 0xB3C */
} ReportView;
typedef struct {
    u8 pad0[0x1096];
    u8 hitBy;           /* 0x1096 */
    u8 hitTo;           /* 0x1097 */
} HitLinkView;
#endif
/* Notes in the play log who helped whom when an enemy is hit. The enemy was going after someone (its target); the hit
   came from a player character, or from something a player character owns (a thrown or fired thing).
   When the game runs it: when an enemy takes a hit (the enemies' TakeHit functions).
   In: o, the enemy that was hit. Out: nothing. What it does, step by step:
   - finds the player character behind the hit (q) and the enemy's target (p); stops when either is missing, the target
     is not in the game or not shown, or a player hit an enemy that was after that same player;
   - when q is this machine's own character: adds one to a hit count kept in game memory (the results' count of hits
     that helped someone) and, when the target is a player character, notes event 7 with the target's character;
   - when the target is this machine's own character: notes event 8 with the helper's character.
   Name: worked out from what it does.

   How the games differ: File 2 keeps the hitter in other places of the enemy's record, logs a character as its number
   and its model together, and also links the two players (hitBy, hitTo: who last helped whom, plus one; 0 is none).

   Games: Both games.
   Versions: Japanese. */
void Net_ReportHit(DrawObjFull *o) {
    DrawObjFull *q;
#ifdef VERSION_F2
    DrawObjFull *p = ((ReportView *)o)->target;
#else
    DrawObjFull *p = FIELD(o, DrawObjFull *, 0xB24);
#endif

#ifdef VERSION_F2
    if (((ReportView *)o)->attackerKind != 0) {
        if (((ReportView *)o)->attackerKind2 != 0) {
#else
    if (o->hitterType != 0) {
        if (o->hitterOwnerType != 0) {
#endif
            return;
        }
#ifdef VERSION_F2
        if (((ReportView *)o)->attackerSlot2 >= gCharacterCount) {
#else
        if (o->hitterOwnerIndex >= gCharacterCount) {
#endif
            return;
        }
#ifdef VERSION_F2
        q = &gPlayers[((ReportView *)o)->attackerSlot2];
#else
        q = &gPlayers[o->hitterOwnerIndex];
#endif
    } else {
#ifdef VERSION_F2
        if (((ReportView *)o)->attackerSlot >= gCharacterCount) {
#else
        if (o->hitterIndex >= gCharacterCount) {
#endif
            return;
        }
#ifdef VERSION_F2
        q = &gPlayers[((ReportView *)o)->attackerSlot];
#else
        q = &gPlayers[o->hitterIndex];
#endif
    }
    /* the target must be in the game and shown; a player who hits an enemy after that same player is not noted */
    if (p == NULL || p->active == 0 || p->visible == 0) {
        return;
    }
#ifdef VERSION_F2
    if (p->type == 0 && q->kind == p->kind) {
#else
    if (p->type == 0 && q->character == p->character) {
#endif
        return;
    }
    /* our own character hit it: count the hit, and note whom it helped */
    if (is_locally_controlled_actor(q) == 1) {
#ifdef VERSION_F2
        D_0038AE12[0]++;
#else
        D_00389692[0]++;
#endif
        if (p->type == 0) {
#ifdef VERSION_F2
            Log_EventRecordWithValues(7, (u16)(((p->character & 0xF) << 12) | (p->npcModel & 0xFFF)), 0);
#else
            Log_EventRecordWithValues(7, p->character, 0);
#endif
        }
    }
    /* the enemy was after our own character: note who helped */
    if (is_locally_controlled_actor(p) == 1 && p->type == 0) {
#ifdef VERSION_F2
        Log_EventRecordWithValues(8, (u16)(((q->character & 0xF) << 12) | (q->npcModel & 0xFFF)), 0);
    }
    /* (File 2) link the two players: who last helped whom */
    if (q->type == 0) {
        ((HitLinkView *)q)->hitTo = 0;
        ((HitLinkView *)q)->hitBy = 0;
    }
    if (p->type == 0) {
        ((HitLinkView *)p)->hitTo = 0;
        ((HitLinkView *)p)->hitBy = 0;
    }
    if (q->type == 0) {
        switch (p->type) {
        case 0:
            ((HitLinkView *)q)->hitBy = p->kind + 1;
            ((HitLinkView *)p)->hitTo = q->kind + 1;
            break;
#else
        Log_EventRecordWithValues(8, q->character, 0);
#endif
    }
}
#ifdef VERSION_F2
}
#endif

/* Stops a character's walking speed (a value it keeps, unkBD0) and sets its "stopped" status bit (0x10000; File 2
   0x2000000); for this machine's own character it also sets one yes/no value in game memory to 1 (D_003065A8; what
   reads it is not known yet). The player sees the character stop.
   When the game runs it: when a character goes through a door or starts a zone action.
   In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Char_SetStopStatus(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->status |= VER(0x10000, 0x2000000);
    if (is_locally_controlled_actor(o) == 1) {
        D_003065A8[0] = 1;
    }
}

/* Status bits (unkBA0) Player_StepHeldStill reads (what sets them isn't known yet); File 2 numbers them otherwise. */
#ifdef VERSION_F2
#define ST_HOLD_ANY 0x160       /* any of these, with flag 0x80 (unkBA4), sets ST_HOLD_SET */

#define ST_HOLD_SET 0x4001C0

#define ST_HOLD 0x80            /* our player is held still */

#define ST_HOLD_HIDE 0x400000   /* and hidden meanwhile */
#else
#define ST_HOLD_ANY 0x1A0

#define ST_HOLD_SET 0x1160

#define ST_HOLD 0x40

#define ST_HOLD_HIDE 0x1000
#endif

/* Holds our player still while the game holds it (status bit 0x80, ST_HOLD: "our player is held still"): either
   hidden, or shown lying in the "dying" action (action 4, step 1), with its held items dropped.
   When the game runs it: once a frame for each player character (Players_Update, Player_UpdateStatusEffects).
   In: o, the character. Out: nothing. The status bits it reads are set elsewhere; what sets them is not known yet.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_StepHeldStill(DrawObjFull *o) {
    s32 f;

    if ((o->flags & 0x80) && (o->status & ST_HOLD_ANY)) {
        o->status |= ST_HOLD_SET;
    }
    /* only in the room the game shows */
    if (o->room != gOptions.room) {
        return;
    }
    f = o->status;
    if (!(f & ST_HOLD)) {
        return;
    }
    if (f & ST_HOLD_HIDE) {
        o->visible = 0; /* not drawn */
        return;
    }
    o->visible = 1; /* drawn */
    /* not yet lying in action 4, step 1: drop what it holds and lie down */
    if (o->act[0] != 4 || o->act[1] != 1) {
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
}

/* Joins each bone of a face to its parent bone, from a list (each row: the bone, its parent, and which of three links;
   the list ends with bone 0xFF). Joined bones then move with their parents.
   When it runs: once a frame for each character with a face (Char_LinkFace and Char_UpdateFace).
   In: bones, the skeleton's bones; face, the list; n, its number (not used). Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Face_LinkBones(void *bones, void *face, u8 n) {
    u8 **b = bones;
    BoneLink *l = face;
    u8 *p;

    for (; l->bone != 0xFF; l++) {
        if (l->parent == 0xFF) {
            p = NULL;
        } else {
            p = b[l->parent];
        }
        /* which of the bone's three parent links (three places in the bone's record) */
        switch (l->kind) {
        case 0:
            *(u8 **)(b[l->bone] + 0xC8) = p;
            break;
        case 1:
            *(u8 **)(b[l->bone] + 0xD0) = p;
            break;
        case 2:
            *(u8 **)(b[l->bone] + 0xCC) = p;
            break;
        }
    }
}

/* Joins the bones of a character's face (Face_LinkBones), from the face list that fits the character: a player
   character's own (by character, in its normal look or its zombie form), or a computer character's by its model.
   Characters with no face list (list number 0xFF, "none"), hidden ones, and costumes other than the first get
   nothing. The player sees the face move with the head.
   When the game runs it: once a frame for each player and computer character, and in event scenes.
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_LinkFace(Person *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        switch (o->type) {
        case 0: /* a player character: its own face, or by its model when it wears a computer character's */
            if (o->npcModel == 0) {
                if (o->form == 1) { /* the zombie form */
                    n = D_0023ABA8[o->character];
                    switch (n) {
                    case 0xFF:
                        return;
                    }
                } else if (o->costume == 0) {
                    n = D_0023ABA0[o->character];
                    switch (n) {
                    case 0xFF:
                        return;
                    }
                } else {
                    return;
                }
            } else {
                n = D_006DB4FF[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            }
            break;
        default:
            return;
        case 1: /* a computer character: by its model */
            if (o->form == 1) {
                n = D_006DB5E0[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            } else {
                n = D_006DB500[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            }
            break;
        }
        Face_LinkBones((u8 *)o->model + 0x820, D_006DB880[n], n);
    }
}
/* Turns the eyes of a character's face so they look ahead, moving a little with the head (up to four eyes or pairs,
   each a chain of bones). Each bone turns towards a point ahead of the head, pulled by the head's movement and a
   drift that fades frame by frame (kept in the character), and stays within its limits.
   When the game runs it: once a frame for each character with a face (Char_UpdateFace).
   In: o, the character; n, its face's eye list (a number into the game's table of eye lists). Out: nothing.
   What the player sees: the character's eyes follow where it looks.
   Name: worked out from what it does.
   Code note: a draft, not yet rebuilt byte for byte; what it does follows the original, and the game uses the
   original machine code meanwhile.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* stack layout and register allocation; logic follows the asm */
void Face_UpdateEyes(DrawObjFull *o, u8 n) {
    f32 m[16];
    f32 pm[16];
    f32 hm[16];
    EyeDef *defs[4];
    f32 wpos[3];
    f32 v[3];
    f32 y[3];
    f32 x[3];
    f32 out[3];
    f32 c[3];
    f32 d[3];
    f32 a[3];
    f32 tgt[3];
    f32 pos[3];
    f32 dir[3];
    s16 *l;
    s16 i;
    s16 cnt;
    s16 k;
    s16 j;
    s16 b;
    u16 first;
    s32 end;
    FlBone **bones;
    FlBone **bp;
    EyeDef **dp;
    f32 *e;
    s32 count;
    f32 rx;
    f32 ry;
    u8 *eyes;

    /* the face's eyes, up to four (the list ends with -1) */
    l = D_006DB6C0[n];
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (*l == -1) {
            break;
        }
        defs[i] = &D_006DB6E0[*l++];
        cnt++;
    }
    count = cnt;
    if (count == 0) {
        return;
    }
    bones = ACTOR_BONES(o);
    flmatCopy(hm, bones[0x15]->world[0]);
    /* each eye: the point it looks at, ahead of the head */
    for (k = 0; k < count; k++) {
        if (defs[k]->ofs != -1) {
            flvecCopy(c, D_006DB740[defs[k]->ofs]);
            flvecApplyMat33_2(c, ACTOR_BONES(o)[0xA]->world[0]);
        }
        dp = &defs[k];
        a[0] = 0.0f;
        a[1] = D_006DB780[(*dp)->aim];
        a[2] = 0.0f;
        v[0] = D_006DB790[(*dp)->pos][0];
        v[1] = D_006DB790[(*dp)->pos][1];
        v[2] = D_006DB790[(*dp)->pos][2];
        flvecApplyMat33_2(v, hm);
        Vec3_Add(a, a, v);
        eyes = (u8 *)o + k * 0x48;
        first = D_006DB730[(*dp)->bones][0];
        end = D_006DB730[(*dp)->bones][1];
        /* each bone of the eye's chain: aim it at the point */
        for (j = 0, b = first; b < end; b++, j++) {
            bp = &bones[b];
            flmatGetTrans(pos, (*bp)->world[0]);
            flmatGetTrans(v, (*bp)->local[0]);
            if (j == 0) {
                flmatCopy(pm, hm);
            } else {
                flmatMul(m, (*bp)->parent->local[0], pm);
                flmatCopy(pm, m);
            }
            flvecApplyMat33_2(v, pm);
            Vec3_Add(wpos, &pm[12], v);
            v[1] = -10.0f;
            v[2] = 0.0f;
            v[0] = 0.0f;
            flvecApplyMat33(dir, v, (*bp)->world[0]);
            PointToPoint(d, pos, wpos);
            Vec3_Scale(d, d, D_006DB7C0[(*dp)->pull]);
            Vec3_Add(dir, dir, d);
            flvecOuterProduct(x, dir, a);
            flvecOuterProduct(y, x, dir);
            flvecNormalize(y);
            Vec3_Scale(y, y, flvecInnerProduct(y, a));
            e = (f32 *)(eyes + 0xE58 + j * 0x24);
            Vec3_Add(e, e, y);
            Vec3_Add(dir, dir, e);
            Vec3_Add(tgt, wpos, dir);
            flmatInvert(m, pm);
            if ((*dp)->ofs == -1) {
                d[0] = -dir[0];
                d[1] = -dir[1];
                d[2] = -dir[2];
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            } else {
                if (Vec3_PushPastSphere(tgt, bones[0x15]->world[3], c, out, D_006DB850[(*dp)->reach][j])) {
                    Vec3_Add(tgt, tgt, out);
                }
                PointToPoint(d, wpos, tgt);
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            }
            /* keep the aim within the eye's limits */
            if ((j == 0 || ((*dp)->flags & 1)) && (*dp)->lim != -1) {
                f32 *lim = D_006DB7D0[(*dp)->lim];

                if (d[0] < lim[0]) {
                    d[0] = lim[0];
                } else if (!(d[0] <= lim[1])) {
                    d[0] = lim[1];
                }
                if (d[1] < lim[2]) {
                    d[1] = lim[2];
                } else if (!(d[1] <= lim[3])) {
                    d[1] = lim[3];
                }
                if (d[2] < lim[4]) {
                    d[2] = lim[4];
                } else if (!(d[2] <= lim[5])) {
                    d[2] = lim[5];
                }
            }
            ry = flArcTan2(d[2], d[1]);
            rx = flArcTan2(-d[0], Math_SafeSqrt(d[1] * d[1] + d[2] * d[2]));
            flmatInit(m);
            flmatRotZ33(m, rx);
            flmatRotX33(m, ry);
            flvecCopy((*bp)->local[0], &m[0]);
            flvecCopy((*bp)->local[1], &m[4]);
            flvecCopy((*bp)->local[2], &m[8]);
            Vec3_Scale(e, e, D_0023ABB0[(*dp)->decay]); /* the drift fades */
        }
    }
    flCalcTransSI(bones[first], hm);
}
#endif

/* Gets a capsule (a rod with rounded ends: two end points and a radius) ready for touch tests: it adds its direction
   (end minus start), its middle, and the radius of a ball round the middle that holds all of it.
   When it runs: from Cindy's hanging bones (Char_UpdateHangingBones) and Avatar_UpdateHangingBones, each frame.
   In: c, the capsule; out, the record to fill. Out: the record.
   Name: from Monster Hunter's symbols (MH1-SYM, 0x0028CD20).

   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0028CD20
void hit_cap_pk(Capsule *c, CapsuleInfo *out) {
    flvecCopy(out->p0, c->p0);
    flvecCopy(out->p1, c->p1);
    out->r = c->r;
    out->dir[0] = c->p1[0] - c->p0[0];
    out->dir[1] = c->p1[1] - c->p0[1];
    out->dir[2] = c->p1[2] - c->p0[2];
    out->mid[0] = 0.5f * (c->p0[0] + c->p1[0]);
    out->mid[1] = 0.5f * (c->p0[1] + c->p1[1]);
    out->mid[2] = 0.5f * (c->p0[2] + c->p1[2]);
    out->bound = flvecCalcDistance(c->p0, out->mid);
    out->bound += c->r;
}

/* Answers 1 when two balls touch (centres a and b, radii ra and rb), else 0. When it runs: from the capsule tests
   (Coll_SphereCapsule, Capsule_TouchSphere), for the hanging bones each frame.
   Name: from Monster Hunter's symbols (MH1-SYM, 0x0028CE50).

   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x0028CE50
static u8 hit_sphr_sphr(f32 *a, f32 *b, f32 ra, f32 rb) {
    f32 r = ra + rb;
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];

    if (dx * dx + dy * dy + dz * dz <= r * r) {
        return 1;
    }
    return 0;
}

/* Coll_SphereCapsule: Coll_ stands for collision.
   Answers 1 when a ball (centre p, radius r) touches a capsule c (see hit_cap_pk), else 0. When it does, out is
   where the centre is pushed out to: the capsule's radius from its middle line, or from the end it is past.
   When the game runs it: for Cindy's hanging bones (Char_UpdateHangingBones).
   Name: worked out from what it does (the code follows Monster Hunter 2's function at 0x003C0230).
   Code note: a draft, not yet rebuilt byte for byte (2 machine words come out in another order, and only with
   another version of the compiler than this file's); the game uses the original machine code meanwhile.

   Games: Both games.
   Versions: Japanese. */
/* match: level 4, and the test of the two spheres has to be static. */
#pragma push
#pragma optimization_level 4
// src: MH2 0x003C0230
/* Coll_SphereCapsule: Coll_ stands for collision.
   Answers 1 when a ball (centre p, radius r) touches a capsule c (see hit_cap_pk), else 0. When it does, out is
   where the centre is pushed out to: the capsule's radius from its middle line, or from the end it is past.
   When the game runs it: for Cindy's hanging bones (Char_UpdateHangingBones).
   Name: worked out from what it does (the code follows Monster Hunter 2's function at 0x003C0230).

   Games: Both games.
   Versions: Japanese. */
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r) {
    f32 dist;
    f32 n[3];
    f32 t[3];
    f32 u[3];
    f32 w[3];
    f32 q[3];
    f32 e[3];
    u8 hit;
    f32 rr;

    /* first a quick test against the ball round the capsule */
    hit = hit_sphr_sphr(p, c->mid, r, c->bound);
    if (!hit) {
        return 0;
    }
    flvecCopy(n, c->dir);
    t[0] = c->p0[0] - p[0];
    t[1] = c->p0[1] - p[1];
    t[2] = c->p0[2] - p[2];
    flvecOuterProduct(u, n, t);
    flvecOuterProduct(w, n, u);
    flvecNormalize(w);
    /* how far the centre is from the middle line */
    dist = flvecInnerProduct(w, t);
    rr = r + c->r;
    if (!(flAbs(dist) <= rr)) {
        return 0;
    }
    u[0] = dist * w[0];
    u[1] = dist * w[1];
    u[2] = dist * w[2];
    q[0] = p[0] + u[0];
    q[1] = p[1] + u[1];
    q[2] = p[2] + u[2];
    t[0] = q[0] - c->p0[0];
    t[1] = q[1] - c->p0[1];
    t[2] = q[2] - c->p0[2];
    /* past the start: push out from the start's rounded end */
    if (flvecInnerProduct(t, n) < 0.0f) {
        if (!(flvecCalcDistance(c->p0, p) <= rr)) {
            return 0;
        }
        t[0] = p[0] - c->p0[0];
        t[1] = p[1] - c->p0[1];
        t[2] = p[2] - c->p0[2];
        flvecNormalize(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p0[0] + t[0];
        out[1] = c->p0[1] + t[1];
        out[2] = c->p0[2] + t[2];
        return 1;
    }
    t[0] = q[0] - c->p1[0];
    t[1] = q[1] - c->p1[1];
    t[2] = q[2] - c->p1[2];
    n[0] = -n[0];
    n[1] = -n[1];
    n[2] = -n[2];
    /* past the end: push out from the end's rounded end */
    if (flvecInnerProduct(t, n) < 0.0f) {
        if (!(flvecCalcDistance(c->p1, p) <= rr)) {
            return 0;
        }
        t[0] = p[0] - c->p1[0];
        t[1] = p[1] - c->p1[1];
        t[2] = p[2] - c->p1[2];
        flvecNormalize(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p1[0] + t[0];
        out[1] = c->p1[1] + t[1];
        out[2] = c->p1[2] + t[2];
        return 1;
    }
    if (flAbs(dist) < kEpsilon) {
        /* On the axis: any direction across it will do. */
        flvecCopy(e, q);
        e[0] += 5.0f;
        t[0] = e[0] - c->p1[0];
        t[1] = e[1] - c->p1[1];
        t[2] = e[2] - c->p1[2];
        flvecOuterProduct(u, t, n);
        if (flvecInnerProduct(u, u) < kEpsilon) {
            q[1] += 5.0f;
            t[0] = e[0] - c->p1[0];
            t[1] = e[1] - c->p1[1];
            t[2] = e[2] - c->p1[2];
            flvecOuterProduct(u, t, n);
        }
        flvecOuterProduct(t, u, n);
        flvecNormalize(t);
    } else {
        t[0] = p[0] - q[0];
        t[1] = p[1] - q[1];
        t[2] = p[2] - q[2];
        flvecNormalize(t);
    }
    /* beside the middle line: push out across it */
    t[0] *= c->r;
    t[1] *= c->r;
    t[2] *= c->r;
    out[0] = q[0] + t[0];
    out[1] = q[1] + t[1];
    out[2] = q[2] + t[2];
    return 1;
}
#pragma pop
/* Moves Cindy's hanging bones (character 7, first costume, her own model): two pairs of bones that hang between two
   other bones and move with them (which part of her model they are is not known yet; the player sees that part
   swing as she moves). Each hangs from two points
   on bones 0 and 2 towards the matching points on the other, and is kept out of the capsules (rods) between bones
   0 and 1 and between 2 and 3. Her zombie form uses its own bone list.
   When the game runs it: once a frame for each character with a face (Char_UpdateFace).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.
   Code note: a draft, not yet rebuilt byte for byte (it keeps its numbers in other places than the original); the
   game uses the original machine code meanwhile.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* register allocation (the original spills bone 2 to the stack) */
void Char_UpdateHangingBones(DrawObjFull *o) {
    f32 d[3];
    f32 v[3];
    FlBone *a[4];
    FlBone *b[4];
    f32 p[4][3];
    Capsule cap;
    CapsuleInfo m0;
    CapsuleInfo m1;
    s32 i;
    s8 *ids;
    s32 j;

    if (o->character == 7 && o->costume == 0 && o->npcModel == 0) {
        ids = D_0023ABE8;
        if (o->form == 1) {
            ids = D_0023ABF0;
        }
        for (i = 0; i < 4; i++) {
            a[i] = ((FlBone **)((Slot1468 *)o->model)->blockTable)[ids[i]];
            b[i] = ((FlBone **)((Slot1468 *)o->model)->blockTable)[ids[i + 4]];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                flvecApplyMat33(p[j + i * 2], D_006DB8A0[j], a[i * 2]->world[0]);
                p[j + i * 2][0] += a[i * 2]->world[3][0];
                p[j + i * 2][1] += a[i * 2]->world[3][1];
                p[j + i * 2][2] += a[i * 2]->world[3][2];
            }
        }
        v[0] = 0.0f;
        cap.r = 10.5f;
        v[1] = -100.0f;
        v[2] = 0.0f;
        flvecCopy(cap.p0, a[0]->world[3]);
        flvecCopy(cap.p1, a[1]->world[3]);
        hit_cap_pk(&cap, &m0);
        flvecCopy(cap.p0, a[2]->world[3]);
        flvecCopy(cap.p1, a[3]->world[3]);
        hit_cap_pk(&cap, &m1);
        for (i = 0; i < 2; i++) {
            d[0] = p[i + 2][0] - p[i][0];
            d[1] = p[i + 2][1] - p[i][1];
            d[2] = p[i + 2][2] - p[i][2];
            flvecNormalize(d);
            v[0] = D_00239E98 * d[0];
            v[1] = D_00239E98 * d[1];
            v[2] = D_00239E98 * d[2];
            flmatCopy(b[i]->world[0], a[0]->world[0]);
            b[i]->world[3][0] = v[0] + p[i][0];
            b[i]->world[3][1] = v[1] + p[i][1];
            b[i]->world[3][2] = v[2] + p[i][2];
            if (Coll_SphereCapsule(b[i]->world[3], &m0, v, 1.0f)) {
                b[i]->world[3][0] = v[0];
                b[i]->world[3][1] = v[1];
                b[i]->world[3][2] = v[2];
            }
            v[0] = D_00239E9C * d[0];
            v[1] = D_00239E9C * d[1];
            v[2] = D_00239E9C * d[2];
            flmatCopy(b[i + 2]->world[0], a[2]->world[0]);
            b[i + 2]->world[3][0] = v[0] + p[i + 2][0];
            b[i + 2]->world[3][1] = v[1] + p[i + 2][1];
            b[i + 2]->world[3][2] = v[2] + p[i + 2][2];
            if (Coll_SphereCapsule(b[i + 2]->world[3], &m1, v, 1.0f)) {
                b[i + 2]->world[3][0] = v[0];
                b[i + 2]->world[3][1] = v[1];
                b[i + 2]->world[3][2] = v[2];
            }
        }
    }
}
#endif
/* The three functions from here to the #endif are a draft, not yet rebuilt byte for byte (52 machine words differ);
   the game still uses the original code. */
#ifdef NON_MATCHING   /* 52 words: how the face form is carried into its switch, and the branches that follows */

/* Which kind of face list a character uses: by its type (0 a player character, 1 a computer character). When one
   game-wide setting is 1 (D_0023BB98) while the event-scene flag is off (D_0048BF88), only the characters whose
   value unkFAC is 0, 1, 3 or 4 get a player's face; the others none (0xFF).
   When it runs: from Char_UpdateFace below, once a frame for each character.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline u8 Char_FaceType(DrawObjFull *o) {
    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        switch (o->unkFAC) {
        case 0:
        case 1:
        case 3:
        case 4:
            return 0;
        }
        return 0xFF;
    }
    return o->type;
}

/* Which of a player character's face lists fits its look: 1 when it wears a computer character's model (npcModel),
   3 in its zombie form, else 0. When it runs: from Char_UpdateFace below, once a frame for each character.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline u8 Char_FaceForm(DrawObjFull *o) {
    if (o->npcModel != 0) {
        return 1;
    }
    return (o->form == 1) ? 3 : 0;
}

/* Moves a character's face for the frame: picks the face list that fits its look (character, costume, zombie form
   or worn model), moves Cindy's hanging bones where they apply, turns the eyes and joins the face bones (so the face
   moves with the head). The player sees the face and eyes move as the character looks about.
   When the game runs it: once a frame for each character in our room (Players_AfterUpdate and others).
   In: o, the character. Out: nothing. Hidden characters and those with no face list get nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_UpdateFace(DrawObjFull *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        switch (Char_FaceType(o)) {
        case 0:
            switch (Char_FaceForm(o)) {
            case 0:
                Char_UpdateHangingBones(o);
                n = D_0023ABA0[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                if (o->costume == 0) {
                    break;
                }
                return;
            case 1:
                n = D_006DB500[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                break;
            case 3:
                Char_UpdateHangingBones(o);
                n = D_0023ABA8[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                break;
            case 4:
                n = D_006DB5E0[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                break;
            }
            break;
        default:
            return;
        case 1:
            if (o->form == 1) {
                n = D_006DB5E0[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            } else {
                n = D_006DB500[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            }
            break;
        }
        Face_UpdateEyes(o, n);
        Face_LinkBones((u8 *)o->model + 0x820, D_006DB890[n], n);
    }
}
#endif

/* Moves a character for the frame: the step itself (Char_MoveCollSphere, which also bumps into others), the floor it
   ends on and the room's walls (Grid_ConstrainMove).
   When the game runs it: once a frame for every character (Characters_StepMoveAll); only for characters in the room
   the game shows, unless the event-scene flag (D_0048BF88) is on.
   In: o, the character. Out: nothing. lastMove keeps how far it moved this frame.
   The floor: on floor kind 3 (water) the character is kept 160 game units under the water's surface (waterY); on
   kind 2 at the floor's height. It moves there half way each frame, at once with flag 0x80. On water and on kind 2
   the character casts no shadow.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_StepMove(DrawObjFull *o) {
    MoveVec v;
    FlBone **b;
    f32 y;
    f32 d;
    f32 d2;
    f32 y2;

    if (o->active == 0) {
        return;
    }
    if (D_0048BF88[0] == 0 && o->room != gOptions.room) {
        return;
    }
    /* the step; unless walls are off for this frame (move flag 1), note how far it went */
    if (!(o->moveFlags & 1)) {
        *(MoveVec *)o->lastMove = *(MoveVec *)o->pos;
        if (o->status & 0x80) {
            o->collMask = 0x41FFFF;
        }
        Char_MoveCollSphere(o);
        o->lastMove[0] = o->pos[0] - o->lastMove[0];
        o->lastMove[1] = o->pos[1] - o->lastMove[1];
        o->lastMove[2] = o->pos[2] - o->lastMove[2];
    } else {
        Char_MoveCollSphere(o);
    }
    /* the floor, unless it keeps its floor this frame (move flag 2) */
    if (!(o->moveFlags & 2)) {
        if (o->motionKind != 0x14) {
            switch (o->floorKind) {
            case 1:
                break;
            case 3:
                y = o->pos[1];
                d = o->waterY - 160.0f - y;
                if (o->flags & 0x80) {
                    o->floorY = y + d;
                } else {
                    o->floorY = y + d / 2.0f;
                }
                break;
            case 2:
                y2 = o->pos[1];
                d2 = o->floorY - y2;
                if (o->flags & 0x80) {
                    o->floorY = y2 + d2;
                } else {
                    o->floorY = y2 + d2 / 2.0f;
                }
                break;
            }
            if (o->pushTime == 0 || (o->moveFlags & 0x4000)) {
                o->pos[1] = o->floorY;
            }
            o->floorId = RoomSound_FindAtPoint(o->pos); /* which floor it stands on, for its step sounds */
        } else {
            /* motion kind 0x14: the floor under bone 2 instead */
            b = (FlBone **)((Slot1468 *)o->model)->blockTable;
            Coll_GetFloorSubKind(b[2]->world[3], &o->floorSubKind, 0xFF);
            o->floorId = RoomSound_FindAtPoint(b[2]->world[3]);
        }
    }
    /* no shadow on water or floor kind 2 */
    switch (o->floorKind) {
    case 1:
        break;
    case 2:
        o->castsShadow = 0;
        break;
    case 3:
        o->castsShadow = 0;
        break;
    }
    if (!(o->moveFlags & 1) || ((o->moveFlags & 1) && (o->status & 0x4000))) {
        if (!(o->moveFlags & 2)) {
            Grid_ConstrainMove(o->pos, o->prevPos, v.v); /* the room's walls stop it */
            *(MoveVec *)o->pos = v;
        }
    }
}
#ifdef NON_MATCHING   /* 2 words: the length reads d[1] and d[2] through the saved element addresses */
/* Works out the step a frame that brings a character to a place over a number of frames. A place more than 500 game
   units away is jumped to at once (the step is then 0).
   When the game runs it: when a push starts (Char_SetUpPush).
   In: o; to, the place; step, filled with the step; frames. Out: the step.
   Name: worked out from what it does.
   Code note: a draft, not yet rebuilt byte for byte (2 machine words differ); the game uses the original machine
   code meanwhile.

   Games: Both games.
   Versions: Japanese. */
void Char_GetStepTo(Person *o, f32 *to, f32 *step, u32 frames) {
    f32 d[3];

    if (frames == 0) {
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = 0.0f;
        return;
    }
    d[0] = to[0] - o->pos[0];
    d[1] = to[1] - o->pos[1];
    d[2] = to[2] - o->pos[2];
    if (!(Math_SafeSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) <= 500.0f)) {
        o->pos[0] = to[0];
        o->pos[1] = to[1];
        o->pos[2] = to[2];
        d[0] = 0.0f;
        d[1] = 0.0f;
        d[2] = 0.0f;
    }
    d[0] /= (f32)frames;
    d[1] /= (f32)frames;
    d[2] /= (f32)frames;
    *(Vec3 *)step = *(Vec3 *)d;
}
#endif

/* Hands back the number it is given. Only Char_GetTurnStepTo uses it. Code note: match: (kept this way to rebuild the
   original exactly) the extra call gives the original's order of work; the game plays the same.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline s32 Identity_S16(s16 v) {
    return v;
}

/* Works out the turn a frame that brings a character to a heading over a number of frames (0 when frames is 0).
   When the game runs it: when a push starts (Char_SetUpPush), so the pushed character turns smoothly to its new
   heading. In: o; to, the heading; step, filled with the turn; frames. Out: the turn. Angles: 0x10000 is a full turn.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_GetTurnStepTo(Person *o, s16 *to, s16 *step, u32 frames) {
    if (frames == 0) {
        *step = 0;
        return;
    }
    *step = Angle_GetTurnStep(o->rot[1], Identity_S16(*to), frames);
}

/* Gets a push ready: the step and the turn a frame that bring the character to where the push ends and the heading it
   ends on (kept in the character as pushEnd and pushEndHeading) over pushTime frames. The player sees the character
   shoved smoothly to its new place.
   When the game runs it: when a character is pushed by another (Npc_StepBeingPushed, Char_StepNetPush).
   In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_SetUpPush(Person *o) {
    Char_GetStepTo(o, o->pushEnd, o->pushStep, o->pushTime);
    Char_GetTurnStepTo(o, &o->pushEndHeading, &o->pushTurn, o->pushTime);
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Ends a grab: the character is let go. It goes to action 1, step 0x60 (falling down, lying and getting up), at the
   given piece; status bits 0xA8 are cleared first and bits 0x18 (dying) set. A character that is out (status 0x800) or
   marked by hit flag 8 instead drops what it holds and goes to the "dying" action (action 4, step 0). Either way the
   other players' machines are told.
   When the game runs it: when an enemy lets go of a character (the held_by_... steps).
   In: o, the character; step, the piece to start at. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_PickEndAction(DrawObjFull *o, s32 step) {
    if ((o->status & 0x800) || (o->hitFlags & 8)) {
        o->status |= 0x40000800;
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        Char_DropHeldItems(o, 0); /* drop what it holds */
    } else {
        o->status &= ~0xA8;
        o->status |= 0x18;
        o->act[0] = 1;
        o->act[1] = 0x60;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
}

/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* Bleeding and poison for the frame. They never take a character's last point of health.

   What the player sees: a bleeding character loses 1 health every third of a second (10 frames at 30 a second) and the
   controller
   shakes every 4 seconds; a poisoned one loses 5 health a second, with a shake, but only while it plays one of the
   animations that show the poison (Char_PoisonGivesOffEffect), for 40 to 150 seconds (picked at random), then the
   poison wears off.
   When the game runs it: once a frame for each player character (Player_Step, Player_UpdateStatusEffects).
   In: o, the character. Status bit 1 is bleeding, bit 2 poison. Out: nothing.
   Frames: 30 a second; the counts are given in sixtieths and halved under gOptions.halfRate.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_UpdateBleedPoison(DrawObjFull *o) {
    u16 bleed = gOptions.halfRate ? 10 : 20;
    u16 hurt = gOptions.halfRate ? 30 : 60;
    s32 lo = gOptions.halfRate ? 1200 : 2400;
    s32 hi = gOptions.halfRate ? 4500 : 9000;
    u16 last = (gOptions.halfRate ? 1200 : 2400) + (u16)((random_number(1) & 0xFFFF) % (u16)(hi - lo));

    if (D_0048BF88[0] != 0) {
        return;
    }
    if (o->status & 0x400000) {
        return;
    }
    /* still alive: clear the dying bits (status 0x18) */
    if ((o->status & 0x18) && o->hp != 0) {
        o->status &= ~0x18;
    }
    /* bleeding: a shake every 4 seconds, 1 health every third of a second (10 frames at 30 a second) */
    if ((o->status & 1) && o->hp > 1) {
        if (gGameTimeS[0] % 4 == 0 && gGameTimeF[0] == 0) {
            Player_StartVibration(o, 6);
        }
        if (o->bleedTick > bleed) {
            o->bleedTick = bleed;
        }
        if (o->bleedTick != 0) {
            if (--o->bleedTick == 0) {
                Char_ChangeHealthIfOurs(o, 1, 0);
            }
        } else {
            o->bleedTick = bleed;
        }
    }
    /* poison: 5 health a second (only in some animations, Char_PoisonGivesOffEffect), until its time is up */
    if (o->status & 2) {
        if (o->poisonTime > last) {
            o->poisonTime = last;
        }
        if (o->poisonTime == 0) {
            return;
        }
        if (o->hp > 1) {
            if (o->poisonTick > hurt) {
                o->poisonTick = hurt;
            }
            if (o->poisonTick != 0) {
                if (--o->poisonTick == 0 && Char_PoisonGivesOffEffect(
                        o)) {
                    Char_ChangeHealthIfOurs(o, 5, 0);
                    if (o->hp == 0) {
                        o->hp = 1;
                    }
                    Player_StartVibration(o, 6);
                }
            } else {
                o->poisonTick = hurt;
            }
        }
        /* time up, or down to 1 health: the poison wears off */
        if (--o->poisonTime == 0 || o->hp < 2) {
            o->poisonTime = 0;
            o->poisonTick = 0;
            Char_Recover(o, 3);
        }
    }
}

/* match: opt_lifetimes off keeps the amount in a saved register across the calls, as the original does; the order
   of the declarations gives the original's order of loading the numbers. */
#pragma push
#pragma opt_lifetimes off
/* Raises our own player's virus gauge, the infection that turns a character into a zombie when it is full.

   What the player sees: the virus gauge on the status screen climbs; when it reaches the character's limit
   (gVirusMax) the character drops what it holds and, when flag 0x100 is set, dies (the play log notes event 0x24).
   When the game runs it: once a frame for this machine's own player character (Player_Step,
   Player_UpdateStatusEffects).
   In: o, the character. Out: 1 when the character died of it this frame, else 0. How fast: normally the gauge grows by
   the character's own amount (a table of one amount for each character) once a second. While status bit 0x10 is on it
   grows 60 times as fast, spread over every frame, and while Jim lies down (his special action, motion kind 0x41) 10
   times as fast; the virus meter shows meanwhile. A character in another's model grows at its own rate (a table of
   rates for the worn models). Three timers hold it back: flags 8, 0x10 and 0x20 start them (90, 180 and 30 seconds) and
   while one runs the gauge does not grow. Status bits 0x1E0 stop it and clear the timers.
   Frames: 30 a second (gOptions.halfRate set).
   Name: worked out from what it does.

   How the games differ: File 2 can switch it off (disabled_feature_query_zero 8), uses other status bits, its own
   rates (scenario 10 has slower ones), motion kind 0x46 (30 times), and the charm (item 0x1A4, ITEM_CHARM) slows
   the gauge by a quarter.

   Games: Both games.
   Versions: Japanese. */
s32 Player_UpdateVirus(DrawObjFull *o) {
    f32 cur = (f32)(u32)o->virus;
#ifdef VERSION_F2
    f32 hold1 = 1.0f;
    f32 hold2 = hold1;
    f32 hold3 = hold1;
    f32 add = (f32)D_00728520[o->character];
    u8 step = 60;
#else
    f32 hold1 = 100.0f;
#endif
    f32 rate = 0.0f;
#ifndef VERSION_F2
    f32 hold2 = hold1;
    u32 add = D_006E6C90[o->character];
    u8 step = 60;
    f32 hold3 = hold1;
#endif
    f32 t;
    u32 max;
#ifdef VERSION_F2
    u32 nv;
#endif

#ifdef VERSION_F2
    if (disabled_feature_query_zero(8) != 0) {
        return 0;
    }
#endif
    if (D_0048BF88[0] != 0) {
        return 0;
    }
    /* only this machine's own player character */
    if (o->type != 0) {
        return 0;
    }
    if (o->kind != gGamePlayerNo[0]) {
        return 0;
    }
#ifdef VERSION_F2
    if (o->status & 0x10000000) {
#else
    if (o->status & 0x400000) {
#endif
        return 0;
    }
#ifdef VERSION_F2
    if (o->status & 4) {
        if (gOptions.scenario == 10) {
            if (o->status & 8) {
                rate = 90.0f;
            } else if (o->character == 2 && o->motionKind == 0x41 && o->act[2] >= 3) {
                rate = 12.0f;
            } else {
                rate = 2.0f;
            }
        } else {
            if (o->status & 8) {
                rate = 120.0f;
            } else if (o->character == 2 && o->motionKind == 0x41 && o->act[2] >= 3) {
                rate = 20.0f;
            } else {
                rate = 60.0f;
            }
        }
    } else {
        if (o->status & 8) {
#else
    if (o->status & 0x10) {
#endif
        rate = 60.0f;
    }
    if (o->character == 2 && o->motionKind == 0x41 && o->act[2] >= 3) {
        rate = 10.0f;
    }
#ifdef VERSION_F2
    }
    if (o->motionKind == 0x46) {
        rate = 30.0f;
    }
#endif
    if (o->npcModel != 0) {
#ifdef VERSION_F2
        add *= D_00728480[o->virusRate & 7];
    }
    if (Char_FindItemSlot(o, 0x1A4) != 0) {
        add *= 0.75f;
#else
        rate *= D_006E6BF0[o->virusRate & 7];
#endif
    }
    /* a faster rate: grow every frame and show the meter; otherwise grow only on the first frame of each second */
    if (rate != 0.0f) {
#ifdef VERSION_F2
        if (disabled_feature_query_zero(0xAD) == 0) {
#endif
        if (is_locally_controlled_actor(o) == 1) {
            show_virus_meter();
        }
#ifdef VERSION_F2
        }
        add = add * rate / (f32)(gOptions.halfRate ? 30 : 60);
#else
        add = (f32)add * rate / (f32)(gOptions.halfRate ? 30 : 60);
#endif
        step = 2;
    } else if (gGameTimeF[0] != 0) {
        return 0;
    }
    if (o->status & 0x1E0) {
        o->virusHold1 = 0;
        o->virusHold2 = 0;
        o->virusHold3 = 0;
        return 0;
    }
#ifdef VERSION_F2
    if (o->status & 0x10) {
#else
    if (o->status & 0x400) {
#endif
        o->virusHold1 = 0;
        o->virusHold2 = 0;
        o->virusHold3 = 0;
    }
    if (o->flags & 0x80000) {
        o->flags &= ~0x80000;
        return 0;
    }
    /* the three hold timers: while one runs, nothing is added. They drop by step each frame (2 at 30 frames a second),
       so they count in sixtieths of a second: 5400 is 90 seconds */
    if (o->flags & 8) {
        o->flags &= ~8;
        o->virusHold1 = 5400;
    }
    if (o->virusHold1 != 0) {
        t = (f32)o->virusHold1 - (f32)step;
        hold1 = 0.0f;
        if (t <= hold1) {
            t = hold1;
        }
        o->virusHold1 = t;
    }
#ifdef VERSION_F2
    add *= hold1;
#else
    add = (f32)add * (hold1 / 100.0f);
#endif
    if (o->flags & 0x10) {
        o->flags &= ~0x10;
        o->virusHold2 = 10800;
    }
    if (o->virusHold2 != 0) {
        t = (f32)o->virusHold2 - (f32)step;
        hold2 = 0.0f;
        if (t <= hold2) {
            t = hold2;
        }
        o->virusHold2 = t;
    }
#ifdef VERSION_F2
    add *= hold2;
#else
    add = (f32)add * (hold2 / 100.0f);
#endif
    if (o->flags & 0x20) {
        o->flags &= ~0x20;
        o->virusHold3 = 1800;
    }
    if (o->virusHold3 != 0) {
        t = (f32)o->virusHold3 - (f32)step;
        hold3 = 0.0f;
        if (t <= hold3) {
            t = hold3;
        }
        o->virusHold3 = t;
    }
#ifdef VERSION_F2
    add *= hold3;
    cur += add;
#else
    add = (f32)add * (hold3 / 100.0f);
    cur += (f32)add;
#endif
    /* the gauge is full: drop what it holds, and with flag 0x100 the character dies */
    max = gVirusMax[o->character];
    if (!(100.0f * (cur / (f32)max) < D_00239DC8)) {
        cur = (f32)max;
    }
    if (!(cur < (f32)max)) {
        if (is_locally_controlled_actor(o) == 1 && !Menu_IsOptionsPageOpen()) {
            ItemMenu_CloseStatus();
        }
        Char_DropHeldAndSetFlag400(o);
        o->virus = gVirusMax[o->character];
        if (!(o->flags & 0x100)) {
            return 0;
        }
        o->hp = 0; /* no health left */
        if (is_locally_controlled_actor(o) == 1 && !(o->flags & 0x10000000)) {
            o->flags |= 0x10000000;
            Log_EventRecordWithValues(0x24, 0, 0);
        }
#ifdef VERSION_F2
        if (o->status & 8) {
            o->status &= ~8;
#else
        if (o->status & 0x18) {
            o->status &= ~0x18;
#endif
            switch (o->type) {
            case 0:
                /* a computer partner in another room lies down and is walked to the nearest place */
                if (o->isNpc && o->room != gOptions.room) {
#ifdef VERSION_F2
                    o->status |= 0xC0;
#else
                    o->status |= 0x60;
#endif
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
#ifdef VERSION_F2
                    func_7DC7A0(o);
#else
                    Partner_WalkToNearestPlace(o);
#endif
                } else {
#ifdef VERSION_F2
                    o->status |= 0x40;
#else
                    o->status |= 0x20;
#endif
                    if (is_session_offline() == 1) {
#ifdef VERSION_F2
                        o->status |= 0x10000;
#else
                        o->status |= 0x40000000;
#endif
                    }
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                }
                break;
            case 1:
#ifdef VERSION_F2
                o->status |= 0x80;
#else
                o->status |= 0x40;
#endif
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                break;
            }
        } else {
#ifdef VERSION_F2
            Player_CollapseOfVirus(o, 2);
#else
            Char_EnterDownOrDead(o, 2);
#endif
            if (o->type == 0 && o->isNpc && o->room != gOptions.room) {
#ifdef VERSION_F2
                func_7DC7A0(o);
#else
                Partner_WalkToNearestPlace(o);
#endif
            }
        }
        return 1;
    }
#ifdef VERSION_F2
    /* not full: store the new value; passing set points sends messages (Virus_SendThresholdMessages) */
    nv = cur;
    Virus_SendThresholdMessages(o, o->virus, nv);
    o->virus = nv;
#else
    add = cur;
    Virus_SendThresholdMessages(o, o->virus, add);
    o->virus = add;
#endif
    return 0;
}
#pragma pop

/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* A character takes an enemy's hit of a set kind: health damage, a rise in the virus gauge, and a chance of poison.
   The amounts come from the kind's row of a table of enemy hit kinds: a damage set and a virus set, each picked at
   random from eight
   for the difficulty, and the poison chance in percent. The hit never takes the last point of health here.
   When the game runs it: when a held or bitten character is hurt (Char_HeldByZombie, Char_BittenByPattern and the
   others).
   In: o, the character; kind, the hit's kind. Out: nothing. Only this machine's own player character is hurt here
   (with a controller shake and the virus meter shown); a computer character only on the machine that runs its room
   online.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_TakeHitByKind(DrawObjFull *o, u8 kind) {
    u16 dmg;
    u16 dmg2;
    f32 chance;

    /* only our own player character, or a computer character whose room this machine runs */
    switch (o->type) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return;
        }
        if (is_locally_controlled_actor(o) == 1) {
            Player_StartVibration(o, 3);
            show_virus_meter();
        }
        break;
    case 1:
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(gGame.playerNo)) {
            return;
        }
        break;
    }
    if (o->status & 0x400000) {
        return;
    }
    /* the damage, the virus and the poison chance, by the kind and the difficulty, one of eight at random */
    dmg = D_006F9BE0[D_006FB3E0[kind][0]][gGameDifficulty[0] & 3][random_number(1) & 7];
    dmg2 = D_006FA7E0[D_006FB3E0[kind][1]][gGameDifficulty[0] & 3][random_number(1) & 7];
    chance = D_006FB3E0[kind][2];
    if (Char_ChangeHealthIfOurs(o, dmg, 0)) { /* it would have died: keep 1 health */
        o->hp = 1;
    }
    adjust_virus_gauge_with_gates(o, dmg2, 0);
    if ((f32)(random_number(1) % 100) < chance) {
        set_status_bit_or_start_poison(o, 2);
    }
}

/* Decides whether a character's blow with an item is a critical hit: answers 2 (double damage) or 1. The chance is the
   weapon's own (from the weapons' table, in percent) plus the character's critChance, kept within 0 to 100; with flag
   0x800 it is sure. A weapon with no chance never crits. A critical hit by this machine's own character shakes the
   controller. The player sees an extra-strong blow now and then.
   When it runs: from File 1's hit sweeps (hit_sweeps_f1.c) as a close-range blow lands.
   In: o, the character; item, the item's row. Out: 2.0 or 1.0.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
f32 Char_GetCritFactor(DrawObjFull *o, u8 *item) {
    f32 c;

    if (item[0xD] >= 100) {
        c = 0.0f;
    } else {
        c = D_006E5948[item[0xD]].crit;
    }
    if (c == 0.0f) {
        return 1.0f;
    }
    c += o->critChance;
    if (!(c < 100.0f)) {
        c = 100.0f;
    }
    if (c < 0.0f) {
        c = 0.0f;
    }
    if (!(o->flags & 0x800)) {
        if (!((f32)((u16)random_number(1) % 100) < c)) {
            return 1.0f;
        }
    }
    if (is_locally_controlled_actor(o) == 1) {
        start_pad0_vibration(8);
    }
    return 2.0f;
}

/* A character is knocked down by a hit.
   What the player sees: with no health left it falls into the dying action (a computer character) or is let go to the
   floor (Char_PickEndAction), playing the fall animation 0x1043 when the hit came from in front
   or 0x1044 from behind. Otherwise it goes to the hurt action (action 3), step 0x11 (hit from in
   front) or 0x10 (from behind).
   When the game runs it: from the hurt steps and the grabs that knock a character down.
   In: o, the character. Out: nothing. The other players' machines are told. "In front": the hit's point (from the
   model) is less than a quarter turn from where the character faces.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_KnockDown(DrawObjFull *o) {
    s32 front = (u16)((s16)Geom_HeadingTo(o->pos, (f32 *)(FIELD((u8 *)o->model, u8 *, 0x874) + 0x30)) -
                      o->rot[1] + 0x4000) < 0x8000;

    /* no health left: down for good */
    if (o->hp == 0 && !(o->status & 0x80)) {
        if (o->type == 1) {
            Char_DropHeldItems(o, 0); /* drop what it holds */
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
        } else {
            Char_PickEndAction(o, 10);
        }
        switch (o->motion) {
        case 0x1043:
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        case 0x1044:
            Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
            break;
        default:
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            if (front) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
    } else {
        /* still alive: the hurt action, by the side the hit came from */
        o->act[0] = 3;
        o->act[1] = front ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
    }
    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
}

/* Moves on the character's timed items (Char_TickTimedItems: items that count down while held), except while this
   machine's own character has a menu page open (the map, for example; func_006AC490 asks), or while the character
   is in motion kind 0x15 (using an item); either one stops it. The player sees the timed items' counts run on.
   When the game runs it: once a frame for each player character. In: o. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Char_TickAuxiliary(DrawObjFull *o) {
    if ((is_locally_controlled_actor(o) != 1 || !func_006AC490()) && o->motionKind != 0x15) {
        Char_TickTimedItems(o);
    }
}

/* A character infected for good (its flag 0x1000): its virus gauge stays at 0, and once it is down (dying, status bits
   0x18; File 2 0x8) a timer of 6 minutes starts; when it runs out the character drops what it holds and goes to the
   "dying"
   action (action 4, step 0).
   When the game runs it: once a frame for each player character. In: o. Out: nothing. Frames: 10800 at 30 a second
   (6 minutes; 21600 sixtieths).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_UpdateDyingInfection(DrawObjFull *o) {
    if ((o->flags & 0x1000) && o->act[0] != 4) {
        o->virus = 0;
        if (o->status & VER(0x18, 0x8)) {
            if (o->turnTime != 0) {
                if (--o->turnTime == 0) {
                    o->status |= VER(0x40000000, 0x10000);
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                }
            } else {
                o->turnTime = gOptions.halfRate ? 10800 : 21600; /* 6 minutes */
            }
        }
    }
}

/* Answers 1 when the character is Jim (character 2) lying down in his special action (motion kind 0x41), else 0.
   Enemies check it when they pick or keep a target.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 Char2_IsInMotion41(DrawObjFull *o) {
    if (o->character != 2) {
        return 0;
    }
    return o->motionKind == 0x41;
}

/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* Mark's guard (character 1, his special action: motion kind 0x41 or animation 0x1049) blocks a hit from in front: the
   hit is marked blocked (hit flag 1) and its damage dropped. A hit of strength 2 gets through. The player sees Mark
   block the blow with his guard.
   When the game runs it: when a hit reaches a character (Char_TakePendingHit).
   In: o, the character. Out: nothing. The hitter: for a hit of hitter type 9 (a shot) the game takes Mark's partner
   (o->partner) as the one behind it; otherwise the one named in the hit record. The hit's direction: from the
   hitter to Mark, or the hitter's heading (turned by the hit's own turn, unk14C, in 256ths of a full turn) when
   either is set, or the hit's own direction with no hitter. "In front": that direction meets Mark's forward
   direction head on.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_GuardBlockFrontHit(DrawObjFull *o) {
    Vec3 dir = gGuardAheadDir;
    DrawObjFull *hitter;

    if (o->type == 0 && o->character == 1 && (o->motionKind == 0x41 || o->motion == 0x1049) &&
        o->hitStrength != 2) {
        /* Who hit it: by the hitter's type. match: (kept this way to rebuild the original exactly) a switch, not an
           if. */
        switch (o->hitterType) {
        case 9:
            hitter = o->partner;
            break;
        default:
            hitter = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
            break;
        }
        if (hitter == NULL) {
            dir = *(Vec3 *)o->hitDir;
        } else if (hitter->rot[1] == 0 && o->unk14C == 0) {
            dir.x = o->pos[0] - hitter->pos[0];
            dir.y = o->pos[1] - hitter->pos[1];
            dir.z = o->pos[2] - hitter->pos[2];
            flvecNormalize(&dir);
        } else {
            flvecRotY(&dir, D_00239D30 * (s32)(u16)(hitter->rot[1] + ((s16)o->unk14C << 8)) / 65536.0f);
        }
        /* the hit comes at his front: blocked */
        if (flvecInnerProduct(o->forward, &dir) < 0.0f) {
            o->hitFlags |= 1;
            if (o->damage > 0) {
                o->damage = 0;
            }
        }
    }
}

/* Starts a character using an item: action 1, step 0x2F (taking the item in hand), and shows others it is using an
   item (motion kind 0x17). The player sees the partner take the item out. Answers 1 when it cannot (the item is gone,
   or the character is busy), else 0.
   When the game runs it: when a computer partner uses an item (Partner_StepUseItem).
   In: o; item, the item's slot. Out: 0 started, 1 not.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_StartUseItem(DrawObjFull *o, u8 item) {
    if (gRoomItems[item].active == 0) {
        return 1;
    }
    if (Char_ItemActionBlocked(o, 1) != 0) {
        return 1;
    }
    o->useItem = item;
    o->motionKind = 0x17; /* what others see it doing: number 0x17 (not named yet) */
    o->act[0] = 1;
    o->act[1] = 0x2F;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    return 0;
}

#pragma push

#pragma optimization_level 4

/* Starts a character picking up an item: action 1, step 0x16, motion kind 9. It picks one of five heights (0 to 4) for
   the animation by how high the item lies against the character (four heights in a table set the limits between
   them), or height 2 when someone carries it. The player sees the partner bend low, reach or stretch up for the item.
   Answers 1 when it cannot (the item is gone, or the character is too busy), else 0.
   When the game runs it: when a computer partner picks up an item.
   In: o; item, the item's slot. Out: 0 started, 1 not.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_StartPickUp(DrawObjFull *o, u8 item) {
    u32 i;
    f32 h;

    if (gRoomItems[item].active == 0) {
        return 1;
    }
    if (Char_TooBusyToUseItem(o, item) != 0) {
        return 1;
    }
    o->motionKind = 9;
    o->act[0] = 1;
    o->act[1] = 0x16;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o); /* remember where it stands as this begins */
    o->pickUpItem = item;
    /* the height to reach for: 2 when someone carries it, else by how high it lies */
    if ((u16)gRoomItems[item].owner != 0) {
        o->pickUpHeight = 2;
    } else {
        h = gRoomItems[item].pos[1] +
            (f32)((D_006EF080[(s8)gRoomItems[item].unk2C].bottom + D_006EF080[(s8)gRoomItems[item].unk2C].top) / 2) -
            o->pos[1];
        for (i = 0; i < 4; i++) {
            if (h < D_006E76E0[i]) {
                break;
            }
        }
        o->pickUpHeight = i;
    }
    return 0;
}

#pragma pop

/* Runs a player character's lasting effects for the frame, in order: bleeding and poison, the virus gauge, timed
   items, the infection for good, and the held-still step. It first sets flag 0x100 (so a full virus gauge kills).
   When the game runs it: once a frame for each player character (Players_Update). In: o. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_UpdateStatusEffects(DrawObjFull *o) {
    o->flags |= 0x100;
    Char_UpdateBleedPoison(o);
    Player_UpdateVirus(o);
    Char_TickAuxiliary(o);
    Player_UpdateDyingInfection(o);
    Player_StepHeldStill(o);
}

/* Starts a character fading out (flag 0x8000): from see-through amount a (0 fully see-through to 255 solid, kept with
   the character's colour) over b frames (30 a second), by an equal step each frame. The player sees the character
   melt away.
   When the game runs it: when a character goes out through a door. In: o; a; b, the frames. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b) {
    u8 k = a;

    o->flags |= 0x8000;
    o->fadeColor = (k << 24) | 0xFFFFFF;
    o->fadeTime = b;
    o->fadeStep = (k / (u32)o->fadeTime) << 24;
}
/* Leans a character's body to fit a sloping floor, or to lie flat on it (Jim's lie-down and the like; action flag 1
   turns it on). Three floor heights around the character (straight ahead, and ahead 0x71C to either side of its
   heading: a 36th of a turn, 10 degrees) give the slope; the body's matrix (the numbers that place and turn it) is
   blended towards it by tilt, which runs from 0 to 1 by tiltStep each frame. It gives up, and tilt goes back to 0, on a
   step of more than 80 game units or a floor that is nearly level.
   When the game runs it: once a frame as each character's matrix is made (Char_UpdateMatrix).
   In: o. Out: 1 when it is not tilting, else 0. Players and computer characters start it themselves when status bit 8
   is on.
   Name: worked out from what it does.
   Code note: a first draft, not yet rebuilt byte for byte; the game uses the original machine code meanwhile.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* first draft: stack layout and the type branch */
s32 Char_TiltToGround(DrawObjFull *o) {
    f32 m2[16];
    f32 m[16];
    Vec3 up;
    Vec3 n;
    Vec3 a = D_006DEC28;
    Vec3 b = D_006DEC38;
    Vec3 c = D_006DEC48;
    Vec3 pc;
    Vec3 pb;
    Vec3 pa;
    u8 kind;

    if (o->type == 1 || o->type == 0) {
        if ((o->status & 8) && !(o->actionFlags & 1)) {
            o->actionFlags |= 1;
            o->tiltStep = kOneTenth;
        }
        if (!(o->actionFlags & 1)) {
            return 1;
        }
    } else if (!(o->actionFlags & 1)) {
        return 1;
    }
    o->tilt += o->tiltStep;
    if (o->tiltStep > 0.0f) {
        if (o->tilt > 1.0f) {
            o->tilt = 1.0f;
        }
    } else if (o->tilt < 0.0f) {
        o->tilt = 0.0f;
    }
    flvecRotY(&a.x, kTwoPi * (u16)o->rot[1] / 65536.0f);
    flvecRotY(&b.x, kTwoPi * (u16)(o->rot[1] - 0x71C) / 65536.0f);
    flvecRotY(&c.x, kTwoPi * (u16)(o->rot[1] + 0x71C) / 65536.0f);
    pa.x = a.x + o->pos[0];
    pa.y = a.y + o->pos[1];
    pa.z = a.z + o->pos[2];
    pb.x = b.x + o->pos[0];
    pb.y = b.y + o->pos[1];
    pb.z = b.z + o->pos[2];
    pc.x = c.x + o->pos[0];
    pc.y = c.y + o->pos[1];
    pc.z = c.z + o->pos[2];
    pa.y = Coll_GetFloorHeight(&pa.x, &kind, 0xFF);
    pb.y = Coll_GetFloorHeight(&pb.x, &kind, 0xFF);
    pc.y = Coll_GetFloorHeight(&pc.x, &kind, 0xFF);
    b.x = pb.x - pa.x;
    b.y = pb.y - pa.y;
    b.z = pb.z - pa.z;
    c.x = pc.x - pa.x;
    c.y = pc.y - pa.y;
    c.z = pc.z - pa.z;
    flvecOuterProduct(&n.x, &b.x, &c.x);
    if (flAbs(pa.y - pc.y) <= 80.0f && flAbs(pa.y - pb.y) <= 80.0f) {
        up = D_006DEC58;
        if (flvecInnerProduct(o->floorNormal, &up.x) <= Angle_Cos16(0x100)) {
            Mat_MakeBasisYAxisYZ(m, &n.x, (f32 *)&o->unkA8);
            flmatCopy(m2, o->mtx);
            m[14] = 0.0f;
            m[13] = 0.0f;
            m[12] = 0.0f;
            m2[14] = 0.0f;
            m2[13] = 0.0f;
            m2[12] = 0.0f;
            flmatBlend(o->mtx, m2, m, 1.0f - o->tilt, o->tilt);
            return 0;
        }
    }
    o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    o->tilt = 0.0f;
    return 0;
}
#endif

/* Swaps a character's walking step when it walks into or out of water (floor kind 3). Action 1's moving steps come in
   two sets of 16 (gWalkStepSets: [0] on ordinary floors, [1] in water); the character takes the same place in the
   other set. Walking into water with a step that has no such place starts the first one; a character that is hit
   (status 0x88) is put back where it was instead. Back on an ordinary floor, a water step is swapped back to the
   ordinary one the same way. The player sees the character change from walking to wading and back.
   When the game runs it: once a frame for each character in our room, after the update (Players_AfterUpdate).
   In: o. Out: nothing. Only in action 1, and not while it keeps its floor (move flag 2).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Char_RemapStep(DrawObjFull *o) {
    Vec3 p;
    u8 kind;
    u8 was;
    u8 i;

    if (!(o->moveFlags & 2) && o->act[0] == 1) {
        p = *(Vec3 *)o->pos;
        p.y += 50.0f;
        was = o->floorKind;
        Coll_GetFloorHeight(&p.x, &kind, 0xFF);
        switch (was) {
        case 2:
        case 0:
        case 1:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < 16; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20;
                break;
            case 3:
                if (o->status & 0x88) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->prevPos;
                    *(Rot4 *)&o->rot[0] = *(Rot4 *)o->prevRot;
                    break;
                }
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20;
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < 16; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20;
                break;
            case 3:
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->motionPassed |= 0x20;
                break;
            }
        }
    }
}

/* Eases a heading from one angle to another over n frames: slow at the start and the end (a Hermite curve, a smooth S
   shape), t frames into the move. With n 0 it goes straight to the end.
   When the game runs it: in steps that turn a character smoothly to a spot (aiming, door and walk-to-spot steps).
   In: h, filled with the heading; from, to, the two angles; t, frames so far; n, frames in all. Out: the heading in h.
   Angles: 0x10000 is a full turn.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n) {
    f32 r;

    if (n == 0.0f) {
        r = 1.0f;
    } else {
        r = t / n;
    }
    r = plFCVFcurveInterpolateHermite(r, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    {
        f32 d = (s16)(*to - *from);

        *h = *from + (s16)(d * r);
    }
}

/* Answers 1 when a character is out of the game (not active, or one of the status bits 0x5E0 on: 0x20 dead, 0x40, 0x80,
   0x100 and 0x400 not known yet; File 2 0x1F0), else 0. Its second number, a, is a switch: any value but 0 makes it
   always answer 0. Enemies use it to drop or skip a target, so the player sees a monster give up on a dead character.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a) {
    u8 r;

    if (a != 0) {
        return 0;
    }
    r = (p->status & VER(0x5E0, 0x1F0)) != 0;
    if (p->active == 0) {
        r = 1;
    }
    return r;
}


/* Remembers where a character stands and faces as an action step begins (startPos, startHeading). Almost every step
   calls it when it starts the next one.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_SaveStart(DrawObjFull *o) {
    *(Vec3 *)o->startPos = *(Vec3 *)o->pos;
    o->startHeading = o->rot[1];
}

/* Clears the remembered start place and heading (as Char_SaveStart keeps them) to 0. When it runs: as a standing,
   walking or backing-away step starts (Char_StepStand, the backing-away step, File 2's wading steps and others). The
   player sees nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_ClearStart(DrawObjFull *o) {
    FIELD(o, s32, VER(0xD94, 0xD98)) = 0;
    FIELD(o, s32, VER(0xD98, 0xD9C)) = 0;
    FIELD(o, s32, VER(0xD9C, 0xDA0)) = 0;
    o->startHeading = 0;
}

/* Takes a pending "change your animation" request from outside a step (the character's flag 4, set when something else
   gives it a new animation): it clears the request and the animation, then answers 1 (or 2 when its flag 0x80 is also
   set); 0 when there is none, or when the step is already finished (its piece is 0xFF). Steps call it first each
   frame, to start again or stand.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_TakeMotionChange(DrawObjFull *o) {
    if (o->flags & 4) {
        o->flags &= ~4;
        o->motion = 0;
        if (o->act[2] == 0xFF) {
            return 0;
        }
        return (o->flags & 0x80) ? 2 : 1;
    }
    return 0;
}

/* Finds the floor under a character (from 50 game units above its feet) and keeps its floor height. In water (floor
   kind 3) it casts no shadow and its floor is the water's surface (or, when it is not marked as in water, 160 game
   units above the character's own feet). In
   File 1 a character hit (status 0x88) while in water goes back to where it was last frame.
   When the game runs it: once a frame for each player character (Player_Step, Player_StepReduced).
   In: o. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 clears inWater on floor kinds 0 and 1 and does not put a hit character back.

   Games: Both games.
   Versions: Japanese. */
void Char_UpdateFloor(DrawObjFull *o) {
#ifdef VERSION_F2
    Vec3 probe;
    f32 *probeY = &probe.y;
#else
    Vec3 p;
#endif

#ifdef VERSION_F2
    probe = *(Vec3 *)o->pos;
    *probeY += 50.0f;
    Char_FindFloor(&o->actor, &probe.x, 0xFF);
#else
    p = *(Vec3 *)o->pos;
    p.y += 50.0f;
    Char_FindFloor(&o->actor, &p.x, 0xFF);
#endif
    switch (o->floorKind) {
    case 3:
        o->floorKind = 3;
        o->castsShadow = 0;
        if (o->inWater != 0) {
            o->floorY = o->waterY;
        } else {
            o->floorY = 160.0f + o->pos[1];
        }
        break;
#ifdef VERSION_F2
    case 0:
    case 1:
        o->inWater = 0;
#endif
    default:
#ifdef VERSION_F2
        if (o->floorY == *probeY) {
#else
        if (o->floorY == p.y) {
#endif
            o->floorY = o->pos[1];
        }
        break;
    }
#ifndef VERSION_F2
    if ((o->status & 0x88) && o->floorKind == 3) {
        *(Vec3 *)o->pos = *(Vec3 *)o->prevPos;
        *(Rot4 *)&o->rot[0] = *(Rot4 *)o->prevRot;
#endif
    }
#ifndef VERSION_F2
}
#endif

/* Looks for water (floor kind 0x81) under the character, from 1000 game units above it: inWater is 1 and waterY the
   water's height when there is some, else both 0.
   When the game runs it: once a frame for each player character (Player_Step). In: o. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_DetectWater(DrawObjFull *o) {
    f32 p[3];
    f32 *y;
    u8 kind;

    y = &p[1];
    *(Vec3 *)p = *(Vec3 *)o->pos;
    *y += 1000.0f;
    *y = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        o->waterY = *y;
        o->inWater = 1;
    } else {
        o->waterY = 0.0f;
        o->inWater = 0;
    }
}

/* Sets a player character's frame counter (unkD2C) back to 0. Player_CountFrameD2C adds one to it each frame, and
   enemies call this when this player hits them, so it counts the frames since the player last hit an enemy (what
   reads it is not known yet). The player sees nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Player_ClearFrameCounterD2C(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD2C = 0;
    }
}

/* Runs the function of the character's action (act[0]) from File 1's list of actions, once. When it runs: when a step
   hands over to a new action at once, in the same frame (the steps that wake on a button or end a held item's use,
   and others). The player sees the new action start without a frame's pause.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_RunAction(DrawObjFull *o) {
    D_006DEC90[o->act[0]](o);
}

/* Adds one to a player character's count of hits on enemies (kept in its field unkD30, up to 0xFFFF). Enemies call it
   when a player hits them. The player sees the count in the results' play record, as a good guess (what reads it is
   not checked).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Player_CountHit(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && *(u16 *)o->unkD30 < 0xFFFF) {
        (*(u16 *)o->unkD30)++;
    }
}

/* Adds one a frame to a player character's frame counter (unkD2C, the frames since it last hit an enemy; see
   Player_ClearFrameCounterD2C), unless the counter is stopped (-1).
   When the game runs it: once a frame (Player_Step).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Player_CountFrameD2C(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD2C != -1) {
        o->unkD2C++;
    }
}

/* As Player_CountFrameD2C, for a second frame counter (unkD28; what starts it again and what reads it are not known
   yet). When it runs: once a frame (Player_Step).
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Player_CountFrameD28(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}

/* Heals a character, by what: 1 full health; 2 stops bleeding; 3 stops poison; 4 and 9 all three; 5 stops bleeding and
   poison; 6 full health and no bleeding; 7 full health and no poison; 0 and 8 nothing. Then it tells the other
   players' machines (update kind 0xE).
   When the game runs it: when a healing item is used (Item_ApplyHealthEffects), when poison wears off, and others.
   In: o; what. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_Recover(DrawObjFull *o, s32 what) {
    switch ((u8)what) {
    case 0:
        break;
    case 1:
        o->hp = o->maxHp;
        break;
    case 2:
        o->status &= ~1;
        break;
    case 3:
        o->status &= ~2;
        break;
    case 4:
        o->hp = o->maxHp;
        o->status &= ~1;
        o->status &= ~2;
        break;
    case 5:
        o->status &= ~1;
        o->status &= ~2;
        break;
    case 6:
        o->hp = o->maxHp;
        o->status &= ~1;
        break;
    case 7:
        o->hp = o->maxHp;
        o->status &= ~2;
        break;
    case 8:
        break;
    case 9:
        o->hp = o->maxHp;
        o->status &= ~1;
        o->status &= ~2;
        break;
    }
    Char_SendUpdate(o, 0xE); /* (online) tell the other players' machines (update kind 0xE) */
}

/* A character with no health left, while moving about or using an item (actions 1 and 2), dies:
   - a computer character falls into the dying action at once;
   - a player character with none of status bits 0x1F0 set is let go to the floor (Char_PickEndAction), when its flag
     0x100 is on;
   - a player character with one of those bits set falls into the dying action (action 4, step 3, status bits 0x120):
     with bit 0x80 it first waits deathWait frames (and needs flag 0x100); with bit 0x10 (and not 0x80) nothing
     happens; otherwise at once.
   Nothing happens while the event-scene flag (D_0048BF88) is on or one game-wide setting (D_0023BB98) is 1.
   What the player sees: a character with no health collapses, dying.
   When the game runs it: once a frame for each player character (Player_Step). In: o. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 2 uses other status bits (0x1E8, 0x20, 0x8, 0x140).

   Games: Both games.
   Versions: Japanese. */
void Char_CheckDeath(DrawObjFull *o) {
    s32 f;

    if (D_0048BF88[0] == 0 && D_0023BB98 != 1 && o->hp == 0) {
        switch (o->act[0]) {
        case 1:
        case 2:
            f = o->status;
            if (!(f & VER(0x1F0, 0x1E8))) {
                if (o->type == 1) {
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                } else if (o->flags & 0x100) {
                    Char_PickEndAction(o, 0);
                }
            } else if (f & VER(0x80, 0x20)) {
                if (o->deathWait != 0) {
                    o->deathWait--;
                }
                if (o->deathWait == 0 && (o->flags & 0x100)) {
                    o->status |= VER(0x120, 0x140);
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                }
            } else if (!(f & VER(0x10, 0x8))) {
                o->status = f | VER(0x120, 0x140);
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 3;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            }
            break;
        }
    }
}

/* Looks dist game units ahead of a character (10 units above its feet) for something in the way: a wall, a door, a
   thing in the room (mask picks which kinds; 0 stands for a fixed set of kinds, 0xFFFF003E). Answers its kind, 0 for
   nothing; the point and the surface's direction are kept (probeHit, probeNormal).
   When the game runs it: when a character checks for an obstacle and when it is knocked back.
   In: o; mask; b, one more number passed on to the room's line test (Grid_ShortenSegment; what it picks is not known
   yet); dist. Out: the kind, or 0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist) {
    s32 kind;
    f32 p[3];

    if (mask == 0) {
        mask = 0xFFFF003E;
    }
    p[0] = o->pos[0] + dist * Angle_Sin16(o->rot[1]);
    p[2] = o->pos[2] + dist * Angle_Cos16(o->rot[1]);
    p[1] = 10.0f + o->pos[1];
    o->probeHitSomething = Grid_ShortenSegment(
            o->pos, p, o->probeHit, o->probeNormal, mask, b, &kind);
    if (o->probeHitSomething) {
#ifdef VERSION_F2
        return kind;
#else
        return (u16)kind;
#endif
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Finds a character by its type and number: 0 a player character (gPlayers), 1 a computer character (gNpcPool), 2 the
   enemy of enemy-set slot n. NULL for any other type.
   When it runs: whenever a step needs the character named in a record, such as whoever hit it or held it (the hurt,
   held and bitten steps and many others).
   In: type; n. Out: the character, or NULL.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void *Char_Get(u8 type, u8 n) {
    void *p = NULL;

    switch (type) {
    case 0:
        p = &gPlayers[n];
        break;
    case 1:
        p = &gNpcPool[n];
        break;
    case 2:
        p = &gEnemyPool[gEnemySets[n].obj];
        break;
    }
    return p;
}

/* Takes this frame's button mashing off a held character's count, for breaking free of a grab. It first asks
   ready_held_item_use whether a shot is wanted instead (it can set the double mark below). The count is kept in the
   character's struggle value: the presses still needed (it does not go below 0), plus one mark (its top bit) that
   makes each press count double. Answers what is left (0: free). The player sees the character break free sooner the
   faster the buttons are pressed.
   When the game runs it: once a frame while a character struggles in a grab (the struggle and grab steps).
   In: o, the character. Out: the count left.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s8 Player_ReduceMashCount(DrawObjFull *o) {
    s8 n;
    s32 k;

    ready_held_item_use(o);
    n = CDD(o) & 0x7F;
    k = (CDD(o) & 0x80) ? 2 : 1;
    n -= (s8)(Player_MashReductionThisFrame(o) * k);
    if (n <= 0) {
        n = 0;
    }
    CDD(o) = (CDD(o) & 0x80) | n;
    return CDD(o) & 0x7F;
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Sets off the room's trigger zones of a kind (Zone_Trigger) at a point by the character, by what: 0 where it stands
   (within 50 game units), 1 just ahead (46 units past its reach, a distance it keeps), 3 at its reach (within 60
   units); 2 asks the room object ahead (46 units) instead (dispatch_first_proxy_outside_polygon finds the first such
   object outside its outline). The player sees whatever the zone does (a door opens, a message shows).
   When the game runs it: when a character checks for a zone, the action button or an obstacle.
   In: o; what; kind, the zone kind. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind) {
    f32 p[3];

    switch (what) {
    case 0:
        p[0] = o->pos[0];
        p[1] = o->pos[1];
        p[2] = o->pos[2];
        Zone_Trigger(50.0f, p, o, kind);
        break;
    case 1:
        p[0] = o->pos[0] + (46.0f + o->unk1B4[0]) * Angle_Sin16(o->rot[1]);
        p[2] = o->pos[2] + (46.0f + o->unk1B4[0]) * Angle_Cos16(o->rot[1]);
        p[1] = o->pos[1];
        Zone_Trigger(50.0f, p, o, kind);
        break;
    case 2:
        p[0] = o->pos[0] + 46.0f * Angle_Sin16(o->rot[1]);
        p[2] = o->pos[2] + 46.0f * Angle_Cos16(o->rot[1]);
        p[1] = o->pos[1];
        dispatch_first_proxy_outside_polygon(p, o, o->unkCB0);
        break;
    case 3:
        p[0] = o->pos[0] + o->unk1B4[0] * Angle_Sin16(o->rot[1]);
        p[2] = o->pos[2] + o->unk1B4[0] * Angle_Cos16(o->rot[1]);
        p[1] = o->pos[1];
        Zone_Trigger(60.0f, p, o, kind);
        break;
    }
}
/* (Online) Moves another machine's player character smoothly to the place and heading it is to reach (pushEnd,
   pushEndHeading), by pushStep and pushTurn a frame for pushTime frames (set by Char_SetUpPush).
   When the game runs it: once a frame for each player character (Players_Update), only in an online session and not
   for this machine's own character.
   In: o. Out: 2 while the move lasts, 1 on its last frame, 0 when there is none. A character that cannot be moved now
   (its movement flag 0x4000 is set; Char_IsStandingStep decides) drops the move; one outside the standing and walking
   steps is put at the end at once. The player sees the other players' characters glide to where their machines say
   they are.
   Name: worked out from what it does.
   Code note: a draft, not yet rebuilt byte for byte: the same work, but the compiler lays it out a little
   differently; the game uses the original machine code meanwhile.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING
s32 Char_StepNetPush(DrawObjFull *o) {
    f32 *vy;
    f32 *vz;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    if (is_session_offline() == 1) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind == gGamePlayerNo[0]) {
        return 0;
    }
    if (!(o->moveFlags & 0x4000)) {
        if (Char_IsStandingStep(o)) {
            o->moveFlags &= ~0x4000;
        } else {
            o->moveFlags |= 0x4000;
        }
    }
    if (o->moveFlags & 0x4000) {
        o->pushTime = 0;
        o->pushStep[0] = 0.0f;
        o->pushStep[1] = 0.0f;
        o->pushStep[2] = 0.0f;
        o->pushTurn = 0;
        return 0;
    }
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        default:
            if (o->pushTime != 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
                o->rot[1] = o->pushEndHeading;
                o->pushTime = 0;
                o->pushStep[0] = 0.0f;
                o->pushStep[1] = 0.0f;
                o->pushStep[2] = 0.0f;
                o->pushTurn = 0;
            }
            return 0;
        case 0:
        case 1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            Char_SetUpPush(&o->person);
            vy = &o->pushStep[1];
            vz = &o->pushStep[2];
            o->pos[0] += o->pushStep[0];
            o->pos[1] += *vy;
            o->pos[2] += *vz;
            o->rot[1] += o->pushTurn;
            Char_ChoosePushStep(o);
            if (o->pushTime == 0) {
                return 0;
            }
            if (--o->pushTime != 0) {
                o->moveFlags |= 1; /* for this frame: walls do not stop it */
                return 2;
            }
            *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
            o->rot[1] = o->pushEndHeading;
            if (o->pushTime == 0) {
                o->pushStep[0] = 0.0f;
                *vy = 0.0f;
                *vz = 0.0f;
                o->pushTurn = 0;
            }
            return 1;
        }
    default:
        if (o->pushTime != 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
            o->rot[1] = o->pushEndHeading;
            o->pushTime = 0;
            o->pushStep[0] = 0.0f;
            o->pushStep[1] = 0.0f;
            o->pushStep[2] = 0.0f;
            o->pushTurn = 0;
        }
        return 0;
    }
}
#endif
/* Puts the item in a character's hand: it takes the hand bone's matrix (its place and turn), then is turned and moved
   by the weapon table's angles and offset for the character's motion set, scaled to the character's size. Bone 15 is
   the left hand: the offset and turn are mirrored. A weapon held the 0xC way (gWeapons' hold) while motionKind is
   0x80 sits instead at its own part 5 (steps 0 and 7) or at a fixed turn and offset (six fixed numbers in the game's
   data).
   Runs once a frame for every player and computer character, when their skeletons are posed (Players_PoseSkeletons,
   Npcs_PoseSkeletons); you see the gun or item in the hand. In: o; item, the room item slot (0: none); bone, the
   bone's number. Out: nothing.
   Name: worked out from what it does. Angles: 0x10000 is a full turn (D_00239D30, a number in the game's data, is two
   pi, the full turn in the maths functions' own measure).
   Code note: a draft, close but not yet rebuilt byte for byte (two pieces of work come out in another order); the
   game uses the original machine code meanwhile.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* close: the item slot's address operand order; the three angles' evaluation order */
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone) {
    f32 m[16];
    f32 p[3];
    ItemObj *it;
    u8 **b;
    WeaponInfo *e;
    u16 *r;
    f32 *py;
    f32 *pz;

    if (item == 0) {
        return;
    }
    it = gRoomItems[item].obj;
    if (it == NULL) {
        return;
    }
    if (o->model == NULL) {
        return;
    }
    /* The bone's matrix (the model's bone list starts at byte 0x820); no bone, nothing to place. */
    b = (u8 **)((u8 *)o->model + bone * 4 + 0x820);
    if (*b == NULL) {
        return;
    }
    flmatInit(m);
    *(Mat44 *)it->mat = *(Mat44 *)*b;
    flvecNormalize(&it->mat[0]);
    flvecNormalize(&it->mat[4]);
    flvecNormalize(&it->mat[8]);
    /* The weapon's row: its turn and offset for this motion set, scaled to the character. */
    e = &gWeapons[Item_GetWeaponKind(item)];
    if (e == NULL) {
        return;
    }
    py = &p[1];
    pz = &p[2];
    r = e->rot[(u8)o->motionGroup];
    *(Vec3 *)p = *(Vec3 *)e->ofs[(u8)o->motionGroup];
    p[0] *= o->scale[0];
    *py *= o->scale[1];
    *pz *= o->scale[2];
    if (bone == 15) {
        p[0] *= -1.0f;
    }
    /* motionKind 0x80 (not named yet) with a weapon held the 0xC way: its own part 5 in steps 0 and 7, else the fixed
       turn and offset. */
    if (o->motionKind == 0x80) {
        switch (o->act[1]) {
        case 0:
        case 7:
            if (gWeapons[(u16)o->weaponKind].hold == 0xC) {
                flmatMul(it->mat, it->parts[5].m[0], it->mat);
                flmatGetTrans(it->pos, it->mat);
                return;
            }
            break;
        default:
            if (gWeapons[(u16)o->weaponKind].hold == 0xC) {
                flmatSetXYZ33(m, D_00239D84, D_00239D88, D_00239D8C);
                m[12] = D_00239D90;
                m[13] = D_00239D94;
                m[14] = D_00239D98;
                if (bone == 15) {
                    m[0] *= -1.0f;
                    m[4] *= -1.0f;
                    m[8] *= -1.0f;
                }
                flmatMul(it->mat, m, it->mat);
                flmatGetTrans(it->pos, it->mat);
                return;
            }
            break;
        }
    }
    /* The usual way: the row's three angles and the offset. */
    flmatSetXYZ33(m, D_00239D30 * (s32)r[0] / 65536.0f, D_00239D30 * (s32)r[1] / 65536.0f,
                  D_00239D30 * (s32)r[2] / 65536.0f);
    m[12] = p[0];
    m[13] = *py;
    m[14] = *pz;
    if (bone == 15) {
        m[0] *= -1.0f;
        m[4] *= -1.0f;
        m[8] *= -1.0f;
    }
    flmatMul(it->mat, m, it->mat);
    flmatGetTrans(it->pos, it->mat);
}
#endif

/* File 1's action 1 (the character's normal moving about): runs the control check of its step (gActionOneStepChecks,
   by act[1]), which may start a new action from what the player presses; not while a change of animation is waiting
   (flag 4).
   When the game runs it: once a frame in action 1 (row 1 of File 1's list of actions). In: o. Out: nothing.
   What the player sees: what the character does next follows the buttons pressed.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Char_RunStep(DrawObjFull *o) {
    if (!(o->flags & 4)) {
        gActionOneStepChecks[o->act[1]](o);
    }
}

/* Starts a character's waiting reaction (reactionPending; which one is in reaction, a number into the game's list of
   reactions), unless one status bit says it may not (0x80; File 2 0x20; what the bit is for is not known yet). It
   first cancels what the character was doing and ends a walk as a pair (status bit 0x80000, "paired"). The player
   sees the character react: a cry, a look, a scripted move.
   When the game runs it: once a frame for each player character (Player_Step), and from scripts. In: o. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StartReaction(DrawObjFull *o) {
    if (o->reactionPending) {
        o->reactionPending = 0;
        if (!(o->status & VER(0x80, 0x20))) {
            Player_CancelForReaction(o);
            o->status &= ~VER(0x80000, 0x8000000);
            D_006DDA80[o->reaction](o);
        }
    }
}

/* What Player_SetStickButtons reads where the games differ: the status bit for the stick being used (WALK_ST_STICK),
   the status bit that lets a held back button turn instead (WALK_ST_FREE; what it is for is not known yet), the
   computer-partner flag (WALK_NPC) and the nearest-enemy search (WALK_NEAR). */
#ifdef VERSION_F2
#define WALK_ST_STICK 0x800000

#define WALK_ST_FREE 0x20

#define WALK_NPC(o) ((o)->prevCondition)

#define WALK_NEAR Char_FindEnemyInView

#else
#define WALK_ST_STICK 0x2000

#define WALK_ST_FREE 0x80

#define WALK_NPC(o) ((o)->isNpc)

#define WALK_NEAR Char_FindEnemyInView
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Turns the analogue stick into the direction buttons the steps read (ctrl.cur's low bits: CTRL_FORWARD 1, CTRL_BACK
   2, CTRL_LEFT 4, CTRL_RIGHT 8, and CTRL_RUN 0x10), so pushing the stick works like the direction buttons.
   Runs once a frame for each player character (Player_Step); you see the character walk the way the stick points.
   In: o, the character. Out: nothing (ctrl.cur, ctrl.pressed and ctrl.released are set again).

   Steps:
     1. During scripted reaction 0x2E (kept in the character's unkBD0), or while one game-wide value is set (D_0048C01D;
        the partners' goal choice also stops for it) and status bit 0x80, the controls are cleared.
     2. The stick barely pushed (how far it is pushed, rmag, under 0x10): the stick bit is cleared and nothing
        else is changed, except that with the status bit named WALK_ST_FREE above a held back button turns left or
        right instead.
     3. Some animations (motionKinds 0x1A, 0xB0, 0x80, 0x27, 0x31, and 0x41 for Mark) take the stick as forward, back,
        left or right by its own angle, a quarter turn each. (The code also lists the half-way directions, but its
        mask only gives quarter turns, so they are never chosen.)
     4. Otherwise the stick's angle is turned into a direction in the room (by the camera) and compared with the
        character's heading. Sector 0 (straight ahead; the widths of the sectors come from two small tables, one for
        motionKind 0x16) is forward; 1 and
        2 are forward with a turn; 3 and 4 (behind) are a turn round while walking, or backing away when an enemy is
        within 300 game units (320 in motionKind 2) and run is not held, or a quick turn (back with run) in
        motionKind 2 after a camera cut. Computer partners and WALK_ST_FREE always turn round.
     5. After a camera cut the stick keeps its old direction (keepDirection, cutStick) while it stays within 0x71C
        (about 10 degrees) of where it was.
   Name: worked out from what it does. Angles: 0x10000 is a full turn.

   How the games differ: File 2's copy (player_38_f2.c) also waits out a floor of kind 3, keeps the stick's heading
   turning with it across a camera cut, and leaves it alone in action 2, step 0x32.

   Games: File 1 only.
   Versions: Japanese. */
void Player_SetStickButtons(DrawObjFull *o) {
    s32 dir;
    u8 eight;
    u16 d;
    u16 sect;
    u8 hold;
    u8 walk;
    u16 i;
    s32 a;
    s32 r;

    dir = 0;
    hold = 1;
    walk = hold;
    eight = 0;
#ifdef VERSION_F2
    if (o->unkBD0 || D_0048C01D[0]) {
#else
    if (o->unkBD0 || ((o->status & 0x80) && D_0048C01D[0])) {
#endif
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    /* (walk is 1 already, so this changes nothing.) */
    if (is_locally_controlled_actor(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    /* Step 2: the stick barely pushed. */
    if (o->ctrl.rmag < 0x10) {
        o->keepDirection = 0;
#ifdef VERSION_F2
        o->cutStick = 0;
        o->status &= ~WALK_ST_STICK;
        if (o->floorKind != 3 && (o->status & WALK_ST_FREE) && (o->ctrl.cur & 2)) {
#else
        o->status &= ~WALK_ST_STICK;
        if ((o->status & WALK_ST_FREE) && (o->ctrl.cur & 2)) {
#endif
            dir &= ~2;
            r = o->ctrl.cur & 0xC;
            dir |= r ? r : 4;
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= dir;
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        return;
    }
    /* Step 3: animations that take the stick by its own angle; motionKinds 0x15 and 0x16 always walk. */
    o->status |= WALK_ST_STICK;
    switch (o->motionKind) {
#ifdef VERSION_F2
    case 0x1A:
    case 0xB0:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
    case 0x80:
        if (o->act[1] != 0x32) {
            eight = 1;
        }
        break;
#else
    case 0x1A:
    case 0xB0:
    case 0x80:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
#endif
    case 0x15:
        hold = 1;
        /* runs on into 0x16 */
    case 0x16:
        walk = 1;
        break;
    }
    if (o->character == 1 && o->motionKind == 0x41) {
        eight = 1;
    }
    if (eight) {
        switch ((o->ctrl.rangle + 0x2000) & 0xC000) {
        case 0:
            dir = 1;
            break;
        case 0x2000:
            dir = 5;
            break;
        case 0x4000:
            dir = 4;
            break;
        case 0x6000:
            dir = 6;
            break;
        case 0x8000:
            dir = 2;
            break;
        case 0xA000:
            dir = 10;
            break;
        case 0xC000:
            dir = 8;
            break;
        case 0xE000:
            dir = 9;
            break;
        }
        o->ctrl.cur &= ~0xF;
        o->ctrl.cur |= dir;
        if (o->unkBD0) {
            o->ctrl.cur = 0;
        }
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        return;
    }
    /* Step 5: on a camera cut, remember the stick so the character keeps walking the old way. */
    if (D_003AEF54[0] && !WALK_NPC(o)) {
#ifdef VERSION_F2
        if (o->keepDirection) {
            o->stickHeading += (s16)((o->ctrl.rangle & 0xFFF0) - (o->cutStick & 0xFFF0));
        }
#endif
        o->keepDirection = 1;
        o->cutStick = o->ctrl.rangle;
    }
    D_003AEF54[0] = 0;
    /* Step 4: the stick's direction in the room (the camera's heading plus the stick's angle), against the
       character's heading (d), and which sector it falls in. */
    a = (s16)((s16)Geom_HeadingTo(gCameraPos, gCameraTarget) & 0xFFF0);
    a = a + (s16)(o->ctrl.rangle & 0xFFF0);
    d = a - o->rot[1];
#ifdef VERSION_F2
    if (!(o->keepDirection && o->act[0] == 2 && o->act[1] == 0x32)) {
        o->stickHeading = a;
    }
#else
    o->stickHeading = a;
#endif
    for (i = 0; i < 5; i++) {
        if (o->motionKind == 0x16) {
            if (d >= D_006DEC10[i][0] || d <= D_006DEC10[i][1]) {
                sect = i;
                break;
            }
        } else {
            if (d >= D_006DEBF0[i][0] || d <= D_006DEBF0[i][1]) {
                sect = i;
                break;
            }
        }
    }
    /* Still near the stick's angle at the cut: keep walking the old way (motionKind 2: sector 4). */
    if (o->keepDirection) {
        if ((u16)(o->cutStick - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->motionKind == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    /* The buttons for the sector: forward, forward with a turn to the stick's side, or (behind) as step 4 says. */
    switch (sect) {
    case 0:
        dir |= 1;
        break;
    case 1:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 2:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 3:
    case 4:
        if (WALK_NPC(o)) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
#ifdef VERSION_F2
        if ((o->status & WALK_ST_FREE) && o->floorKind != 3) {
#else
        if (o->status & WALK_ST_FREE) {
#endif
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if (o->keepDirection) {
            hold = 1;
        }
        r = (s32)WALK_NEAR(o, 0, -0x8000, 0, o->motionKind == 2 ? 320.0f : 300.0f);
        if (r && !(o->ctrl.cur & 0x10)) {
            walk = 1;
            hold = 0;
        }
        if (o->motionKind == 2 && o->keepDirection && ((o->ctrl.pressed & 0x10) || !r)) {
            walk = 0;
            hold = 1;
        }
        if (hold && walk) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
        } else {
            dir |= 2;
        }
        if (!walk) {
            dir |= 0x10;
            o->ctrl.prev[0] &= ~0x10;
        }
        break;
    }
    /* Put the direction buttons in, and work out again which were pressed or let go this frame. */
    o->ctrl.cur &= ~0xF;
    o->ctrl.cur |= dir;
    if (o->unkBD0) {
        o->ctrl.cur = 0;
    }
    o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
    o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
}

/* Says whether a player's change of step is a small one that needs no whole-state message: 1 when its new step is
   one of action 1's ways of moving about (turning, walking, running, backing away, steps 0x31, 0x32 and 0xC to 0xE, the
   shouldered pair 0x98 to 0xA0, the held-up partner 0xA3 to 0xAB, step sets 1 and 2, the wall steps 0x81 to 0x83 and
   0xCD, 0xD0, 0xD1), or one of action 2's aiming steps 0, 1, 5, 6, 7 and 10, or action 2's step 2 with an empty
   weapon (no rounds in the hand item). From aiming step 5 or 6 into step 9, and from step 1, 5 or 6 into step 2 with
   an empty weapon, also counts. 0 otherwise.
   Runs once a frame for each player character whose action or step has just changed (Player_Step); a 0 sends the
   new step to the other machines. In: o, the character; act and step, the ones it had before. Out: 1 or 0.
   Name: worked out from what it does.

   How the games differ: File 2 leaves out action 1's steps 0xC to 0xE and 0x32, and takes action 2's step 0x32
   instead of 7.

   Games: Both games.
   Versions: Japanese. */
s32 Char_IsActionFree(DrawObjFull *o, u8 act, u8 step) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x31:
        case 0x9:
        case 0xA:
        case 0xB:
#ifdef VERSION_F1 /* not in File 2 */
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x32:
#endif
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    case 2:
        if (act == 2) {
            switch (step) {
            case 1:
                switch (o->act[1]) {
                case 2:
                    if (gRoomItemCount[o->handItem][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            case 5:
            case 6:
                switch (o->act[1]) {
                case 9:
                    return 1;
                case 2:
                    if (gRoomItemCount[o->handItem][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            }
        }
        switch (o->act[1]) {
        case 2:
            if (gRoomItemCount[o->handItem][0] == 0) {
                return 1;
            }
            break;
        case 0:
        case 1:
#ifdef VERSION_F1
        case 7:
#endif
        case 5:
        case 6:
        case 10:
#ifdef VERSION_F2 /* File 2 lets 0x32 through here instead of 7 */
        case 0x32:
#endif
            return 1;
        }
        break;
    }
    return 0;
}

/* Online: once a second (every 30 frames), while this machine's own player stands or moves about, tells the other
   machines where it is (Char_SendUpdate kind 2), so they keep it in the right place. Its own list of steps: standing
   0, turning, walking, running and backing away (1 to 0xE), the shouldered pair 0x99 to 0xA0, step 0x24, the step
   sets 1 and 2 (0x4A to 0x55, 0x74 to 0x7C) and the wall steps 0x81 to 0x83, 0xCD, 0xD0 and 0xD1; unlike
   Char_IsActionFree it leaves out 0x31, 0x32, 0x98 and the held-up partner's 0xA3 to 0xAB. Not while the event-scene
   flag (D_0048BF88) is set. The player sees nothing; the others see our character where it really is.
   Runs once a frame for each player character (Player_Step). In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 uses Char_PeriodicSync instead.

   Games: File 1 only.
   Versions: Japanese. */
void send_own_actor_message_every_30_ticks(DrawObjFull *o) {
    if (D_0048BF88[0] == 0 && gGameTimeF[0] % 30 == 0 && o->kind == gGamePlayerNo[0]) {
        switch (o->act[0]) {
        case 1:
            switch (o->act[1]) {
            case 0:
            case 1:
            case 0x2:
            case 0x3:
            case 0x4:
            case 0x5:
            case 0x6:
            case 0x7:
            case 0x8:
            case 0x9:
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
            case 0xE:
            case 0x99:
            case 0x9A:
            case 0x9B:
            case 0x9C:
            case 0x9D:
            case 0x9E:
            case 0x9F:
            case 0xA0:
            case 0x24:
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77:
            case 0x78:
            case 0x79:
            case 0x7A:
            case 0x7B:
            case 0x7C:
            case 0x4A:
            case 0x4B:
            case 0x4C:
            case 0x4D:
            case 0x4E:
            case 0x4F:
            case 0x50:
            case 0x51:
            case 0x52:
            case 0x53:
            case 0x54:
            case 0x55:
            case 0xCD:
            case 0xD0:
            case 0xD1:
            case 0x81:
            case 0x82:
            case 0x83:
                Char_SendUpdate(o, 2); /* (online) tell the other players' machines (update kind 2) */
                break;
            }
            break;
        }
    }
}

/* A player character's whole frame: everything that happens to it once a frame, in order.
   Runs once a frame for each player character (Players_RoomStart, reset_player_frame_and_step and others call it);
   you see the character move, get hurt, bleed and act. In: o, the character. Out: nothing.

   Steps:
     1. Water and floor under it; last frame's place and turn kept; its two frame counts moved on.
     2. For characters this machine runs (computer characters always; players unless the event-scene flag D_0048BF88
        is set or, online, it is another machine's player): func_005C41A0 (not decompiled yet), bleeding and poison,
        death, the hit taken this frame, the virus, timed items, the dying infection.
     3. For players: a waiting reaction, the stick into buttons, a request to walk as a pair (one holding up the
        other), then the control check of its action (from File 1's list of actions; while this machine's player has
        the map open, only the zone checks).
     4. When its action or step changed (or the step ended, piece 0xFF): a hurt, dead or held action sends a hit
        message (kind 5); any other change that is not a small one (Char_IsActionFree) sends the whole state (kind
        1). Then the every-30-frames place message.
     5. Status bit 0x800000 (File 2 0x2000) and flags 0x10100 are cleared; the action's step runs (online, only in
        our room or while the event-scene flag is set); flag 0x400 cleared (and 0x100 during scripted reaction 0x2E).
     6. Breathing; with status bit 0x80 (File 2 0x20), the head's height mode 3.
   Name: worked out from what it does.

   How the games differ: File 2 calls its own helpers (func_005C8A00, not decompiled yet, and Char_PeriodicSync), and
   a request to walk as a pair that was taken sends the character to its zone checks instead of its control check.

   Games: Both games.
   Versions: Japanese. */
void Player_Step(DrawObjFull *o) {
    /* Step 1. */
    Char_DetectWater(o);
    Char_UpdateFloor(o);
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(Rot4 *)o->prevRot = *(Rot4 *)&o->rot[0];
    Player_CountFrameD2C(o);
    Player_CountFrameD28(o);
    if (o->type != 0 || (D_0048BF88[0] == 0 && (is_session_submode_1_or_2() != 1 || o->kind == gGamePlayerNo[0]))) {
        /* Step 2: keep the action and step it starts the frame with. */
        D_0023BF14 = o->act[0];
        D_0023BF10 = o->act[1];
#ifdef VERSION_F2
        func_005C8A00(o);
#else
        func_005C41A0(o);
#endif
        Char_UpdateBleedPoison(o);
        Char_CheckDeath(o);
        Char_TakePendingHit(o);
        Player_UpdateVirus(o);
        Char_TickAuxiliary(o);
        Player_UpdateDyingInfection(o);
        /* Step 3. */
        if (o->type == 0) {
            Char_StartReaction(o);
            Player_SetStickButtons(o);
#ifdef VERSION_F2
            if (Char_HandleJointRequest(o)) {
                Char_CheckZonesAndIdle(o);
            } else
#else
            Char_HandleJointRequest(o);
#endif
            if (is_locally_controlled_actor(o) == 1) {
                if (D_0048BF7E[0] == 0) {
                    D_006DEC90[o->act[0]](o);
                } else {
                    Char_CheckZonesAndIdle(o);
                }
            } else {
                D_006DEC90[o->act[0]](o);
            }
            /* Step 4. */
            if (o->act[0] != D_0023BF14 || o->act[1] != D_0023BF10 || o->act[2] == 0xFF) {
                if (o->act[2] == 0xFF) {
                    Char_SaveStart(o); /* remember where it stands as this begins */
                }
                switch (o->act[0]) {
                case 3:
                case 4:
                case 5:
                    Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
                    break;
                default:
                    if (!Char_IsActionFree(o, D_0023BF14, D_0023BF10)) {
                        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    }
                    break;
                }
            }
#ifdef VERSION_F2
            Char_PeriodicSync(o);
#else
            send_own_actor_message_every_30_ticks(o);
#endif
        }
    }
    /* Step 5. */
    o->status &= ~VER(0x800000, 0x2000);
    o->flags &= ~0x10100;
    if (is_session_submode_1_or_2() == 1) {
        if (o->room == gOptions.room || D_0048BF88[0] != 0) {
            jtbl_006DECD0[o->act[0]](o);
        }
    } else {
        jtbl_006DECD0[o->act[0]](o);
    }
    o->flags &= ~0x400;
    if (o->unkBD0) {
        o->flags &= ~0x100;
    }
    /* Step 6. */
    Char_Breathe(o, 1.0f);
    if (o->status & VER(0x80, 0x20)) {
        set_head_node_height_by_mode(o, 3);
    }
}

/* A short frame for some computer characters: the floor under it, a request to walk as a pair (one character holding
   up the other on its shoulder), its own run (Char_StepComputerRun:
   death, a pending hit, its action), and breathing.
   Runs once a frame for the computer characters of some models (Npc0C_Update, Npc26_Update, NpcCB_Update and others
   in commands_f1.c, command_steps_f1.c and their File 2 copies). In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Player_StepReduced(DrawObjFull *o) {
    Char_UpdateFloor(o);
    Char_HandleJointRequest(o);
    Char_StepComputerRun(o);
    Char_Breathe(o, 1.0f);
}

/* The character's hit fields as Char_TakePendingHit reads them (actor_fields.h names): f115 contactFlags, f138
   damage, f13D hurtStep, f13F hitPending, f140 hitStrength, f143 hitFlags, f148 and f149 hitterType and
   hitterIndex, f14E the virus gauge change (staggerDamage in actor_fields.h), f150 one more kind byte of the hit (2
   for a fall into a pit, as a good guess), fC5E deathWait.
   Code note: match: (kept this way to rebuild the original exactly) HitView names the fields the function reads, so
   the compiler reaches them the way the original does. */
typedef struct {
    u8 pad115[0x115];
    u8 f115;
    u8 pad138[0x22];
    s32 f138;
    u8 pad13D[0x1];
    u8 f13D;
    u8 pad13F[0x1];
    u8 f13F;
    u8 f140;
    u8 pad143[0x2];
    u8 f143;
    u8 pad148[0x4];
    u8 f148;
    u8 f149;
    u8 pad14E[0x4];
    u16 f14E;
    u8 f150;
    u8 padC5E[0xC5E - 0x151];
    u16 fC5E;
} HitView;

/* NOT USED BY FILE 2: its own is in game/player/player_46_f2.c. */
/* Answers the hit a character took this frame (hitPending), so you see it flinch, fall or die.
   Runs once a frame for each character (Player_Step, and Char_StepComputerRun for computer characters). In: o, the
   character. Out: nothing.

   Steps:
     1. While a message plays, the hit is dropped. No hit: nothing.
     2. A player whose hit has kind byte 2 (f150 below) with hurt step 9 (a fall into a pit, as a good guess) dies at
        once (action 4) and tells the others.
     3. No answer while status bits 8 or 0x200000 are set, or for a computer character this machine does not run;
        and while the character is in a scripted reaction (unkBD0 not 0), a hit from a player character (hitter type
        0) is dropped.
     4. With status bit 0x80: the hit shortens deathWait (frames before a dying player falls) by a number of frames
        from a small table, by the hit's strength, and the hurt step starts (steps 0x10 and up become 1).
     5. Otherwise: a log entry when a player in status 0x80 hit it, poison or bleeding from the hit's flags 2 and 4,
        waiting door, joint and reaction requests dropped, the item menu closed, a pick-up (step 0x16), item use
        (0x24) or step 2, 0xB given up, the virus gauge change, the guard against a hit from the front.
     6. A strong hit (hurt step 0x80 and up) starts action 5 at that step less 0x80 (a hold), unless status bits
        0x800000 or 0xB8 or override_hit_reaction stop it. Any other hit shakes the controller, takes the damage,
        keeps 1 health point when the damage took it all but it had more than 1, and starts action 3 at the hurt
        step.
     7. Online, a computer character's hit is sent to the others.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the attacker tests are switches and the early
   returns are separate ifs.

   How the games differ: File 2's copy (player_46_f2.c) adds its own virus gauge change and effect bits.

   Games: File 1 only.
   Versions: Japanese. */
void Char_TakePendingHit(DrawObjFull *o) {
    HitView *h = (HitView *)o;
    s16 hp;
    s32 id;

    if (gGame.msgPlaying != 0) {
        h->f13F = 0;
        return;
    }
    if (h->f13F == 0) {
        return;
    }
    h->f13F = 0;
    h->f115 |= 1;
    if (o->type == 0 && h->f150 == 2 && h->f13D == 9) {
        o->status |= 0x40000800;
        o->hp = 0; /* no health left */
        o->status |= 0x20;
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        h->f115 |= 1;
        Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        return;
    }
    if (o->status & 0x200008) {
        return;
    }
    if (o->type == 1 && test_first_room_owner_by_session_mode(gGame.playerNo) == 0) {
        return;
    }
    if (o->unkBD0 != 0 && h->f148 == 0) {
        return;
    }
    if (o->status & 0x80) {
        if ((s16)h->fC5E - D_0023AE70[h->f140] <= 0) {
            h->fC5E = 1;
        } else {
            h->fC5E -= D_0023AE70[h->f140];
        }
        if (h->f13D >= 0x10) {
            h->f13D = 1;
        }
        o->act[0] = 3;
        o->act[1] = h->f13D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        h->f115 |= 1;
        return;
    }
    if (h->f148 == 0 && is_locally_controlled_actor(o) == 1 && (gPlayers[h->f149 & 3].status & 0x80)) {
        Log_EventRecordWithValues(0x25, gPlayers[h->f149].character, 0);
    }
    if ((h->f143 & 2) && !(o->status & 0x400000)) {
        set_status_bit_or_start_poison(o, 1);
    }
    if ((h->f143 & 4) && !(o->status & 0x400000)) {
        set_status_bit_or_start_poison(o, 2);
    }
    o->unkC64 = 0;
    o->doorPending = 0;
    o->reactionPending = 0;
    if (is_locally_controlled_actor(o) == 1) {
        ItemMenu_CloseStatus();
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x16) {
        if (o->type == 0) {
            id = o->kind + 1;
        } else {
            id = o->npcModel + 5;
        }
        {
            u16 cur = gRoomItems[o->pickUpItem].owner;

            if (cur != id) {
                clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            }
        }
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x24) {
        clear_answer_and_send_item_message(o, 1, o->useItem);
        Item_RemoveFromRoomForActor(o, 0, o->useItem);
    }
    if (o->type == 0 && o->act[0] == 2 && o->act[1] == 0xB) {
        o->status |= 0x80000000;
        Player_PutAwayHandItem(o);
    }
    clear_actor_ba0_bit_80000(o);
    clear_nonnull_class_zero_actor_d28_word(o);
    if (h->f14E != 0) {
        adjust_virus_gauge_with_gates(o, h->f14E, 0);
    }
    if (is_locally_controlled_actor(o) == 1) {
        show_virus_meter();
    }
    Char_GuardBlockFrontHit(o);
    if (is_locally_controlled_actor(o) == 1 && !(h->f143 & 1)) {
        D_00389694[0] = 1;
    }
    if (h->f13D >= 0x80) {
        if (o->status & 0x800000) {
            return;
        }
        if (o->status & 0xB8) {
            return;
        }
        if (override_hit_reaction(o) != 0) {
            return;
        }
        o->act[0] = 5;
        o->act[1] = (s8)h->f13D - 0x80;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        memset(&o->grabHeld, 0, 0x18);
    } else {
        hp = o->hp;
        if (h->f138 > 0) {
            Player_StartVibration(o, 3);
        }
        if (Char_ChangeHealthIfOurs(o, h->f138, 0) != 0) {
            o->hp = 0; /* no health left */
            if (override_hit_reaction(o) != 0) {
                return;
            }
            if (hp > 1) {
                o->hp = 1;
            }
            o->act[0] = 3;
            o->act[1] = h->f13D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        } else {
            if (override_hit_reaction(o) != 0) {
                return;
            }
            o->act[0] = 3;
            o->act[1] = h->f13D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        }
    }
    h->f115 |= 1;
    if (is_session_submode_1_or_2() == 1 && o->type == 1) {
        o->status |= 0x10000000;
        Char_SendUpdate(o, 5); /* (online) tell the other players' machines (update kind 5) */
        o->status &= ~0x10000000;
    }
}

/* Runs the step of the character's action (act[0]) from File 1's list of actions: action 0 appears, action 1 runs its
   step's function, and so on (docs/VALUES.md, "Player actions"). The player sees the character do whatever its
   action and step say: stand, walk, aim, flinch, die.
   When the game runs it: once a frame for each character, and from the computer characters' own steps.
   In: o. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_RunSecondaryAction(DrawObjFull *o) {
    jtbl_006DECD0[o->act[0]](o);
}

/* Action 0: the character appears. It is shown, the action moves on to 1, its eye records are cleared
   (func_005E91A0), its flag 0x8000000 goes on, a player character's walking speed (unkBD0) is cleared, the session is
   told (online), and the step of action 1 runs at once. The player sees the character appear in the room.
   When the game runs it: on a character's first frame (action 0 of File 1's list of actions). In: o. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_ActAppear(DrawObjFull *o) {
    o->act[0]++;
    o->visible = 1; /* drawn */
    func_005E91A0(o);
    o->flags |= 0x8000000;
    if (o->type == 0) {
        o->unkBD0 = 0;
    }
    route_session_op_two_zero_args(o->kind);
    Char_RunKindStep(o);
}

/* Action 1: runs the function of the character's step (act[1]) from the list of action 1's steps (226 steps;
   docs/VALUES.md lists them). It first clears status bit 0x200 (File 2 0x400; it holds for one frame, and what sets
   it is not known yet). The player sees the character stand, walk, run or do the step's move.
   When the game runs it: once a frame in action 1. In: o. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_RunKindStep(DrawObjFull *o) {
    o->status &= ~VER(0x200, 0x400);
    jtbl_006DED10[o->act[1]](o);
}
/* How far the character turns this frame (0x10000 is a full turn). The amount comes from tables by the kind of
   movement (motionKind), its condition (fine, caution, danger; row 3 with status bits 8 or 0x10, row 0 with 0x20)
   and how heavy its weapon is: one table with the buttons, another with the stick (status bit 0x2000), one row of a
   third with status bit 0x80, and a fourth for motionKind 0x80. A value with bit 0x8000 picks a row of a
   per-character table instead. It is doubled at 30 frames a second and scaled by the animation's speed for some
   motionKinds. With the stick it then fits the turn still to make: never more than is left; 4 times as much when
   more than 0x6000 (three eighths of a turn) is left, twice as much when more than a quarter; doubled in the
   turning-while-moving steps (4, 5, 7, 8) while the main animation's frame is still under a set frame of the
   animation; when backing away (steps 9 to
   11) it turns to face away from the stick. No turn while an online move is under way (pushTime).
   Runs once a frame from the turning, walking, running and aiming steps (Char_StepTurn, Char_StepWalk,
   Char_StepRun, Char_StepAimTurnPos and others); you see how quickly the character turns. In: o, the character.
   Out: the turn this frame.
   Name: worked out from what it does.
   Code note: a draft, close but not yet rebuilt byte for byte; the game uses the original machine code meanwhile.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING /* close: delay slots in the action switch and the tail's returns */
s16 Char_GetTurnSpeed(DrawObjFull *o) {
    s16 sp;
    u8 cond;
    s16 t;
    f32 f;
    s16 d;
    s16 r;
    u8 w;

    cond = o->condition;
    if (o->pushTime != 0) {
        return 0;
    }
    if (o->status & 0x18) {
        cond = 3;
    }
    if (o->status & 0x20) {
        cond = 0;
    }
    /* Which row of the tables (t) and whether the animation's speed scales the turn (f). */
    switch (o->motionKind) {
    case 0xA:
    case 0:
        f = o->motionSpeed;
        t = 0;
        break;
    case 1:
        f = 1.0f;
        t = 1;
        break;
    case 2:
        f = 1.0f;
        t = 2;
        break;
    case 3:
        f = 1.0f;
        t = 3;
        break;
    case 4:
        f = 1.0f;
        t = 4;
        break;
    case 7:
    case 0x2D:
    case 0x2F:
    case 0x2E:
        f = 1.0f;
        t = 5;
        break;
    case 0x80:
        f = o->motionSpeed;
        t = 0;
        break;
    case 0x21:
        f = o->motionSpeed;
        t = 6;
        break;
    case 0x22:
        f = 1.0f;
        t = 7;
        break;
    case 0x23:
        f = 1.0f;
        t = 8;
        break;
    case 0x24:
        f = 1.0f;
        t = 9;
        break;
    default:
        t = 0;
        f = 1.0f;
        break;
    }
    /* The turn from the tables. */
    switch (o->motionKind) {
    default:
        w = D_006E5944[(u16)o->weaponKind].heavy;
        if (o->status & 0x2000) {
            sp = D_006E7690[t][cond * 10 + w];
        } else {
            sp = D_006E72E0[t][cond * 10 + w];
        }
        if (o->status & 0x80) {
            sp = D_006E76C0[t];
        }
        break;
    case 0x80:
        sp = D_006E7210[cond][D_006E5944[(u16)o->weaponKind].unk1];
        break;
    }
    /* Bit 0x8000: the value is a row of the per-character tables. */
    if (sp & 0x8000) {
        if (o->status & 0x2000) {
            sp = D_006E7630[sp & 0x7FFF][o->character];
        } else {
            sp = D_006E7280[sp & 0x7FFF][o->character];
        }
    }
    /* Twice as much at 30 frames a second; scaled by the animation's speed. */
    sp *= (s16)(gOptions.halfRate ? 2 : 1);
    if (!(f <= 0.0f)) {
        sp = sp * f;
    }
    /* With the buttons, or in motionKind 0x80, that is all. With the stick, fit the turn still to make. */
    if (!(o->status & 0x2000)) {
        return sp;
    }
    if (o->motionKind == 0x80) {
        return sp;
    }
    switch (o->act[1]) {
    case 4:
    case 5:
    case 7:
    case 8:
        if (o->unk1E4 < FIELD(o, f32, 0x1EC)) {
            sp *= 2;
        }
        break;
    }
    switch (o->act[1]) {
    case 9:
    case 10:
    case 11:
        if (flAbs(o->stickHeading - 0x8000 - o->rot[1]) <= sp) {
            sp = flAbs(o->stickHeading - 0x8000 - o->rot[1]);
        }
        return sp;
    }
    d = o->stickHeading - o->rot[1];
    if (d == -0x8000) {
        d = 0x7FFF;
    }
    r = flAbs(d);
    if (r < sp) {
        sp = r;
    } else if (r > 0x6000) {
        sp *= 4;
    } else if (r > 0x4000) {
        sp *= 2;
    }
    return sp;
}
#endif

/* Turns the character on the spot: step 1 turns one way (heading down), step 2 the other, by Char_GetTurnSpeed each
   frame, with the turning animation (0x2003, or 0x2004 when that is already playing); with the stick the animation
   just plays on.
   Runs every frame while the character is in action 1, step 1 or 2 (both games' step tables); the control checks
   (Char_ChooseActionTurningOnSpot) end it. You see the character turn where it stands. In: o, the character. Out:
   nothing.
   Name: worked out from what it does.

   Pieces (act[2]): 0 sets up (animation speed 1, or 1.2 with status bit 0x80, the one whose use is not known yet),
   runs on into 1; 1 starts or carries on the animation; 2 plays it; 0xFF (the control checks ended the turn) or an
   animation change asked for from outside: stand (blend 12 or 10 frames).

   How the games differ: File 2's status bits are 0x20 (for 0x80) and 0x800000 (the stick, for 0x2000).

   Games: Both games.
   Versions: Japanese. */
void Char_StepTurn(DrawObjFull *o) {
    s16 m;

    o->flags |= 0x100;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    if (o->act[1] == 1) {
        o->rot[1] -= Char_GetTurnSpeed(o);
    } else {
        o->rot[1] += Char_GetTurnSpeed(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->status & 8) {
            o->motionSpeed = 1.0f; /* animations play at normal speed */
        }
        if (o->status & VER(0x80, 0x20)) {
            o->motionSpeed = kOnePointTwo;
        }
        /* runs on into piece 1 */
    case 1:
        o->act[2]++; /* on to the next piece */
        if (!(o->status & VER(0x2000, 0x800000))) {
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(o);
            switch (o->motion) {
            case 0x2003:
                m = 0x2003;
                break;
            case 0x2004:
                m = 0x2004;
                break;
            default:
                m = 0x2003;
                break;
            }
            if (o->motion != m) {
                Char_StartMotion(o, m, Char_GetMotionLoopFrame(o, m, 0), 14.0f);
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            } else {
                Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            }
        } else {
            Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xFF:
    default:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 12.0f); /* the standing animation, blended in over 12 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* How far a point is from the character, in game units. When it runs: when a computer-run person walks to a point
   (the commands' walks in commands_f1.c, command_steps_f1.c and others), to see whether it has arrived.
   In: o; pos. Out: the distance.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
f32 Char_GetDistance(DrawObjFull *o, f32 *pos) {
    f32 d[3];

    d[0] = pos[0] - o->pos[0];
    d[1] = pos[1] - o->pos[1];
    d[2] = pos[2] - o->pos[2];
    return flvecCalcLength(d);
}

/* How far a point is from the character across the floor, its height left out, in game units. When it runs: when a
   computer-run person walks, backs away or runs to a point (Npc_WayWalkTo and the others), to see how far is left.
   In: o; pos. Out: the distance.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *pos) {
    Vec3 d;
    f32 *p = &d.x;

    p[0] = pos[0] - o->pos[0];
    p[1] = pos[1] - o->pos[1];
    p[2] = pos[2] - o->pos[2];
    d.y = 0.0f;
    return flvecCalcLength(p);
}

/* The character this one is linked to (a number it keeps, unkC66: Char_GetNetId's number of the other): a player
   character by number, or with bit 0x8000 a computer character by its model (Npc_FindInUseByModel); NULL for 0xFFFF,
   none. When it runs: whenever a pair acts together (walking with one holding up the other, a revive, a push), from
   those steps each frame.
   In: o. Out: the other character, or NULL.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
DrawObjFull *Char_GetLinked(DrawObjFull *o) {
    DrawObjFull *r = NULL;
    u16 h = o->unkC66;

    if (h == 0xFFFF) {
        return r;
    }
    switch ((s32)(h & 0x8000) >> 15) {
    case 0:
        r = &gPlayers[h & 0x7FFF];
        break;
    case 1:
        r = Npc_FindInUseByModel(h & 0x7FFF);
        break;
    }
    return r;
}

/* The number that names a character to the other players' machines: a player character's number, or a computer
   character's model with bit 0x8000. When it runs: when a pair is formed or ended, to tell the other machines who is
   paired with whom (Char_HandleJointRequest, Char_StartJointAction and others).
   In: o. Out: the number.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u16 Char_GetNetId(DrawObjFull *o) {
    switch (o->type) {
    case 0:
        return o->kind;
    case 1:
        return o->npcModel | 0x8000;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Answers 1 when the floor 30 game units ahead of the character (behind it when its animation moves it backwards) is
   of floor kind 1, a slope, else 0xFF. out gets the point looked at, 50 units up.
   When the game runs it: when a walk or run starts or goes on, and when a slope is sorted.
   In: o; out. Out: 1 or 0xFF.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out) {
    u8 kind;
    u8 r = 0xFF;

    out[0] = 0.0f;
    out[1] = 50.0f;
    out[2] = 30.0f;
    if (!(*(f32 *)&o->unk4E4[2] < 0.0f)) {
        flvecRotY(out, D_00239D30 * (s32)(u16)o->rot[1] / 65536.0f);
    } else {
        flvecRotY(out, D_00239D30 * (s32)((o->rot[1] + 0x7FFF + 1) & 0xFFFF) / 65536.0f);
    }
    out[0] += o->pos[0];
    out[1] += o->pos[1];
    out[2] += o->pos[2];
    Coll_GetFloorHeight(out, &kind, 1);
    if (kind == 1) {
        r = 1;
    }
    Coll_GetFloorHeight(out, &kind, 0xFF);
    return r;
}

/* Picks the walking animation for the floor ahead: on a floor of kind 1 ahead (a slope, as Char_IsFloorKind1Ahead's
   callers sort it) the slope's own animation (D_006E7C10, by Char_ClassifyFloorSlope's class), else back to the
   flat one when a slope animation (0x2010 to 0x2015) still plays. n is the way of moving: 0 walking (Char_StepWalk),
   1 backing away (actor_action_one_states_09_0a_0b), 2 running (Char_StepRun); its motionKind is n + 1. When it
   changes animation within the same way of moving, it carries the step's frame over and keeps the old animation as
   the blend layer (a copy of the main animation layer's record), so the feet do not jump; the blend is 30 frames. It
   sets
   act[2] to 1 when the right animation already plays, 2 when it started one. Nothing on piece 0xFF.
   Runs every frame from those three steps. In: o, the character; n. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StartWalkMotion(DrawObjFull *o, u8 n) {
    f32 frame;
    u8 kind;
    u8 r;
    u16 *id;
    f32 tmp[4];

    /* The step is ending: leave it. match: (kept this way to rebuild the original exactly) a switch, not an if. */
    switch (o->act[2]) {
    case 0xFF:
        return;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    switch (n) {
    case 0:
        kind = 1;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 3;
        break;
    }
    /* A slope ahead: its animation, unless it already plays. */
    if (r == 1) {
        id = &D_006E7C10[Char_ClassifyFloorSlope(o) & 3][n];
        if (o->motion == *id) {
            o->act[2] = 1;
            return;
        }
        if (o->motionKind == kind) {
            frame = Char_MapFrameToMotion(o, *id, 0);
            *(MotTrack32 *)((u8 *)o + 0x364) = *(MotTrack32 *)((u8 *)o + 0x1E4);
            Model_CopyPartParameters(o, 0);
        } else {
            frame = 0.0f;
            memset((u8 *)o + 0x364, 0, 0x20);
        }
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionSpeed *= o->walkScale;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, *id, frame, 30.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->motionKind = kind;
        o->act[2] = 2;
        return;
    }
    /* Off the slope while its animation plays: back to the flat one, frame carried over. */
    switch (o->motion) {
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        id = &D_006E7C10[0][n];
        frame = Char_MapFrameToMotion(o, *id, 0);
        *(MotTrack32 *)((u8 *)o + 0x364) = *(MotTrack32 *)((u8 *)o + 0x1E4);
        Model_CopyPartParameters(o, 0);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->motionSpeed *= o->walkScale;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, *id, frame, 30.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->motionKind = kind;
        o->act[2] = 2;
        break;
    }
}

/* Walks the character forward with the walking animation (0x2003); step 4 also turns one way and step 5 the other,
   by Char_GetTurnSpeed each frame. Slopes take their own animation (Char_StartWalkMotion). The animation speed is 1
   (1.2 with status bit 0x80, File 2 0x20) times the character's walkScale; the animation's own move carries it
   along (Char_TakeStepMove).
   Runs every frame while the character is in action 1, steps 3 to 5 (both games' step tables; File 2's
   Char_AlignWaitThenMoveF2, a scripted walk to a spot, also calls it); the control checks end it. You see the
   character walk. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]): 0 starts walking (from a run, at the matching stride frame); 1 sets the speed; 2 walks on; 0xFF
   (the control checks ended the walk) or an animation change asked for from outside: stand (blend 10 frames).

   How the games differ: File 2 works out the speed again every frame (piece 2) and takes the stride from motionKind
   3 (running) only, File 1 also from 4.

   Games: Both games.
   Versions: Japanese. */
void Char_StepWalk(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, start, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[1]) {
    case 3:
    case 4:
    case 5:
        o->flags |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 3:
        break;
    case 4:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 5:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    Char_StartWalkMotion(o, 0);
    switch (o->act[2]) {
    /* Piece 0: start the walk; coming from a run on a flat floor, at the frame of the run's stride. */
    case 0:
        o->act[2]++; /* on to the next piece */
        if (r != 1) {
            switch (o->motionKind) {
            case 3:
#ifndef VERSION_F2
            case 4:
#endif
                Char_StepWalkTrack(o);
                start = Char_GetStrideFrame(o, 0x2003);
                break;
            }
        }
        o->motionKind = 1;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        if (o->motion != 0x2003) {
            Char_StartMotion(o, 0x2003, start, 10.0f);
        }
        break;
    case 1:
        if (r != 1 && o->motion != 0x2003) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
        }
        o->act[2]++; /* on to the next piece */
        o->motionKind = 1;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Char_ClearStart(o);
            break;
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        /* runs on into piece 2 (File 2: piece 2 starts here) */
#ifdef VERSION_F2
    case 2:
#endif
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->status & VER(0x80, 0x20)) {
            o->motionSpeed *= kOnePointTwo;
        }
        o->motionSpeed *= o->walkScale;
        /* (File 1: piece 2 starts here) */
#ifndef VERSION_F2
    case 2:
#endif
        Char_StepWalkTrack(o);
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 0xFF:
    default:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
    Char_TakeStepMove(o);
}

/* The quick turn: the character turns round on the spot (the first half of the spin, animation 0x200A; then half a
   turn added to its heading and the second half, 0x200B), then stands (blend 12 frames).
   Runs every frame while the character is in action 1, step 0x15 (both games' step tables); back and run held
   together start it (the control checks). You see the character spin round to face the other way. In: o, the
   character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StepTurnRound(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    o->flags |= 0x100;
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 5;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x200A, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            Char_StartMotion(o, 0x200B, 0.0f, 0.0f);
            o->rot[1] += 0x8000;
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 12.0f); /* the standing animation, blended in over 12 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        }
        break;
    }
}

/* Runs the character forward with the running animation (0x2005); step 7 also turns one way and step 8 the other,
   by Char_GetTurnSpeed each frame. Slopes take their own animation (Char_StartWalkMotion). The speed is as walking.
   Runs every frame while the character is in action 1, steps 6 to 8 (both games' step tables); the control checks
   end it. You see the character run. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]): 0 starts running (from a walk on a flat floor, at the matching stride frame; Kevin, character
   0, starting from neither a walk nor a stride, blends it in over 10 sixtieths of a second with the minus sign that
   picks the other of the game's two blend styles); 1 sets the speed; 2 runs on; 0xFF (the control checks ended the
   run) or an animation change asked for from outside: stand (blend 10 frames).

   How the games differ: File 2 slows the run in water (by a fixed factor in the game's data) when it is below the
   water line, not on a slope and not in danger.

   Games: Both games.
   Versions: Japanese. */
void Char_StepRun(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    o->flags |= 0x100;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, start, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[1]) {
    case 6:
    case 7:
    case 8:
        o->flags |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 6:
        break;
    case 7:
        o->rot[1] -= Char_GetTurnSpeed(o);
        break;
    case 8:
        o->rot[1] += Char_GetTurnSpeed(o);
        break;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    Char_StartWalkMotion(o, 2);
    switch (o->act[2]) {
    /* Piece 0: start the run; coming from a walk on a flat floor, at the frame of the walk's stride. */
    case 0:
        o->act[2]++; /* on to the next piece */
        if (r != 1) {
            switch (o->motionKind) {
            case 1:
                Char_StepWalkTrack(o);
                start = Char_GetStrideFrame(o, 0x2005);
                break;
            }
        }
        o->motionKind = 3;
        o->startingMotion = 2;
        if (o->motion != 0x2005) {
            if (o->character == 0 && o->motion != 0x2003 && start < 1.0f) {
                /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
                or_primary_motion_track_flags_82(o);
                Char_StartMotion(o, 0x2005, start, -10.0f);
            } else {
                Char_StartMotion(o, 0x2005, start, 10.0f);
            }
        }
        break;
    case 1:
        if (r != 1 && o->motion != 0x2005) {
            Char_StartMotion(o, 0x2005, 0.0f, 10.0f);
        }
        o->act[2]++; /* on to the next piece */
        o->motionKind = 3;
        o->startingMotion = 2;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Char_ClearStart(o);
            break;
        }
        /* runs on into piece 2 (File 2: piece 2 starts at the speed) */
#ifdef VERSION_F2
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    case 2:
#endif
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        if (o->status & VER(0x80, 0x20)) {
            o->motionSpeed *= kOnePointTwo;
        }
        o->motionSpeed *= o->walkScale;
#ifdef VERSION_F2
        /* Wading slows it: in water, below the water line, not at a floor-kind-1 edge and not in danger. */
        if (o->inWater && r != 1 && o->condition < 2 && o->pos[1] < o->waterY) {
            o->motionSpeed *= D_00239D80;
        }
#else
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
    case 2:
#endif
        Char_StepWalkTrack(o);
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 0xFF:
    default:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
    Char_TakeStepMove(o);
}

/* On a slope (a floor of kind 1 ahead), moves the slope's extra animation layer on with the main one, at the same
   share of its length (twice as far at 30 frames a second), poses it, and works out the move it gives the model's
   root, with the root's own offset (its three numbers of place) cleared. The player sees the feet keep to the slope.
   Runs every frame from the walking, running and backing-away steps. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_StepWalkTrack(DrawObjFull *o) {
    MotLayers *l = (MotLayers *)o;
    f32 tmp[4];
    f32 len;
    f32 k;
    s32 a;

    if (Char_IsFloorKind1Ahead(o, tmp) == 1) {
        len = l->len;
        if (len != 0.0f && (l->flags0 & 8)) {
            k = 1.0f;
            if (gOptionsHalfRate[0]) {
                k *= 2.0f;
            }
            Actor_AdvanceTrackFrame(&l->frame, k * (o->motionSpeed * (len / l->len0)));
            a = **(s32 **)((u8 *)o->model + 4);
            if (a != 0) {
                Anim_PoseLayer(l->frame, a, 0);
                flCalcTransVelocity(l->frame - o->motionSpeed * (k * (l->len / l->len0)), l->frame, l->root,
                                    *(void **)((u8 *)o->model + 0xA24));
                (*(s32 **)((u8 *)o->model + 0xA24))[0x70 / 4] = 0;
                (*(s32 **)((u8 *)o->model + 0xA24))[0x74 / 4] = 0;
                (*(s32 **)((u8 *)o->model + 0xA24))[0x78 / 4] = 0;
            }
        }
    }
}
/* Hands back the number it is given; Char_StepScriptedOffset passes the scripted move through it. Code note: match:
   (kept this way to rebuild the original exactly) the extra call gives the original's order of work.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline f32 OffsetValF32(f32 v) {
    return v;
}

/* As OffsetValF32, for the scripted turn added to the heading (Char_StepScriptedOffset). match: kept for the same
   reason.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline s16 OffsetValS16(s16 v) {
    return v;
}

/* What a cutscene script asks of a character each frame:
   - a request to play its scripted animation (its request flags hold 2): action 1, step 0x23 starts;
   - scaleMove 0: its animation moves it by the animation's own distance (MOVE_UNSCALED);
   - a chest pose blended in over inFrames, held for holdFrames, then blended out over outFrames
     (Char_LerpBreathNodes, the breathing bones);
   - a move: stepZ game units a frame along its pitch and yaw, and turnStep a frame added to its heading, for
     moveSteps frames.
   Runs every frame while the character is in action 6 (the scripted action, Char_StepAction6, from its piece 2).
   You see it move as the cutscene says. In: o, the character. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
void Char_StepScriptedOffset(Character *o) {
    ScriptedOffsetView *v = (ScriptedOffsetView *)o;
    f32 rotStep[3];
    f32 step[3];
    Mat44 m;

    if (v->reqFlags & 2) {
        o->act[1] = 0x23;
        v->reqFlags &= ~2;
        v->subClear = 0;
        o->act[3] = 0;
        o->act[2] = 0;
    }
    if (v->scaleMove == 0) {
        o->moveFlags |= 8; /* for this frame: it moves as far as its animation does */
    }
    if (v->inFrames != 0) {
        Char_LerpBreathNodes(o, v->inFrames, 0);
        if (--v->inFrames == 0) {
            o->breathTimer = v->holdFrames;
        }
    } else if (v->holdFrames != 0) {
        Char_LerpBreathNodes(o, v->holdFrames, 1);
        if (--v->holdFrames == 0) {
            o->breathTimer = v->outFrames;
        }
    } else if (v->outFrames != 0) {
        Char_LerpBreathNodes(o, v->outFrames, 2);
        if (--v->outFrames == 0) {
            o->breathTimer = 0;
        }
    }
    if (v->moveSteps != 0) {
        flmatInit(&m);
        Mtx_SetAngles(v->pitch, v->yaw, 0, &m);
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = v->stepZ;
        flvecApplyMat33(rotStep, step, &m);
        o->pos[0] += rotStep[0];
        o->pos[1] += OffsetValF32(rotStep[1]);
        o->pos[2] += OffsetValF32(rotStep[2]);
        o->rot[1] += OffsetValS16(v->turnStep);
        v->moveSteps--;
        if (v->moveSteps == 0) {
            v->turnWord = 0;
            v->stepZ = v->pitch = v->yaw = 0;
        }
    }
}

/* Whether the player has answered the pick-up screen (File 2's takes no second argument), and whether the wait for the
   answer is over (in File 2 also when the character's virus is at its limit). */
#ifdef VERSION_F2
#define PICK_UP_TIME_IS_UP(o) ((o)->timer1 == 0 || (u32)(o)->virus >= gVirusMax[(o)->character])
#define PICK_UP_ANSWERED(o) (pickup_confirmation_ui_service(o) != 0)
#else
#define PICK_UP_TIME_IS_UP(o) ((o)->timer1 == 0)
#define PICK_UP_ANSWERED(o) (pickup_confirmation_ui_service(o, 0) != 0)
#endif

/* Picks up an item (pickUpItem, from Char_StartPickUp): the character bends for it at its height (or takes it from
   another character), asks for it (online, the server says yes or no), shows the pick-up screen to the player, and
   stands again.
   Runs every frame while the character is in action 1, step 0x16 (File 1's step table). You see the character reach
   down and the "pick up?" screen. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]):
     0-2  the wait for the answer set (timer1: 900 frames, 30 seconds at 30 a second; half a second for an offline
          computer partner) and the animation started: by height (a table of pick-up animations, one for each
          height), or 0x2036 when another character holds
          the item (act[3] keeps which); computer characters go straight to piece 6
     3    plays until the frame it is taken (a table of take frames by motion set, condition and height); online this
          machine's player then asks the server for it, with 20 seconds to answer (timer0, 600 frames at 30 a second)
     4    online: gives up (piece 6) when another character took it; the server's yes goes on to 5, a no or the time
          running out to 6 (a time-out also lets go of the claim)
     5    an offline computer partner waits out timer1 and takes it (apply_inventory_admission); this machine's
          player sees the pick-up screen (pickup_confirmation_ui_service) until it is answered; the time running
          out, or the giver leaving motionKind 0x15, presses the run button (0x10) for the player to close it
     6, 7 the rest of the animation from the take frame, then stands
   A request from outside (flag 0x400) makes this machine's player give the item up: it stands at once in piece 0,
   else goes to piece 6.

   How the games differ: File 2's step table runs func_00641F50 at step 0x16; this code's File 2 lines also stop the
   wait when the character's virus is at its limit.

   Games: Both games.
   Versions: Japanese. */
void Char_StepPickUp(DrawObjFull *o) {
    u8 cond = o->condition;
    u8 own;
    DrawObjFull *q;

    if (o->status & 8) {
        cond = 3;
    }
    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    o->unk31[1] = 0xFF;
    /* A request from outside to give up. */
    if (o->flags & 0x400) {
        if (o->kind == gGame.playerNo) {
            if (o->kind + 1 != (u16)gRoomItems[o->pickUpItem].owner) {
                clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            }
            o->unkC64 = 0;
            if (o->act[2] == 0) {
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                TAKE_ITEM_DONE(o);
                return;
            }
            o->act[2] = 6;
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
    }
    if (Char_TakeMotionChange(o) != 0) {
        TAKE_ITEM_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 9;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->timer1 = gOptions.halfRate != 0 ? 900 : 1800;
        if (o->type == 0 && is_session_offline() == 1 && o->isNpc != 0) {
            o->timer1 = gOptions.halfRate != 0 ? 15 : 30;
        }
        /* fall through */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* fall through */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        if ((u16)gRoomItems[o->pickUpItem].owner != 0) {
            o->pickUpHeight = 2;
            Char_StartMotion(o, 0x2036, 0.0f, 10.0f);
            o->act[3] = 5;
        } else {
            Char_StartMotion(o, D_006E77E0[o->pickUpHeight], 0.0f, 10.0f);
            o->act[3] = o->pickUpHeight;
        }
        if (o->type == 1) {
            o->act[2] = 6;
        }
        break;
    case 3:
        if (Motion_PassesFrame(o, 0, D_006E76F0[(u8)o->motionGroup][cond][o->act[3]],
                o->motionSpeed) != 0) {
            o->act[2]++; /* on to the next piece */
            o->timer0 = gOptions.halfRate != 0 ? 600 : 1200;
            if (is_session_submode_1_or_2() == 1) {
                if (o->kind == gGame.playerNo) {
                    clear_answer_and_send_item_message(o, 1, o->pickUpItem);
                } else {
                    o->act[2]++; /* on to the next piece */
                }
            } else {
                o->act[2]++; /* on to the next piece */
            }
        }
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        break;
    case 4:
        if (is_session_submode_1_or_2() != 1) {
            break;
        }
        own = (u8)gRoomItems[o->pickUpItem].owner;
        if (own && own != o->kind + 1) {
            if (own < 5) {
                if (gPlayers[own - 1].motionKind != 0x15) {
                    o->act[2] = 6;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    if (is_session_offline() == 1) {
                        o->serverAnswer = 0;
                        ItemSlot_Release(o->pickUpItem, o->kind);
                    }
                    break;
                }
            } else {
                q = (Character *)Npc_FindByModel(own - 1);
                if (q == NULL) {
                    o->act[2] = 6;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    if (is_session_offline() == 1) {
                        o->serverAnswer = 0;
                        ItemSlot_Release(o->pickUpItem, o->kind);
                    }
                    break;
                }
                if (q->motionKind != 0x15) {
                    o->act[2] = 6;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    if (is_session_offline() == 1) {
                        o->serverAnswer = 0;
                        ItemSlot_Release(o->pickUpItem, o->kind);
                    }
                    break;
                }
            }
        }
        if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
            o->serverAnswer = 0;
        }
        if (o->serverAnswer == 1) {
            o->serverAnswer = 0;
            o->act[2] = 5;
            break;
        }
        if (--o->timer0 == 0 || o->serverAnswer == 2) {
            o->serverAnswer = 0;
            o->act[2] = 6;
            if (o->timer0 == 0) {
                clear_answer_and_send_item_message(o, 2, o->pickUpItem);
            }
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 5:
        o->unk31[1] = 0;
        if (is_session_offline() == 1 && o->isNpc != 0) {
            if (o->timer1 != 0) {
                o->timer1--;
                break;
            }
            o->act[2]++; /* on to the next piece */
            if ((s8)apply_inventory_admission(o, o->wantItem, o->itemPlace,
                    o->itemFound) == 0) {
                clear_answer_and_send_item_message(o, 2, o->wantItem);
            }
            break;
        }
        if (o->kind != gGame.playerNo) {
            break;
        }
        if (o->timer1 != 0) {
            o->timer1--;
        }
        if (PICK_UP_TIME_IS_UP(o)) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        own = (u8)gRoomItems[o->pickUpItem].owner;
        if (own && gPlayers[own - 1].motionKind != 0x15) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        if (PICK_UP_ANSWERED(o)) {
            o->act[2]++; /* on to the next piece */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        }
        break;
    case 6:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], D_006E76F0[(u8)o->motionGroup][cond][o->act[3]], 10.0f);
        /* fall through */
    case 7:
        o->unk31[1] = 0;
        if ((s8)Actor_AdvanceMotionTracks(o, o->motionSpeed) <= 0) {
            break;
        }
        TAKE_ITEM_DONE(o);
        break;
    }
}

/* Takes an item in hand (useItem, from Char_StartUseItem): it plays the take-in-hand animation and puts the item in
   its hand (or, when it already holds that item, puts it away), then stands, or goes on to step 0x40 when act[3]
   asks for it.
   Runs every frame while the character is in action 1, step 0x2F (both games' step tables). You see the character
   draw a weapon or item, or put it away. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]):
     0  the animations 0x2051 and 0x2055; the item into the hand (owned by it, shown, its weapon kind), and a task
        (Task_HideTakenItem) told 13 frames (17 in danger; at 30 a second); online, only this machine's own
        player changes the item
     1  when the animation reaches its end frame: standing (blend 20 frames), or step 0x40 (File 2 also 0x3E)
   Code note: match: (kept this way to rebuild the original exactly) the put-away part is reached by a jump from the
   piece above, and the end is a switch.

   How the games differ: File 2 can also go on to step 0x3E.

   Games: Both games.
   Versions: Japanese. */
void Char_StepTakeInHand(DrawObjFull *o) {
    s16 *e;
    s32 n;

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
    if (Char_TakeMotionChange(o) != 0) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0x17; /* what others see it doing: number 0x17 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Char_StartMotion(o, 0x2055, 0.0f, 10.0f);
        if (is_session_submode_1_or_2() == 1 && o->kind != gGame.playerNo) {
            break;
        }
        if (o->useItem == 0) {
            break;
        }
        if (o->handItem != 0) {
            if (o->handItem == o->useItem) {
                /* The same item: put it away instead. */
                goto same_item;
            }
            ItemSlot_PutAway(o->handItem);
        }
        o->handItem = o->useItem;
        if (o->type == 0) {
            n = o->kind + 1;
        } else {
            n = o->npcModel + 5;
        }
        gRoomItems[o->handItem].owner = n;
        ItemSlot_ShowInHand(o->handItem);
        o->weaponKind = Char_GetHeldWeaponKind(o);
        e = create_callback_task(o, Task_HideTakenItem);
        if (e != NULL) {
            e[6] = gOptions.halfRate != 0 ? (o->condition == 2 ? 0x22 : 0x1A) / 2 : (o->condition == 2 ? 0x22 : 0x1A);
        }
        break;
    same_item:
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
        if (*(f32 *)&o->unk204[0] < *(f32 *)&o->unk204[4]) {
            break;
        }
        Char_StartMotion(o, 0x2051, 0.0f, 20.0f);
        /* Where it goes next. */
        switch (o->act[3]) {
#ifdef VERSION_F2
        case 0x3E: /* File 2 can also go on to step 0x3E */
            o->act[0] = 1;
            o->act[1] = 0x3E;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
#endif
        case 0x40:
            o->act[0] = 1;
            o->act[1] = 0x40;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            break;
        }
        break;
    }
}
/* Goes through a door: the character gets to the door's spot, plays the door's animation while the door opens, and
   fades out for the room change.
   Runs every frame while the character is in action 1, step 0x17 (both games' step tables; Zone_StepDoor sets it
   up). You see the character open the door and step through. In: o, the character. Out: nothing.
   Name: worked out from what it does.

   Pieces (act[2]):
     0     the spot and heading to reach (standPos, standHeading)
     1-3   getting there (Char_StepToDoorSpot)
     4     exactly there; the door's animation (from the table of door actions, by doorAction; blended in over 10
           sixtieths of a second with the minus sign's other blend style after a side step, else over 2); a player
           leaving its room tells the others; status bit 0x10000
     5, 6  the animation plays, its own moves gathered and given to the bones (DOOR_ROOT, so the model stays in step
           with the door); at the door's frame (by
           motion set) the door model's program starts (the door opens); at the "open" frame a player gets its stop
           status; when it ends, the character is moved by the gathered move and fades over 15 frames (at 30 a
           second)
     7     offline, a player waits for the fade and takes its partner through (Npc_TakePartnerThroughDoor); else it
           stands (blend 20 frames)
   Code note: a first draft, about half its machine code still different from the original in both games; the game
   uses the original machine code meanwhile.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void Char_StepDoor(DrawObjFull *o) {
    f32 m[16];
    f32 v[4];

    /* For this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does. */
    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        /* What others see it doing: 0x38, "being moved to a spot (a door's, or one a script gives)". */
        o->motionKind = 0x38;
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        return;
    default:
        if (Char_StepToDoorSpot(o, 1) != 0) {
            o->act[2] = 4;
            o->motionKind = 10;
        }
        break;
    case 4:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 10;
        o->pos[0] = o->moveStart[0];
        o->pos[1] = o->moveStart[1];
        o->pos[2] = o->moveStart[2];
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        if (o->motion == 0x201C || o->motion == 0x201B) {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -10.0f);
        } else {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 2.0f);
        }
        if (o->atDoor != 0 && o->type == 0) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
        }
        o->status |= 0x10000;
        break;
    case 5:
        o->act[2]++; /* on to the next piece */
        o->moveSum[0] = 0;
        o->moveSum[1] = 0;
        o->moveSum[2] = 0;
        DOOR_ROOT(o);
        break;
    case 6:
        if (Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].frame[o->motionGroup],
                o->motionSpeed) != 0) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (o->type == 0 && Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].open,
                o->motionSpeed) != 0) {
            Char_SetStopStatus(o);
        }
        if ((s8)Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            flmatInit(m);
            Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)m);
            flvecApplyMat33(v, o->moveSum, m);
            o->pos[0] += v[0];
            o->pos[1] += v[1];
            o->pos[2] += v[2];
            o->act[2]++; /* on to the next piece */
            Char_StartColorFade(o, 0xFF, gOptions.halfRate != 0 ? 15 : 30);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        DOOR_ROOT(o);
        break;
    case 7:
        if (is_session_offline() == 1 && o->type == 0) {
            if (o->fadeTime == 0) {
                Npc_TakePartnerThroughDoor(o);
            }
            break;
        }
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f); /* the standing animation, blended in over 20 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}
#endif
#ifdef NON_MATCHING /* first draft; 184 instructions differ (original: 319) */

/* NOT USED BY FILE 2: its own is in game/player/walk_through_door_steps_f2.c. */
/* Gets the character to a door's spot by sliding it there smoothly while it turns to the door's heading. With status
   bit 0x80 it walks there over 8 frames (about a quarter of a second at 30 a second). Within 40 game units it plays
   the door's animation and slides there over the same 8 frames (16 only at 60 a second); further away it side-steps
   (animation 0x201B or 0x201C, by which side the spot is on;
   some door actions the other way round) with the door's start animation, sliding over that animation's length.
   Runs every frame from Char_StepToDoorSpot (its way 1) while a character goes to a door (Char_StepDoor). In: o, the
   character. Out: 1 once it is there, else 0.
   Name: worked out from what it does.

   Pieces (act[2]): 0 chooses; 0xF0 the short slide; 0xF1 the slide over the animation.
   Code note: a first draft, more than half its machine code still different from the original; the game uses the
   original machine code meanwhile.

   Games: File 1 only.
   Versions: Japanese. */
s32 Char_SlideToDoorSpot(DrawObjFull *o) {
    f32 d[3];
    CmMotRef ref;
    CmMotInfo info;
    f32 n;
    s16 m;
    u32 w;

    switch (o->act[2]) {
    case 0:
        o->moveSum[0] = o->pos[0];
        o->moveSum[1] = o->pos[1];
        o->moveSum[2] = o->pos[2];
        FIELD(o, s16, 0xC4E) = o->rot[1];
        if (o->status & 0x80) {
            Char_StartMotion(o, 0x2003, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        switch (o->doorAction) {
        default:
            m = 0x201B;
            if ((u16)((s16)Geom_HeadingTo(o->pos, o->moveStart) - o->moveHeading) < 0x8000) {
                m = 0x201C;
            }
            break;
        case 2:
        case 4:
        case 6:
        case 0xA:
        case 0x22:
        case 0x28:
        case 0x13:
            m = 0x201C;
            if (!((u16)((s16)Geom_HeadingTo(o->pos, o->moveStart) - o->moveHeading) < 0x8001)) {
                m = 0x201B;
            }
            break;
        }
        d[0] = o->moveStart[0] - o->pos[0];
        d[1] = o->moveStart[1] - o->pos[1];
        d[2] = o->moveStart[2] - o->pos[2];
        if (flAbs(flvecCalcLength(d)) <= 40.0f) {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        Char_StartMotion(o, m, 0.0f, 2.0f);
        w = *(u32 *)&D_006E78F0[o->doorAction];
        if (w & 0xF000) {
            ref = *Char_GetMotionRef(o, w & 0xFFFF);
            Char_UnpackMotionRef(o, &info, &ref);
            Player_StartOwnMotion(o, info.frame1, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
            FIELD(o, s32, 0x388) = 0;
        } else if (w & 0xFFF) {
            Player_StartOwnMotion(o, w & 0xFFF, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
            FIELD(o, s32, 0x388) = 0;
        }
        if (gOptions.halfRate != 0) {
            o->timer3 = o->motionTracks[0].endFrame / 2.0f;
        } else {
            o->timer3 = o->motionTracks[0].endFrame;
        }
        o->act[2] = 0xF1;
        break;
    case 0xF0:
    case 0xF1:
        if (o->timer3 != 0) {
            if (o->act[2] == 0xF1) {
                if (gOptions.halfRate != 0) {
                    n = o->motionTracks[0].endFrame / 2.0f;
                } else {
                    n = o->motionTracks[0].endFrame;
                }
            } else {
                n = gOptions.halfRate != 0 ? 8 : 16;
            }
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - o->timer3, n);
            Angle_Ease(&o->rot[1], &FIELD(o, s16, 0xC4E), &o->moveHeading, n - o->timer3, n);
            if (o->timer3 == 0) {
                o->pos[0] = o->moveStart[0];
                o->pos[1] = o->moveStart[1];
                o->pos[2] = o->moveStart[2];
                o->rot[1] = o->moveHeading;
                return 1;
            }
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
    return 0;
}
#endif
