/* GAME.BIN: setting up a game from what the select screens chose (D_002F88B0). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    s16 a;
    s16 b;
} Pair16;

typedef struct {
    u8 unk0[0xE4];
    s32 unkE4[0x20];
    u8 unk164[0xA3C - 0x164];
} Work7194C0;

typedef struct {
    u8 unk0[0xDB0];
    s32 unkDB0;
    s32 unkDB4;
    s32 unkDB8;
    s16 unkDBC;
    s16 unkDBE;
    s8 unkDC0;
    s8 unkDC1;
    s16 unkDC2;
    s8 unkDC4;
    s8 unkDC5;
    s8 unkDC6;
    s8 unkDC7;
    u8 unkDC8[0x10E0 - 0xDC8];
} PlayerDB0;

typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02: 0xFF ends the file */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    s32 pos[3];         /* 0x10 */
    u8 room;            /* 0x1C */
    u8 unk1D;
    u8 variant;         /* 0x1E */
    u8 unk1F;
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[10];       /* 0x27 */
    u8 unk31;
    u8 unk32;
    u8 hpIndex;         /* 0x33 */
    u8 unk34[6];        /* 0x34 */
    u8 unk3A;
    u8 unk3B[6];        /* 0x3B */
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 unk44;
    u8 unk45[3];        /* 0x45 */
    u8 unk48;
    u8 difficulties;    /* 0x49: a bit per difficulty */
    u8 unk4A;
    u8 unk4B;
    u8 unk4C[0x60 - 0x4C];
} EnemyRec;

typedef struct {
    s8 index;           /* 0x00 */
    u8 unk1;
    u8 type;            /* 0x02 */
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[2];
    s32 unk8;
    s32 unkC;
    f32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C */
    s16 hpMax;          /* 0x1E */
    u8 unk20;
    u8 unk21;
    u8 room;            /* 0x22 */
    u8 unk23[3];
    u8 unk26;           /* 0x26 */
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F[10];       /* 0x2F */
    s8 unk39;
    s8 unk3A;
    u8 unk3B;
    s16 unk3C;          /* 0x3C */
    u8 unk3E[2];
    s8 unk40;           /* 0x40 */
    u8 unk41;
    s8 unk42;           /* 0x42 */
    u8 unk43;
    u8 unk44;
    s8 unk45;
    u8 unk46;
    u8 unk47;
    u8 unk48[6];        /* 0x48 */
    u8 unk4E[6];        /* 0x4E */
    u8 unk54;
    u8 unk55;
    u8 unk56;
    u8 unk57[3];        /* 0x57 */
    u8 unk5A;
    u8 unk5B;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E[2];
} EnemySlot;            /* 0x60 */

/* Which loaded enemy model set (2) holds a type, and its index per room. */
/* The scene data (D_0048AC10) as this file reads it: the two set types are at 0xDA0 (D_0048B9B0). */
extern struct {
    u8 pad[0xDA0];
    u16 types[2];
} D_0048AC10;

/* The room's items, then (offline, with the start option's bit 0) the ones left alone get
   unk24 = 1. */

/* A job as initialize_confirmation_selection_and_register_draw_callback_candidate sees it. */
typedef struct {
    u8 unk0[4];
    s8 result;          /* 0x04 */
    u8 unk5[0xC - 0x5];
    s16 side;           /* 0x0C */
    u8 unkE[2];
    s16 timer;          /* 0x10 */
} SideJob;

/* The room's doors (door%03d.dat). */
typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *unk8;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;

/* What initialize_record_route_work_and_publish_pose_fields_candidate fills in. */
typedef struct {
    u8 unk0[0x10];
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12: a countdown */
    u8 unk14[2];
    s16 unk16;          /* 0x16 */
    u8 unk18;           /* 0x18 */
} EnemyPlace;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

