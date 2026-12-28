// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_44_hurt_with_body_f2.c */
/* How File 2's enemy type 44 is hurt by a character it has taken inside it, who fights to break free. */

#include "common.h"
#include "enemy_type_44_hurt_with_body_f2.h"

/* Hurts enemy type 44 when a character it holds wins a round of the struggle: the first enemy joined to it loses a
   tenth of its full health, and it glows brighter, plays its motion 31 and makes one of two sounds. Nothing happens
   when it is dead or already glows as much as it can.
   Runs from Char_HurtHoldingEnemy.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy44_HurtByStruggle(ActorF2 *a) {
    Enemy44Part *o = (Enemy44Part *)a;

    if (o != NULL && o->active != 0 && o->kind == 0x2C) {
        if (o->hp <= 0) {
            /* match: a test that is never true: the original has two instructions of it left before it returns; a
               plain return is 62 instructions against 64. */
            a = NULL;
            if (a) {
                return;
            }
            return;
        }
        if (o->to < 1.0f && o->body != NULL) {
            o->to = Enemy44_HurtFirstPart(o, (s16)(o->body->maxHp / 10));
            Enemy44_StartGlowChange((ActorF2 *)o);
            o->timer0 = 120 / gFrameStep;
            Enemy44_StartTrackMotion((DrawObjFull *)o, 31, 2, 0.0f);
            request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 0x30, 0);
        }
    }
}
