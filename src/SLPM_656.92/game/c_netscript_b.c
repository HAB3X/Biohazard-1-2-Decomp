#include "common.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "zone.h"
#include "sgl.h"
#include "gamedecl.h"

typedef struct {
    u32 unk0[0x60];
    u32 ev[0x10];       /* 0x180: = D_0048AD90 */
    u32 ev2[0x10];      /* 0x1C0: = D_0048ADD0 */
} SceneFlags;
extern s32 D_0023C004;
extern SceneFlags D_0048AC10;
extern DrawObjFull D_00476DD0[];
extern u32 D_0048ABD0[][0x10];
void func_7D7050(f32 *out, s32 id, s32 place);
s32 func_7D6FE0(f32 r, f32 *pos, f32 *to);
s32 script_op_1aa_condition_single_actor_at_room_entry_within_30_candidate(u32 *args);

static s32 query_first_context_selected_script_flag_family(u32 n) {
    s32 p = D_0023C004;

    if (p == 0) {
        return (1 << (n & 0x1F)) & D_0048AC10.unk0[n >> 5];
    }
    return (1 << (n & 0x1F)) & D_0048ABD0[p][n >> 5];
}

s32 script_op_1aa_condition_single_actor_at_room_entry_within_30_candidate(u32 *args) {
    s32 id = args[1];
    s32 place = args[2];
    DrawObjFull *p = &D_00476DD0[args[0]];
    s32 r = 2;
    f32 pos[4];

    if (p->active == 0 || p->isNpc == 0) {
        Script_SkipFalseIf();
        return 2;
    }
    if (p->unk1E2 == id && p->unk100C == place) {
        func_7D7050(pos, p->unk1E2, p->unk100C);
        if (func_7D6FE0(30.0f, p->unk38, pos) == 0) {
            r = 0;
        }
    }
    if (r != 0) {
        Script_SkipFalseIf();
    }
    return r;
}