extern DrawObjFull D_00476DD0[8];   /* the players */
extern u32 D_0023BE14;              /* characters in the game */
extern s8 D_0023BB28;
extern u8 D_00718B40[0x980];
extern u8 D_0023BF78[2];
extern s32 D_00718AC0[2][0x10];
extern Work7194C0 D_007194C0;
extern Pair16 D_00717B20[0x3E8];
extern s32 D_0023BF74;
extern s32 D_0023BF70;
extern u8 D_0048BE24[0x40];
extern u8 D_0048AE20[0x10];
extern u8 D_0048AE30[0x10];
extern u8 D_0048AE70[0x10];
extern u8 D_0048AE50[0x10];
extern u8 D_0048AEA4[];
extern s8 D_0023BD84;
extern s8 D_0023BD85;
extern EnemySlot D_0071A030[0x100];
extern u8 D_00386310[0x100];
extern s8 D_007200B0[0x80];         /* each room's first slot */
extern s8 D_00720030[0x80];         /* each room's number of slots */
extern s16 D_006F5EC0[][4][8];      /* hit points by type, difficulty and index */
extern s16 D_006F4F40[][4][8];
extern u8 D_0023AFD0[];
extern char D_0070BFB0[];           /* "data/rom/scene/em_set/sgl_e%03d.emd" */
extern char D_0070BFE0[];           /* "data/rom/scene/em_set/e%03d.emd" */
extern s8 D_0048C01E[];
extern u16 D_0048B7B0[2][0x80];
extern s8 **D_006FD570[];           /* by scenario: by model index: by unk5D: rooms (-1 ends) */

/* Ten message strings (D_006D5F20's ids) copied out, at most 38 characters each. */
extern u16 D_006D5F20[10];

extern char *D_0070E280[10];
extern char D_0070E2B0[10][0x28];
extern s32 D_003063E0[];        /* buttons pressed */
extern s32 D_00387650[];        /* (the job hooks: hook 0's first word) */
extern DoorData D_00720990;
extern char D_0070DA80[];   /* "data\rom\scene\item_msg\door%03d.dat" */
extern char D_0070DAA8[];   /* "door%03d.dat" */
extern s16 D_006FD620[];        /* per enemy type */
extern s8 D_0048BF88[];

s32 get_session_mode_byte(void);
void func_005BA390(void);
s32 is_session_submode_1_or_2(void);
void func_001AB970(u16 scenario);
void load_current_scenario_common_sound_bank_into_slot_one_candidate(u16 scenario);
void format_scenario_environment_archive_and_initialize_descriptor_candidate(s32 scenario);
void format_current_movie_archive_and_initialize_descriptor_candidate(void);
void func_0034B100(void);
s32 sprintf(char *buf, const char *fmt, ...);
u8 test_current_session_mode_equals_one_candidate(void);
void resolve_emd_route_selector_into_signed_record_route_index_candidate(EnemySlot *s);
void clear_scene_resource_group_trackers_and_all_four_current_previous_id_arrays(void);
void ItemSlot_ClearAll(void);
void Item_LoadPlacesOnline(u16 room);
void Item_LoadPlacesOffline(u16 room);
void Item_LoadRoomFile(u16 room);
void Item_GiveNpcItems(void);
s32 ItemSlot_TestFlags(u8 i, s32 mask);
char *get_resident_interaction_prompt_string_unchecked_candidate(s32 id);
u32 strlen(const char *s);
void display_at_most_two_indexed_resource_message_lines_candidate(s32 msg, u16 color, s32 mode);
void display_two_cached_confirmation_strings_candidate(u16 color);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void func_00575030(SideJob *j);
void Job_Hook(s32 a, SideJob *j, void (*fn)(SideJob *j));
void DemoCameraRequest(s32 id, s32 bank);
void unregister_first_room_entity_matching_kind_and_signed_id(u8 type, s32 id);
void route_six_byte_type_six_two_argument_message(u8 i, s8 v);
s8 find_nearest_route_point_index_for_neighbor_filters_candidate(f32 *pos, s8 a, s8 b, s8 c);
s8 sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(f32 *pos, s8 a, s8 b, s8 c, s8 d);
void write_record_pose(EnemyRec *e, f32 *pos, s32 a, s32 b, s8 c);
void initialize_record_route_from_integer_xyz_or_clear_cursor_candidate(void);
void net_flps0004(SpriteBox *b);

