// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_choose_next_step_f2.c */
/* What File 2's enemy type 44 does next. */

#include "common.h"
#include "enemy_type_44_choose_next_step_f2.h"

/* Chooses what to do next unless it was hit: answers a player who is near, or walks (seven times in eight) or
   stands.
   File 2 only. */
void Enemy44_ChooseNextStep(ActorF2 *o) {
    if ((s8)Enemy_CheckDeathOrHit(o) == 0) {
        o->prevAct[0] = o->act[0];
        o->prevAct[1] = o->act[1];
        if (gGame.playerNo == get_first_room_owner(o->room)) {
            if (((Enemy44Work *)o)->rest <= 0 && Enemy44_AnswerNearestPlayer(o) != 0) {
                return;
            }
        }
        o->act[0] = 1;
        {
            typedef enum { NO, YES } B; /* match: 0 and 1 as an enum; as plain numbers two instructions are missing */
            s32 r = random_number(1) & 7;

            o->act[1] = r == 0 ? NO : YES;
        }
        o->act[2] = 0;
        o->act[3] = 0;
        Enemy44_SetStepTimer(o);
        o->tellOthers = 1;
    }
}
