/* BOTH GAMES | game > enemies > thanatos > thanatos_walk_to_door.c */
/* Thanatos Tyrant (type 43): walking to the door to the next room (action 8, step 0). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "thanatos.h"


extern u8 gFrameStep;
extern f32 D_0023BFEC;
extern f32 D_0023BFE8;
extern f32 D_0023BFE4;
extern s16 D_00707EA6[];
extern s16 gSharedLoopCounter;
extern void *D_0023BFF4;
extern DrawObjFull gPlayers[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 resolve_interaction_pose_through_two_id_banks_candidate(s32 id, Thing *t, Vec3 *pos, s32 *yaw, s32 z);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
s16 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
s8 Enemy_FindNextRouteDoorPose(Thing *t, u8 *id, s32 *yaw, Vec3 *pos);
u8 resolve_actor_route_goal_with_trace(Thing *t, Vec3 *goal, Vec3 *from, f32 *pos);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Thanatos_IsRouteSetToDoor(Thing *t);
void Thanatos_PickAttack(Thing *t);

#ifdef VERSION_F2
/* File 2's Thanatos has its own versions of these three. */
s32 func_006D0950(Thing *t);
void Thanatos_PickAttack(Thing *t);
s16 func_00613E30(Thing *t, void *pos, s32 a, u16 view, s32 b);
#define Thanatos_IsRouteSetToDoor func_006D0950
#define Thanatos_PickAttack Thanatos_PickAttack
#define periodically_recompute_target_heading_and_return_limited_turn_step_candidate func_00613E30
#endif

/* Action 8, step 0: walks to the door to the next room, from route point to route point, and starts step 1 when it gets
   there. The first player it notices within 170 becomes its target instead. File 2 calls its own versions of three
   helpers.
   Both games. */
void Thanatos_WalkToDoorStep(Thing *t) {
    ThanatosDoorLinkView *v = (ThanatosDoorLinkView *)t;
    ThanatosGoalView *g = (ThanatosGoalView *)t;

    switch (t->act[2]) {
    case 0xFF:
        if (Enemy_FindNextRouteDoorPose(t, &v->link, &v->savedYaw, &v->saved) == 0) {
            func_006C4410(t);
            return;
        }
        t->tellOthers = 0x47;
        goto start;   /* match: sub-steps 0xFF and 0 share one copy of the block below */
    case 0:
        if (resolve_interaction_pose_through_two_id_banks_candidate(v->link, t, &v->saved, &v->savedYaw, 0) == 0) {
            return;
        }
    start:
        t->act[2] = 1;
        t->unkD68 = 0;
        g->goal = v->saved;
        t->timer1 = 600 / gFrameStep;
        t->node = t->nextNode;
        t->nextNode = resolve_actor_route_goal_with_trace(t, &g->goal, &v->saved, t->pos);
        if (Thing_IsInView(t, (f32 *)&g->goal, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        if (D_00707EA6[0] != (u16)t->layers[0].motion) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        for (gSharedLoopCounter = 0; gSharedLoopCounter < 4; gSharedLoopCounter++) {
            if (gate_related_actor_admission_by_room_owner_authority_candidate(t, &gPlayers[gSharedLoopCounter],
                    0x4718, VER(0, 0x14),
                                                                               170.0f)) {
                D_0023BFF4 = &gPlayers[gSharedLoopCounter];
                t->target = D_0023BFF4;
                t->targetIndex = gSharedLoopCounter;
                Thanatos_PickAttack(t);
                return;
            }
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    D_0023BFEC = g->goal.x - t->pos[0];
    D_0023BFE8 = g->goal.z - t->pos[2];
    D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
    if (D_0023BFE4 <= 100.0f) {
        if (Thanatos_IsRouteSetToDoor(t) != 0) {
            t->act[0] = 8;
            t->act[1] = 1;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        t->node = t->nextNode;
        t->nextNode = resolve_actor_route_goal_with_trace(t, &g->goal, &v->saved, t->pos);
        t->timer1 = 600 / gFrameStep;
    }
    if (VER(t->targetHidden, (s8)t->targetHidden) != 0) {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                                                                                                  t->turnSpeed2, 0xE38,
                                                                                                          0);
    } else {
        t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
            t->turnSpeed, 0x6AA4, t->unkC84);
    }
}
