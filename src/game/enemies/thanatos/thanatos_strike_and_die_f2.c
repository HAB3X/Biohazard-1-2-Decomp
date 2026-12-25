// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > thanatos > thanatos_strike_and_die_f2.c */
/* Thanatos in File 2: when it goes for a player at once, and how it dies. */

#include "common.h"
#include "thanatos_strike_and_die_f2.h"

/* Sometimes goes for a player at once: its target when that one stands over 100 units above or below it, else the first
   in its list it can go for, less often while its waits run. Returns 1 when it does (action 2, step 3).
   File 2 only. */
s32 Thanatos_ScriptedTryRetarget(ActorF2 *o) {
    s8 r;
    s16 i;
    s16 busy;
    f32 dy;

    if ((u8)func_006DE5A0() == 0) {
        return 0;
    }
    if (o->unkD68 != 0) {
        return 0;
    }
    if ((random_number(1) & 0xF) < 8 && Enemy_CanTargetPlayerF2(o, (s16)D_0024B298->kind == 1) != 0) {
        dy = D_0024B298->pos[1] - o->pos[1];
        if (dy > 100.0f || dy < -100.0f) {
            o->act[0] = 2;
            o->act[1] = 3;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return 1;
        }
    }
    for (i = 0, busy = 0; i < 4; i++) {
        if (o->unkC00[i] != 0) {
            busy = 7;
        }
    }
    if ((random_number(1) & 0xF) < 8 - busy) {
        for (i = 0; i < 4; i++) {
            r = Enemy_CanTargetPlayerF2(o, o->unkBCE[i]);
            if (r == -1) {
                continue;
            }
            if (r == 1) {
                break;
            }
        }
        if (r == 1) {
            o->targetIndex = o->unkBCE[i];
            o->target = D_0024B298 = (ActorF2 *)&gPlayers[o->unkBCE[i]];
            o->act[0] = 2;
            o->act[1] = 3;
            o->act[2] = 0xFF;
            o->act[3] = 0;
            return 1;
        }
    }
    return 0;
}

/* Dies: marks its set, plays its fall, turned round when it was in the middle of a turn, then its last motion; after a
   second and a half it sets the event flag for it.
   File 2 only. */
void Thanatos_StepDieB(ActorF2 *o) {
    o->noHitTimer = 0xFF;
    o->contactFlags |= 1;
    o->moveFlags = 0xE;
    o->enemyFlags |= 0x201;
    D_0024B294 = (ActorF2 *)o->unk11C;
    switch (o->act[2]) {
    case 0:
        Enemy_RunHitReaction(o, o->kind);
        Player_CountHit(D_0024B294);
    case 0xFF:
        if (o->act[2] == 0xFF) {
            o->unkC54 = 0x46;
        }
        o->act[2] = 1;
        D_0071A04C[o->set].v = -1;
        gEnemySetsDead[o->set].v |= 1;
        if (D_00709540[0] == o->unk1F2 && o->motionTracks >= 40.0f) {
            o->rot[1] += -0x8000;
            flmatInit33((u8 *)((ModelPartsNext *)o->model)->parts[0] + 0x40);
        }
        Enemy_StartMotionForSet((Thing *)o, 0x16, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            o->act[2]++;
            o->timer0 = 90 / gFrameStep;
            Enemy_StartMotionForSet((Thing *)o, 0x1C, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (--o->timer0 <= 0) {
            o->act[2]++;
            if (o->unk4 == 0) {
                EvFlag_PutAsOurs(0x99, 1);
            }
        }
        break;
    default:
        o->moveFlags |= 1;
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}
