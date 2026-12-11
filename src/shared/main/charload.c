/* Loading a character's model and textures: textures 0x1000 + 8 * kind (0x1100 for the high
   detail ones, unk54D == 1), models in D_0047F4D0[kind], what they hold in D_003BB520[kind]. */
#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"

void flSetRenderState(s32 cmd, u32 arg);
void set_current_asset_registry_key(s32 base);
void load_texture_list_file(u32 arg, s32 id);
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);
u8 *record_pool_reserve(s32 count, s32 owner);

extern u8 D_003BB520[][0x824];      /* per character: what they hold (byte 0: loaded) */
extern Slot1468 D_0047F4D0[];

typedef struct {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[4];
} Unk3559A0;

extern Unk3559A0 D_003559A0[];
extern s32 D_0023A0C4;
void load_character_stat_table(Slot1468 *m, void *model, s16 *tex);
void func_001B1D30(Slot1468 *m);
void load_room_object_table(Slot1468 *m, void *model, u8 mode);
void model_load_dispatch_by_id(s32 id, Slot1468 *m, void *motion);
char *build_texture_file_name(s32 id, u32 arg, s32 mode, s32 high);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
u32 strlen(const char *s);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
extern u8 *D_0023BC7C;      /* the load buffer */
extern char D_00238098[];   /* ".AMO" */
extern char D_002380A0[];   /* ".AHI" */

/* The room's effects model (ef%02d, textures 0x2000) and its effect table (efdata%02d.bin). */
typedef struct {
    u8 unk0[0x18];
    Slot1468 *model;    /* 0x18 */
    u8 *unk1C;          /* 0x1C: -> unk460 */
    s32 unk20;
    s32 unk24;
    u8 unk28[0x60 - 0x28];
    u8 data[0x400];     /* 0x60 */
    u8 unk460[4];
} EffectData;

extern EffectData D_00363950;
extern Slot1468 D_00389750;
extern Slot1468 D_0039A3D0;
extern char D_002382D0[];   /* "ef%02d" */
extern char D_002382E0[];   /* "data\\rom\\etc\\efdata%02d.bin" */
extern char D_00238300[];   /* "efdata%02d.bin" */
extern char D_00238218[];   /* "objS%02d" */
extern u8 *D_003065DC;
void asset_load_named_or_indexed(const char *name, Slot1468 *m, s32 id, u32 flags);
s32 sprintf(char *dst, const char *fmt, ...);
void *memset(void *p, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
void construct_object_bank_key_2A00(u8 room);
extern u8 D_0023BE2C;           /* the room texture buffer in use (0/1) */
extern Slot1468 D_004700F0;     /* (Room + 0x60) */
extern u8 D_00470090[];         /* Room */
extern Slot1468 D_0038E774;
void func_001A97A0(u8 room, u8 a, u8 b);

/* The room's effects (e%03d%02d%02d.bin): {n1, n1 * 8 bytes} {n2, n2 * 12} {n3, n3 * 0x30} and
   the rest for copy_packed_three_span_scene_parameter; the object model (D_0038E774) draws them. */
typedef struct {
    u8 unk0[0x18];
    Slot1468 *model;    /* 0x18 */
    u8 unk1C[4];
    s32 n1;             /* 0x20 */
    s32 n3;             /* 0x24 */
    s32 n2;             /* 0x28 */
} RoomEffects;

extern RoomEffects D_0036397C;
extern Slot1468 *D_00363994;    /* (D_0036397C.model) */
extern u8 D_00363910[];
extern u8 D_003632F0[];
extern u8 D_00363310[];
extern u8 D_0037B9B0[];
extern char *D_0023A0F8;
extern char D_00238230[];   /* "%sr%03d\\e%03d%02d%02d.bin" */
extern char D_00238250[];   /* "e%03d%02d%02d.bin" */
extern char D_00238270[];   /* "ROOM EFFECT OVER!! (num %d)" */
extern char D_00238290[];   /* "ROOM EFFECT OVER!! (size %x)" */
extern char D_002382B0[];   /* "    ARE U OK?" */
extern char D_002382C0[];   /* "   PUSH START" */
extern s16 D_0023BB98;          /* debug checks */
extern u32 D_003064D0[];        /* (pad 1: buttons) */
s32 load_current_scenario_member_by_name(const char *name, void *buf);
void func_001AF820(void);
void set_palette_entry_opaque(s32 a);
void printf_at_in_color(s32 x, s32 y, s32 color, s32 a, const char *fmt, ...);
void func_001B9140(s32 a);
void copy_packed_three_span_scene_parameter(void *data, RoomEffects *fx, u8 *out);
void load_room_script_and_event_data(u8 room, u8 a, u8 b);
extern char D_002380C0[]; /* "%03d%02d%02d.bin" */
extern char D_002380E0[]; /* "DATA\\ROM\\MODEL\\ST_HIT\\r%03d\\w%s" */
extern char D_00238100[]; /* "w%s" */
extern char D_00238110[]; /* "DATA\\ROM\\MODEL\\ST_HIT\\r%03d\\g%s" */
extern char D_00238130[]; /* "g%s" */
extern u8 *D_003065FC[]; /* (Options) */
void initialize_and_relocate_collision_grid(u8 *walls);
void initialize_and_relocate_floor_grid_b(u8 *ground);
s32 load_paired_data_files(u8 room, u8 a, u8 b);

/* The render state models are loaded under. */
// src: PAL-SERVER 0x001CF360 GUESS (confidence: high)
void set_default_msg_attributes(void) {
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0);
    flSetRenderState(2, 0);
}

