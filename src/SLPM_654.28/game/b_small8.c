/* GAME.BIN (File 1 only): small actor, job and script functions (eighth pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"

extern s8 D_0023BF64;
extern Thing *D_0023BFF4;
extern void (*D_0023B290[2])(Thing *);
extern void (*D_00707AF8[])(Thing *);
extern void (*D_00708290[])(Thing *);
extern void (*D_00708230[])(Thing *);
extern s16 D_0023B378[4];
extern Vec3 D_00708420[];
extern s8 D_0023B2EE[8];
extern s8 D_0023B310[8];
extern s16 D_0023C000;
extern s16 D_0023C034;
extern u8 D_00476DD0[];
extern void (*D_006FC130[])(Thing *);

s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, u8 b);
void *memset(void *dst, s32 c, u32 n);
void func_006C4410(void);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
s32 Thing_PickTarget(Thing *t, s32 range);
void func_006C4640(Thing *t);
s32 is_idle(void);
void spawn_yaw_effect5c_then_selector5_directional_burst_candidate(Vec3 *pos, s32 yaw);
void request_bank2_sound_remapped(f32 *pos, s32 a);
void Job_Clear(Job *j);

/* Clears one 0x38-byte record and counts it off, when it exists and is in use. */
s32 func_006808F0(u8 *p) {
    if (D_0023BF64 <= 0) {
        return 0;
    }
    if (p != NULL && *p != 0) {
        memset(p, 0, 0x38);
        D_0023BF64--;
        return 1;
    }
    return 0;
}

/* Tells whether two stored positions of the actor are equal. */
u8 func_006C08F0(Thing *t) {
    if (FIELD(t, f32, 0xD14) != FIELD(t, f32, 0xC44)) {
        return 0;
    }
    if (FIELD(t, f32, 0xD18) != FIELD(t, f32, 0xC48)) {
        return 0;
    }
    return FIELD(t, f32, 0xD1C) == FIELD(t, f32, 0xC4C);
}

/* Tells whether two stored positions of the actor are equal. */
u8 func_006C0950(Thing *t) {
    if (FIELD(t, f32, 0xABC) != FIELD(t, f32, 0xC44)) {
        return 0;
    }
    if (FIELD(t, f32, 0xAC0) != FIELD(t, f32, 0xC48)) {
        return 0;
    }
    return FIELD(t, f32, 0xAC4) == FIELD(t, f32, 0xC4C);
}

/* Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it
   has no target. */
void func_006C23B0(Thing *t) {
    Thing *v = FIELD(t, Thing *, 0x24);

    D_0023BFF4 = v;
    if (v == 0) {
        func_006C4410();
        return;
    }
    D_0023B290[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Ends the actor's task when it finds a target; otherwise sets its stop bit and runs the handler for its substate. */
void func_006C09B0(Thing *t) {
    if (Thing_PickTarget(t, 0xFA) != 0) {
        func_006C4640(t);
        return;
    }
    t->parts[33] |= 1;
    D_00707AF8[t->act[1]](t);
    PlayerFlag_Put(0x50, 1, 0);
}

/* Runs the handler for the actor's type: the idle handler when the game is idle and the actor has a part set, the
   normal one otherwise. */
void func_006C7740(Thing *t) {
    if (is_idle() == 1 && t->parts[12] != 0) {
        D_00708290[t->type](t);
        return;
    }
    D_00708230[t->type](t);
}

/* Spawns an effect for each of a job's five arguments that is set, plays a sound and ends the job. */
void func_006CC440(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        s32 n = j->args[i];

        if (n != 0) {
            n--;
            spawn_yaw_effect5c_then_selector5_directional_burst_candidate(&D_00708420[n], D_0023B378[n]);
        }
    }
    request_bank2_sound_remapped(NULL, 0xA5);
    Job_Clear(j);
}

/* Finds which of the four players is in front of the actor within its range and returns its index, or -1 when none
   is. */
s8 func_006C4A00(Thing *t) {
    u8 *p = D_00476DD0;

    t->rot[1] ^= -0x8000;
    for (D_0023C000 = 0; D_0023C000 < 4; D_0023C000++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= -0x8000;
            return D_0023C000;
        }
        p += 0x10E0;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* Finds which of the four players is in front of the actor within its range and returns its index, or -1 when none
   is. */
s8 func_006D3F80(Thing *t) {
    u8 *p = D_00476DD0;

    t->rot[1] ^= -0x8000;
    for (D_0023C034 = 0; D_0023C034 < 4; D_0023C034++) {
        if (gate_related_actor_admission_by_room_owner_authority_candidate(t, p, 0x5550, 0x14, 500.0f)) {
            t->rot[1] ^= -0x8000;
            return D_0023C034;
        }
        p += 0x10E0;
    }
    t->rot[1] ^= -0x8000;
    return -1;
}

/* Puts the actor in action 7, picks its substate by its scenario and table, and moves it to its saved position and
   facing. */
void func_006C0840(Thing *t) {
    t->act[0] = 7;
    t->act[1] = 0;
    t->act[2] = 0xFF;
    t->act[3] = 0;
    switch (t->scenario) {
    case 0x50:
        if (D_0023B2EE[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_0023B310[FIELD(t, u8, 0xD6C)] == 1) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)t->pos = FIELD(t, Vec3, 0xD14);
    t->rot[1] = FIELD(t, s16, 0xD4C);
}

/* Picks the actor's target and runs the handler for its current substate. */
void evaluate_actor_6c_primary_one_policy(Thing *t) {
    func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0x18);
    D_006FC130[t->act[1]](t);
}
