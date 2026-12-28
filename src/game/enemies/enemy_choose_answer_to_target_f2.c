// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_choose_answer_to_target_f2.c */
/* What an enemy of File 2 does next about its target. */

#include "common.h"
#include "enemy_choose_answer_to_target_f2.h"

/* Chooses by the enemy's character and how near the target is: 1 goes nearer, 2 attacks, 3 waits, 4 does what it is
   there for,
   5 something special, 0 nothing.
   File 2 only. */
s32 Enemy_ChooseAnswerToTarget(ChoosingEnemy *o, u32 range, s32 kind, f32 far) {
    s32 r;
    ChoosingEnemy *who;
    u16 a;
    u16 b;

    r = 0;
    who = o->target;
    if (o == NULL) {
        return 0;
    }
    switch (o->policy) {
    case 0:
        if (Npc_MayInteractWith(o, who, range, far, kind) != 0) {
            r = 4;
            goto end;
        }
        if (!(o->dist <= far)) {
            r = 1;
            break;
        }
        r = 3;
        break;
    case 2:
        if (!(o->dist <= 500.0f)) {
            r = 1;
            break;
        }
        if (((u16)random_number(1) & 1) && Npc_MayInteractWith(o, who, range, far, kind) != 0 &&
            Enemy_Notices(who, o, 0x8000, far, kind) != 0) {
            r = 4;
            break;
        }
        if (o->dist < o->reach && who->motionKind > 0 && who->motionKind < 4) {
            r = 2;
            break;
        }
        r = 3;
        break;
    case 3:
        if (!(o->dist <= 500.0f)) {
            r = 1;
            break;
        }
        if (((u16)random_number(1) & 1) && Npc_MayInteractWith(o, who, range, far, kind) != 0 &&
            (who->condition == 2 || Enemy_Notices(who, o, 0x8000, far, kind) != 0)) {
            r = 4;
            break;
        }
        if (o->dist < o->reach && who->motionKind > 0 && who->motionKind < 4) {
            r = 2;
            break;
        }
        r = 3;
        break;
    case 4:
        a = (u16)random_number(1) % 10;
        b = ((u16)random_number(1) & 3) + 3;
        if (Npc_MayInteractWith(o, who, range, far, kind) != 0) {
            r = 4;
            break;
        }
        if ((o->act[0] == 3 || o->act[0] == 4) && a < b) {
            r = 2;
            break;
        }
        break;
    case 5:
        a = (u16)random_number(1) % 10;
        b = ((u16)random_number(1) & 3) + 3;
        if (!(o->dist <= 500.0f)) {
            r = 1;
            break;
        }
        if (Npc_MayInteractWith(o, who, range, far, kind) != 0) {
            r = 4;
            break;
        }
        if ((o->act[0] == 3 || o->act[0] == 4) && a < b) {
            r = 2;
            break;
        }
        r = 3;
        break;
    case 6:
        a = (u16)random_number(1) % 10;
        b = ((u16)random_number(1) & 3) + 3;
        if (Npc_MayInteractWith(o, who, range, far, kind) != 0) {
            r = 4;
            break;
        }
        if ((o->act[0] == 3 || o->act[0] == 4) && a < b) {
            r = 2;
            break;
        }
        break;
    case 7:
        if (!(o->dist <= 500.0f)) {
            r = 1;
            break;
        }
        if (((u16)random_number(1) & 1) && Npc_MayInteractWith(o, who, range, far, kind) != 0 &&
            Enemy_Notices(who, o, 0x8000, far, kind) != 0) {
            r = 4;
            break;
        }
        if (o->dist < o->reach && who->motionKind > 0 && who->motionKind < 4) {
            r = 2;
            break;
        }
        if (who->motionKind == 0x80) {
            r = 5;
            break;
        }
        r = 3;
        break;
    case 8:
        if (!(o->dist <= 500.0f)) {
            r = 1;
            break;
        }
        if (((u16)random_number(1) & 1) && Npc_MayInteractWith(o, who, range, far, kind) != 0 &&
            (who->condition == 2 || Enemy_Notices(who, o, 0x8000, far, kind) != 0)) {
            r = 4;
            break;
        }
        if (o->dist < o->reach && who->motionKind > 0 && who->motionKind < 4) {
            r = 2;
            break;
        }
        if (who->motionKind == 0x80) {
            r = 5;
            break;
        }
        r = 3;
        break;
    case 9:
        if ((f32)who->health < 0.5f * (f32)who->healthMax) {
            if (((u16)random_number(1) & 1) && Npc_MayInteractWith(o, who, range, far, kind) != 0 &&
                Enemy_Notices(who, o, 0x8000, far, kind) != 0) {
                r = 4;
                break;
            }
            if (who->motionKind == 0x80) {
                r = 5;
                break;
            }
            r = 3;
            break;
        }
        if (!(o->dist <= 500.0f)) {
            r = 1;
            break;
        }
        if (o->dist < o->reach && who->motionKind > 0 && who->motionKind < 4) {
            r = 2;
            break;
        }
        if (((u16)random_number(1) & 1)) {
            r = 1;
            break;
        }
        r = 2;
        break;
    case 1:
    default:
        if (Npc_MayInteractWith(o, who, range, far, kind) != 0) {
            r = 4;
            break;
        }
        if (!(o->dist <= far)) {
            r = 1;
        }
        break;
    }
end:
    return r;
}