void func_005BA5A0(void) {
    Options *opt = &D_00306590;
    GameState *g = &D_0048BF60;
    u8 *sel = D_002F88B0;
    DrawObjFull *o;
    s32 i;

    if (get_session_mode_byte() == 0) {
        g->unk62 = 1;
    }
    o = D_00476DD0;
    g->unkC6 = sel[1];
    opt->unk1A = sel[3];
    for (i = 0; i < sel[4]; i++, o++) {
        o->unkB98 = sel[8 + i];
        o->costume = sel[0xC + i];
        o->unkBB4 = ((s16 *)sel)[8 + i];
        o->isNpc = 0;
    }
    for (i = 0; i < sel[5]; i++, o++) {
        o->unkB98 = sel[0x18 + i];
        o->costume = sel[0x1A + i];
        o->unkBB4 = ((s16 *)sel)[0xE + i];
        o->isNpc = 1;
    }
    D_0023BE14 = sel[4] + sel[5];
    D_0048BF60.unkBF = D_0023BE14;
    g->unkBA = sel[2];
    D_0023BB28 = func_001ADEF0(3) & 3;
}

void zero_scene_auxiliary_sixteen_record_pool_and_two_pointer_banks_candidate(void) {
    s32 i;
    s32 j;

    memset(D_00718B40, 0, sizeof(D_00718B40));
    memset(D_0023BF78, 0, sizeof(D_0023BF78));
    for (i = 0; i < 2; i++) {
        for (j = 0xF; j >= 0; j--) {
            D_00718AC0[i][j] = 0;
        }
    }
}

void func_00685280(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    memset(&D_007194C0, 0, sizeof(D_007194C0));
    zero_scene_auxiliary_sixteen_record_pool_and_two_pointer_banks_candidate();
    for (i = 0x1F; i >= 0; i--) {
        D_007194C0.unkE4[i] = -1;
    }
    for (i = 0; i < 0x3E8; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = D_0023BE14;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)D_00476DD0)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

/* The same without clearing D_007194C0. */
void reset_scene_auxiliary_work_pools_preserving_primary_state_block_candidate(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    zero_scene_auxiliary_sixteen_record_pool_and_two_pointer_banks_candidate();
    for (i = 0x1F; i >= 0; i--) {
        D_007194C0.unkE4[i] = -1;
    }
    for (i = 0; i < 0x3E8; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = D_0023BE14;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)D_00476DD0)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

void clear_four_pending_command_slots_for_four_session_members(void) {
    memset(D_0048BE24, 0, sizeof(D_0048BE24));
}

void initialize_claim_owner_arrays_and_clear_pending_member_commands(void) {
    memset(D_0048AE20, 0xFF, sizeof(D_0048AE20));
    memset(D_0048AE30, 0, sizeof(D_0048AE30));
    memset(D_0048AE70, 0, sizeof(D_0048AE70));
    memset(D_0048AE50, -1, sizeof(D_0048AE50));
    clear_four_pending_command_slots_for_four_session_members();
}

