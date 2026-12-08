#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"
#include "ctrl.h"

/* One 0x1100 byte player record (only its address is used here). */
typedef struct {
    u8 pad[0x1100];
} PlayerRec;

/* A job that sends one player's actor an interaction code: its step at 4, a countdown at 0xC, the proxy id at 0x60 and the player at 0x100. */
typedef struct {
    u8 pad00[4];
    s8 step; /* 0x04 */
    u8 pad05[7];
    s16 timer; /* 0x0C */
    u8 pad0E[0x60 - 0xE];
    u8 proxy; /* 0x60 */
    u8 pad61[0x100 - 0x61];
    u8 player; /* 0x100 */
} ProxyJob;

/* An actor that returns to a home position: the position at 0xD2C, the heading at 0xD64 and an index at 0xD88. */
typedef struct {
    u8 pad00[0xD2C];
    Vec3 home; /* 0xD2C */
    u8 padD38[0xD64 - 0xD38];
    s16 homeYaw; /* 0xD64 */
    u8 padD66[0xD88 - 0xD66];
    u8 index; /* 0xD88 */
} HomeActor;

extern s8 D_24A2F6[4];
extern s8 D_24A318[4];

/* The menu's copy of the controls: the local player's buttons, the repeating buttons and the two sticks. */
typedef struct {
    u8 pad00[0x32C2];
    s16 buttons; /* 0x32C2 */
    s16 repeat; /* 0x32C4 */
    s16 rx; /* 0x32C6 */
    s16 lx; /* 0x32C8 */
    s16 ry; /* 0x32CA */
    s16 ly; /* 0x32CC */
    s16 rmag; /* 0x32CE */
    s16 lmag; /* 0x32D0 */
} MenuInput;

/* One player record as the controls see it: the buttons pressed are its first word. */
typedef struct {
    u32 pressed; /* 0x00 */
    u8 pad04[0x1100 - 4];
} PlayerButtons;

extern MenuInput D_00720BE0;
extern Ctrl D_003063E0;
extern PlayerButtons D_0047CCC0[];
extern u8 D_004912BD[];
extern s32 D_00491360[];
extern s16 D_00723EA0[];
extern PlayerRec D_00476DD0[];
extern void *D_24B2EC;
extern void (*D_00750160[])(ActorF2 *a);
extern s16 D_0071A140[];
extern s16 D_0071A146[];
extern u8 D_0023BF7C;
extern s32 D_0048FFF8[];
void activate_actor_animation_track_banks(ActorF2 *a);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_006F21E0(ActorF2 *a, s32 motion);
void *memset(void *dst, s32 c, u32 n);
void func_00708430(ActorF2 *a);
void func_00708780(ActorF2 *a);
s32 func_00708350(ActorF2 *a);
s32 gate_related_actor_admission_by_room_owner_authority_candidate(ActorF2 *a, void *p, s32 c, s32 d, f32 range);
void Job_Clear(void *j);
s32 func_006B37F0(void);
u8 func_006B3580(ActorF2 *a);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_005B29C0(ActorF2 *a, s32 b);
s32 is_session_submode_1_or_2(void);
void find_linked_interaction_proxy_kind_one_by_id_candidate(s32 id, s32 player);
void publish_actor_pending_interaction_code_candidate(ActorF2 *a, s32 code);
void func_006BBB60(ActorF2 *a, s32 b, s32 c);
void func_006BBF30(ActorF2 *a, s32 b);

/* When the actor's target is in state 0xB0, moves the actor to action step 2 with a 3 frame wait and starts its animation banks; otherwise counts down and, at zero, hands over and drops the actor's flag 0x2000. */
void func_006CB4C0(ActorF2 *a) {
    ActorF2 *target = (ActorF2 *)a->target;
    s16 timer;

    if (target->unk54B == 0xB0) {
        a->act[2] += 2;
        a->unkE = 3;
        if (a->unkC57 != 0) {
            func_006BBF30(a, 4);
        } else {
            func_006BBF30(a, 7);
        }
        activate_actor_animation_track_banks(a);
        target->unkB36 = 0x62;
        return;
    }
    timer = a->unk10 - 1;
    a->unk10 = timer;
    if (timer <= 0) {
        func_006BBB60(a, 3, 0);
        a->unkCB0 &= ~0x2000;
    }
}

/* Moves to the next action step, sets a blend length from the frame rate and starts turning the actor back by its yaw over that time. */
void func_006F5200(ActorF2 *a) {
    u8 step = a->act[2];

    a->act[2] = step + 1;
    a->unk115 |= 1;
    a->unkE = 0xA / D_0023BF7C;
    func_003405D0((f32 *)&a->unkCC, &a->unkD18, 1.0f / (f32)(a->unkE + 1));
    a->unk98 = (f32)-a->rot[0] / (f32)a->unkE;
}

