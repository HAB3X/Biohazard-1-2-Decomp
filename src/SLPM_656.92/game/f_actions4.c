#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

extern u8 D_24B1D0;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void func_00701F10(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_00708360(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
s32 func_00346C50(f32 *from, f32 *to);
s32 Thing_IsInView(ActorF2 *a, f32 *pos, s32 range);
void func_00708430(ActorF2 *a);
void clear_active_byte_zero_for_both_actor_animation_track_banks(ActorF2 *a);
void func_0069F480(ActorF2 *a, s32 motion, u8 set, f32 start, f32 blend);
void func_0069E9E0(ActorF2 *a, s32 x);
s32 func_0069F7A0(ActorF2 *a, f32 range);

/* Action handler: step 0 turns the actor toward the point at 0xC60 by the shorter way (motion 6 or 7), step 1 keeps turning until the point is in view and then returns to action 1. */
void func_006FEDF0(ActorF2 *a) {
    u32 target;
    u32 cur;

    switch (a->act[2]) {
    default:
        return;
    case 0:
    case 0xFF:
        a->act[2] = 1;
        target = func_00346C50(a->pos, a->unkC60) & 0xFFFF;
        cur = (u16)a->rot[1];
        if (target < cur) {
            target += 0x10000;
        }
        target -= cur;
        if (target > 0x8000U) {
            a->unk9A = -(D_24B1D0 * 0xB6);
            func_00701F10(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = D_24B1D0 * 0xB6;
            func_00701F10(a, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        a->rot[1] = a->rot[1] + a->unk9A;
        if (Thing_IsInView(a, a->unkC60, 0x71C) != 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Same as func_006FEDF0 for another actor kind, starting the motions through func_00708360 and ending with motion 3. */
void func_00704C20(ActorF2 *a) {
    u32 target;
    u32 cur;

    switch (a->act[2]) {
    default:
        return;
    case 0:
    case 0xFF:
        a->act[2] = 1;
        target = func_00346C50(a->pos, a->unkC60) & 0xFFFF;
        cur = (u16)a->rot[1];
        if (target < cur) {
            target += 0x10000;
        }
        target -= cur;
        if (target > 0x8000U) {
            a->unk9A = -(D_24B1D0 * 0xB6);
            func_00708360(a, 6, 0, 0.0f, 10.0f);
        } else {
            a->unk9A = D_24B1D0 * 0xB6;
            func_00708360(a, 7, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        a->rot[1] = a->rot[1] + a->unk9A;
        if (Thing_IsInView(a, a->unkC60, 0x71C) != 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00708360(a, 3, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Action handler with five steps: plays motion 8, waits one frame, turns the actor around with motion 9, waits for the timer and then calls func_00708430. */
void func_00704A70(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00708360(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        func_00708360(a, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->unkC = 1;
        }
        break;
    case 2:
        left = a->unkC - 1;
        a->unkC = left;
        if (left < 4) {
            a->act[2]++;
            a->rot[1] ^= -0x8000;
            func_00708360(a, 9, 0, 4.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->unkC = 0x3C / D_24B1D0;
        }
        break;
    case 4:
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            func_00708430(a);
        }
        break;
    }
}

/* Same steps as func_00704A70 for another actor kind that ends by returning to action 1. */
void func_006FEC20(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
        a->act[2] = 1;
        func_00701F10(a, 8, 0, 0.0f, 10.0f);
        a->unkC54 = 0x3C;
        break;
    case 0:
        a->act[2] = 1;
        func_00701F10(a, 8, 0, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->unkC = 1;
        }
        break;
    case 2:
        left = a->unkC - 1;
        a->unkC = left;
        if (left < 4) {
            a->act[2]++;
            a->rot[1] ^= -0x8000;
            func_00701F10(a, 9, 0, 4.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0) {
            a->act[2]++;
            a->unkC = 1;
        }
        break;
    case 4:
        left = a->unkC - 1;
        a->unkC = left;
        if (left <= 0) {
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 0xFF;
            a->act[3] = 0;
            if (a->unk1F2 != 0x6E) {
                func_00701F10(a, 5, 0, 0.0f, 10.0f);
            }
        }
        break;
    }
}

/* Action handler: step 0 starts motion 13 plus 5 times the actor's step, step 1 waits for the animation or func_0069F7A0 and then waits out a timer, step 2 hands over to func_0069E9E0. */
void func_0069CA20(ActorF2 *a) {
    s16 left;

    switch (a->act[2]) {
    case 0xFF:
    case 0:
        a->unk115 |= 1;
        func_0069F480(a, a->act[1] * 5 + 0xD, 0, 10.0f, 10.0f);
        clear_active_byte_zero_for_both_actor_animation_track_banks(a);
        if (a->act[2] == 0xFF) {
            a->unkC54 = 0x3C;
        }
        a->act[2] = 1;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) != 0 || func_0069F7A0(a, 56.0f) != 0) {
            a->act[2]++;
            if (func_0069F7A0(a, 56.0f) != 0) {
                ((ActorAltF2 *)a)->unkD80 = 0x3C;
                func_0069E9E0(a, 1);
            } else {
                a->unkE = 0x3C / D_24B1D0;
                func_0069F480(a, 0, 0, 0.0f, 10.0f);
            }
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            ((ActorAltF2 *)a)->unkD80 = 0x3C;
            func_0069E9E0(a, 1);
        }
        break;
    }
}
