/* BOTH GAMES | game > enemies > regis licker > regis_licker_anchor_task.c */
/* The Regis Licker (enemy type 20): the small task that keeps a caught victim on the end of its tongue.

   Games: Both games.
   Versions: Japanese. */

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

/* Returns the number it is given. Task_CopyTargetAnchor passes the model addresses through it.

   Code note: passing them through it makes the compiler add the parts of each address in the original's order, so the
   rebuilt code is the same (match: IdU32 is an identity inline around the model pointers; the pointer joins the slot
   address after the index, like the original).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline u32 IdU32(u32 v) { return v; }

/* Keeps a caught victim fixed to the Regis Licker's tongue while the holding animations play.

   What the player sees: the character hangs from the tongue; the tongue's tip swells and shrinks as the licker takes
   hold and lets go.
   When the game runs it: once a frame as a task (a small job the game keeps running), started by the licker when it has
   caught someone.
   In: o, the task. Its owner is the licker; its target the victim. Out: nothing; the task ends itself.

   Each frame of the licker's holding animations (0x15F and 0x160, numbers in the game's animation list): the victim's
   anchor point (the turn and place of one bone of the victim's model, its list at 0x870) is copied onto one bone of the
   licker's tongue (its model's list at 0x820). A bone is one moving part of a model's skeleton. The copy is scaled up
   and back down over frames 10 to 16 of the first animation and frames 28 to 34 of the second. After a wait (8 frames
   in normal play, a quarter of a second at 30 a second; 16 at 60 a second) a second bone (list at 0x81C) gets the
   same anchor, shifted by an offset turned the way the victim faces. The task ends when the licker leaves those
   animations, at the edge frames, or when the licker's "let go" byte is set. On ending it sets that byte and hides
   the tongue part.
   The task's owner (at 0x28) is the licker; its target (unk24) is the victim. The licker's unk1F2 is its animation
   and unk1E4 that animation's frame.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: the "let go" byte is at 0xD32 in File 1 and 0xD4A in File 2.

   Games: Both games.
   Versions: Japanese. */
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
            flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)target->rot[1] / 65536.0f);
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
