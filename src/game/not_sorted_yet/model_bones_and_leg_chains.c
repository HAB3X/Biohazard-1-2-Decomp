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
/* match: (kept this way to rebuild the original exactly) the floor kind is declared as a byte here, so it is passed
   as the original passes it. */
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, u8 want);
void walk_model_node_child(u8 *bone, f32 *parent, f32 sx, f32 sy, f32 sz);

/* Works out where one bone of a model is in the world from its parent bone's, as its matrix (16 numbers that place,
   turn and size it). It multiplies, in order: the bone's own size (its three numbers at 0x104; also handed back in
   `scale` for its children), its turn (the turn matrix at 0x40), its place (at 0x70) with the parent's size
   (`px`, `py`, `pz`) undone so a big parent does not stretch the child, and the parent's matrix.
   walk_model_node_child runs it for each ordinary bone, and the chain code runs it for a chain's last bone.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void compose_model_node_matrix(u8 *bone, f32 *parent, f32 *scale, f32 px, f32 py, f32 pz) {
    f32 m110[16];
    f32 mD0[16];
    f32 m90[16];
    f32 m50[16];

    /* the bone's own size */
    flmatInit(m110);
    scale[0] = *(f32 *)(bone + 0x104);
    scale[1] = *(f32 *)(bone + 0x108);
    scale[2] = *(f32 *)(bone + 0x10C);
    flmatMakeScale(m110, scale[0], scale[1], scale[2]);
    /* the parent's size undone, and the bone's place under its parent */
    flmatInit(mD0);
    mD0[0] = 1.0f / px;
    mD0[5] = 1.0f / py;
    mD0[10] = 1.0f / pz;
    mD0[12] = *(f32 *)(bone + 0x70);
    mD0[13] = *(f32 *)(bone + 0x74);
    mD0[14] = *(f32 *)(bone + 0x78);
    /* size, then turn, then place, then the parent's: the bone in the world */
    flmatInit(m90);
    flmatMul33(m90, m110, (f32 *)(bone + 0x40));
    flmatMul(m50, m90, mD0);
    flmatMul((f32 *)bone, m50, parent);
}

