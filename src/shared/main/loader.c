/* Loading files by name from ROMDATA.AFS or the current room's archive. */
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"

extern u16 D_003065AA[];

s32 sprintf(char *dst, const char *fmt, ...);
s32 strlen(const char *s);
char *strupr(char *s);
s32 find_archive_name_in_table(char **table, s32 n, const char *name);
s32 find_data_archive_member(const char *path);
void load_default_data_archive(const char *name, RoomPart *part, s32 unused);
s32 get_session_mode_byte(void);
void func_822180(void);     /* NETAQ.BIN: keep the connection going while loading */

extern ADXF D_0023BB04;     /* file being read */

#ifdef VERSION_F2
#define OVL_NETAQ_FLAG 0xDA
#define ONLINE_CHECK 9      /* is_overlay_loaded's check for "online" (File 2 numbers them differently) */
#else
#define OVL_NETAQ_FLAG 0xCA
#define ONLINE_CHECK 7
#endif

extern char D_0022ECE0[];   /* "rfff/rfff.afs" */
extern char D_0022ECF0[];   /* "%sr%03d/r%03d.afs" */
extern char D_0022ED08[];   /* "scenario/" */
extern char D_0022ED18[];   /* "RFFF_H.BIN" */
extern char D_0022ED28[];   /* "R%03d_H.BIN" */

typedef struct {
    s32 unk0;
    s32 tex;            /* 0x04: offset of the textures ({size, LZ data}...) */
    s32 unk8;
    s32 ntex;           /* 0x0C */
    s32 unk10;
    s32 model;          /* 0x14 */
    s32 unk18[3];
    s32 motion;         /* 0x24 */
    s32 unk28[7];
    s32 unk44;          /* 0x44: 0x1324 bytes for D_0023BCD0 */
    s32 unk48[3];
    s32 held;           /* 0x54: the held item's model */
    s32 unk58[10];
} NbdHeader;

extern u8 *D_003065DC[];        /* (Options.unk4C) work memory */
extern u8 *D_00306640[];        /* (Options) */
extern u8 *D_0023BCD0;
extern char D_0022ED60[];   /* "%sPL\\HP%02d.NBD" */
extern char D_0022ED70[];   /* "COMMON\\" */
extern char D_0022ED80[];   /* "%sNPC\\N%02d.NBD" */
extern char D_0022ED90[];   /* "%sNPC\\N%d.NBD" */
extern char D_0022EDA0[];   /* "%sPL\\P%02d_%02d.NBD" */
extern char D_0022EDC0[];   /* "%sPL\\EP%02d_%02d.NBD" */
extern Slot1468 D_0047F4D0[];
extern u8 D_003BB520[][0x824];
void lz_decompress_halfwords(void *src, void *dst);
s32 register_texture_bytes(u32 tim, s32 id);
void set_current_asset_registry_key(s32 base);
void flCompact(void);
void flMemcpy(void *dst, void *src, s32 size);
void prepare_actor_main_model_record(DrawObjFull *obj, u8 kind, u8 costume);
void prepare_area_member_update_aux(DrawObjFull *obj, u8 kind);
s32 build_model_from_raw_sections(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex);
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj);
extern char D_0022EDD8[]; /* ".NBD" */
extern char D_0022EDE0[]; /* "%s.NBD" */
extern char D_0022EDE8[]; /* "%s%s.NBD" */
s32 get_current_asset_registry_key(void);
char *build_texture_file_name(s32 id, u32 arg, s32 kind, s32 alt);
s32 load_current_scenario_member_by_name(const char *name, void *buf);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
char *strrchr(const char *s, s32 c);
void asset_load_named_or_indexed(const char *name, Slot1468 *m, s32 id, u32 flags);

/* The room's geometry (R%03d%02d%02d.NBD): its textures (files of the room's archive, ids
   0x1800 + 0x80 * the double buffer), model (D_004700F0) and its object model (D_0038E774,
   textures 0x2100 + 0x30 * the buffer). */
typedef struct {
    s32 unk0;
    s32 tex; /* 0x04: {count, count file ids} */
    s32 unk8[3];
    s32 model; /* 0x14 */
    s32 unk18[3];
    s32 motion; /* 0x24 */
    s32 unk28[3];
    s32 objModel; /* 0x34 */
    s32 unk38[3];
    s32 objMotion; /* 0x44 */
    s32 unk48[2];
} RoomNbdHeader;