#ifdef VERSION_F2
void func_005BEBF0(void);
void func_00692AA0(void);
void func_0065FDB0(void);
extern u8 D_24AF3C[3];
#endif
void reset_pools_initialize_roster_and_session_actor_flags_candidate(void) {
#ifdef VERSION_F2
    s32 i;

#endif
    func_005BA390();
#ifdef VERSION_F2
    func_005BEBF0();
    func_00692AA0();
    for (i = 2; i >= 0; i--) {
        D_24AF3C[i] = 0;
#else
    func_005BA5A0();
    func_00685280();
    D_0048BF60.unk36 = 1;
    D_0048AEA4[0] = 0xFF;
    D_0023BD84 = 0;
    D_0023BD85 = 0;
    initialize_claim_owner_arrays_and_clear_pending_member_commands();
    is_session_submode_1_or_2();
#endif
}
#ifdef VERSION_F2
    (*(u8 *)0x4912D6) = 1;
    (*(u8 *)0x490104) = 0xFF;
    func_0065FDB0();
    (*(u16 *)0x3137BA) = (*(u8 *)0x308073);
}
#endif

/* Per-scenario set-up. */
void prepare_current_scenario_resource_subsystems_candidate(void) {
    func_001AB970(D_00306590.unk1A);
    load_current_scenario_common_sound_bank_into_slot_one_candidate(D_00306590.unk1A);
    format_scenario_environment_archive_and_initialize_descriptor_candidate(D_00306590.unk1A);
    format_current_movie_archive_and_initialize_descriptor_candidate();
    decode_nested_npc_set_file_into_at_most_sixty_four_spawn_records_candidate();
    load_scenario_emd_records_and_expand_selected_spawn_group_candidate();
    load_asset_with_callback();
    func_0034B100();
    if (return_disabled_resident_feature_query_zero_candidate(0x58) == 0) {
        load_single_mode_navigation_resource_and_initialize_owned_overlay_consumers_candidate();
    }
}

/* The scenario's enemy placements (em_set/e%03d.emd, or sgl_e%03d.emd offline): records of 0x60
   bytes for this difficulty and this game's variant (0-3), copied into D_0071A030 by room. */