/* The character's textures. */
void select_actor_texture_list(DrawObjFull *obj, u8 kind, u8 costume) {
    u32 arg;

    if (obj->unkBB4 != 0) {
        arg = (obj->unkBB4 - 1) | 0x8000;
        if (obj->unk54D == 1) {
            load_texture_list_file(kind, obj->kind * 8 + 0x1100);
            return;
        }
        load_texture_list_file(arg, obj->kind * 8 + 0x1000);
        return;
    }
    if (obj->unk54D == 1) {
        load_texture_list_file(kind, obj->kind * 8 + 0x1100);
        return;
    }
    load_texture_list_file((costume << 16) | kind, obj->kind * 8 + 0x1000);
}

/* The held item's model (only for characters whose kind has one). */
// src: PAL-SERVER 0x001CF570 GUESS (confidence: medium)
void prepare_area_member_update_aux(DrawObjFull *obj, u8 kind) {
    Slot1468 *m;

    D_003BB520[obj->kind][0] = 0;
    /* match: reading unkC through an s32 view of the entry; the member access compiles differently. */
    if (((s32 *)&D_003559A0[kind])[3] != 0) {
        flSetRenderState(0x15, 2);
        flSetRenderState(1, 0x800);
        flSetRenderState(0x12, 0x8000);
        flSetRenderState(0x62, 1);
        flSetRenderState(0xC, 0);
        flSetRenderState(0x66, 1);
        flSetRenderState(2, 0);
        flSetRenderState(0, 0);
        D_003BB520[obj->kind][0] = 1;
        m = (Slot1468 *)&D_003BB520[obj->kind][4];
        m->buf = record_pool_reserve(0x20, 1);
        m->unk818 = NULL;
    }
}

/* The character's model. */
void prepare_actor_main_model_record(DrawObjFull *obj, u8 kind, u8 costume) {
    s32 n;
    Slot1468 *m;
    s32 high = obj->unk54D;
    u32 arg = kind;

    if (D_00306590.unk17 == 0) {
        if (obj->unkBB4 != 0) {
            n = 0;
            if (high == 1) {
                set_current_asset_registry_key(obj->kind * 8 + 0x1100);
            } else {
                set_current_asset_registry_key(obj->kind * 8 + 0x1000);
                arg = (obj->unkBB4 - 1) | 0x8000;
            }
        } else {
            n = 0;
            if (high == 1) {
                set_current_asset_registry_key(obj->kind * 8 + 0x1100);
            } else {
                set_current_asset_registry_key(obj->kind * 8 + 0x1000);
            }
        }
    }
    set_default_msg_attributes();
    if (high == 1) {
        n++;
    }
    n |= kind << 16;
    m = &D_0047F4D0[obj->kind];
    m->buf = record_pool_reserve(0x20, n);
    m->unk0 = (u32 *)m->unk820;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (D_00306590.unk17 == 0) {
        load_model_by_file_name((costume << 16) | arg, -1, m, ((high & 7) << 29) | 2);
        if (high == 1) {
            prepare_area_member_update_aux(obj, kind);
        }
    }
}

