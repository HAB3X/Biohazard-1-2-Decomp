/* The game's work memory: part buffers handed out per owner, the scenario's player motions and the room's enemy
   kinds. */
#include "common.h"
#include "options.h"
#include "model.h"
#include "enemy.h"
#include "game.h"

void initialize_sixteen_model_texture_cache_slots_and_four_motion_payloads_candidate(GameWork *w);

void push_front_arena_checkpoint_into_eight_slot_tracker(u32 *mark);
u32 allocate_front_arena_bytes_and_update_checkpoint_usage(u32 size);
void restore_front_arena_checkpoint_and_clear_tracker_suffix(u32 *mark);

void cScriptBase_sm_printf(const char *fmt, ...);     /* debug print, empty */
extern char D_00231C80[];
extern char D_00231CA0[];
u8 *record_pool_reserve(s32 count, s32 owner);
#ifdef VERSION_F2   /* File 2's names */
#define D_0048B9B8 D_48B9B8
#define D_0048B9BA D_48B9BA
#define D_0048B5B0 D_490810
#endif
extern u16 D_0048B9B8[];    /* the player motion set loaded */
extern s16 D_0048B9BA[];
extern u16 D_0048B5B0[];    /* per scenario: its player motion set */
void release_motion_families_one_and_two_candidate(void);
void load_numbered_common_and_active_character_motion_banks_candidate(u16 id);
extern u16 D_0048B7B0[];
extern u16 D_0048B8B0[];
extern u16 D_0048B9B0[];
extern u16 D_0048B9B2[];
extern u16 D_0048B9BC[];
extern u16 D_0048B9BE[];
extern s8 D_0023BD84;
extern s8 D_0023BD85;
extern u32 D_006D6150[];
extern EnemySet D_0071A030[];
#define BIT(a, n) ((1 << ((n) & 0x1F)) & (a)[(n) >> 5])
void func_001B1E70(void);

/* Takes the game's work memory (again), with room for count entries. */
void initialize_model_part_record_arena_candidate(s32 count) {
    GameWork *w;
    u8 *p;
    s32 size;
    s32 n;

    w = &D_0029B140;
    if (D_00306590.unk10[3] != 0) {
        restore_front_arena_checkpoint_and_clear_tracker_suffix(w->mark);
    }
    memset(w, 0, sizeof(GameWork));
    push_front_arena_checkpoint_into_eight_slot_tracker(w->mark);
    n = count * 0x98;
    size = n + 0x2B680;
    p = (u8 *)allocate_front_arena_bytes_and_update_checkpoint_usage(size);
    memset(p, 0, size);
    w->unk10 = p;
    w->unk14 = (u32)(p + n);
    w->count = count;
    w->used = 0;
    w->nbufs = 0;
    initialize_sixteen_model_texture_cache_slots_and_four_motion_payloads_candidate(w);
    D_00306590.unk10[3] = 1;
}

/* A free part buffer of count entries handed out before (to owner). */
u8 *reuse_inactive_model_part_span_by_length_candidate(count, owner)
s16 count;
u8 owner;
{
    GameWork *w = &D_0029B140;
    s32 i;

    if (D_0029B140.nbufs == 0) {
        return NULL;
    }
    for (i = 0; i < w->nbufs; i++) {
        if (w->owner[i] == 0 && w->counts[i] == count) {
            w->owner[i] = owner + 1;
            return w->bufs[i];
        }
    }
    return NULL;
}

#ifdef NON_MATCHING   /* registers/scheduling of the stores */
/* A part buffer of count entries for owner. */
// src: PAL-SERVER 0x001AB460 GUESS (confidence: medium)
u8 *record_pool_reserve(s32 count, s32 owner) {
    GameWork *w;
    u8 *p;
    s32 n;

    if (D_00306590.unk10[3] == 0) {
        cScriptBase_sm_printf(D_00231C80);
    }
    if ((p = reuse_inactive_model_part_span_by_length_candidate(count, owner)) != NULL) {
        return p;
    }
    w = &D_0029B140;
    if (D_0029B140.nbufs == 100) {
        cScriptBase_sm_printf(D_00231CA0);
    }
    if (w->count - w->used < count) {
        cScriptBase_sm_printf(D_00231CA0);
    }
    p = w->unk10 + w->used * 0x98;
    n = w->nbufs;
    w->bufs[n] = p;
    w->counts[n] = count;
    w->owner[n] = (u8)owner + 1;
    w->used += (s16)count;
    w->nbufs++;
    return p;
}
#endif

void clear_two_shared_motion_bank_cursors_candidate(void) {
    D_0048B9B8[0] = 0;
    D_0048B9BA[0] = 0;
}

/* (empty) */
void func_001B1D30(Slot1468 *m) {
}

