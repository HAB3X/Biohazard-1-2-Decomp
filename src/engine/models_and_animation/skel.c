/* BOTH GAMES | engine > models and animation > skel.c */
/* SUBMAIN.BIN (the program that is always loaded): posing the characters' skeletons. A skeleton is the chain of bones
   inside a 3D model that its motion (animation) moves; each frame, and when a room is set up, the game puts every
   player's, NPC's (computer-controlled helper's) and enemy's skeleton at its place and size and poses it from its
   motion, so the player sees them move.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"
#include "partner_ai.h"
#include "engine_models_and_animation_decls.h"
#include "enums/actor_type.h"
extern Thing *D_0023BCCC; /* the thing being done */

extern Npc *gNpcList;             /* the NPCs */
extern Thing *gEnemyList;           /* the things */
void Model_AdjustRootY(void *o);
void Char_PoseSkeletonWithFootIk(void *o);
void Actor_PoseSkeleton(void *o);
void Char_PlaceHandItem(void *o, u8 item, s32 bone);
#ifdef VERSION_F2
void func_005A39E0(void *o);        /* (File 2, GAME.BIN) */
void Effect_FollowTargetBone();         /* (File 2, GAME.BIN) */
/* File 2's Thing is 0x18 longer from 0xB1C (include/object.h, OBJ_F2_B1C); include/thing.h doesn't carry
   that yet, so def is reached at its File 2 offset here. */
typedef struct {
    u8 unk0[0xBD2];
    u16 def;
} ThingDefView;
#define ACTOR_DEF(t) (((ThingDefView *)(t))->def)
#else
#define ACTOR_DEF(t) ((t)->def)
#endif

/* A model's first bone. */
#define SKELETON(model) (*(FlBone **)(model)->blockTable)

#define SKEL_SCALE(o) \
    flmatMakeScale(SKELETON((Slot1468 *)(o)->model)->local[0], (o)->scale[0], (o)->scale[1], (o)->scale[2])

/* For each of the eight player places in use: puts the skeleton at the player's position and size, poses it from its
   motion (with the feet set on the floor unless the player's moveFlags hold MOVE_KEEP_FLOOR or bit 0x10), and puts the
   items in both hands (bones 0x13 and 0xF). Runs every frame of play and when a room finishes loading.
   Name: worked out from what it does.

   How the games differ: File 2 first runs func_005A39E0 on each player.

   Games: Both games.
   Versions: Japanese. */
void Players_PoseSkeletons(void) {
    DrawObjFull *p;
    s32 i;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
#ifdef VERSION_F2
        func_005A39E0(p);
#endif
        p->unk80[0] = p->pos[0];
        p->unk80[1] = p->pos[1];
        p->unk80[2] = p->pos[2];
        SKEL_SCALE(p);
        Model_AdjustRootY(p);
        if (!(p->moveFlags & 0x12)) {
            Char_PoseSkeletonWithFootIk(p);
        } else {
            Actor_PoseSkeleton(p);
        }
        Char_PlaceHandItem(p, p->handItem, 0x13);
        Char_PlaceHandItem(p, p->otherHandItem, 0xF);
    }
}

/* The same for each NPC (computer-controlled character) in play, without the feet step, with one item in hand (bone
   0x13). Runs every frame of play and of a message scene.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npcs_PoseSkeletons(void) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        if (n->active == 0) {
            continue;
        }
        n->unk80[0] = n->pos[0];
        n->unk80[1] = n->pos[1];
        n->unk80[2] = n->pos[2];
        SKEL_SCALE(n);
        Model_AdjustRootY(n);
        Actor_PoseSkeleton(n);
        Char_PlaceHandItem(n, n->handItem, 0x13);
    }
}

/* The same for each enemy that is shown, with what some kinds need first: a floor-height fix for kinds 1 (unless its
   definition says not) and 0x1B, the Queen Leech's link to its bone (kind 0x38), and File 2's kinds 0x0F and 0x2A. The
   feet are set on the floor unless moveFlags holds 0x12 or the enemy's form is 2. Runs every frame of play and of a
   message scene.
   Name: worked out from what it does.

   How the games differ: File 2 also runs Effect_FollowTargetBone for kinds 0x0F and 0x2A, and reads the enemy's
   definition at File 2's place in the thing.

   Games: Both games.
   Versions: Japanese. */
void Enemies_PoseSkeletons(void) {
    for (D_0023BCCC = gEnemyList; D_0023BCCC != NULL; D_0023BCCC = D_0023BCCC->next) {
        if (D_0023BCCC->visible == 0) {
            continue;
        }
        D_0023BCCC->mtx[12] = D_0023BCCC->pos[0];
        D_0023BCCC->mtx[13] = D_0023BCCC->pos[1];
        D_0023BCCC->mtx[14] = D_0023BCCC->pos[2];
        flmatMakeScale(SKELETON(D_0023BCCC->model)->local[0], D_0023BCCC->scale[0], D_0023BCCC->scale[1],
                       D_0023BCCC->scale[2]);
        /* The work some kinds need before they are posed. Kind 1 runs on into kind 0x1B's height fix. */
        switch (D_0023BCCC->kind) {
        case 1:
            if (gThingKinds[D_0023BCCC->kind].defs[ACTOR_DEF(D_0023BCCC)].unk5 == 1) {
                break;
            }
        case 0x1B:
            Model_AdjustRootY(D_0023BCCC);
            break;
        case 0x38:
            if (D_0023BCCC->unk4 == 0) {
                QueenLeech_AttachAtBone(D_0023BCCC);
            }
            break;
#ifdef VERSION_F2
        case 0x0F:
        case 0x2A:
            Effect_FollowTargetBone();
            break;
#endif
        }
        /* Pose it: with the feet set on the floor, or straight from the motion. */
        if (!(D_0023BCCC->moveFlags & 0x12) && D_0023BCCC->form != 2) {
            Char_PoseSkeletonWithFootIk(D_0023BCCC);
        } else {
            Actor_PoseSkeleton(D_0023BCCC);
        }
    }
}

/* Poses one character's skeleton at its size, straight from its motion, when it is in use. Runs when the players move
   between rooms and in File 2's model viewer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Character_PoseSkeleton(DrawObjFull *o) {
    if (o->active != 0) {
        SKEL_SCALE(o);
        Model_AdjustRootY(o);
        Actor_PoseSkeleton(o);
    }
}

/* Turns the character's collision sphere's offset (sphere, the ball used to test what it touches) through its matrix
   (its turn), into sphereTurned, so the sphere follows the way it faces. Runs every frame for enemies and NPCs.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Character_TurnSphereCentre(DrawObjFull *o) {
    flvecApplyMat33(o->sphereTurned, o->unk1AC, (f32 *)o->unk50);
}

/* Poses the skeleton of o from its matrix (its place and turn, at 0x50) and its motion. Runs for each character the
   other functions here pose, and from the feet step.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Actor_PoseSkeleton(void *p) {
    DrawObjFull *o = p;
    void **b = (void **)((Slot1468 *)o->model)->blockTable;

    /* match: the original tests the object's type, and both branches pose the skeleton the same way. */
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        flCalcTransSI(*b, (f32 *)o->unk50);
        return;
    }
    flCalcTransSI(*b, (f32 *)o->unk50);
}
