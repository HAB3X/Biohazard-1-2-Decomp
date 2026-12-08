#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_0056A560(Thing *t, s32 id);
void func_0056A5D0(Thing *t, s32 a, f32 x, f32 y);
void func_0056A330(Thing *t, s32 a, s32 b);
void flmatScaleFactor33(void *m, f32 x, f32 y, f32 z);
void func_005D9DB0(Thing *t, s32 id, f32 start);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void func_005D8CF0(Thing *t);
extern s8 D_00729008[];
extern s8 D_00729010[];
s32 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(Thing *t);
void serialize_actor_state_message_candidate(Thing *t, s32 a);
extern s8 D_00729050[];
void func_006F21E0(Thing *t, s32 a);
void func_005B29C0(Thing *t, s32 a);

/* Plays one of two motions with a squashed model, then returns the actor to action 1 when the animation ends. */
void func_00569B70(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0056A560(t, (t->act[3] & 1) + 0x96);
        func_0056A5D0(t, 0, 100.0f, 4.0f + FIELD(t, f32, 0x1E8));
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_0056A330(t, 1, 0);
        }
        func_0056A5D0(t, 1, 100.0f, 4.0f + FIELD(t, f32, 0x1E8));
        flmatScaleFactor33((u8 *)*(u8 **)((u8 *)t->model + 0x830) + 0x40, 1.0f, 0.75f, 1.0f);
        break;
    }
}

/* Starts motion 0x12 or 0x13 with two contact descriptors, then runs the actor's next step when the animation
   ends. */
void func_005D7060(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->parts[33] &= 0xFE;
        if (t->unk4 == 3 || t->unk4 == 5) {
            func_005D9DB0(t, 0x13, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x31, 1);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x32, 1);
        } else {
            func_005D9DB0(t, 0x12, 0.0f);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x2F, 1);
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x30, 1);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->parts[33] |= 1;
            func_005D8CF0(t);
        }
        break;
    }
}

/* In the actor's first step clears a flag and sets its counter from its health; later steps reduce its metric and
   move it on. */
s32 func_00568B30(Thing *t) {
    switch (t->act[2]) {
    case 0:
        FIELD(t, u32, 0xBBC) &= 0xFF7FFFFF;
        FIELD(t, s8, 0xCE5) = D_00729008[t->set];
        if (t->hp == 1) {
            (*(u32 *)((s32)t + 0xBBC)) |= 0x200;
        } else {
            (*(u32 *)((s32)t + 0xBBC)) &= ~0x200;
        }
        break;
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t);
        break;
    case 4:
        if (!(FIELD(t, u32, 0xBBC) & 0x200)) {
            if ((s8)reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t) <= 0) {
                if (t->hp > 1) {
                    t->act[2] = 5;
                    serialize_actor_state_message_candidate(t, 1);
                }
            }
        }
        break;
    }
    return 0;
}

/* In the actor's first step clears a flag and sets its counter from its health; later steps reduce its metric and
   move it on. */
s32 func_00568C40(Thing *t) {
    switch (t->act[2]) {
    case 0:
        FIELD(t, u32, 0xBBC) &= 0xFF7FFFFF;
        FIELD(t, s8, 0xCE5) = D_00729010[t->set];
        if (t->hp == 1) {
            (*(u32 *)((s32)t + 0xBBC)) |= 0x200;
        } else {
            (*(u32 *)((s32)t + 0xBBC)) &= ~0x200;
        }
        break;
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t);
        break;
    case 4:
        if (!(FIELD(t, u32, 0xBBC) & 0x200)) {
            if ((s8)reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t) <= 0) {
                if (t->hp > 1) {
                    t->act[2] = 5;
                    serialize_actor_state_message_candidate(t, 1);
                }
            }
        }
        break;
    }
    return 0;
}

/* Clears a flag in the actor's first step and, once its metric has run out, moves it on to step 0xA. */
s32 func_00569450(Thing *t) {
    switch (t->act[2]) {
    case 0:
        FIELD(t, u32, 0xBBC) &= 0xFF7FFFFF;
        FIELD(t, s8, 0xCE5) = D_00729050[t->set];
        break;
    case 2:
    case 3:
        if ((s8)reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(t) <= 0) {
            switch (t->act[2]) {
            case 2:
            case 3:
                if (t->hp > 1) {
                    t->act[2] = 0xA;
                    serialize_actor_state_message_candidate(t, 1);
                }
                break;
            }
        }
        break;
    }
    return 0;
}

/* Plays two motions in turn, then fades the actor out and puts it in action 4. */
void func_006F20D0(Thing *t) {
    u8 v;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006F21E0(t, 0);
        break;
    case 1:
        if ((*(u32 *)0x48FFF8) & 0x200000) {
            t->act[2]++;
            func_006F21E0(t, 1);
            func_005B29C0(t, 0);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
        }
        break;
    case 3:
        v = t->color[3];
        if (v <= 7) {
            (*(u8 *)((s32)t + 0xCE7)) = 0xFF;
            t->visible = 0;
            t->act[0] = 4;
            t->act[1] = 0;
            t->act[2] = 0;
            t->act[3] = 0;
        } else {
            (*(u8 *)((s32)t + 0xCE7)) = v - 8;
        }
        break;
    }
}