extern char D_0022ED40[]; /* "R%03d%02d%02d.NBD" */
extern u8 D_0023BE2C; /* the room texture buffer in use (0/1) */
extern Slot1468 D_004700F0; /* (Room + 0x60) */
extern u8 D_00470090[]; /* Room */
extern Slot1468 D_0038E774;
void flSetRenderState(s32 cmd, u32 arg);
u8 *record_pool_reserve(s32 count, s32 owner);
void func_001A97A0(u8 room, u8 a, u8 b);
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base);

/* Is overlay `id` loaded in range `slot` (0: 0x540000, 1: 0x820000, 2: 0x6C0000)? */
s32 is_overlay_loaded(s32 id, s32 slot) {
    switch (slot) {
    case 0:
        if (D_00306590.ovl54 == id) {
            return 1;
        }
        break;
    case 1:
        if (D_00306590.ovl82 == id) {
            return 1;
        }
        break;
    case 2:
        if (((u8 *)&D_00306590)[OVL_NETAQ_FLAG] == id) {
            return 1;
        }
        break;
    }
    return 0;
}

/* A file's number in a partition, or -1. */
s32 find_archive_member_index_by_name(RoomPart *pt, const char *name) {
    char up[0x100];
    s32 i;
    char *names;
    char base[0x100];
    char *p;
    char tmp[0x11];
    char *e;

    strcpy(up, name);
    if (pt->kind == 0) {
        return find_archive_name_in_table(pt->names, pt->count, up);
    }
    strupr(up);
    p = strrchr(up, '/');
    if (p != NULL) {
        strcpy(base, p + 1);
    } else {
        p = strrchr(up, '\\');
        if (p == NULL) {
            strcpy(base, up);
        } else {
            strcpy(base, p + 1);
        }
    }
    if (strlen(base) == 0) {
        return -1;
    }
    for (p = base; *p != 0; p++) {
        if ((s8)(s32)*p == '\\') {
            *p = '_';
        }
        if (*p == '/') {
            *p = '_';
        }
        if (*p == '.') {
            *p = '_';
        }
        if (*p == '-') {
            *p = '_';
        }
    }
    names = pt->names;
    i = 0;
    e = &tmp[0x10];
    for (; i < pt->count; names += 0x10, i++) {
        memcpy(tmp, names, 0x10);
        *e = 0;
        if (strcmp(base, tmp) == 0) {
            return i + pt->base;
        }
    }
    return -1;
}

/* While a file loads online, keep the connection serviced */
void service_online_file_load(void) {
    s32 m;

    if (D_00306590.unk3A == 0) {
        return;
    }
    m = get_session_mode_byte();
    switch (m) {
    case 1:
        func_822180();
        break;
    case 0:
    case 2:
    case 3:
        break;
    }
}

/* Read a whole file into buf; returns its size (sectors * 2048), 0 if it isn't there. */
s32 read_whole_file(RoomPart *pt, const char *name, void *buf, s32 byNumber) {
    s32 fid;
    s32 n;
    s32 online = is_overlay_loaded(ONLINE_CHECK, 1);

    if (byNumber == 0) {
        fid = find_archive_member_index_by_name(pt, name);
    } else {
        fid = (s32)name;
    }
    if (fid == -1) {
        return 0;
    }
    while ((D_0023BB04 = ADXF_OpenAfs(pt->ptid, fid)) == NULL) {
    }
    n = ADXF_GetFsizeSct(D_0023BB04);
    ADXF_ReadNw(D_0023BB04, n, buf);
    while (ADXF_GetStat(D_0023BB04) != 3) {
        if (online == 1) {
            service_online_file_load();
        }
    }
    ADXF_Close(D_0023BB04);
    D_0023BB04 = NULL;
    return n << 11;
}

/* Make `room`'s archive the room partition (0xFFFF: the common room). */
#pragma push
#pragma optimization_level 4
void select_room_archive(u32 room) {
    char path[0x100];
    s32 fid;
    s32 *h;

    if (D_0023BB00 != NULL && (D_0023BB00->ptinfo == NULL || D_0023BB00->room != room)) {
        if (D_00306590.roomBuf == NULL) {
            while (1) {
            }
        }
        D_0023BB00->ptinfo = D_00306590.roomBuf;
        D_0023BB00->names = D_00306590.roomBuf + 0x6000;
        if (room == 0xFFFF) {
            strcpy(path, D_0022ECE0);
        } else {
            sprintf(path, D_0022ECF0, D_0022ED08, room, room);
        }
        load_default_data_archive(path, D_0023BB00, 0x6000);
        D_0023BB00->room = room;
        if (room == 0xFFFF) {
            sprintf(path, D_0022ED18, room);
        } else {
            sprintf(path, D_0022ED28, room);
        }
        fid = find_data_archive_member(path);
        if (fid >= 0) {
            while ((D_0023BB04 = ADXF_OpenAfs(10, fid)) == NULL) {
            }
            ADXF_ReadNw(D_0023BB04, ADXF_GetFsizeSct(D_0023BB04), D_0023BB00->names);
            while (ADXF_GetStat(D_0023BB04) != 3) {
            }
            ADXF_Close(D_0023BB04);
            D_0023BB04 = NULL;
            h = D_0023BB00->names;
            D_0023BB00->base = h[0];
            D_0023BB00->count = h[1];
            D_0023BB00->names = (u8 *)D_0023BB00->names + 8;
        }
    }
}

