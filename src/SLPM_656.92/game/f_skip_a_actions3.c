#include "common.h"
#include "object.h"
#include "game.h"
#include "doormot.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
#define RETURN_TO_ACTION_ONE_IDLE(o, blend) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, blend); \
    activate_actor_animation_track_banks(o)
typedef struct MotRec {
    s32 motion;
    f32 start;
    f32 blend;
} MotRec;
extern MotRec D_006DF0A0[];
extern MotRec D_006DF0C0[];

/* Plays the two-part motion sequence of action one states 0x21 and 0x22, then returns the actor to its idle state. */
void actor_action_one_states21_22_motion_sequence_candidate(DrawObjFull *o) {
    o->unk54A |= 0xD;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x21:
            o->unk54F = 0x12;
            FIELD(o, MotRec *, 0xBA4) = D_006DF0A0;
            break;
        case 0x22:
            o->unk54F = 0x13;
            FIELD(o, MotRec *, 0xBA4) = D_006DF0C0;
            break;
        }
    case 2:
        o->act[2]++;
        o->unkBA8 = 1.0f;
        /* match: the record pointer is read through an integer address, so no register keeps it across the calls */
        Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xBA4))->motion, (*(MotRec **)((s32)o + 0xBA4))->start, (*(MotRec **)((s32)o + 0xBA4))->blend);
        FIELD(o, MotRec *, 0xBA4) += 1;
        if (FIELD(o, u8, 3) != D_0048BF60.unk1D) {
            FIELD(o, s16, 0xC5E) = 0;
            o->unkC = 0;
        }
        break;
    case 3:
        if (o->unkC != 0) {
            o->unkC--;
            o->unk92 += FIELD(o, s16, 0xC5E);
        }
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, o->unkBA8) > 0) {
            if ((*(MotRec **)((s32)o + 0xBA4))->motion == 0xFFFF) {
                o->act[2]++;
            } else {
                Char_StartMotion(o, (s16)(*(MotRec **)((s32)o + 0xBA4))->motion, (*(MotRec **)((s32)o + 0xBA4))->start, (*(MotRec **)((s32)o + 0xBA4))->blend);
                FIELD(o, MotRec *, 0xBA4) += 1;
            }
        }
        break;
    case 5:
        RETURN_TO_ACTION_ONE_IDLE(o, 10.0f);
        break;
    }
}
