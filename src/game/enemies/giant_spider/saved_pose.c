/* BOTH GAMES | game > enemies > giant spider > saved_pose.c */
/* Online: can the giant spider slide to the pose another machine sent?

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "vu0.h"

/* Answers whether the spider may slide to the sent pose; on the floor, in action 1, it keeps the distance and turn
   for the slide.

   How the games differ: File 2 also refuses slides of 10 game units or less.

   Runs online when another machine sends where the spider is.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 GiantSpider_CheckSavedPose(Thing *t) {
    s32 ok = 0;
    f32 len;

    if (t->posture == 0 && t->slideBlock == 0 && t->slideAct[0] == 1) {
        switch (t->slideAct[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            Vec3_Sub(t->slideStep, t->slideEnd, t->pos);
            len = flvecCalcLength(t->slideStep);
            t->slideTurn = t->slideHeading - t->rot[1];
#ifdef VERSION_F2
            if (len <= 10.0f || !(len < 500.0f))
#else
            if (!(len < 500.0f))
#endif
                return 0;
            ok = 1;
            break;
        }
    }
    return ok;
}
