/* BOTH GAMES | game > not sorted yet > model_bones_and_leg_chains.c */
/* A model's skeleton: each bone's place in the world from its parent's, walked from the root bone, and the two-bone
   leg chains that bend so a foot rests on the floor.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "low_detail_zombie.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "room_model_task.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_common_update_decls.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_decls.h"
#include "game_not_sorted_yet_types.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "character_steps_and_update_lists_decls.h"
#include "enums/actor_type.h"

/* The world matrix of a bone: scale, then the bone's position moved by the scale's translation. */
#define BONE_MATRIX(out, b)                                                         \
    flvecApplyMat33(p, (f32 *)((b) + 0xF4), m);                                       \
    p[0] += m[12];                                                                  \
    p[1] += m[13];                                                                  \
    p[2] += m[14];                                                                  \
    flmatSetTrans(m, p[0], p[1], p[2]);                                             \
    flmatCopy(out, m)
typedef struct {
    u8 unk0[8];
    f32 scale;          /* 0x08 */
    u8 unkC[8];
} IkNpcModel;           /* 0x14 */
extern IkNpcModel gNpcModelTable[];     /* per NPC model (from 1) */
void compose_model_node_matrix(u8 *bone, f32 *parent, f32 *scale, f32 px, f32 py, f32 pz);
void update_model_hierarchy(void *root, f32 *m);
void IkMiddleBone_NoOp(IkChain *ik, u8 *bone, f32 *parent);
void solve_two_link_model_constraint(IkChain *ik, u8 *bone, f32 *parent);
void construct_two_link_constraint_frames(IkChain *ik, s32 mode, f32 angle, u8 *b0, u8 *b1, u8 *b2, f32 *scale,
        f32 x, f32 y, f32 z);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the floor kind is passed
   without a widening. */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, u8 want);
void walk_model_node_child(u8 *bone, f32 *parent, f32 sx, f32 sy, f32 sz);

/* Works out where one bone of a model is in the world (its matrix: the numbers that place, turn and size it) from
   its parent bone's: its own size (bytes 0x104 on, also handed down to its children in scale), turn (0x40) and place
   (0x70), with the parent's size px, py, pz taken back out. walk_model_node_child runs it for each ordinary bone,
   and the chain code runs it for a chain's last bone.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void compose_model_node_matrix(u8 *bone, f32 *parent, f32 *scale, f32 px, f32 py, f32 pz) {
    f32 m110[16];
    f32 mD0[16];
    f32 m90[16];
    f32 m50[16];

    flmatInit(m110);
    scale[0] = *(f32 *)(bone + 0x104);
    scale[1] = *(f32 *)(bone + 0x108);
    scale[2] = *(f32 *)(bone + 0x10C);
    flmatMakeScale(m110, scale[0], scale[1], scale[2]);
    flmatInit(mD0);
    mD0[0] = 1.0f / px;
    mD0[5] = 1.0f / py;
    mD0[10] = 1.0f / pz;
    mD0[12] = *(f32 *)(bone + 0x70);
    mD0[13] = *(f32 *)(bone + 0x74);
    mD0[14] = *(f32 *)(bone + 0x78);
    flmatInit(m90);
    flmatMul33(m90, m110, (f32 *)(bone + 0x40));
    flmatMul(m50, m90, mD0);
    flmatMul((f32 *)bone, m50, parent);
}

/* Places every bone of a skeleton again, from its root bone under the model's world matrix m
   (walk_model_node_child). Char_PoseSkeletonWithFootIk calls it after it has moved a foot.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void update_model_hierarchy(void *root, f32 *m) {
    walk_model_node_child(root, m, 1.0f, 1.0f, 1.0f);
}

/* Places a bone, then its children (under it) and its brothers (beside it), one after another. A bone with an active
   chain runs the chain's own function for it (bytes 0x178): compose_model_node_matrix for an ordinary bone, which
   also hands its size to its children.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void walk_model_node_child(u8 *bone, f32 *parent, f32 sx, f32 sy, f32 sz) {
    IkChain *ik;
    void (*cb)();
    f32 *pz;
    f32 *py;
    f32 s[3];

    py = &s[1];
    pz = &s[2];
    s[0] = sx;
    *py = sy;
    *pz = sz;
    ik = *(IkChain **)(bone + 0x17C);
    if (ik != NULL && ik->on) {
        cb = *(void (**)())(bone + 0x178);
        if (cb == (void (*)())compose_model_node_matrix) {
            compose_model_node_matrix(bone, parent, s, sx, sy, sz);
        } else {
            cb(ik, bone, parent);
        }
    }
    if (*(u8 **)(bone + 0xD0) != NULL) {
        walk_model_node_child(*(u8 **)(bone + 0xD0), (f32 *)bone, s[0], *py, *pz);
    }
    if (*(u8 **)(bone + 0xCC) != NULL) {
        walk_model_node_child(*(u8 **)(bone + 0xCC), parent, sx, sy, sz);
    }
}

/* Does nothing: a leg chain's middle bone (the knee) is placed by the chain's first bone
   (solve_two_link_model_constraint). construct_two_link_constraint_frames hangs it on that bone.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void IkMiddleBone_NoOp(IkChain *ik, u8 *bone, f32 *parent) {
}

/* Bends a two-bone chain (a leg: thigh and shin) so its end reaches the target point (bytes 0xAC): it aims the first
   bone at the target and bends the middle by the cosine rule (the angle a triangle's three side lengths give), or
   keeps the leg straight when the target is out of reach. The bend's side comes from mode: 0 none, 1 a direction in
   the parent's frame, 2 a point. construct_two_link_constraint_frames hangs it on the chain's first bone; it runs as
   the skeleton is placed every frame. A draft: the build uses the original code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* register allocation and scheduling differ; logic follows the asm */
