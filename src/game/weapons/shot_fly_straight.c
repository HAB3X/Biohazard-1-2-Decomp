// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > weapons > shot_fly_straight.c */
/* A shot that flies straight on. */

#include "common.h"
#include "shot_fly_straight.h"

/* Lets a shot of kind 15 fly straight on, 50 game units a frame along its facing, for up to 60 frames (2 seconds).
   Shot_Update calls it every frame. When the time runs out the shot ends. When it hits something, the table at
   D_006D5610 may name what it becomes for its kind: a new shot that plays its sound, with a white flash of light for
   0x6B. With no such row it ends. The table may also give a sound for the hit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Shot_FlyStraightThenReplace(StraightShot *w) {
    Vec3 move;
    u32 i;
    StraightShotTouch *t;

    ClearBytes(&move, 12);
    t = &w->touch;
    switch (w->step) {
    case 0:
        w->speed = 50.0f;
        w->before = w->pos;
        w->step++;
        w->timer = 60;
        Effect_NewFollowing1A(w);
        break;
    case 1:
        w->before = w->pos;
        move.z = w->speed;
        flvecApplyMat33_2(&move, w->mtx);
        ((f32 *)&w->pos)[0] += ((f32 *)&move)[0];
        ((f32 *)&w->pos)[1] += ((f32 *)&move)[1];
        ((f32 *)&w->pos)[2] += ((f32 *)&move)[2];
        if (--w->timer <= 0) {
            w->step = 3;
            w->touch.flags |= 1;
        } else if (w->touch.what != 0) {
            for (i = 0; i < 6; i++) {
                if (w->weapon == D_006D5610[i].weapon) {
                    if (t->who[0] == 0xFF && t->who[1] == 0xFF && t->who[2] == 0xFF && t->who[3] == 0xFF &&
                        w->unk188 == 0 && (t->what == 1 || t->what == 2)) {
                        route_packed_sound_byte(w, D_006D5610[i].sound);
                    }
                    i = D_006D5610[i].next;
                    break;
                }
            }
            if (i >= 100) {
                w->step = 2;
                w->touch.flags &= ~1;
                Sound_StartFromBank(w, i, 0);
                if (i == 0x6B) {
                    Light_SpawnWhiteAt(&w->pos);
                }
            } else {
                w->step = 3;
                w->touch.flags |= 1;
            }
        }
        break;
    case 2:
        w->step = 3;
        w->touch.flags |= 1;
        break;
    case 3:
    default:
        Shot_HideAndFree(w);
        break;
    }
}