/* Loads a model by its file name (build_texture_file_name; id -1: the current texture id base): the .AMO file sets the
   model up (1), the .AHI file its motion (2). The sum of what was loaded. */
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags) {
    char path[0x100];
    s32 loaded = 0;
    char *name;
    u8 *buf;
    char *file;

    if (id == -1) {
        id = D_0023A0C4;
        if (id == -1) {
            return 0;
        }
    }
    name = build_texture_file_name(id, arg, 1, (flags >> 29) & 7);
    if (name == NULL) {
        return 0;
    }
    if (strlen(name) == 0) {
        return 0;
    }
    strcpy(path, name);
    strcat(path, D_00238098);
    buf = D_0023BC7C;
    file = path;
    if (gfx_decode_image_dispatch(file, buf, 1, 0) > 0) {
        load_character_stat_table(m, buf, 0);
        func_001B1D30(m);
        load_room_object_table(m, buf, flags);
        loaded = 1;
    }
    strcpy(path, name);
    strcat(path, D_002380A0);
    buf = D_0023BC7C;
    if (gfx_decode_image_dispatch(file, buf, 1, 0) > 0) {
        m->unk81C = 0;
        model_load_dispatch_by_id(id, m, buf);
        loaded += 2;
    }
    return loaded;
}

/* Sets a model up from its data (and its motion, when there is one). */
s32 build_model_from_raw_sections(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex) {
    load_character_stat_table(m, model, tex);
    func_001B1D30(m);
    load_room_object_table(m, model, mode);
    if (motion == NULL) {
        return 1;
    }
    model_load_dispatch_by_id(D_0023A0C4, m, motion);
    return 3;
}

/* Left empty in the release. */
void func_001D4E00(u8 kind) {
}

/* Sets up the render states and creates a snapshot slot under asset key 0x2000. */
// src: PAL-SERVER 0x001D0040 GUESS (confidence: high)
void libsnap_send_op04_create_slot(void) {
    char name[0x20];
    void *p;
    u8 *buf;
    s32 n;

    set_current_asset_registry_key(0x2000);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0x62, 1);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 0);
    flSetRenderState(2, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0, 0);
    p = &D_00389750;
    D_00389750.buf = record_pool_reserve(0x400, 4);
    D_00389750.unk818 = NULL;
    if (D_00306590.unk17 == 0) {
        load_model_by_file_name(D_00306590.unk1A, -1, p, 2);
    } else {
        memset(name, 0, 0x20);
        sprintf(name, D_002382D0, D_00306590.unk1A);
        asset_load_named_or_indexed(name, p, 0x2000, 0x10002);
    }
    p = &D_00363950;
    D_00363950.unk20 = 0;
    D_00363950.unk24 = 0;
    D_00363950.model = &D_00389750;
    buf = (u8 *)(D_00306590.unk4C + 0x2FF000);
    memset(name, 0, 0x20);
    sprintf(name, D_002382E0, D_00306590.unk1A);
    if (D_00306590.unk17 != 0) {
        sprintf(name, D_00238300, D_00306590.unk1A);
    }
    n = gfx_decode_image_dispatch(name, buf, 0x10001, 0);
    if (n != 0) {
        memcpy(D_00363950.data, buf, n);
        ((EffectData *)p)->unk1C = D_00363950.unk460;
    }
}

