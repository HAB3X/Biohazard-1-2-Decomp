/* File 2 game overlay: the item reload for a room and the two tasks of a child effect (follow its owner, then update). */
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
#include "options.h"

extern ItemSlot D_003967D0[];
void func_005657C0(void);
s32 func_00565B10(u16 room);
s32 func_00565CF0(u16 room);
void func_00566280(void);
s32 is_idle(void);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void Item_LoadRoomFile(u16 room);
s32 func_00620530(void *task);
void release_render_work_child_matrix_records_candidate(void *task);

/* Reloads the room's item data: runs the two loaders for the current room, and, when bit 0 of the option byte is set, gives every
   owned item that can be picked up and has no count a count of one. */
void Item_ReloadRoom(void) {
    u16 room = D_00306590.unk1A;
    s32 i;

    func_005657C0();
    if (is_idle() == 1) {
        func_00565CF0(room);
    } else {
        func_00565B10(room);
    }
    Item_LoadRoomFile(room);
    if (D_0048BF60.unkC6 & 1) {
        ItemSlot *slot = D_003967D0;

        for (i = 0; i < 0x100; i++, slot++) {
            if (slot->active != 0 && slot->unk6 != 0x20 && ItemSlot_TestFlags(i, 1) != 0 && ItemSlot_TestFlags(i, 0x6000) != 0 && slot->unk24 <= 0) {
                slot->unk24 = 1;
            }
        }
    }
    func_00566280();
}

/* The part of a followed actor the child effect reads: its kind byte and position. */
typedef struct EffectFollowed {
    u8 pad00[2];
    u8 type; /* 0x02 */
    u8 kind; /* 0x03 */
    u8 pad04[0x38 - 0x4];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x1F0 - 0x44];
    f32 unk1F0[3]; /* 0x1F0: the point the child follows */
} EffectFollowed;

void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(EffectFollowed *t, s32 id, f32 *pos);
void request_class1_actor_sound_bank13(EffectFollowed *t, s32 id);
void attenuate_spatial_sound_and_request(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
s8 sample_child_transform_into_matrix_work_candidate(EffectChild *e, s32 part, s32 id);
void EffectChild_Update(EffectChild *e);

/* Child effect update: counts its delay down (hidden until it ends), then after the sound delay plays the variant's sound once, ends when its life
   counter drops below zero, and otherwise samples each part's transform into the matrix work and ages its counters. */
void EffectChild_Update(EffectChild *e) {
    EffectFollowed *target;
    s16 *ids;
    s32 i;

    if (e->started == 0) {
        if (--e->delay >= 0) {
            e->visible = 0;
            return;
        }
        e->visible = 1;
        e->started = 1;
        e->sounded = 0;
    }
    if (e->sounded == 0) {
        if (--e->soundDelay < 0) {
            switch (e->variant) {
            case 1:
                target = e->target;
                attenuate_spatial_sound_and_request(target->kind + 8, e->soundId, target->kind, target->pos, 1, 0, 0);
                break;
            case 2:
                request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(e->target, e->soundId, e->pos);
                break;
            case 3:
                request_class1_actor_sound_bank13(e->target, e->soundId);
                break;
            case 0:
                break;
            }
            e->sounded = 1;
        }
    }
    if (e->unkE < 0) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    ids = e->unk114;
    for (i = 0; i < e->count; i++) {
        /* match: the part table is read relative to the id table */
        e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, *(s32 *)((u8 *)ids + i * 4 + 0x20), ids[i]);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}
