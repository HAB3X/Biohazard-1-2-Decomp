/* File 2 game overlay: item table reset, a delayed text task, the local player's terminal snapshot and a flying effect, rebuilt byte-exact. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"

extern ItemSlot D_003967D0[];
extern ItemPropEntry D_00716100[];
extern u8 D_007177A0[];
extern u8 D_007175A0[];
extern u8 D_00716770[];
extern u8 D_491146[];
extern s16 D_0048AC10[];
extern s32 D_24B0B8;
extern s16 D_24B1C0;

void remove_text_bank_messages(s32 kind, s32 entry);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_005436F0(void *task);
s32 is_locally_controlled_actor(PlayerFlagsView *a);
void request_room_owner_by_session_mode(u8 player);
void Char_SaveStart(void *a);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(PlayerFlagsView *a, s32 kind);
void Char_DropHeldItems(PlayerFlagsView *a, s32 flag);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 unused4, s32 unused5, f32 *kind);

/* Task of a delayed text display: waits the delay, applies the bank's layout, keeps the text up for its timer, and ends the
   task early when the global flag byte clears or the other flag byte is set. */
void tick_spk_text_task(TextShowTask *t) {
    if (*(u8 *)0x4912DA == 0 || *(u8 *)0x4912BE != 0) {
        remove_text_bank_messages(t->unkE, t->unk12);
        *(u8 *)0x4912DA = 0;
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(t->unkE, t->unk12, (s32)t->unk70, (s32)t->unk74, t->timer, t->unk5);
        t->step++;
    case 1:
        if (--t->timer <= 0) {
            t->step++;
            *(u8 *)0x4912DA = 0;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}

/* Advances an actor that flies on its own: turns by its rotation speeds, moves by its velocity (which grows by its acceleration),
   fades its value at 0x214 once the timer runs out, and ends the action when the value reaches zero or its path hits the floor grid. */
void integrate_saved_origin_effect_and_delayed_fade_without_matrix_rebuild_candidate(ActorM *a) {
    f32 normal[4];
    f32 hit[3];
    f32 kind[1];

    a->rot[0] += a->rotVel[0];
    a->rot[1] += a->rotVel[1];
    a->rot[2] += a->rotVel[2];
    *(V3F *)a->prevPos = *(V3F *)a->pos;
    a->pos[0] += a->vel[0];
    a->pos[1] += a->vel[1];
    a->pos[2] += a->vel[2];
    a->vel[0] += a->accel[0];
    a->vel[1] += a->accel[1];
    a->vel[2] += a->accel[2];
    if (--a->unkC < 0) {
        a->unk214 -= a->unkF0;
        if (a->unk214 < 0.0f) {
            a->unk214 = 0.0f;
            a->act[0] = 2;
            a->visible = 0;
        }
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(a->prevPos, a->pos, hit, normal, 0, 0, kind) != 0) {
        a->act[0] = 2;
        a->visible = 0;
    }
}