#ifdef NON_MATCHING /* first draft; File 1: 220 instructions differ (original: 369), File 2: 246 instructions differ (original: 383) */
void load_scenario_emd_records_and_expand_selected_spawn_group_candidate(void) {
    char name[0x100];
    s32 *file;
    EnemyRec *r;
    EnemySlot *s;
    s16 i;
    s16 n;
    s8 count;
    u16 room;
    u16 slot8;
    u16 variant;
    u8 diff;
    s16 hp;

    memset(D_0071A030, 0, sizeof(D_0071A030));
    for (i = 0; i < 0x100; i++) {
        D_00386310[i] = 0xFF;
    }
    file = (s32 *)D_00306590.unk4C;
    for (i = 0; i < 0x100; i++) {
        name[i] = 0;
    }
    if (is_idle() == 1) {
        sprintf(name, D_0070BFB0, D_00306590.unk1A);
    } else {
        sprintf(name, D_0070BFE0, D_00306590.unk1A);
    }
    if (gfx_decode_image_dispatch(name, file, 0x10001, 0) == 0) {
        return;
    }
    diff = 1 << D_0048BF60.unkBA;
    r = (EnemyRec *)&file[file[0] / 4];
    for (i = 0; i < 0x80; i++) {
        D_007200B0[i] = 0;
        D_00720030[i] = 0;
    }
    n = 0;
    count = 0;
    room = 0xFF;
    slot8 = func_001ADEF0(0) & 7;
    variant = func_001ADEF0(2) & 3;
    if (is_idle() == 1) {
        variant = D_0048BF60.unkBA & 3;
    }
    for (; r->type != 0xFF; r++) {
        if (r->variant != variant || !(r->difficulties & diff)) {
            continue;
        }
        s = &D_0071A030[n];
        s->index = count;
        s->unk27 = count;
        s->type = r->type;
        s->pos[0] = r->pos[0];
        s->pos[1] = r->pos[1];
        s->pos[2] = r->pos[2];
        s->unk8 = r->unk8;
        s->unkC = r->unkC;
        s->unk3 = r->unk3;
        s->unk4 = r->unk22;
        s->unk5 = r->unk4;
        s->room = r->room;
        s->unk29 = r->unk1F;
        s->unk2A = r->unk20;
        s->unk2B = r->unk5;
        s->unk3A = r->unk21;
        s->unk2D = r->unk23;
        s->unk41 = r->unk24;
        s->unk43 = r->unk25;
        s->unk44 = r->unk26;
        s->unk45 = 0;
        for (i = 0; i < 10; i++) {
            s->unk2F[i] = r->unk27[i];
        }
        hp = 0x7FFF;
        if (r->hpIndex < 8) {
            if (test_current_session_mode_equals_one_candidate()) {
                hp = D_006F5EC0[s->type][D_0048BF60.unkBA & 3][r->hpIndex];
            } else {
                hp = D_006F4F40[s->type][D_0048BF60.unkBA & 3][r->hpIndex];
            }
            s->hp = hp;
        } else {
            s->hp = 0x7FFF;
        }
        s->hpMax = hp;
        s->unk3C = r->unk44;
        s->unk20 = r->unk3A;
        s->unk26 = r->unk1D;
        s->unk46 = r->unk31;
        s->unk47 = r->unk32;
        s->unk48[0] = r->unk34[0];
        s->unk48[1] = r->unk34[1];
        s->unk48[2] = r->unk34[2];
        s->unk48[3] = r->unk34[3];
        s->unk48[4] = r->unk34[4];
        s->unk48[5] = r->unk34[5];
        s->unk4E[0] = r->unk3B[0];
        s->unk4E[1] = r->unk3B[1];
        s->unk4E[2] = r->unk3B[2];
        s->unk4E[3] = r->unk3B[3];
        s->unk4E[4] = r->unk3B[4];
        s->unk4E[5] = r->unk3B[5];
        s->unk55 = r->unk42;
        s->unk56 = r->unk43;
        s->unk57[0] = r->unk45[0];
        s->unk57[1] = r->unk45[1];
        s->unk57[2] = r->unk45[2];
        if (s->unk57[0] != 0) {
            s->unk57[0] += 0x31;
        }
        if (s->unk57[1] != 0) {
            s->unk57[1] += 0x31;
        }
        if (s->unk57[2] != 0) {
            s->unk57[2] += 0x31;
        }
        s->unk5A = r->unk48;
        s->unk5B = r->difficulties;
        s->unk5C = D_0023AFD0[r->unk4A];
        s->unk5D = r->unk4B;
        if (r->room != room) {
            room = r->room;
            D_007200B0[room] = n;
        }
        s->index = n;
        if (s->unk26 != 0) {
            register_unique_room_entity_kind_and_id_in_first_free_slot(2, n);
        }
        n++;
        count++;
        D_00720030[room]++;
        s->unk42 = slot8;
        slot8 = (slot8 + 1) & 7;
        if (s->unk26 != 0) {
            resolve_emd_route_selector_into_signed_record_route_index_candidate(s);
        }
    }
    D_0048C01E[0] = n;
    clear_scene_resource_group_trackers_and_all_four_current_previous_id_arrays();
}
#endif

u16 lookup_halfword_from_one_of_two_matching_type_banks_candidate(s8 type, s16 room) {
    s8 i;

    for (i = 0; i < VER(2, 3); i++) {
        if (type == D_0048AC10.types[i]) {
            return D_0048B7B0[i][room];
        }
    }
    return 0xFFFF;
}

s8 *lookup_record_route_sequence_for_type_bank_and_selector_candidate(EnemySlot *s) {
    u16 m = lookup_halfword_from_one_of_two_matching_type_banks_candidate((s8)s->type, s->room);
    s8 **t;
    s8 *list;

    if (m == 0xFFFF) {
        return NULL;
    }
    t = (s8 **)D_006FD570[D_00306590.unk1A][m];
    if (t == NULL) {
        return NULL;
    }
    list = t[s->unk5D];
    if (list == NULL) {
        return NULL;
    }
    if (list[0] < 0) {
        return NULL;
    }
    return list;
}

