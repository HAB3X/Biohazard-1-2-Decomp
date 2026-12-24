/* FILE 2 ONLY | game > enemies > dog > dog_get_up_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: Dog_GetUpStepF2. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "enemy_ai.h"


s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Dog_ChangeMotion(ActorD *a, s32 motion, f32 start);
void Dog_StartAction(ActorD *a, s32 act, s32 step);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original passes these
   callees an argument register it did not set (a third value in a2, the character slot in a1), so they are declared
   without a prototype. */
void Enemy_SendChangedMessage();

/* File 2's version of Dog_GetUpStep: step 0 turns the dog by an amount that fits the motion it was in, starts motion
   0x21, sets its set's timer to 0xFF, gives it full health when it had none and clears its knock-down counter; when
   the motion ends, step 1 goes to action 1, step 7 if its angle is more than about a quarter turn out, else to step 6.
   File 2 only. */
void Dog_GetUpStepF2(ActorD *a) {
    s16 t;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->motion == 26) {
            a->rot[1] = a->rot[1] - 0x4000;
        } else if (a->motion == 30) {
            a->rot[1] = a->rot[1] + 0x16C1;
        } else if (a->motion == 21 || a->motion == 22) {
            a->rot[0] = -a->rot[0];
            a->rot[1] = a->rot[1] - 0x8000;
        }
        Dog_ChangeMotion(a, 0x21, 0.0f);
        gEnemySetTimer[a->set] = 0xFF;
        if (a->hp <= 0) {
            a->hp = a->maxHp;
            Enemy_SendChangedMessage(a, 8);
        }
        a->unkC4C = 0;
        gEnemySets[a->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            t = a->unkBF4;
            if (t >= 0x1556 || t < -0x1555) {
                Dog_StartAction(a, 1, 7);
                a->act[2] = 0;
                a->act[3] = 6;
                return;
            }
            Dog_StartAction(a, 1, 6);
        }
        break;
    }
}