/* Empty function. */
void func_001A96D0(void) {
}

/* Loads the room part file list, then reads name into buf by number. */
void load_current_scenario_member_by_index(const char *name, void *buf) {
    select_room_archive(D_003065AA[0]);
    read_whole_file(D_0023BB00, name, buf, 1);
}
#pragma pop

/* From the room's archive */
s32 load_current_scenario_member_by_name(const char *name, void *buf) {
    select_room_archive(D_00306590.unk1A);
    return read_whole_file(D_0023BB00, name, buf, 0);
}

/* From ROMDATA.AFS */
s32 read_default_archive_member(const char *name, void *buf) {
    return read_whole_file(D_0023BAFC, name, buf, 0);
}

/* Load a file: flags 0x10000 from the room, else from ROMDATA.AFS. */
// src: PAL-SERVER 0x001CB360 GUESS (confidence: medium)
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber) {
    if (flags & 0x10000) {
        return load_current_scenario_member_by_name(name, buf);
    }
    if ((flags & 0xFFFF) == 0) {
        return 0;
    }
    return read_default_archive_member(name, buf);
}

/* A character's model file (the release: *.NBD in ROMDATA.AFS): its textures (LZ packed, ids
   0x1000 + 8 * kind, 0x1100 for the high detail), model, motion and what it holds. */