s8 find_signed_byte_in_negative_terminated_route_sequence_candidate(s8 room, s8 *list) {
    s8 i;
    s8 r;

    i = 0;
    r = -1;
    for (; list[i] >= 0; i++) {
        if (room == list[i]) {
            r = i;
            break;
        }
    }
    return r;
}

/* The rooms either side of `at` in ring (out[0] before, out[2] after, out[1] o's own 0x22), with
   wrap-around and 0 meaning o's own. */
void build_previous_current_next_route_node_triplet_candidate(u8 *o, s8 *ring, s8 at, s8 *out) {
    s8 i;

    out[1] = o[0x22];
    i = at - 1;
    if (i < 0) {
        for (i = 0; ring[(s8)(s32)i] > 0; i++) {
        }
    }
    if ((out[0] = ring[(s8)(s32)i]) <= 0) {
        if (out[0] == 0) {
            out[0] = out[1];
        } else {
            out[0] = ring[(s8)(s32)i - 1];
        }
    }
    if ((out[2] = ring[at + 1]) <= 0) {
        if (out[2] == 0) {
            out[2] = out[1];
        } else {
            out[2] = ring[0];
        }
    }
}

void resolve_emd_route_selector_into_signed_record_route_index_candidate(EnemySlot *s) {
    s8 *list;
    s8 r = -1;

    if ((list = lookup_record_route_sequence_for_type_bank_and_selector_candidate(s)) != NULL) {
        r = find_signed_byte_in_negative_terminated_route_sequence_candidate(s->room, list);
        if (r < 0) {
            r = -1;
        }
    }
    s->unk40 = r;
}

void initialize_scenario_resource_records_tables_and_actor_grants_candidate(void) {
    u16 room = D_00306590.unk1A;
    s32 i;
    ItemSlot *e;

    ItemSlot_ClearAll();
    if (is_idle() == 1) {
        Item_LoadPlacesOffline(room);
    } else {
        Item_LoadPlacesOnline(room);
    }
    Item_LoadRoomFile(room);
    if (is_idle() == 1 && (D_0048BF60.unkC6 & 1)) {
        for (i = 0, e = D_003967D0; i < 0x100; i++, e++) {
            if (e->active != 0 && e->unk6 != 0x20 && ItemSlot_TestFlags(i, 1) != 0 &&
                ItemSlot_TestFlags(i, 0x6000) != 0 && e->unk24 <= 0) {
                e->unk24 = 1;
            }
        }
    }
    Item_GiveNpcItems();
}

void cache_ten_localized_resource_strings_in_bounded_slots_candidate(void) {
    s32 n;
    s32 i;
    char *src;
    s32 j;
    char *dst;

    for (i = 0; i < VER(10, 0xB); i++) {
        src = get_resident_interaction_prompt_string_unchecked_candidate(D_006D5F20[i]);
        n = strlen(src);
        if (n >= 0x27) {
            n = 0x26;
        }
        dst = D_0070E2B0[i];
        D_0070E280[i] = dst;
        for (j = 0; j < n; j++) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}

/* display_at_most_two_indexed_resource_message_lines_candidate in mode 0. */
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color) {
    display_at_most_two_indexed_resource_message_lines_candidate(msg, color, 0);
}

/* display_at_most_two_indexed_resource_message_lines_candidate in mode 0, then display_two_cached_confirmation_strings_candidate. */
void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color) {
    display_at_most_two_indexed_resource_message_lines_candidate(msg, color, 0);
    display_two_cached_confirmation_strings_candidate(color);
}

/* Draws the first one or two of n text lines at x, y (the second 0x16 lower) in color. */
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y) {
    if (n--) {
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, x, y, color, 0x18, lines[0]);
        if (n) {
            create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, x, y + 0x16, color, 0x18, lines[1]);
        }
    }
}

