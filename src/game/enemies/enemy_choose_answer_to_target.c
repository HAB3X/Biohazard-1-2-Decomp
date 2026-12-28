// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > enemies > enemy_choose_answer_to_target.c */
/* What an enemy does next about its target. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "enemy_choose_answer_to_target_decls.h"


/* match: (his file gives no note for these settings) */
#pragma pack(0)
/* Chooses an enemy's reaction code (0..5) toward its target from policy mode unkC27 (0..9), the target's distance
   and sight checks.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Enemy_ChooseAnswerToTarget(Thing *t, s32 range, s32 a, f32 far) {
    s32 result = 0;
    VictimPolicyView *p = (VictimPolicyView *)t->target;
    u16 r1;
    u16 r2;

    if (t == NULL) {
        return 0;
    }
    switch (t->unkC27) {
    case 0:
        if (Npc_MayInteractWith(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->targetDist > far) {
            result = 1;
        } else {
            result = 3;
        }
        break;
    case 2:
        if (t->targetDist > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            Npc_MayInteractWith(t, p, range, far, a) != 0 &&
            Enemy_Notices(p, t, 0x8000, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->targetDist < t->prevTargetDist && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
        } else {
            result = 3;
        }
        break;
    case 3:
        if (t->targetDist > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            Npc_MayInteractWith(t, p, range, far, a) != 0) {
            if (p->unkB9B == 2 || Enemy_Notices(p, t, 0x8000, far, a) != 0) {
                result = 4;
                break;
            }
        }
        if (t->targetDist < t->prevTargetDist && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
        } else {
            result = 3;
        }
        break;
    case 4:
        r1 = random_number(1) % 10;
        r2 = (random_number(1) & 3) + 3;
        if (Npc_MayInteractWith(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if ((t->act[0] == 3 || t->act[0] == 4) && r1 < r2) {
            result = 2;
        }
        break;
    case 5:
        r1 = random_number(1) % 10;
        r2 = (random_number(1) & 3) + 3;
        if (t->targetDist > 500.0f) {
            result = 1;
            break;
        }
        if (Npc_MayInteractWith(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if ((t->act[0] == 3 || t->act[0] == 4) && r1 < r2) {
            result = 2;
        } else {
            result = 3;
        }
        break;
    case 6:
        r1 = random_number(1) % 10;
        r2 = (random_number(1) & 3) + 3;
        if (Npc_MayInteractWith(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if ((t->act[0] == 3 || t->act[0] == 4) && r1 < r2) {
            result = 2;
        }
        break;
    case 7:
        if (t->targetDist > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            Npc_MayInteractWith(t, p, range, far, a) != 0 &&
            Enemy_Notices(p, t, 0x8000, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->targetDist < t->prevTargetDist && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
            break;
        }
        if ((u8)p->motionKind == 0x80) {
            result = 5;
        } else {
            result = 3;
        }
        break;
    case 8:
        if (t->targetDist > 500.0f) {
            result = 1;
            break;
        }
        if ((random_number(1) & 1) != 0 &&
            Npc_MayInteractWith(t, p, range, far, a) != 0) {
            if (p->unkB9B == 2 || Enemy_Notices(p, t, 0x8000, far, a) != 0) {
                result = 4;
                break;
            }
        }
        if (t->targetDist < t->prevTargetDist && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
            result = 2;
            break;
        }
        if ((u8)p->motionKind == 0x80) {
            result = 5;
        } else {
            result = 3;
        }
        break;
    case 9:
        if ((f32)p->hp < 0.5f * (f32)p->maxHp) {
            if ((random_number(1) & 1) != 0 &&
                Npc_MayInteractWith(t, p, range, far, a) != 0 &&
                Enemy_Notices(p, t, 0x8000, far, a) != 0) {
                result = 4;
                break;
            }
            if ((u8)p->motionKind == 0x80) {
                result = 5;
            } else {
                result = 3;
            }
        } else {
            if (t->targetDist > 500.0f) {
                result = 1;
                break;
            }
            if (t->targetDist < t->prevTargetDist && (u8)p->motionKind > 0 && (u8)p->motionKind < VER(5, 4)) {
                result = 2;
                break;
            }
            if ((random_number(1) & 1) != 0) {
                result = 1;
            } else {
                result = 2;
            }
        }
        break;
    case 1:
    default:
        if (Npc_MayInteractWith(t, p, range, far, a) != 0) {
            result = 4;
            break;
        }
        if (t->targetDist > far) {
            result = 1;
        }
        break;
    }
    return result;
}
#pragma pack reset