#ifdef NON_MATCHING /* 9 extra words: the name-building branches keep a copy of n = unkBB4 - 1 the original moved into
   a delay slot and leave two delay slots empty; the rest follows with every branch offset shifted */
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj) {
    NbdHeader hdr;
    char name[0x100];
    u8 *buf;
    u8 *p;
    u8 *out;
    s32 id;
    s32 i;
    s32 size;
    s32 n;
    u8 *held;
    s32 ntex;
    s32 tex;
    s32 cfg;

    if (obj->kind >= 0x14) {
        ((Slot1468 *)obj->model)->unk1460 = NULL;
        ((Slot1468 *)obj->model)->unk1464 = NULL;
    }
    buf = D_003065DC[0];
    if (obj->unkBB4 != 0) {
        switch (obj->unk54D) {
        case 1:
            sprintf(name, D_0022ED60, D_0022ED70, obj->unkB98);
            break;
        default:
            n = obj->unkBB4 - 1;
            if (n < 10) {
                sprintf(name, D_0022ED80, D_0022ED70, n);
            } else {
                sprintf(name, D_0022ED90, D_0022ED70, n);
            }
            break;
        }
    } else {
        switch (obj->unk54D) {
        case 1:
            sprintf(name, D_0022ED60, D_0022ED70, obj->unkB98);
            break;
        case 0:
            sprintf(name, D_0022EDA0, D_0022ED70, obj->unkB98, obj->costume);
            break;
        default:
            sprintf(name, D_0022EDC0, D_0022ED70, obj->unkB98, obj->costume);
            break;
        }
    }
    if (read_default_archive_member(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    if (obj->unk54D == 1) {
        id = slot * 8 + 0x1100;
    } else {
        id = slot * 8 + 0x1000;
    }
    set_current_asset_registry_key(id);
    tex = hdr.tex;
    if (tex == 0) {
        return;
    }
    p = buf + tex;
    ntex = hdr.ntex;
    out = D_003065DC[0] + 0x180000;
    for (i = 0; i < ntex; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = p + 4 + size;
    }
    flCompact();
    if (hdr.model == 0 || hdr.motion == 0) {
        return;
    }
    prepare_actor_main_model_record(obj, obj->unkB98, obj->costume);
    build_model_from_raw_sections(&D_0047F4D0[obj->kind], 2, buf + hdr.model, buf + hdr.motion, NULL);
    flCompact();
    initialize_or_restore_actor_slot_models(obj, obj->unkB98);
    if (obj->unkBB4 != 0) {
        return;
    }
    D_0023BCD0 = D_00306640[0];
    cfg = hdr.unk44;
    if (D_0023BCD0 != NULL && cfg != 0) {
        p = D_0023BCD0 + obj->kind * 0x1324;
        flMemcpy(p, buf + cfg, 0x1324);
        ((Slot1468 *)obj->model)->unk1460 = p;
        ((Slot1468 *)obj->model)->unk1464 = p + 0x74;
    }
    if (obj->unk54D == 1 && hdr.held != 0) {
        prepare_area_member_update_aux(obj, obj->unkB98);
        held = D_003BB520[obj->kind];
        if (held[0] == 1) {
            build_model_from_raw_sections((Slot1468 *)(held + 4), 2, buf + hdr.held, NULL, NULL);
        }
    }
}
#endif

/* A model file (*.NBD) by name (from the room's archive with 0x10000 in flags, else COMMON\ in
   ROMDATA.AFS), or with no name the one texture id's list names; textures from id on. */
typedef struct {
    s32 unk0;
    s32 tex;
    s32 unk8;
    s32 ntex;
    s32 unk10;
    s32 model;
    s32 unk18[3];
    s32 motion;
    s32 unk28[3];
} NbdHeadShort;

#ifdef NON_MATCHING /* not matching: the original tests name then id up front and lays the no-name branch before the named one; it also keeps hdr.ntex in the extra saved register $fp, so the prologue saves one more register and about 12 words differ in order and registers */
// src: PAL-SERVER 0x001A1750 GUESS (confidence: medium)
void asset_load_named_or_indexed(const char *name, Slot1468 *m, s32 id, u32 flags) {
    char path[0x100];
    NbdHeadShort hdr;
    u8 *buf;
    u8 *p;
    u8 *out;
    char *s;
    s32 size;
    s32 n;
    s32 i;

    buf = D_003065DC[0];
    if (name == NULL) {
        n = id;
        id = get_current_asset_registry_key();
        if (id == -1) {
            return;
        }
        s = build_texture_file_name(id, n, 0, 0);
        if (s == NULL || strlen(s) == 0) {
            return;
        }
        s = strrchr(s, '\\');
        if (s == NULL) {
            return;
        }
        strcpy(path, s + 1);
        s = strrchr(path, '.');
        if (s != NULL) {
            *s = 0;
        }
        strcat(path, D_0022EDD8);
        path[0x10] = 0;
        if (load_current_scenario_member_by_name(path, buf) <= 0) {
            return;
        }
    } else {
        if (id == -1) {
            return;
        }
        if (flags & 0x10000) {
            sprintf(path, D_0022EDE0, name, name);
            n = load_current_scenario_member_by_name(path, buf);
        } else {
            sprintf(path, D_0022EDE8, D_0022ED70, name);
            n = read_default_archive_member(path, buf);
        }
        if (n <= 0) {
            return;
        }
    }
    memcpy(&hdr, buf, 0x30);
    set_current_asset_registry_key(id);
    if (hdr.tex == 0) {
        return;
    }
    p = buf + hdr.tex;
    out = D_003065DC[0] + 0x180000;
    for (i = 0; i < hdr.ntex; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = p + 4 + size;
    }
    flCompact();
    if (hdr.model != 0 && hdr.motion != 0) {
        build_model_from_raw_sections(m, flags & 0x7FFFFFFF, buf + hdr.model, buf + hdr.motion, NULL);
        flCompact();
    }
}
#endif

/* Reads file fid of the partition into buf. */
void read_partition_file(RoomPart *pt, s32 fid, void *buf) {
    s32 online = is_overlay_loaded(ONLINE_CHECK, 1);

    while ((D_0023BB04 = ADXF_OpenAfs(pt->ptid, fid)) == NULL) {
    }
    ADXF_ReadNw(D_0023BB04, ADXF_GetFsizeSct(D_0023BB04), buf);
    while (ADXF_GetStat(D_0023BB04) != 3) {
        if (online == 1) {
            service_online_file_load();
        }
    }
    ADXF_Close(D_0023BB04);
    D_0023BB04 = NULL;
}

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
void func_001A97A0(u8 room, u8 a, u8 b) {
    s32 i;
    Slot1468 *m;
    Slot1468 *om;
    u8 *buf = (u8 *)D_00306590.unk4C;
    u8 *packed;
    u8 *out;
    s32 *list;
    s32 n;
    s32 id;
    RoomNbdHeader hdr;
    char name[0x100];

    sprintf(name, D_0022ED40, room, a, b);
    if (load_current_scenario_member_by_name(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    packed = (u8 *)(D_00306590.unk4C + 0x180000);
    D_0023BE2C ^= 1;
    out = (u8 *)((s32)packed + 0xC0000);
    list = (s32 *)(buf + hdr.tex);
    n = *list++;
    id = (D_0023BE2C << 7) + 0x1800;
    for (i = 0; i < n; i++) {
        read_partition_file(D_0023BB00, *list++, packed);
        lz_decompress_halfwords(packed, out);
        register_texture_bytes((u32)out, id);
        id++;
    }
    flCompact();
    set_current_asset_registry_key((D_0023BE2C << 7) + 0x1800);
    m = &D_004700F0;
    m->buf = record_pool_reserve(0x80, 6);
    m->unk818 = NULL;
    build_model_from_raw_sections(m, 2, buf + hdr.model, buf + hdr.motion, NULL);
    flCompact();
    for (i = 0; i < m->nparts; i++) {
        D_00470090[0x8A0 + i] = 1;
    }
    if (hdr.objModel != 0) {
        set_current_asset_registry_key(D_0023BE2C * 0x30 + 0x2100);
        flSetRenderState(0x15, 0);
        flSetRenderState(1, 0);
        flSetRenderState(0x12, 0);
        flSetRenderState(0x62, 0);
        flSetRenderState(0xC, 0);
        flSetRenderState(0x66, 1);
        flSetRenderState(2, 0);
        om = &D_0038E774;
        om->buf = record_pool_reserve(0x400, 7);
        om->unk818 = NULL;
        build_model_from_raw_sections(om, 2, buf + hdr.objModel, buf + hdr.objMotion, NULL);
    }
}
#endif

/* The pictures of COMMON\name.NBD as textures from base; ids gets their ids (up to 7, -1
   ends). */
#ifdef NON_MATCHING /* 78 of 86 words: the original tests 0 < n twice around the loop and keeps base in s1, buf in s2, with unfilled delay slots; ours folds the tests and picks other registers */
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base) {

    struct {
        s32 w0, off, w2, n, rest[8];
    } hdr;
    char path[0x100];
    u8 *buf;
    u8 *p;
    u8 *tim;
    s32 n;
    s32 size;
    s32 i;
    s32 *id;

    ids[0] = -1;
    if (base == -1) {
        return;
    }
    buf = (u8 *)D_00306590.unk4C;
    sprintf(path, D_0022EDE8, D_0022ED70, name);
    if (read_default_archive_member(path, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, 0x30);
    set_current_asset_registry_key(base);
    if (hdr.off == 0) {
        return;
    }
    n = hdr.n;
    p = buf + hdr.off;
    tim = (u8 *)D_00306590.unk4C + 0x180000;
    id = (s32 *)(tim + 8);
    for (i = 0; i < n; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, tim);
        if (register_texture_bytes((u32)tim, *id) != 0) {
            *ids = *id;
        }
        ids++;
        p = p + 4 + size;
    }
    if (i < 7) {
        *ids = -1;
    }
    flCompact();
}
#endif

/* A model from COMMON\name.NBD (textures from id): its parts unless flags & 0x7F < 2, its motion
   when asked (and not flags & 0x80). */
#pragma push
#pragma optimization_level 4
void load_nbd_model_sections(const char *name, Slot1468 *m, s16 *tex, s32 id, s32 mode, u32 flags, s32 motion) {
    s32 hdr[12];
    char path[0x100];
    u8 *buf;

    if (id == -1) {
        return;
    }
    buf = (u8 *)D_00306590.unk4C;
    sprintf(path, D_0022EDE8, D_0022ED70, name);
    if (read_default_archive_member(path, buf) <= 0) {
        return;
    }
    memcpy(hdr, buf, 0x30);
    set_current_asset_registry_key(id);
    if ((s32)(flags & 0x7F) < 2) {
        if (motion == 0) {
            return;
        }
    } else {
        if (hdr[5] == 0) {
            return;
        }
        build_model_from_raw_sections(m, mode, buf + hdr[5], NULL, tex);
        flCompact();
    }
    if (motion != 0 && !(flags & 0x80) && hdr[9] != 0) {
        model_load_dispatch_by_id(id, m, buf + hdr[9]);
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4
/* Sets up the model of an NBD file already in memory (no motion). */
void build_model_from_nbd_header(Slot1468 *m, void *buf, u8 mode, s16 *tex) {
    u8 *data;
    NbdHeader hdr;

    if (m == NULL) {
        return;
    }
    data = buf;
    memcpy(&hdr, data, sizeof(hdr));
    if (hdr.model == 0 || hdr.motion == 0) {
        return;
    }
    build_model_from_raw_sections(m, mode, data + hdr.model, NULL, tex);
    flCompact();
}
#pragma pop