/* Shows side's message lines (D_0070E280: both marked 0x37) for 15 frames, run by func_00575030. */
void initialize_confirmation_selection_and_register_draw_callback_candidate(SideJob *j, s8 side) {
    j->side = side;
    j->timer = 0xF;
    D_0070E280[side][2] = 0x37;
    D_0070E280[side ^ 1][2] = 0x37;
    Job_Hook(0, j, func_00575030);
}

/* The yes/no choice of job j: after its timer, up and down (or the 0x10 button) pick a side,
   with a sound; the 0x20 button takes it (yes for side 0, else no). Returns the result. */
s8 tick_confirmation_input_and_route_parent_task_phase_candidate(SideJob *j, s8 yes, s8 no) {
    u8 old;

    if (j->timer != 0) {
        j->timer--;
        return j->result;
    }
    old = j->side;
    if (*(s32 *)D_0048BF60.unkC0 & 0x20) {
        if (j->side == 0) {
            j->result = yes;
        } else {
            j->result = no;
        }
        DemoCameraRequest(0xC, 0);
    } else {
        if (*(s32 *)D_0048BF60.unkC0 & 0x10) {
            j->side = 1;
        } else if (D_003063E0[0] & 8) {
            j->side = 1;
        } else if (D_003063E0[0] & 4) {
            j->side = 0;
        }
        if (j->side != old) {
            DemoCameraRequest(0xB, 0);
        }
    }
    D_00387650[0] = 1;
    Job_Hook(0, j, func_00575030);
    return j->result;
}

/* Loads the room's door file (door%03d.dat, by D_00306590.unk1A) into D_00306590.door and makes its offsets
   pointers. */
void load_scenario_door_records_and_initialize_admission_bytes_candidate(void) {
    char name[0x100];
    DoorData *d;
    u8 *buf;
    s32 size;

    if (D_00306590.door == NULL) {
        return;
    }
    memset(D_00306590.door, 0, 0x4000);
    memset(&D_00720990, 0, sizeof(D_00720990));
    D_00720990.buf = D_00306590.door;
    d = &D_00720990;
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_0070DA80, D_00306590.unk1A);
        size = gfx_decode_image_dispatch(name, D_00720990.buf, 1, 0);
    } else {
        sprintf(name, D_0070DAA8, D_00306590.unk1A);
        size = load_current_scenario_member_by_name(name, D_00720990.buf);
    }
    d->size = size;
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}

/* Script op: enemy group args[0] back (its bit in D_0048BBC0 cleared; the marks of its enemies
   gone). */
s32 script_op_clear_flag_and_notify_matching_scene_records(u32 *args) {
    EnemySlot *s = D_0071A030;
    u32 n = args[0];
    s32 i;

    D_0048BBC0[n >> 5] &= ~(1 << (n & 0x1F));
    for (i = 0; i < 0x100; i++, s++) {
        if (s->unk26 != 0 && s->unk4 == n) {
            unregister_first_room_entity_matching_kind_and_signed_id(2, i);
        }
    }
    return 0;
}

/* The enemy of group (its number sub in it): unk2E = v, told on. */
void set_first_matching_record2e_and_emit_actor_index_notification_candidate_00578AA0(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySlot *s = D_0071A030;

    for (i = 0; i < D_0048BF60.unkBE; i++, s++) {
        if (s->unk4 == group && s->unk2D == sub) {
            s->unk2E = v;
            route_six_byte_type_six_two_argument_message(i, v);
            return;
        }
    }
}

/* Sets t's countdown (unk12) to ten times the slot's unk3C, or 150 when that is not positive. */
void seed_record_route_work_timer_from_ten_times_parameter_candidate(EnemySlot *e, EnemyPlace *t) {
    s16 n = e->unk3C * 10;

    t->unk12 = n;
    if (n <= 0) {
        t->unk12 = 150;
    }
}