void solve_two_link_model_constraint(IkChain *ik, u8 *bone, f32 *parent) {
    f32 m70[16];
    f32 mB0[16];
    f32 mF0[16];
    f32 m130[16];
    f32 m170[16];
    f32 m1B0[16];
    f32 m1F0[16];
    f32 m230[16];
    Vec3 sc;
    f32 d[3];
    f32 u[3];
    f32 *dy;
    f32 *dz;
    f32 *r1;
    f32 *r4;
    f32 *r5;
    f32 len0;
    f32 len1;
    f32 l2;
    f32 a2;
    f32 b2;
    f32 c;
    f32 sn;

    flmatInit(m70);
    flmatRotX33(m70, ik->unkBC);
    sc = D_006D7550;
    compose_model_node_matrix(bone, parent, &sc.x, *(f32 *)(*(u8 **)(bone + 0xC8) + 0x104), *(f32 *)(*(u8 **)(bone
            + 0xC8) + 0x108),
                  *(f32 *)(*(u8 **)(bone + 0xC8) + 0x10C));
    flmatCopy(m1F0, (f32 *)bone);
    dy = &d[1];
    dz = &d[2];
    d[0] = ik->tgt[0] - m1F0[12];
    *dy = ik->tgt[1] - m1F0[13];
    *dz = ik->tgt[2] - m1F0[14];
    switch (ik->mode) {
    case 2:
        u[0] = ik->up[0] - m1F0[12];
        u[1] = ik->up[1] - m1F0[13];
        u[2] = ik->up[2] - m1F0[14];
        break;
    case 1:
        flvecApplyMat33(u, ik->up, parent);
        break;
    case 0:
        break;
    }
    Mat_MakeBasisXAxisXY(m1F0, d, u);
    flmatInit(m1B0);
    flmatRotX33(m1B0, ik->angle);
    flmatMul2(m1B0, m1F0);
    flmatCopy(m1F0, m1B0);
    len0 = ik->len0;
    len1 = ik->len1;
    l2 = d[0] * d[0] + *dy * *dy + *dz * *dz;
    a2 = len0 * len0;
    b2 = len1 * len1;
    c = Math_SafeSqrt(l2);
    if (!(c < len0 + len1)) {
        flmatMul(m1B0, m70, m1F0);
        flmatCopy(m1F0, m1B0);
        flmatMul((f32 *)ik->b0, ik->m0, m1F0);
        flmatMul((f32 *)ik->b1, ik->m1, m1F0);
        *(f32 *)(ik->b1 + 0x30) += m1F0[0] * len0;
        *(f32 *)(ik->b1 + 0x34) += m1F0[1] * len0;
        *(f32 *)(ik->b1 + 0x38) += m1F0[2] * len0;
        return;
    }
    flmatInit(m230);
    c = (a2 + l2 - b2) / (2.0f * c * len0);
    if (c == 1.0f) {
        sn = 0.0f;
    } else {
        sn = Math_SafeSqrt(1.0f - c * c);
    }
    m230[0] = c;
    r1 = &m230[1];
    *r1 = sn;
    r4 = &m230[4];
    *r4 = -sn;
    r5 = &m230[5];
    *r5 = c;
    flmatMul(m170, m230, m1F0);
    flmatMul(mF0, m70, m170);
    flmatMul((f32 *)ik->b0, ik->m0, mF0);
    c = (b2 + a2 - l2) / (2.0f * len0 * len1);
    if (c == 1.0f) {
        sn = 0.0f;
    } else {
        sn = Math_SafeSqrt(1.0f - c * c);
    }
    m230[0] = -c;
    *r1 = -sn;
    *r4 = sn;
    *r5 = -c;
    m230[12] = ik->len0;
    m230[13] = 0.0f;
    m230[14] = 0.0f;
    flmatMul(m130, m230, m170);
    flmatMul(mB0, m70, m130);
    flmatMul((f32 *)ik->b1, ik->m1, mB0);
}
#endif

