// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_wait_for_event_then_leave_f2.c */
/* A zombie of File 2 that leaves when an event comes. */

#include "common.h"
#include "zombie_wait_for_event_then_leave_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(u8 n) {
    u32 word = gEventFlags[n >> 5];
    return word & (1 << (n & 0x1F));
}

/* Waits hidden until its event flag is set, then plays its motion and goes away.
   File 2 only. */
void Zombie_WaitForEventThenLeave(EventZombie *o) {
    o->unk546 = 5;
    o->unkBBD = 1;
    o->unk32 = 0xFF;
    o->flags |= 0x201;
    o->unkC9E = 1;
    o->flags |= 8;
    switch (o->act[2]) {
    case 0:
        if (o->event && EvFlag_IsSet(o->event)) {
            o->act[2] = 3;
            o->visible = 0;
            break;
        }
        o->act[2]++;
        o->rate = (f32)(u32)o->speed / 10.0f;
        if (o->rate <= 0.0f) {
            o->rate = 1.0f;
        }
        o->rateIn = o->rate / 2.5f;
        Zombie_SetMotionFromFrame((Thing *)o, 0x33, 0, (u16)random_number(1) % 80);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)o, o->rateIn);
        if (o->event && EvFlag_IsSet(o->event)) {
            o->act[2]++;
            if ((u16)random_number(1) & 1) {
                Zombie_SetMotionBlend(o, 0x3E, 0);
            } else {
                Zombie_SetMotionBlend(o, 0x36, 0);
            }
        }
        break;
    case 2: {
        Vec3 v = D_006E5670;

        flvecRotY(&v, kTwoPi * (f32)(s32)(u16)o->rotY / 65536.0f);
        o->pos[0] += v.x;
        o->pos[2] += v.z;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, o->rate) > 0) {
            o->act[2]++;
            o->visible = 0;
        }
        break;
    }
    case 3:
        o->visible = 0;
        break;
    }
}
