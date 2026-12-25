/* BOTH GAMES | game > enemies > regis licker > regis_licker_tongue_snare.c */
/* Action 2, step 1: shoots its tongue toward the target's bone with motion 5, rotates the head bone toward the
   goal and switches to step 2 if the target is snared. */

#include "regis_licker_tongue_snare_decls.h"

/* Action 2, step 1: shoots its tongue toward the target's bone with motion 5, rotates the head bone toward the goal
   and switches to step 2 if the target is snared.
   Both games. */
void RegisLicker_TongueSnareF2(Thing *t) {
    RegisVec3 baseAxis = D_006D64F0;
    f32 dir[3];
    RegisVec3 headPos;
    Mat44 m;
    f32 q[4];
    Thing *target = t->target;
    f32 dist;

    if (target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        RegisLicker_StartMotion(t, 5, 0.0f);
        Actor_SetTrackRestartMarks(t);
        *(RegisVec3 *)t->goalPos = *(RegisVec3 *)((RegisBones *)target->model)->targetBone->world[3];
        t->vel[0] = (t->pos[0] - t->goalPos[0]) / 38.0f * gFrameStep;
        t->vel[1] = 0.0f;
        t->vel[2] = (t->pos[2] - t->goalPos[2]) / 38.0f * gFrameStep;
        headPos = *(RegisVec3 *)((RegisBones *)t->model)->headBone->world[3];
        dist = flvecCalcDistance(headPos.v, t->goalPos);
        if (!(dist <= 300.0f)) {
            dist = 300.0f;
        }
        t->unkC40 = dist / (headPos.v[1] - t->goalPos[1]);
        t->grabAnswer = 0;
        t->contactFlags &= ~1;
        Sound_StartFromBank(t, 0x3F, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn2[t->speedRow][0]) > 0) {
            RegisLicker_ChooseNextAction(t);
        } else if (t->grabAnswer == 1 && VER(Enemy_TakeTouchedAsTarget, Enemy_TakeCachedTarget)(t) != 0) {
#ifdef VERSION_F2
            t->enemyFlags |= 0x2000;
#endif
            RegisLicker_SetAction(t, 2, 2);
        }
        headPos = *(RegisVec3 *)((RegisBones *)t->model)->headBone->world[3];
        PointToPoint(dir, t->goalPos, headPos.v);
        if (dir[0] != 0.0f || dir[1] != 0.0f || dir[2] != 0.0f) {
            flvecRotY(dir, kTwoPi * (f32)(s32)(u16)(-t->rot[1]) / 65536.0f);
            flvecNormalize(dir);
            Quat_FromDirections(baseAxis.v, dir, q);
            flQuatCnv(q, &m);
            flmatMul33_2(((RegisBones *)t->model)->headBone->local, &m);
        }
        if (!(t->motionTracks[0].frame < 40.0f)) {
            Vec3_Add(t->goalPos, t->goalPos, t->vel);
        }
        if (t->unkC40 != 1.0f) {
            f32 s;
            f32 f = t->motionTracks[0].frame;

            if (f <= 36.0f) {
                s = 1.0f + (t->unkC40 - 1.0f) / 36.0f * f;
            } else {
                s = t->unkC40 - (t->unkC40 - 1.0f) / 36.0f * (f - 36.0f);
            }
            s /= t->scale[2];
            flmatScaleFactor33((Mat44 *)((RegisBones *)t->model)->scaleBone->local, 1.0f, 1.0f, s);
        }
        break;
    }
}