/* Sets up a two-bone chain (a leg) on bones b0, b1 and b2 (hip, knee and foot) from how the model stands now: the
   two bone lengths, each bone's frame against the leg's line, the bend side (mode, up x, y, z) and the angle. It
   hangs the chain's functions on the three bones (solve_two_link_model_constraint, IkMiddleBone_NoOp,
   compose_model_node_matrix) and turns the chain on. Char_SetupLegIk calls it once per leg. A draft: the build uses
   the original code.
   Code note: angle goes in register f12 wherever it is listed; listed third, the callers load it first, as the
   original does.
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING /* first draft; 254 instructions differ (original: 279) */
void construct_two_link_constraint_frames(IkChain *ik, s32 mode, f32 angle, u8 *b0, u8 *b1, u8 *b2, f32 *scale,
                                          f32 x, f32 y, f32 z) {
    f32 m[16];
    f32 r[16];
    f32 w0[16];
    f32 w1[16];
    f32 w2[16];
    f32 t[16];
    f32 inv[16];
    f32 sc[3];
    f32 up[3];
    f32 d[3];
    f32 p[3];
    f32 n[3];
    f32 len0;
    f32 len1;

    sc[0] = scale[0];
    sc[1] = scale[1];
    sc[2] = scale[2];
    up[0] = x;
    up[1] = y;
    up[2] = z;
    flmatMakeScale(m, sc[0], sc[1], sc[2]);
    BONE_MATRIX(w0, b0);
    BONE_MATRIX(w1, b1);
    BONE_MATRIX(w2, b2);
    d[0] = w2[12] - w0[12];
    d[1] = w2[13] - w0[13];
    d[2] = w2[14] - w0[14];
    Mat_MakeBasisXAxisXY(m, d, up);
    flmatInit(r);
    flmatRotX33(r, -angle);
    flmatMul(m, r, m);
    n[0] = m[8];
    n[1] = m[9];
    n[2] = m[10];
    d[0] = w1[12] - w0[12];
    d[1] = w1[13] - w0[13];
    d[2] = w1[14] - w0[14];
    len0 = Math_SafeSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    flmatCopy(t, w0);
    Mat_BuildBasisXZ(t, d, n);
    flmatInvert(inv, t);
    flmatMul(ik->m0, w0, inv);
    d[0] = w2[12] - w1[12];
    d[1] = w2[13] - w1[13];
    d[2] = w2[14] - w1[14];
    len1 = Math_SafeSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    flmatCopy(t, w1);
    Mat_BuildBasisXZ(t, d, n);
    flmatInvert(inv, t);
    flmatMul(ik->m1, w1, inv);
    ik->mode = mode;
    ik->on = 1;
    ik->up[0] = x;
    ik->up[1] = y;
    ik->up[2] = z;
    ik->angle = angle;
    ik->b0 = b0;
    ik->b1 = b1;
    ik->len0 = len0;
    ik->len1 = len1;
    ik->unkBC = 0.0f;
    *(void **)(b0 + 0x178) = solve_two_link_model_constraint;
    *(void **)(b0 + 0x17C) = ik;
    *(void **)(b1 + 0x178) = IkMiddleBone_NoOp;
    *(void **)(b1 + 0x17C) = ik;
    *(void **)(b2 + 0x178) = compose_model_node_matrix;
    *(void **)(b2 + 0x17C) = ik;
}
#endif