/* Places every bone of a skeleton again, starting at its root bone (the first bone, which all others hang from) under
   the model's own place and turn in the world (`m`), through walk_model_node_child. Char_PoseSkeletonWithFootIk calls
   it after it has lifted a foot.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void update_model_hierarchy(void *root, f32 *m) {
    walk_model_node_child(root, m, 1.0f, 1.0f, 1.0f);
}

/* Places a bone, then its children (the bones that hang from it) and the bones beside it under the same parent, one
   after another. Only a bone whose chain record (at 0x17C) is there and switched on is placed here: it runs the
   function its chain stored (at 0x178), which is compose_model_node_matrix for an ordinary bone (that also hands the
   bone's size to its children). A bone without a switched-on record keeps its old place.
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
   (solve_two_link_model_constraint). construct_two_link_constraint_frames stores this as the knee's bone function, so
   the skeleton walk leaves the knee alone.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void IkMiddleBone_NoOp(IkChain *ik, u8 *bone, f32 *parent) {
}

/* Bends a two-bone limb (an arm or a leg) so its end reaches a target: the first bone turns toward the target and the
   limb folds at the middle joint by just enough, worked out with the cosine rule from the two bone lengths and the
   distance. A target further away than both bones together leaves the limb straight, pointing at it.
   When it runs: construct_two_link_constraint_frames calls it each frame a model with such a chain is posed; the
   player sees a hand or foot stay on its mark while the body moves.
   In: ik, the chain (target, bend direction and its mode, roll angle, the two bone lengths, each bone's own
   matrix m0 and m1); bone, the first bone's node; parent, the parent's matrix. Out: the two bones' matrices (ik->b0,
   ik->b1).
   Code note (match): some parts of the vectors and of the bend matrix are reached through pointers taken once; that
   gives the original's code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void solve_two_link_model_constraint(IkChain *ik, u8 *bone, f32 *parent) {
    f32 u[3];
    f32 d[3];
    Vec3 sc;
    f32 bend[16];
    f32 aim[16];
    f32 tmp[16];
    f32 upper[16];
    f32 lower[16];
    f32 upperOut[16];
    f32 lowerOut[16];
    f32 twist[16];
    f32 *dy;
    f32 *dz;
    f32 *r1;
    f32 *r4;
    f32 *r5;
    f32 upperLen;
    f32 lowerLen;
    f32 dist2;
    f32 upper2;
    f32 lower2;
    f32 c;
    f32 sn;
    f32 px;
    f32 py;
    f32 pz;

    /* The extra twist about the limb's own axis, used at the end. */
    flmatInit(twist);
    flmatRotX33(twist, ik->unkBC);
    /* The first bone's matrix as the model would place it (scale D_006D7550), and from it the limb's root. */
    sc = D_006D7550;
    compose_model_node_matrix(bone, parent, &sc.x, *(f32 *)(*(u8 **)(bone + 0xC8) + 0x104),
                              *(f32 *)(*(u8 **)(bone + 0xC8) + 0x108), *(f32 *)(*(u8 **)(bone + 0xC8) + 0x10C));
    flmatCopy(aim, (f32 *)bone);
    px = aim[12];
    dy = &d[1];
    dz = &d[2];
    py = aim[13];
    /* d: from the root to the target. */
    d[0] = ik->tgt[0] - px;
    *dy = ik->tgt[1] - py;
    pz = aim[14];
    *dz = ik->tgt[2] - pz;
    /* u: which way the bend should point (mode 0: not set; 1: a direction in the parent's frame; 2: a point). */
    switch (*(u16 *)&ik->mode) {
    case 0:
        break;
    case 1:
        flvecApplyMat33(u, ik->up, parent);
        break;
    case 2:
        u[0] = ik->up[0] - px;
        u[1] = ik->up[1] - py;
        u[2] = ik->up[2] - pz;
        break;
    }
    /* A frame whose x axis points at the target, rolled by the chain's angle. */
    Mat_MakeBasisXAxisXY(aim, d, u);
    flmatInit(tmp);
    flmatRotX33(tmp, ik->angle);
    flmatMul2(tmp, aim);
    flmatCopy(aim, tmp);
    upperLen = ik->len0;
    lowerLen = ik->len1;
    dist2 = d[0] * d[0] + *dy * *dy + *dz * *dz;
    upper2 = upperLen * upperLen;
    lower2 = lowerLen * lowerLen;
    c = Math_SafeSqrt(dist2);
    /* Out of reach: both bones point straight at the target, the second one bone-length along. */
    if (!(c < upperLen + lowerLen)) {
        flmatMul(tmp, twist, aim);
        flmatCopy(aim, tmp);
        flmatMul((f32 *)ik->b0, ik->m0, aim);
        flmatMul((f32 *)ik->b1, ik->m1, aim);
        ((f32 *)ik->b1)[12] += aim[0] * upperLen;
        ((f32 *)ik->b1)[13] += aim[1] * upperLen;
        ((f32 *)ik->b1)[14] += aim[2] * upperLen;
        return;
    }
    /* In reach: the cosine rule gives the angle at the root; turn the first bone by it. */
    flmatInit(bend);
    c = (upper2 + dist2 - lower2) / (2.0f * c * upperLen);
    if (c != 1.0f) {
        sn = Math_SafeSqrt(1.0f - c * c);
    } else {
        sn = 0.0f;
    }
    bend[0] = c;
    r1 = &bend[1];
    *r1 = sn;
    r4 = &bend[4];
    *r4 = -sn;
    r5 = &bend[5];
    *r5 = c;
    flmatMul(upper, bend, aim);
    flmatMul(upperOut, twist, upper);
    flmatMul((f32 *)ik->b0, ik->m0, upperOut);
    /* The angle at the middle joint; the second bone starts one bone-length along the first. */
    c = (lower2 + upper2 - dist2) / (2.0f * upperLen * lowerLen);
    if (c != 1.0f) {
        sn = Math_SafeSqrt(1.0f - c * c);
    } else {
        sn = 0.0f;
    }
    bend[0] = -c;
    *r1 = -sn;
    *r4 = sn;
    *r5 = -c;
    bend[12] = ik->len0;
    bend[13] = 0.0f;
    bend[14] = 0.0f;
    flmatMul(lower, bend, upper);
    flmatMul(lowerOut, twist, lower);
    flmatMul((f32 *)ik->b1, ik->m1, lowerOut);
}

/* Adds two places. match: a copied-in helper, so the sums load and store in the original's order.
   Both games. */