/* The scenario's player motions, when they differ from the ones loaded. */
void reload_common_and_character_motion_banks_when_room_selector_changes(void) {
    u16 *p;
    u16 cur = D_0048B9B8[0];
    u16 n = D_0048B5B0[D_00306590.unk1C];
    if (n != cur) {
        if (cur) {
            release_motion_families_one_and_two_candidate();
        }
        p = &D_0048B5B0[D_00306590.unk1C];
        D_0048B9B8[0] = *p;
        load_numbered_common_and_active_character_motion_banks_candidate(*p);
    }
}

/* Gives back every part buffer after the last one still owned. */
void trim_inactive_model_part_arena_tail_after_highest_marked_span(void) {
    GameWork *w = &D_0029B140;
    s32 i;
    s32 n;

    for (i = 99; i >= 0; i--) {
        if (w->owner[i] != 0) {
            break;
        }
    }
    if (i >= 0) {
        for (i++; i < 100; i++) {
            n = w->counts[i];
            if (n != 0) {
                w->bufs[i] = NULL;
                w->counts[i] = 0;
                w->used -= (s16)n;
                w->nbufs--;
            }
        }
    }
}

/* The enemy kinds (and their models) the room's enemy sets have now, for the two enemy groups:
   the lists before are kept in prev*, and D_0023BD84/5 say the group's table changed. */
#ifdef NON_MATCHING   /* two unrolled passes in the original */
void func_001B1E70(void) {
    u16 id = D_00306590.unk1C;
    u16 cur;
    u16 model;
    EnemySet *e;
    s32 nk;
    s32 nm;
    s32 n = D_0048BF60.unkBE;
    s32 i;
    s32 j;
    s32 found;
    s32 g;

    for (g = 0; g < 2; g++) {
        cur = g == 0 ? D_0048B7B0[id] : D_0048B8B0[id];
        if (cur != (g == 0 ? D_0048B9BC[0] : D_0048B9BE[0])) {
            if (g == 0) {
                D_0023BD84 = 1;
            } else {
                D_0023BD85 = 1;
            }
        }
        for (i = 0x1F; i >= 0; i--) {
            D_0048A810.prevKinds[g][i] = D_0048A810.kinds[g][i];
            D_0048A810.prevModels[g][i] = D_0048A810.models[g][i];
            D_0048A810.kinds[g][i] = -1;
            D_0048A810.models[g][i] = -1;
        }
        nk = 0;
        nm = 0;
        for (i = 0, e = D_0071A030; i < n; i++, e++) {
            if (!BIT(D_006D6150, e->type) || e->type != (g == 0 ? D_0048B9B0[0] : D_0048B9B2[0])) {
                continue;
            }
            if (g == 0) {
                if (D_0048AC10.areaA[e->room] != D_0048AC10.areaA[id]) {
                    continue;
                }
            } else if (D_0048AC10.areaB[e->room] != D_0048AC10.areaB[id]) {
                continue;
            }
            if (e->always == 0 && e->room != id) {
                continue;
            }
            if (!BIT(D_0048AC10.flags, e->flag)) {
                continue;
            }
            found = 0;
            for (j = 0; j < nk; j++) {
                if (D_0048A810.kinds[g][j] == e->variant) {
                    found = 1;
                }
            }
            if (found == 0) {
                D_0048A810.kinds[g][nk++] = e->variant;
            }
            model = g == 0 ? D_0048AC10.modelA[D_0048AC10.areaA[id]] : D_0048AC10.modelB[D_0048AC10.areaB[id]];
            found = 0;
            for (j = 0; j < nm; j++) {
                if (D_0048A810.models[g][j] == model) {
                    found = 1;
                }
            }
            if (found == 0) {
                D_0048A810.models[g][nm++] = model;
            }
        }
        if (g == 0) {
            D_0048B9BC[0] = cur;
        } else {
            D_0048B9BE[0] = cur;
        }
    }
}
#endif

/* Whether an enemy set of a group's type is in the same area (by the group's table) as us. */
s32 test_scene_record_type_and_room_group_against_either_active_group(EnemySet *e) {
    if (e->type == D_0048AC10.type[0] && D_0048AC10.areaA[D_00306590.unk1C] == D_0048AC10.areaA[e->room]) {
        return 1;
    }
    if (e->type == D_0048AC10.type[1] && D_0048AC10.areaB[D_00306590.unk1C] == D_0048AC10.areaB[e->room]) {
        return 1;
    }
    return 0;
}

/* Gives the game's work memory back, when it is taken. */
void release_and_clear_model_part_record_arena_candidate(void) {
    if (D_00306590.unk10[3] != 0) {
        restore_front_arena_checkpoint_and_clear_tracker_suffix(D_0029B140.mark);
        memset(&D_0029B140, 0, sizeof(GameWork));
        D_00306590.unk10[3] = 0;
    }
}