/* The room's "ST" textures (loose files only). */
/* Sets up the render states and loads the small model for slot i into the model at t + 0x70. */
void send_op0b_small(u8 *t, u8 slot, u16 id);
#ifdef NON_MATCHING   /* the original saves four registers (frame 0x50, 2 words more) and keeps t in s3; the compile saves three, so all register numbers differ */
void send_op0b_small(u8 *t, u8 slot, u16 id) {
    s32 i = slot;
    Slot1468 *m;

    set_current_asset_registry_key(0x3000 + i * 8);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0x62, 0);
    flSetRenderState(0xC, 1);
    flSetRenderState(0x66, 0);
    flSetRenderState(2, 0);
    flSetRenderState(0, 0);
    m = (Slot1468 *)(t + 0x70);
    m->buf = record_pool_reserve(8, 0xB);
    m->unk0 = (u32 *)(t + 0x890);
    m->unk818 = t + 0x910;
    if (D_00306590.unk17 == 0) {
        load_model_by_file_name(i, -1, m, 3);
    } else {
        asset_load_named_or_indexed(NULL, m, i, 3);
    }
}
#endif

// src: PAL-SERVER 0x001D1640 GUESS (confidence: medium)
void queue_stream_request_2a00_if_online(u16 room) {
    if (D_00306590.unk17 == 0) {
        load_texture_list_file(room << 16, 0x2A00);
    }
}

/* The room's object model (objS%02d, textures 0x2A00). */
void construct_object_bank_key_2A00(u8 room) {
    char name[0x100];
    Slot1468 *m;

    set_current_asset_registry_key(0x2A00);
    flSetRenderState(0x15, 2);
    flSetRenderState(1, 0x800);
    flSetRenderState(0x12, 0x8000);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(0x62, 1);
    flSetRenderState(0, 0x20);
    flSetRenderState(2, 0);
    m = &D_0039A3D0;
    m->buf = record_pool_reserve(0x240, 8);
    m->unk818 = NULL;
    if (D_00306590.unk17 == 0) {
        load_model_by_file_name(room << 16, -1, m, 3);
        return;
    }
    sprintf(name, D_00238218, room);
    asset_load_named_or_indexed(name, m, 0x2A00, 0x10003);
}

/* The room's geometry: loose files (textures first, buffered 0/1). */
void load_room_geometry_files(u8 room, u8 a, u8 b) {
    u8 old;

    if (D_00306590.unk17 == 0) {
        old = D_0023BE2C;
        D_0023BE2C = old ^ 1;
        load_texture_list_file((room << 16) | (a << 8) | b, (D_0023BE2C << 7) + 0x1800);
    }
}