/* Places a character's skeleton every frame and keeps its feet on the floor: it poses the skeleton; when a leg chain
   is on (0x560 left, 0x620 right) it aims each chain at its foot and, where the floor under a foot is higher than
   the foot (by the foot's height above the floor, which differs by character and by condition 3), lifts the foot to
   it, then places the bones again. With D_0048BF88 set, or no chain on, it only poses the skeleton.
   Players_PoseSkeletons and Enemies_PoseSkeletons call it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_PoseSkeletonWithFootIk(DrawObjFull *o) {
    f32 m110[16];
    f32 mD0[16];
    f32 m90[16];
    f32 m50[16];
    f32 p[3];
    u8 k;
    u8 *bones = (u8 *)o->model + 0x820;
    u32 i;
    u8 n;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a byte, so the floor kind
       loads with daddiu. */
    u8 want;
    u8 r;
    f32 *py;

    if (D_0048BF88[0]) {
        Actor_PoseSkeleton(o);
        return;
    }
    n = 0;
    for (i = 0; i < 7; i++) {
        n += o->ik[i].on != 0;
    }
    if (!n) {
        Actor_PoseSkeleton(o);
        return;
    }
    /* each foot's height above the floor: by character for players and NPCs, 10 game units for others */
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        D_0023BE78 = o->condition == 3 ? D_006D7580[o->character] : D_006D7560[o->character];
        D_0023BE78 +=
            o->gravity * (o->scale[1] / (o->npcModel ? gNpcModelTable[o->npcModel - 1].scale
                    : gCharacterScales[o->character][0]));
        D_0023BE74 = 0.0f;
        break;
    default:
        D_0023BE78 = 10.0f;
        D_0023BE78 += o->gravity;
        D_0023BE74 = 0.0f;
        break;
    }
    Actor_PoseSkeleton(o);
    if (!(o->ik[0].on | o->ik[1].on)) {
        return;
    }
    /* aim each leg's chain at its foot */
    flmatCopy(m90, *(f32 **)(bones + 0x1C));
    flmatCopy(m110, *(f32 **)(bones + 0x24));
    flmatCopy(m50, *(f32 **)(bones + 0x10));
    flmatCopy(mD0, *(f32 **)(bones + 0x18));
    flmatGetTrans(o->ik[0].tgt, m110);
    o->ik[0].up[0] = m90[12] - 50.0f * m90[0];
    o->ik[0].up[1] = m90[13] - 50.0f * m90[1];
    o->ik[0].up[2] = m90[14] - 50.0f * m90[2];
    flmatGetTrans(o->ik[1].tgt, mD0);
    o->ik[1].up[0] = m50[12] + 50.0f * m50[0];
    o->ik[1].up[1] = m50[13] + 50.0f * m50[1];
    o->ik[1].up[2] = m50[14] + 50.0f * m50[2];
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: both arms give 0xFF,
           and the original keeps the two branches */
        switch (o->motionKind) {
        case 0:
            want = 0xFF;
            break;
        default:
            want = 0xFF;
            break;
        }
        break;
    case ACTOR_TYPE_NPC:
        want = 0xFF;
        break;
    case ACTOR_TYPE_ENEMY:
        want = 0xFF;
        break;
    }
    /* the floor under each foot */
    py = &p[1];
    *(Vec3 *)p = *(Vec3 *)o->ik[0].tgt;
    *py = o->pos[1];
    if (o->floorKind == 1) {
        o->leftFootY = Coll_GetFloorHeight(p, &k, want);
        o->leftFootY += D_0023BE78 + D_0023BE74;
    } else {
        o->leftFootY = Coll_GetFloorHeight(p, &k, 0xFF);
        o->leftFootY += D_0023BE78;
    }
    *(Vec3 *)p = *(Vec3 *)o->ik[1].tgt;
    *py = o->pos[1];
    if (o->floorKind == 1) {
        o->rightFootY = Coll_GetFloorHeight(p, &k, want);
        o->rightFootY += D_0023BE78 + D_0023BE74;
    } else {
        o->rightFootY = Coll_GetFloorHeight(p, &k, 0xFF);
        o->rightFootY += D_0023BE78;
    }
    /* lift a foot that is below its floor, then place the bones again */
    r = 0;
    if (o->ik[0].tgt[1] < o->leftFootY) {
        o->ik[0].tgt[1] = o->leftFootY;
        r = 1;
    }
    if (o->ik[1].tgt[1] < o->rightFootY) {
        r |= 2;
        o->ik[1].tgt[1] = o->rightFootY;
    }
    if (r) {
        update_model_hierarchy(*(void **)bones, o->mtx);
    }
}

/* Sets up the two leg chains of a character's model (bones 7 to 9 and 4 to 6), so the feet can follow the floor. It
   does nothing during a message scene. initialize_or_restore_actor_slot_models, Msg_ApplyActorCommand and the code
   at 0x005BF950 call it when a model is set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_SetupLegIk(DrawObjFull *obj) {
    u8 *bones;

    if (gGame.msgPlaying != 0) {
        return;
    }
    bones = (u8 *)obj->model + 0x820;
    if (*(s32 *)bones != 0 && bones != NULL) {
        construct_two_link_constraint_frames((IkChain *)((u8 *)obj + 0x560), 2, D_00239E00, *(u8 **)(bones
                + 0x1C), *(u8 **)(bones + 0x20),
                      *(u8 **)(bones + 0x24), obj->scale, 1.0f, 0.0f, 0.0f);
        construct_two_link_constraint_frames((IkChain *)((u8 *)obj + 0x620), 2, D_00239E04, *(u8 **)(bones
                + 0x10), *(u8 **)(bones + 0x14),
                      *(u8 **)(bones + 0x18), obj->scale, -1.0f, 0.0f, 0.0f);
    }
}
