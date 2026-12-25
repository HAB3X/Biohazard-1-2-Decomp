/* FILE 2 ONLY | game > enemies > dog > dog_get_up_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: getting up (Dog_GetUpStepF2).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "enemy_ai.h"


s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Dog_ChangeMotion(ActorD *a, s32 motion, f32 start);
void Dog_StartAction(ActorD *a, s32 act, s32 step);
/* Code note: declared without its list of inputs, because the original calls it leaving two of its inputs as they
   happen to be; written with the list, the rebuilt game would not match byte for byte. The game plays the same. */
void Enemy_SendChangedMessage();

/* Action 4, step 2: the dog gets back up (animation 0x21, getting up).

   Pieces:
     0  turn it to fit the animation it lay down from (0x1A thrown back, 0x1E, or 0x15 and 0x16, which also flip it;
        written 26, 30, 21 and 22 in the code); start getting up; its set's wait timer is switched off (255, "off"). A
        dog with no health gets it all back and the others are told (message 8, its health). Its knock-down count and
        its set's "down" mark are cleared
     1  when the animation ends: with the target more than about 30 degrees to the side, turn to it (step 7), then
        watch (step 6); else watch it (step 6)
   Runs every frame of the step; you see the dog get back up. Angles: 0x10000 is a full turn.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_GetUpStep does not turn first and goes to steps 12 and 10.

   Games: File 2 only.
   Versions: Japanese. */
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