static inline void Ik_Vec3Add(Vec3 *dst, Vec3 *a, Vec3 *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* Sets up a two-bone chain (a leg) on bones b0, b1 and b2 (hip, knee and foot) from how the model stands now: the two
   bone lengths, how each bone sits against the line from hip to foot (so the bend keeps the model's own look), the
   way the knee points (`mode` and the direction or point x, y, z) and the chain's angle. It stores the chain's
   functions on the three bones (solve_two_link_model_constraint on the hip, IkMiddleBone_NoOp on the knee,
   compose_model_node_matrix on the foot) and switches the chain on. Char_SetupLegIk calls it once per leg when a
   model is set up.
   Name: worked out from what it does.
   Code note: `angle` is listed third, so the callers load it first, as the original does.
   Games: Both games.
   Versions: Japanese. */
void construct_two_link_constraint_frames(IkChain *ik, s32 mode, f32 angle, u8 *b0, u8 *b1, u8 *b2,
                                          f32 *scale, f32 x, f32 y, f32 z);
void Actor_PoseSkeleton(void *p);
void walk_model_node_child(u8 *bone, f32 *parent, f32 sx, f32 sy, f32 sz);

/* Runs the route of a record of kind 0: y 0 starts it, y 1 moves it on. Other kinds return 0.
   Games: Both games.
   Versions: Japanese. */
void construct_two_link_constraint_frames(IkChain *ik, s32 mode, f32 angle, u8 *b0, u8 *b1, u8 *b2,
                                          f32 *scale, f32 x, f32 y, f32 z) {
    Vec3 sc;
    f32 up[3];
    f32 d[3];
    f32 p[3];
    f32 n[3];
    f32 w0[16];
    f32 w1[16];
    f32 w2[16];
    f32 t0[16];
    f32 inv0[16];
    f32 t1[16];
    f32 inv1[16];
    f32 m[16];
    f32 r[16];
    f32 len0;
    f32 len1;

    sc = *(Vec3 *)scale;
    up[0] = x;
    up[1] = y;
    up[2] = z;
    flmatMakeScale(m, sc.x, sc.y, sc.z);
    flvecApplyMat33(p, (f32 *)(b0 + 0xF4), m);
    Ik_Vec3Add((Vec3 *)p, (Vec3 *)p, (Vec3 *)&m[12]);
    flmatSetTrans(m, p[0], p[1], p[2]);
    flmatCopy(w0, m);
    flvecApplyMat33(p, (f32 *)(b1 + 0xF4), m);
    Ik_Vec3Add((Vec3 *)p, (Vec3 *)p, (Vec3 *)&m[12]);
    flmatSetTrans(m, p[0], p[1], p[2]);
    flmatCopy(w1, m);
    flvecApplyMat33(p, (f32 *)(b2 + 0xF4), m);
    Ik_Vec3Add((Vec3 *)p, (Vec3 *)p, (Vec3 *)&m[12]);
    flmatSetTrans(m, p[0], p[1], p[2]);
    flmatCopy(w2, m);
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
    flmatCopy(t0, w0);
    Mat_BuildBasisXZ(t0, d, n);
    flmatInvert(inv0, t0);
    flmatMul(ik->m0, w0, inv0);
    d[0] = w2[12] - w1[12];
    d[1] = w2[13] - w1[13];
    d[2] = w2[14] - w1[14];
    len1 = Math_SafeSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    flmatCopy(t1, w1);
    Mat_BuildBasisXZ(t1, d, n);
    flmatInvert(inv1, t1);
    flmatMul(ik->m1, w1, inv1);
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

/* Places a character's skeleton every frame and keeps its feet on the floor. It poses the skeleton; when a leg chain is
   on (0x560 the left, 0x620 the right) it aims each chain at its foot and, where the floor under a foot is higher than
   the foot, lifts the foot to it, then places the bones again. The foot's height above the floor differs by character,
   and players and NPCs in condition 3 (set while status bit 8 is on; not named yet) use a second table. While a
   message scene (a scripted cutscene) plays (gGame.msgPlaying, seen here as D_0048BF88), or with no chain on, it only
   poses the skeleton. Players_PoseSkeletons and Enemies_PoseSkeletons call it every frame; the player sees feet rest
   on stairs and slopes.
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
    u8 want; /* match: (kept this way to rebuild the original exactly) a byte, as the original's floor kind is */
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
        /* match: (kept this way to rebuild the original exactly) both cases give 0xFF (any floor), as in the
           original */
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

/* Sets up the two leg chains of a character's model (bones 7 to 9 and 4 to 6), so the feet can follow the floor,
   with the knee hints 1 and -1 across (Char_PoseSkeletonWithFootIk sets new ones each frame) and the chains' angles
   D_00239E00 and D_00239E04 (turns in radians; their values are not listed here). It does nothing while a message
   scene plays. Model set-up calls it: initialize_or_restore_actor_slot_models and Msg_ApplyActorCommand (both
   games).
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
