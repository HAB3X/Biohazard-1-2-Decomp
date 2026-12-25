/* BOTH GAMES | game > enemies > zombie > zombie_chase_in_home_circle.c */
/* Zombie (type 1): the chase that keeps it inside its home circle (Zombie_ChaseInHomeCircle).

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"
#include "gamedecl.h"
#include "zombie_home.h"
#include "alpha_hunter_actions.h"
#include "gamma_hunter_actions.h"
#include "zombie_f1.h"

/* The script argument the chase tests. */
typedef struct {
    u8 pad0[VER(0xD62, 0xD7A)];
    s16 arg0;           /* 0xD62 / 0xD7A */
} ChaseArgView;


/* Action 1, step 19 (Zombie_ChaseDirect), piece 2: the zombie chases its target but stays inside its home circle
   (D_006E5380, its row picked by its variant unkBA7: a centre and a radius in game units). It walks at its speed
   (times unkC40, its motion speed) and turns to its goal. When the target is in front of it (inside half its view each
   side) and within 100 game units, it ends the action and chooses again. When it has no target (enemy mark 0x800
   off) or has left the circle: chasing with its walk (arg0, the motion it chases with, the field at 0xD62; 5 in
   File 1, 2 in File 2) it ends the action, chasing with anything faster it rushes (step 5, Zombie_Rush). When its
   plays of the motion (timer1) run out it ends the action.
   Runs every frame it is in that piece; you see it chase a player but turn back at the edge of its patch.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: BEHAVIOUR (action 1, step 0x13 home-limited chase)
void Zombie_ChaseInHomeCircle(Thing *t) {
    ChaseArgView *v = (ChaseArgView *)t;
    s8 anim;
    f32 dx;
    f32 dz;
    f32 r;
    f32 dist;
    s16 halfSight;

    anim = Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40 * gEnemySpeeds[t->speedRow][1]);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, t->goalPos, t->turnSpeed);
    dx = (f32)D_006E5380[t->unkBA7].x - t->pos[0];
    dz = (f32)D_006E5380[t->unkBA7].z - t->pos[2];
    r = (f32)D_006E5380[t->unkBA7].radius;
    dist = Math_SafeSqrt(dx * dx + dz * dz);
    halfSight = (u32)t->sightAngle >> 1;
    if (t->targetAngle >= -halfSight && t->targetAngle <= halfSight && t->targetDist < 100.0f) {
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) {
        if (v->arg0 != VER(5, 2)) {
            Enemy_EnterAction(t, 1, 5);
        } else {
            Enemy_EndAction(t);
        }
    } else if (dist > r) {
        if (v->arg0 != VER(5, 2)) {
            Enemy_EnterAction(t, 1, 5);
        } else {
            Enemy_EndAction(t);
        }
    } else if (anim == 1 && --t->timer1 <= 0) {
        Enemy_EndAction(t);
    }
}
