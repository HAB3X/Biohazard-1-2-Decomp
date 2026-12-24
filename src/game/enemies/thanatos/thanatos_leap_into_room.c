/* BOTH GAMES | game > enemies > thanatos > thanatos_leap_into_room.c */
/* Thanatos leaping into a room. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "options.h"
#include "thanatos_leap_into_room_decls.h"
#include "enums/scenario.h"

/* Its entrance by a leap into the room. It waits out its timer (at once when bit 31 of D_0048ADA0 is set), shows
   itself with motion 0x11, marks its enemy set released, sets event flag 0x9F and aims at (4800, 0, 8700). Then it
   leaps 22 ahead and 32 up, falling 2 a frame (D_00707B70 to D_00707B7C; the first values set are overwritten), lands
   on its floor with motion 0xF and effect 0x81, and picks its next action once the motion and a short wait are over.
   Meanwhile it sets event flag 0x42 after 6 frames and player flag 0x50 30 frames after that.
   File 2 keeps its goal and fall speed 0x1C further on, and leaves flag 0x50 alone in scenarios 0x15 to 0x17.
   Both games. */
void Thanatos_LeapIntoRoom(Thing *t) {
    ThanatosLeapView *v = (ThanatosLeapView *)t;
    Mat44 m;
    Vec3 out;
    Vec3 dir;

    Enemy_SendScenarioMessageOnce(t, 0);
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        if (D_0048ADA0[0] & 0x80000000) {
            t->timer0 = 1;
        }
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->castsShadow = 1;
            Thanatos_SetMotion(t, 0x11, 0, 0.0f, 0.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
            t->unkC2B = 0;
            gEnemySets[t->set].released = 1;
            EvFlag_PutAsOurs(0x9F, 1);
            t->timer0 = 0x32 / gFrameStep;
            ((GoalView *)t)->goal.x = 4800.0f;
            ((GoalView *)t)->goal.y = 0.0f;
            ((GoalView *)t)->goal.z = 0x21FC;
            t->tellOthers = 0x1E;
        }
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->act[3] = 1;
            t->timer1 = 6 / gFrameStep;
        }
        break;
    case 2:
        t->act[2] = 3;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 50.0f;
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
        flvecApplyMat33(&out, &dir, &m);
        *(Vec3 *)v->vel = out;
        v->vel[1] = 40.0f;
        v->accel[0] = 0.0f;
        v->accel[1] = -4.0f;
        v->accel[2] = 2.5f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = D_00707B70[0];
        Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
        flvecApplyMat33(&out, &dir, &m);
        *(Vec3 *)v->vel = out;
        v->vel[1] = D_00707B74[0];
        v->accel[1] = D_00707B78[0];
        v->accel[2] = D_00707B7C[0];
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 4:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[2] += v->vel[2];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            Thanatos_SetMotion(t, 0xF, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks((Actor *)t);
        }
        break;
    case 5:
        t->act[2]++;
        Effect_SpawnWithCounter(0x81, (Mat44 *)t->mtx, NULL, 0);
        /* fall through */
    case 6:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 0x14 / gFrameStep;
        }
        break;
    case 7:
        if (--t->timer0 <= 0) {
            Enemy_ForgetTargets(t);
            Thanatos_ChooseNext(t);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[3]++;
            t->timer1 = 0x1E / gFrameStep;
            EvFlag_PutAsOurs(0x42, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->act[3]++;
#ifdef VERSION_F2
            /* File 2 leaves the flag alone in scenarios 0x15 to 0x17 */
            if (gOptions.scenario < SCENARIO_SHOWDOWN_1 || gOptions.scenario > SCENARIO_SHOWDOWN_3) {
                PlayerFlag_Put(0x50, 1, 0);
            }
#else
            PlayerFlag_Put(0x50, 1, 0);
#endif
        }
        break;
    }
}