/* Puts the actor into its start pose: builds its matrix from its rotation, clears its counters and flags and starts action 4 (hidden) when the global flag 0x200000 is set, otherwise action 1. */
void func_006F2010(ActorF2 *a) {
    func_00340310(a->rot[0], a->rot[1], a->rot[2], a->unk50);
    a->visible = 1;
    a->unkC9C = 0;
    a->unk520 = -1;
    a->unk1A8 = 0;
    a->unk1D8 = 0;
    memset(&a->unkBFC, 0, 4);
    memset(&a->unkC, 0, 8);
    func_006F21E0(a, 0);
    if (D_0048FFF8[0] & 0x200000) {
        a->act[0] = 4;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->visible = 0;
        return;
    }
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Once, hands the player's actor the interaction proxy named by the job (its position and heading become the proxy's), then waits 150 frames and ends the job. */
void func_006E7BD0(ProxyJob *job) {
    ActorF2 *a;
    s16 left;

    if (job->step == 0) {
        a = (ActorF2 *)&D_00476DD0[job->player];
        find_linked_interaction_proxy_kind_one_by_id_candidate(job->proxy, job->player);
        a->unkAC8 = a->rot[1];
        *(Vec3 *)a->unkABC = *(Vec3 *)a->pos;
        a->unkACC = 100.0f;
        a->unkAEA = 0;
        publish_actor_pending_interaction_code_candidate(a, 0x1D);
        job->step = 1;
        job->timer = 0x96;
    }
    left = job->timer - 1;
    job->timer = left;
    if (left < 0) {
        Job_Clear(job);
    }
}

/* Starts action 7 and picks its step from a per-slot table for the scenarios 4, 0x50 and 0x56, then puts the actor back at its home position and heading. */
void func_006D0830(ActorF2 *a) {
    HomeActor *h = (HomeActor *)a;

    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0xFF;
    a->act[3] = 0;
    switch (a->unk1E2) {
    case 0x4:
    case 0x50:
        if (D_24A2F6[h->index] == 1) {
            a->act[1] = 0;
        } else {
            a->act[1] = 1;
        }
        break;
    case 0x56:
        if (D_24A318[h->index] == 1) {
            a->act[1] = 0;
        } else {
            a->act[1] = 1;
        }
        break;
    }
    *(Vec3 *)a->pos = h->home;
    a->rot[1] = h->homeYaw;
}

/* Follows the actor's target: with no target runs func_00708430; when the target gate admits it hands over to func_00708780; otherwise runs the handler for the current step. */
void func_00705610(ActorF2 *a) {
    void *target = a->target;

    D_24B2EC = target;
    if (target == NULL) {
        func_00708430(a);
        return;
    }
    if (func_00708350(a) != 0 && a->unk1F2 != D_0071A140[0] && a->unk1F2 != D_0071A146[0] && gate_related_actor_admission_by_room_owner_authority_candidate(a, D_24B2EC, 0x4718, 0xE, 100.0f) != 0) {
        func_00708780(a);
        return;
    }
    D_00750160[a->act[1]](a);
}

/* Copies the local player's buttons (or the first player's when the session is not mode 1 or 2) and the current controller state into the menu's input record. */
void func_006BBA00(void) {
    Ctrl *c;
    MenuInput *in;

    in = &D_00720BE0;
    c = &D_003063E0;
    D_00723EA0[0] = D_00491360[0];
    if (is_session_submode_1_or_2() == 1) {
        in->buttons = D_0047CCC0[D_004912BD[0]].pressed;
    } else {
        in->buttons = D_0047CCC0[0].pressed;
    }
    in->repeat = c->repeat;
    in->rx = c->rx;
    in->ry = c->ry;
    in->rmag = c->rmag;
    in->lx = c->lx;
    in->ly = c->ly;
    in->lmag = c->lmag;
}

/* Keeps the actor at or above its floor limit, finds the floor 500 units above its position down to it, and starts func_005B29C0 when it dropped through that floor this frame. */
void func_006F5440(ActorF2 *a) {
    u8 kind;
    Vec3 probe;

    if (a->unk174 != 0xFF) {
        if (!(a->unk170 < a->pos[1])) {
            a->pos[1] = a->unk170;
        }
    }
    probe = *(Vec3 *)a->pos;
    probe.y += 500.0f;
    a->unkD40 = Coll_GetFloorHeight(&probe.x, &kind, 0x81);
    if (kind == 0x81) {
        if (!(a->prevPos[1] <= a->unkD40) && a->pos[1] <= a->unkD40) {
            func_005B29C0(a, 0);
        }
    }
}

/* While the room check passes and the action step is 0, counts down the wait; when it ends, picks a target slot: with one found it starts action 2, otherwise it waits again for 180 frames scaled by the frame rate. */
void func_006B2F50(ActorF2 *a) {
    s16 wait;

    if (func_006B37F0() & 0xFF) {
        switch (a->act[2]) {
        case 0:
            wait = a->unkC - 1;
            a->unkC = wait;
            if (wait <= 0) {
                a->unkC43 = func_006B3580(a);
                if (a->unkC43 != 0xFF) {
                    a->act[0] = 2;
                    a->act[1] = 0;
                    a->act[2] = 0;
                    a->act[3] = 0;
                    a->unk12 = 1;
                    a->unkC54 = 0x37;
                    return;
                }
                a->unkC = 0xB4 / D_0023BF7C;
            }
            break;
        }
    }
}
