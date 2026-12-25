/* FILE 1 ONLY | game > not sorted yet > func_005E30B0_f1.c */
/* File 1's alpha hunter: the step that puts it back to its start, and its answer to a hit.
   Games: File 1 only.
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
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "alpha_hunter_actions.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "func_005E30B0_f1_decls.h"
#include "enums/actor_type.h"

/* The two-byte value at 0x3E of an enemy set.
   match: (kept this way to rebuild the original exactly) it is reached through a name of its own; reached as a part
   of EnemySet, the game's code would come out in another order. */
typedef struct {
    s16 v;
    u8 pad2[0x5E];
} EnemySetHalf3E;
extern EnemySetHalf3E D_0071A06E[];
void Nav_GetNodePos(f32 *route, u8 node);

/* A step that puts an alpha hunter back to its start, hidden. Every frame of the step: walls do not stop it, nothing
   can hit it, players and partners do not aim at it, and it is not put on the floor. On its first frame only: it is
   hidden, stands, its enemy set's entry place goes back to the one it started with (set byte 0x43 into byte 0x24),
   the set's byte 0x3E gets its start delay's last three bits (0 to 7), it plays its first animation with no blend, it
   is placed at the route point nearest to it, the other players are told (event 0x1E), its colour goes back to plain
   white, and it moves on to action 7, step 3. No caller or table naming it was found in File 1's code (File 2's copy
   is in enemies/alpha_hunter/alpha_hunter_f2.c).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the first-frame test is written as a switch whose
   default returns; the game plays the same.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ResetStep(Thing *t) {
    t->moveFlags = 5; /* this frame: walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* marks 1 and 0x200: players' and partners' aim skips it; mark 8 (not known yet) */
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        gEnemySets[t->set].unk23[1] = gEnemySets[t->set].unk43[0];
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8;
        AlphaHunter_ChangeMotionNoBlend(t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0; /* (what this byte does is not known yet) */
        Nav_GetNodePos(t->goalPos, flGetHierarchySI(t->pos, -1)); /* the route point nearest to it */
        Enemy_SendChangedMessage(t, 0x1E);
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->act[0] = 7;
        t->act[1] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}
