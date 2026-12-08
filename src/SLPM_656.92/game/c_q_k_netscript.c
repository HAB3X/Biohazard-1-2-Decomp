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
void Char_DropHeldItems(DrawObjFull *p, s32 a);
s32 func_006D9870(u32 *args);

/* Tests script flag n in the current script context. */
static s32 query_first_context_selected_script_flag(u32 n) {
    s32 p = D_0023C004;

    if (p == 0) {
        return (1 << (n & 0x1F)) & D_0048AC10.unk0[n >> 5];
    }
    return (1 << (n & 0x1F)) & D_0048ABD0[p][n >> 5];
}

/* Script command: retires a character that is an NPC and drops what it holds; returns 0. */
s32 func_006D9870(u32 *args) {
    DrawObjFull *p = &D_00476DD0[args[0]];

    if (p->active == 0 || p->isNpc == 0) {
        return 0;
    }
    p->unkBA0 |= 0x1F0;
    Char_DropHeldItems(p, 0);
    p->active = 0;
    p->visible = 0;
    return 0;
}