/* The slot's type's entry in D_006FD620. */
s16 read_record_type_route_wait_parameter_candidate(EnemySlot *e) {
    return D_006FD620[e->type];
}

/* Whether the slot's unk44 is 1. */
s8 test_record_byte44_equals_one(EnemySlot *e) {
    s8 r = 0;

    if (e->unk44 == 1) {
        r = 1;
    }
    return r;
}

/* Places t from record e: its unk10 and unk16 from the record's position and v (find_nearest_route_point_index_for_neighbor_filters_candidate,
   sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate), its countdown, then write_record_pose. */
void initialize_record_route_work_and_publish_pose_fields_candidate(EnemyRec *e, EnemyPlace *t, s32 a, s32 b, s8 *v, s32 c) {
    f32 pos[3];

    pos[0] = e->pos[0];
    pos[1] = e->pos[1];
    pos[2] = e->pos[2];
    t->unk10 = find_nearest_route_point_index_for_neighbor_filters_candidate(pos, v[1], v[2], v[0]);
    t->unk16 = sample_route_point_with_random_xz_jitter_and_endpoint_result_candidate(pos, v[1], v[2], v[0], (s8)t->unk10);
    seed_record_route_work_timer_from_ten_times_parameter_candidate((EnemySlot *)e, t);
    write_record_pose(e, pos, a, b, (s8)c);
    t->unk18 = 0;
}

/* Sets t's unk18 from record e: 8 when its unk2E is 0; 0x14 or 0x15 (by test_record_byte44_equals_one) with bit
   0 of unk45, 0x16 with bit 1; otherwise 10 when D_0048BF88 is set, after initialize_record_route_from_integer_xyz_or_clear_cursor_candidate. */
s32 initialize_record_route_work_phase_from_flags_candidate(EnemyRec *e, EnemyPlace *t) {
    if (e->unk27[7] == 0) {
        t->unk18 = 8;
    } else if (e->unk45[0] & 1) {
        if (test_record_byte44_equals_one((EnemySlot *)e)) {
            t->unk18 = 0x14;
        } else {
            t->unk18 = 0x15;
        }
    } else if (e->unk45[0] & 2) {
        t->unk18 = 0x16;
    } else {
        initialize_record_route_from_integer_xyz_or_clear_cursor_candidate();
        if (D_0048BF88[0] != 0) {
            t->unk18 = 10;
        }
    }
    return 0;
}

/* Draws the two lines D_0070E280[0] and [1] at (0x188, 0x198) and (0x1D0, 0x198) in color. */
void display_two_cached_confirmation_strings_candidate(u16 color) {
    create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, 0x188, 0x198, color, 0x18, (u8 *)D_0070E280[0]);
    create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(0, 0x1D0, 0x198, color, 0x18, (u8 *)D_0070E280[1]);
}

/* Steps e's unk40 through list; back to 0 at a negative entry. */
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(EnemyRec *e, s8 *list) {
    e->unk3B[5]++;
    if (list[e->unk3B[5]] < 0) {
        e->unk3B[5] = 0;
    }
}

/* Draws a box in color round w by h cells of 24 at x, y. */
void emit_grid_sized_rectangle_from_signed_coordinates_candidate(s16 x, s16 y, s16 w, s16 h, u32 color) {
    SpriteBox b;

    b.x0 = x - 3;
    b.y0 = y - 1;
    b.x1 = x + w * 24 + 5;
    b.y1 = y + h * 24 + 3;
    b.color = color;
    net_flps0004(&b);
}

/* Whether record e has bit 0 of unk45, unk44 at 1 and its set's timer off (0xFF). */
s8 test_record_route_flag_and_unassigned_owner_slot_candidate(EnemyRec *e) {
    s8 r = 0;

    if ((e->unk45[0] & 1) && e->unk44 == 1 && D_00386310[e->unk0[0]] == 0xFF) {
        r = 1;
    }
    return r;
}
