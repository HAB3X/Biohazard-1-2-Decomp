/* GAME.BIN, File 2: functions between 0x5C0000 and 0x640000 that behave like the original but do not match yet. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"

typedef struct CondRec {
    u8 unk0;
    u8 op; /* 0x01 */
    u8 unk2[2];
    s32 value; /* 0x04 */
} CondRec;

extern ActorD D_00476DD0[];
extern u8 D_0071A05A[];
s32 Char_TakeMotionChange(ActorD *a);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void Char_StartMotionRef(ActorD *a, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(ActorD *a);
void activate_actor_animation_track_banks(ActorD *a);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void func_00620530(RenderWork *p);
s8 sample_child_transform_into_matrix_work_candidate(RenderWork *rw, RenderChild *part, s16 id);

#ifdef NON_MATCHING /* jump table: the original copies a0 to s0 before the byte load and keeps the constant in v1; 52 words off */
void func_00340560(f32 *out, const f32 *a, const f32 *b);
/* Script bearing test: for the six modes of the byte at 0xCDB, measures the vector to the stored point and answers 1 with the yaw error stored when the point is between 100 and 500 units away. */
s32 func_005E9B10(ActorD *a) {
    f32 dist;

    if (a->unkCDA == 1) {
        switch (a->unkCDB) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            func_00340560(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
            dist = flvecCalcLength(a->unkCC8);
            a->unkCD8 = a->unkCD6 - a->rot[1];
            if (dist < 500.0f) {
                if (dist <= 100.0f) {
                    return 0;
                }
                if (dist <= 200.0f) {
                    a->unkCE2 = 0;
                } else {
                    a->unkCE2 = 1;
                }
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
#endif

#ifdef NON_MATCHING /* jump table: same shape as func_005E9B10 with nine modes; 64 words off */
/* Same test as func_005E9B10 for nine modes and a visible actor, with the near limit at 10 units. */
s32 func_00630ED0(ActorD *a) {
    f32 dist;
    s32 ret = 0;

    if (a->visible == 0) {
        return 0;
    }
    if (a->unkBB8.byte[3] == 0 && a->unkCE3 == 0 && a->unkCDA == 1) {
        switch (a->unkCDB) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            func_00340560(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
            dist = flvecCalcLength(a->unkCC8);
            a->unkCD8 = a->unkCD6 - a->rot[1];
            if (dist <= 10.0f || !(dist < 500.0f)) {
                return 0;
            }
            if (dist <= 200.0f) {
                a->unkCE2 = 0;
            } else {
                a->unkCE2 = 1;
            }
            return 1;
        }
    }
    return ret;
}
#endif

#ifdef NON_MATCHING /* jump table: the original's normalisation is a trapping addi; 48 words off */
extern u8 D_00726F98[][0x44];
s32 is_locally_controlled_actor();
s32 Char_GetHeldWeaponKind(ActorD *a);
void request_port0_vibration_gated();
/* Starts a controller vibration pattern for the local player by selector: 3 by the actor's health counter, 4 to 8 fixed or by the held weapon's row. */
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(ActorD *a, s32 selector) {
    u8 pattern;
    s32 weapon;

    if (is_locally_controlled_actor() != 0) {
        switch (selector & 0xFF) {
        case 3:
            if (a->unk138 < 0xC9) {
                pattern = 1;
            } else if (a->unk138 < 0x2BC) {
                pattern = 2;
            } else {
                pattern = 3;
            }
            request_port0_vibration_gated(pattern);
            break;
        case 4:
            request_port0_vibration_gated(4);
            break;
        case 5:
            weapon = Char_GetHeldWeaponKind(a) & 0xFFFF;
            pattern = D_00726F98[weapon][0];
            if (pattern != 0) {
                request_port0_vibration_gated(pattern, weapon);
            }
            break;
        case 6:
            request_port0_vibration_gated(1);
            break;
        case 7:
            request_port0_vibration_gated(2);
            break;
        case 8:
            request_port0_vibration_gated(3);
            break;
        }
    }
}
#endif

#ifdef NON_MATCHING /* delay slots: the original leaves the delay slots of its bnez tests empty; 75 words off */
void release_render_work_child_matrix_records_candidate();
/* Render work that waits its start delay, then samples each child's transform until its time is up; at the end it stays, is released or restarts by the mode at 0x1FF. */
void update_sampled_effect(RenderWork *rw) {
    RenderChild **list;
    s16 delay;
    s32 i;

    if (rw->state == 0) {
        if (rw->unk9 == 0) {
            rw->unk9 = 1;
            rw->visible = 0;
            rw->unk1F8 = (s32)rw->unk1F4->data;
        }
        delay = rw->unkC - 1;
        rw->unkC = delay;
        if (delay >= 0) {
            return;
        }
        rw->visible = 1;
        rw->state = 1;
    }
    if (rw->unkA == 1) {
        return;
    }
    rw->unkE -= 2;
    list = rw->list;
    if (rw->unkE < 0) {
        if (rw->unk1FF == 2) {
            rw->unkA = 1;
        } else if (rw->unk1FF == 1) {
            release_render_work_child_matrix_records_candidate(rw, 1);
            func_00620530(rw);
        } else {
            rw->state = 0;
            rw->unk9 = 0;
            rw->unkE = rw->unk240;
            rw->unk10 = 0;
        }
        return;
    }
    for (i = 0; i < rw->count; i++) {
        rw->unkF4[i] = sample_child_transform_into_matrix_work_candidate(rw, list[i + 8], *((s16 *)list + i));
    }
    rw->unk10 += 2;
}
#endif

#ifdef NON_MATCHING /* registers: kind, count, i and the room pointer take a3, t0, t1 where the original has t0, t1, a3; 6 words off */
/* Script condition: counts the other visible actors in this actor's room and compares the count with the record's value by the record's operator. */
s32 func_005CB690(CondRec *rec) {
    u8 localKind;
    u8 count = 0;
    u8 i;
    u16 *localRoom;
    ActorD *actor;

    localKind = *(u8 *)0x4912BD;
    localRoom = &D_00476DD0[localKind].unk1E2;

    for (i = 0; i < 8; i++) {
        actor = &D_00476DD0[i];
        if (actor->active != 0) {
            if (actor->visible != 0 && localKind != actor->kind && actor->unk1E2 == *localRoom) {
                count++;
            }
        }
    }
    switch (rec->op) {
    case 0:
        return count == rec->value;
    case 1:
        return count != rec->value;
    case 2:
        return count < rec->value;
    case 3:
        return count > rec->value;
    case 4:
        return count <= rec->value;
    case 5:
        return count >= rec->value;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING /* addressing: the original adds the offset (pair + 4) * 8 to the table base in the other order; 10 words off */
extern u8 D_006DC220[][8];
/* Plays the pair of motion references of the actor's variant (plus 4), waits for the animation and returns to the base action. */
void play_ab9_pair_descriptor_plus_four(ActorD *a) {
    u8 pair = a->unkAB9 == 0x18 ? 0 : 5;

    a->unk546 |= 0x1C;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x32;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0.0f;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006DC220[pair + 4], 0.0f, 20.0f);
        activate_actor_animation_track_banks(a);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) == 1) {
            a->act[2]++;
        }
        break;
    case 3:
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        break;
    }
}
#endif
