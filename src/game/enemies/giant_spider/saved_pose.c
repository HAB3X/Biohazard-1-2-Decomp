/* BOTH GAMES | game > enemies > giant spider > saved_pose.c */
/* Online: can the giant spider slide to the pose another machine sent?

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "thing.h"
#include "enemy_ai.h"
#include "vu0.h"

/* Answers whether the spider may glide to the pose another player's machine sent (1 yes, 0 no). Only a spider on the
   floor, not blocked (slideBlock 0, a byte that stops slides), sent in action 1 at steps 0 to 5, may glide, and the
   glide must be shorter than 500 game units. When it may, it keeps the move and the turn the glide needs (slideStep and
   slideTurn) for GiantSpider_SlideBackStep.

   How the games differ: File 2 also refuses glides of 10 game units or less.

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
