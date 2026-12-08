/* GAME.BIN (File 1): the per-frame reset of a player. */

#include "common.h"
#include "ver.h"
#include "object.h"

s32 is_session_submode_1_or_2(void);
void Player_Step(DrawObjFull *o);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);
void Char_UpdateMatrix(DrawObjFull *o);
void *memset(void *p, s32 c, u32 n);

extern s16 D_0023BF0C;
extern s8 D_0048BF88[];
extern u8 D_0048BF7D[];

/* The player members that object.h does not name. */
typedef struct {
    u8 pad0[0x194];
    s32 unk194;
} PlayerFrameView;

/* Clears the transient per-frame fields of a player (draw flags, held item slot, item action, hit counters), gives it a shadow unless the room has none, wipes a remote player's controls, then runs its step, displacement and matrix updates. */
void reset_player_frame_and_step(DrawObjFull *o) {
    D_0023BF0C = 0;
    o->unk190 = 0x1FFFF;
    ((PlayerFrameView *)o)->unk194 = 0;
    o->unkC82 = 0;
    o->unkD92 = 0;
    o->unkB9D[1] = 0;
    o->unk54A = 0;
    o->unkBDC[0] = 0;
    o->unkBDC[1] = 0;
    if (D_0048BF88[0] == 0) {
        o->unk553 = 1;
    }
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == 0 && o->kind != D_0048BF7D[0]) {
            memset(&o->ctrl, 0, 0x30);
        }
    }
    o->unk31[1] = 0;
    Player_Step(o);
    build_rotated_actor_displacement_candidate_0062CA30(o);
    Char_UpdateMatrix(o);
}
