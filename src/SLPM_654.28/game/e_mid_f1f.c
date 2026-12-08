/* GAME.BIN (File 1): actor state, item and position routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The members of an actor that object.h does not name yet: the scale height at 0xC40. */
typedef struct {
    u8 pad0[0xC40];
    f32 scale;
} ScaleView;

/* The members of an actor that object.h does not name yet: two distances at 0xBBC and 0xBD4 and a look byte at 0xBE8. */
typedef struct {
    u8 pad0[0xBBC];
    f32 unkBBC;
    u8 padBC0[0xBD4 - 0xBC0];
    f32 unkBD4;
    u8 padBD8[0xBE8 - 0xBD8];
    u8 unkBE8;
} ApproachView;

/* The members of an actor that object.h does not name yet: the two item ids of a combination in progress at 0xCAA. */
typedef struct {
    u8 pad0[0xCAA];
    u8 firstItem;
    u8 secondItem;
} CombineView;

/* match: the identity wrapper keeps the compiler's operand order of the vertical and depth position adds. */
static inline f32 IdF32(f32 v) {
    return v;
}

extern ItemSlot D_003967D0[];

s16 Char_GetHeldWeaponKind(void *o);
void Char_SaveStart(DrawObjFull *o);
void choose_actor_approach_or_attack_state_from_target_distance_bearing_and_alignment_mode(DrawObjFull *o);
s32 classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(DrawObjFull *o, u8 *first, u8 *second);
void flmatInit(f32 *m);
void flmatMakeScale(f32 x, f32 y, f32 z, f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
u16 func_001ADEF0(s32 n);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
s8 Item_Combine(u8 a, u8 b);
s16 Item_GetCombineKind(u8 a, u8 b);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 id);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(DrawObjFull *o, s32 range, s32 a, f32 far);

/* Turns the animation's root translation by the actor's rotation and scale, then adds the scaled result to the actor's position. */
void accumulate_root_translation(DrawObjFull *o) {
    f32 rot[16];
    f32 scale[16];

    flmatInit(rot);
    if (o->act[0] == 3 && o->act[1] == 5) {
        func_340310(0, o->unk92, 0, rot);
    } else {
        func_340310(o->unk90, o->unk92, o->unk94, rot);
    }
    if (o->act[0] == 5 && o->act[1] == 3) {
        flmatMakeScale(((ScaleView *)o)->scale, 1.0f, ((ScaleView *)o)->scale, scale);
        flmatMul33_2(rot, scale);
    } else if (!(o->unk54A & 8)) {
        flmatMakeScale(o->unkB4[0], 1.0f, o->unkB4[2], scale);
        flmatMul33_2(rot, scale);
    }
    o->unk54A &= ~8;
    flvecApplyMat33(o->unkC0, (f32 *)o->unk4E4, rot);
    o->unkC0[0] *= o->unkF0;
    o->unkC0[1] *= o->unkF0;
    o->unkC0[2] *= o->unkF0;
    o->unk38[0] += o->unkC0[0];
    o->unk38[1] = IdF32(o->unk38[1] + o->unkC0[1]);
    o->unk38[2] = IdF32(o->unk38[2] + o->unkC0[2]);
}

/* Picks the actor's next state from how it should respond to its target: an approach, a close-range state or an attack, with a random choice for some response codes. Returns the response code, or 0 with no target. */
s32 choose_state_from_response(DrawObjFull *o) {
    ApproachView *v = (ApproachView *)o;
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    s32 code;

    if (target == NULL) {
        return 0;
    }
    o->act[2] = 0;
    o->act[3] = 0;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(o, 0x2AA8, 0x19, o->unkBC0);
    switch (code) {
    case 1:
        o->act[0] = 1;
        if ((func_001ADEF0(1) & 0xF) < 0xA) {
            o->act[1] = 6;
        } else {
            o->act[1] = 7;
        }
        break;
    case 2:
        o->act[0] = 1;
        o->act[1] = 9;
        break;
    case 3:
        if ((func_001ADEF0(1) & 0xF) < 0xA && !(target->unkBA0 & 0x02000000) && v->unkBE8 != 2) {
            choose_actor_approach_or_attack_state_from_target_distance_bearing_and_alignment_mode(o);
        } else if (v->unkBD4 <= v->unkBBC) {
            o->act[0] = 1;
            o->act[1] = 5;
        } else {
            o->act[0] = 1;
            o->act[1] = 4;
        }
        break;
    case 4:
        choose_actor_approach_or_attack_state_from_target_distance_bearing_and_alignment_mode(o);
        break;
    default:
        o->act[0] = 1;
        o->act[1] = 4;
        break;
    }
    return code;
}

/* Combines two held items: a recipe that applies at once is done on the spot, anything else starts the combine action on the actor. Returns 1 when nothing further is waiting, 0 when the action started. */
s32 combine_items(DrawObjFull *o, u8 first, u8 second) {
    CombineView *v = (CombineView *)o;
    s32 kind;
    u8 pending;

    if (D_003967D0[first].active == 0) {
        return 1;
    }
    if (D_003967D0[second].active == 0) {
        return 1;
    }
    kind = Item_GetCombineKind(first, second) & 0xFF;
    switch (kind) {
    case 7:
    case 8:
    case 0x16:
    case 0x17:
        switch (Item_Combine(first, second)) {
        case 3:
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, second);
            break;
        }
        o->unkCA8 = Char_GetHeldWeaponKind(o);
        return 1;
    }
    pending = classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(o, &first, &second);
    switch (pending) {
    case 0:
    case 0xFF:
        return 1;
    }

    o->unk54F = 0x1C;
    o->act[0] = 1;
    o->act[1] = 0x40;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    v->firstItem = first;
    v->secondItem = second;
    o->act[3] = pending;
    return 0;
}