#pragma push
#pragma opt_propagation off
/* Loads the models and textures of a room's objects, or the saved ones when the session flag is set. */
void load_room_object_resources(u8 room, u8 a, u8 b) {
    s32 i;
    Slot1468 *m;

    if (D_00306590.unk17 != 0) {
        func_001A97A0(D_00306590.unk1A, D_00306590.unk1C, D_00306590.unk1E);
        return;
    }
    set_current_asset_registry_key((D_0023BE2C << 7) + 0x1800);
    m = &D_004700F0;
    m->buf = record_pool_reserve(0x80, 6);
    m->unk818 = NULL;
    load_model_by_file_name((room << 16) | (a << 8) | b, -1, m, 2);
    for (i = 0; i < m->nparts; i++) {
        D_00470090[0x8A0 + i] = 1;
    }
}
#pragma pop

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void load_room_script_and_event_data(u8 room, u8 a, u8 b) {
    char name[0x100];
    s32 *p;
    u32 size;
    s32 n1;
    s32 n3;

    set_current_asset_registry_key(D_0023BE2C * 0x30 + 0x2100);
    flSetRenderState(0x15, 0);
    flSetRenderState(1, 0);
    flSetRenderState(0x12, 0);
    flSetRenderState(0x62, 0);
    flSetRenderState(0xC, 0);
    flSetRenderState(0x66, 1);
    flSetRenderState(2, 0);
    if (D_00306590.unk17 == 0) {
        D_0038E774.buf = record_pool_reserve(0x400, 7);
        D_0038E774.unk818 = NULL;
        load_model_by_file_name((room << 16) | (a << 8) | b, -1, &D_0038E774, 2);
    }
    D_00363994 = &D_0038E774;
    D_0036397C.model = &D_0038E774;
    D_0036397C.n1 = 0;
    p = (s32 *)(D_003065DC + 0x200000);
    D_0036397C.n3 = 0;
    D_0036397C.n2 = 0;
    memset(name, 0, sizeof(name));
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00238230, D_0023A0F8, D_00306590.unk1A, D_00306590.unk1A, D_00306590.unk1C, D_00306590.unk1E);
        size = gfx_decode_image_dispatch(name, p, 1, 0);
    } else {
        sprintf(name, D_00238250, D_00306590.unk1A, D_00306590.unk1C, D_00306590.unk1E);
        size = load_current_scenario_member_by_name(name, p);
    }
    if (size == 0) {
        return;
    }
    n1 = *p++;
    memcpy(D_00363910, p, n1 * 8);
    p = (s32 *)((u8 *)p + ((n1 * 8) & ~3));
    D_0036397C.n2 = *p++;
    memcpy(D_003632F0, p, D_0036397C.n2 * 12);
    p = (s32 *)((u8 *)p + ((D_0036397C.n2 * 12) & ~3));
    n3 = *p++;
    if (D_0023BB98 != 0) {
        if (n3 > 0x20 || size > 0x8000) {
            while (!(D_003064D0[0] & 0x8000)) {
                func_001AF820();
                set_palette_entry_opaque(1);
                if (n3 > 0x20) {
                    printf_at_in_color(0xD, 0xA, 2, -1, D_00238270, n3);
                } else {
                    printf_at_in_color(0xD, 0xA, 2, -1, D_00238290, size);
                }
                printf_at_in_color(0xD, 0xB, 2, -1, D_002382B0);
                printf_at_in_color(0xD, 0xD, 2, -1, D_002382C0);
                func_001B9140(1);
            }
        }
        set_palette_entry_opaque(0);
    }
    memcpy(D_00363310, p, n3 * 0x30);
    copy_packed_three_span_scene_parameter((u8 *)p + ((n3 * 0x30) & ~3), &D_0036397C, D_0037B9B0);
    D_0036397C.n1 = n1;
    D_0036397C.n3 = n3;
}
#endif

/* The room's hit data (w%03d%02d%02d.bin walls, g... ground); 1 and 2 say which loaded. */
#ifdef NON_MATCHING /* 99 vs 95 words: the original shares the "call init, r += n" tail between the two file-source branches, this compiles each copy in full; the locals also land in other saved registers */
// src: PAL-SERVER 0x001CD160 GUESS (confidence: high)
s32 load_paired_data_files(u8 room, u8 a, u8 b) {
    char id[0x100];
    char name[0x100];
    s32 r;
    u8 *buf;
    u32 off;
    s32 n;

    sprintf(id, D_002380C0, room, a, b);
    r = 0;
    buf = D_003065FC[0];
    off = 0;
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_002380E0, room, id);
        n = gfx_decode_image_dispatch(name, buf, 1, 0);
        if (n > 0) {
            off = (n + 0x3F) & ~0x3F;
            initialize_and_relocate_collision_grid(buf);
            r = 1;
        }
    } else {
        sprintf(name, D_00238100, id);
        n = load_current_scenario_member_by_name(name, buf);
        if (n > 0) {
            off = (n + 0x3F) & ~0x3F;
            initialize_and_relocate_collision_grid(buf);
            r = 1;
        }
    }
    buf += off;
    if (D_00306590.unk17 == 0) {
        sprintf(name, D_00238110, room, id);
        n = gfx_decode_image_dispatch(name, buf, 1, 0);
        if (n > 0) {
            initialize_and_relocate_floor_grid_b(buf);
            r += 2;
        }
    } else {
        sprintf(name, D_00238130, id);
        n = load_current_scenario_member_by_name(name, buf);
        if (n > 0) {
            initialize_and_relocate_floor_grid_b(buf);
            r += 2;
        }
    }
    return r;
}
#endif

/* Loads a room's paired data files (collision data). */
void room_collision_load_adapter(u8 room, u8 a, u8 b) {
    load_paired_data_files(room, a, b);
}
