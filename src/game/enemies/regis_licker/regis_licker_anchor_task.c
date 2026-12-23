/* BOTH GAMES | game > enemies > regis licker > regis_licker_anchor_task.c */
/* The task the Regis Licker starts while it holds a victim: it copies the licker's anchor to its target each
   frame of the holding motions. */

#include "common.h"
#include "contact_basis.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "actor_motion_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "game_not_sorted_yet_types.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_player_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "prompt_jobs_and_helpers_decls.h"

/* match: IdU32 is an identity inline around the model pointers (the pointer joins the slot address after the index,
   like the original).
   Both games. */
static inline u32 IdU32(u32 v) { return v; }

/* A task the Regis Licker starts while it holds a victim: each frame of the owner's motion 0x15F or 0x160 it copies
   the target's anchor matrix into the owner's model slot (0x820 + kind * 4), scaled up and back down over the
   motion's frames, and once its delay runs out also into the slot at 0x81C + kind * 4, moved by an offset turned to
   the target's facing. It ends when the motion window is over. The matrix copies go through src and dst locals to
   match.
   Both games. */
void Task_CopyTargetAnchor(DrawObjFull *o) {
    f32 scale = 1.0f;
    Vec3 v = D_006D54A0;
    DrawObjFull *owner = FIELD(o, DrawObjFull *, 0x28);
    DrawObjFull *target = (DrawObjFull *)o->unk24;
    f32 frame;

    if (owner->unk1F2 != 0x15F && owner->unk1F2 != 0x160) {
        o->act[0] = 0xFF;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->timer0 = gOptionsHalfRate[0] ? 8 : 0x10;
        owner->partShown[2] = 1;
        target = (DrawObjFull *)owner->unk24;
        o->unk24 = (s32)target;
    case 1:
        {
            Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
            Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820);

            *dst = *src;
        }
        frame = owner->unk1E4;
        if (owner->unk1F2 == 0x15F && frame < 16.0f) {
            if (frame < 10.0f) {
                o->act[0] = 0xFF;
                return;
            }
            if (frame <= 14.0f) {
                scale = 0.375f * (frame - 10.0f);
            } else {
                scale = 1.5f + -0.25f * (frame - 14.0f);
            }
        } else if (owner->unk1F2 == 0x160) {
            if (!(frame <= 28.0f)) {
                if (frame <= 30.0f) {
                    scale = 1.0f + 0.25f * (frame - 28.0f);
                } else if (frame <= 34.0f) {
                    scale = 1.5f + -0.375f * (frame - 30.0f);
                } else {
                    o->act[0] = 0xFF;
                    return;
                }
            }
        }
        if (scale != 1.0f) {
            flmatScale33(*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x820), scale);
        }
        if (--o->timer0 < 0) {
            {
                Mat44 *src = *(Mat44 **)(IdU32((s32)target->model) + 0x870);
                Mat44 *dst = *(Mat44 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C);

                *dst = *src;
            }
            flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)target->unk92 / 65536.0f);
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[12] += v.x * target->scale[0];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[13] += v.y * target->scale[1];
            (*(f32 **)(IdU32((s32)owner->model) + (o->kind << 2) + 0x81C))[14] += v.z * target->scale[2];
        }
        if (FIELD(owner, s8, VER(0xD32, 0xD4A)) != 0) {
            o->act[0] = 0xFF;
        }
        break;
    default:
        FIELD(owner, u8, VER(0xD32, 0xD4A)) = 1;
        owner->partShown[2] = 0;
        Task_Free(o);
        break;
    }
}
