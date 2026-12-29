/* BOTH GAMES | game > enemies > enemies.c */
/* The Queen Leech: keeping something fixed to one bone of its body. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "rusted_rods.h"
#include "enums/actor_type.h"
#include "enums/enemy_type.h"

/* The place and turn of bone 17 of p's skeleton, as the drawing code keeps it. */
#define BONE_17(p) (((Mat44 **)((u8 *)(p)->model + 0x820))[17])

/* Puts an object on bone 17 of the Queen Leech, turned as the bone is.

   When the game runs it: once a frame while the enemies' skeletons are posed (Enemies_PoseSkeletons), for an object
   that rides on the Queen Leech. (The code first copies the Queen Leech into the place named for the rusted rods'
   owner, gRustedRodsOwner, and reads it from there.)
   In: o, the object. Out: nothing. Nothing happens when there is no Queen Leech (an enemy of type 19) in the room. */
void QueenLeech_AttachAtBone(DrawObjFull *o) {
    DrawObjFull *p;

    if ((gRustedRodsOwner = gQueenLeech) != NULL) {
        p = gRustedRodsOwner;
        if (p->type == ACTOR_TYPE_ENEMY && p->kind == ENEMY_QUEEN_LEECH) {
            *(Vec3 *)o->pos = *(Vec3 *)BONE_17(p)->m[3];
            *(Mat44 *)o->mtx = *BONE_17(p);
        }
    }
}
