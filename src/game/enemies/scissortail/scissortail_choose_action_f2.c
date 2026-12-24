/* FILE 2 ONLY | game > enemies > scissortail > scissortail_choose_action_f2.c */
/* Chooses floor or wall attack/approach step from target range and bearing. */

#include "actord.h"
#include "scissortail.h"


/* Chooses floor or wall attack/approach step from target range and bearing.
   File 2 tests other target flags (0x8DC8) and attacks across a wider angle.
   File 2 only. */
// src: BEHAVIOUR (target distance and bearing choice)
void Scissortail_ChooseTargetActionF2(ActorD *actor) {
    Thing *t = (Thing *)actor;
    ScissortailWork *sw = (ScissortailWork *)t;
    Vec3 ofs = D_006DE720;
    Thing *target = t->target;
    s16 yawErr;
    f32 dy;

    if (target == NULL) {
        return;
    }
    if (((ScissortailTargetView *)target)->targetFlags & VER(0x02000000, 0x8DC8)) {
        t->act[0] = 1;
        if (t->targetDist <= t->chaseRange) {
            t->act[1] = 5;
        } else {
            t->act[1] = 4;
        }
        return;
    }
    t->chaseRange = 180.0f + flvecCalcDistance(t->pos, ((FlBone **)t->model->blockTable)[25]->world[3]);
    switch (t->posture) {
    case 0:
        if (t->targetDist <= t->chaseRange) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else if (t->targetDist <= 700.0f) {
            if (t->targetAngle > VER(-0x800, -0x2AAB) && t->targetAngle < VER(0x800, 0x2AAB) &&
                flAbs(target->pos[1] - t->pos[1]) < 20.0f) {
                t->act[0] = 2;
                t->act[1] = 1;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 7;
        }
        break;
    case 1:
        Vec3_Add(&ofs.x, &ofs.x, t->pos);
        yawErr = heading_to_target_aligned((HeadingView *)t, &ofs.x) - t->rot[1];
        dy = t->pos[1] - sw->floorY;
        if (yawErr >= -0x2000 && yawErr <= 0x2000 &&
            !(t->targetDist < 200.0f) && t->targetDist <= 500.0f && dy > 200.0f && dy < 500.0f) {
            t->act[0] = 2;
            t->act[1] = 2;
            break;
        }
        t->act[0] = 1;
        if (random_number(1) & 1) {
            t->act[1] = 6;
        } else {
            t->act[1] = 4;
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    }
}
