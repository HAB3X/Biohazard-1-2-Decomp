#include "common.h"
#include "ver.h"
#include "game.h"
#include "object.h"
#include "options.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "model.h"
#include "effect.h"
#include "gamedecl.h"

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: (D_006ED780) */
    u8 unk2;
    u8 state;           /* 0x03: 2 running */
    u8 unk4;            /* 0x04 */
    u8 unk5;
    u8 model;           /* 0x06: its room model */
    u8 anim;            /* 0x07: D_006ED840 entry */
    u8 step;            /* 0x08: in the anim */
    u8 unk9;            /* 0x09 */
    u8 unkA;            /* 0x0A */
    u8 unkB;            /* 0x0B */
    s16 frame;          /* 0x0C */
    s16 key;            /* 0x0E: in D_006ED8D0[unk9] */
    s16 ev;             /* 0x10: in D_006EDD70[unk9] (-1 done) */
    u8 unk12[0x20 - 0x12];
    Mat44 mtx;          /* 0x20 */
} RoomSwitch;
#define SWITCH(i) ((RoomSwitch *)(D_00470090 + (i) * 0x60 + 0x4F40))
extern u8 D_00470090[0x6D40];
extern u8 *D_006ED840[];
extern u8 D_006ED800[];
void clear_active_byte_in_sixteen_interaction_records(void);
void restart_current_scene_program_curve_group_at_existing_cursor_candidate(u8 i);
void restart_scene_slot_curve_from_direct_remap_selector_candidate(u8 v, u8 i);

void clear_active_byte_in_sixteen_interaction_records(void) {
    s32 i;

    for (i = 0xF; i >= 0; i--) {
        (D_00470090 + 0x4F40 + i * 0x60)[2] = 0;
    }
}

void restart_current_scene_program_curve_group_at_existing_cursor_candidate(u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED840[e->anim][e->step] << 2;
}

void restart_scene_slot_curve_from_direct_remap_selector_candidate(u8 v, u8 i) {
    RoomSwitch *e = SWITCH(i);

    e->unk4 = 1;
    e->unk9 = D_006ED800[v] << 2;
}
