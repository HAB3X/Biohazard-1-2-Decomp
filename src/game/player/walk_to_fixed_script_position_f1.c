/* FILE 1 ONLY | game > player > walk_to_fixed_script_position_f1.c */
/* How an NPC of File 1 walks to a fixed place of a script. */

#include "common.h"
#include "npc.h"
#include "walk_to_fixed_script_position_f1_decls.h"

/* Gives the NPC a way to go, from its first step, unless it is being moved by a script (status bit 0x80000).
   Games: File 1 only.
   Versions: Japanese. */
static inline void set_way(Npc *n, s32 way) {
    if (!(n->status & 0x80000)) {
        if (n->way != way) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->wayStep[0] = 0;
        }
        n->way = way;
        n->visible = 1;
    }
}

/* Starts a scripted way to go, from its first step.
   Games: File 1 only.
   Versions: Japanese. */
static inline void start_way(Npc *n, s32 way) {
    if (n->way != way) {
        n->act[0] = 2;
        n->act[1] = 0;
        n->act[2] = 0;
        n->act[3] = 0;
        n->wayStep[0] = 0;
    }
    n->visible = 1;
    n->way = way;
}

/* Walks an NPC (model 0x64) to a fixed place of the room (D_006FB850), way 2, while it is more than 50 units away.
   Within 50 units it starts way 0xE and makes a second place (D_006FB860) the goal of that.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
void Npc_WalkToFixedSpot(Npc *n) {
    Vec3 spot = D_006FB850;
    Vec3 next = D_006FB860;
    f32 d;
    f32 y;
    f32 z;

    /* match: the height and depth go through y and z, and are taken from them again below. Copied straight from spot,
       2 instructions more; as a whole Vec3, 1 fewer. */
    n->scriptGoal[0] = spot.x;
    n->scriptGoal[1] = y = spot.y;
    n->scriptGoal[2] = z = spot.z;
    d = Char_GetDistance(n, n->scriptGoal);
    n->scriptStep[2] = 0;
    if (50.0f > d) {
        n->scriptStep[2] = 1;
    }
    switch (n->scriptStep[2]) {
    case 0:
        set_way(n, 2);
        n->scriptGoal[0] = spot.x;
        n->scriptGoal[1] = y;
        n->scriptGoal[2] = z;
        Npc_WalkTo(n, n->scriptGoal);
        break;
    case 1:
        n->scriptStep[2]++;
        n->scriptKind = 1;
        start_way(n, 0xE);
        if (n->way != 0xE) {
            Npc_SendActionToOthers(n, 1);
        }
        /* fallthrough */
    case 2:
        *(Vec3 *)n->walkGoal = next;
        /* @bug: the others are never told that the way has ended. The step is worked out again from the distance at
           every call, so this runs only straight after the step above, which has just set scriptKind to 1. */
        if (n->scriptKind == 0) {
            Npc_SendActionToOthers(n, 1);
        }
        break;
    }
}
