/* BOTH GAMES | engine > files and disc > nbd_loading.c */
/* NBD bundles: one file that packs a room's, a player character's or another character's textures (pictures wrapped on
   models) and models, with the motions (animations) that go with them. Names look like R001xxyy.NBD (a room),
   PL\\P00_00.NBD (a player character and costume) and NPC\\N00.NBD. The textures inside are LZ packed (squeezed to save
   room) and are unpacked one by one into the work memory, then registered under a texture number (its key). Start with
   load_actor_nbd_textures_and_model.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/render_state.h"
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "actor_step.h"
#include "gamedecl.h"
#include "engine_models_and_animation_decls.h"
#include "engine_starting_up_decls.h"
#include "shared_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "room_model_task.h"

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
} NbdBundleHeader;

extern u8 *gOptionsWorkMemory[];        /* (Options.unk4C) work memory */
#define NBD_UNPACK_AT 0x180000  /* where in the work memory a bundle's textures are unpacked */
extern u8 *D_00306640[];        /* (Options) */
extern u8 *D_0023BCD0;
extern char gPlayerHpNbdFmt[];   /* "%sPL\\HP%02d.NBD" */
extern char gCommonFolder[];   /* "COMMON\\" */
extern char gNpcNbdFmt[];   /* "%sNPC\\N%02d.NBD" */
extern char gNpcNbdShortFmt[];   /* "%sNPC\\N%d.NBD" */
extern char gPlayerNbdFmt[];   /* "%sPL\\P%02d_%02d.NBD" */
extern char gPlayerExtraNbdFmt[];   /* "%sPL\\EP%02d_%02d.NBD" */
extern Slot1468 gCharacterModelSlots[];
extern u8 D_003BB520[][0x824];
void flMemcpy(void *dst, void *src, s32 size);
void load_character_model(DrawObjFull *obj, u8 kind, u8 costume);
void reserve_held_item_model_slot(DrawObjFull *obj, u8 kind);
void func_638C00(DrawObjFull *obj, u8 kind); /* the game overlay's initialize_or_restore_actor_slot_models */
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj);
extern char gNbdExtension[]; /* ".NBD" */
extern char gNbdNameFmt[]; /* "%s.NBD" */
extern char gNbdPathFmt[]; /* "%s%s.NBD" */
void load_nbd_bundle_by_name(const char *name, Slot1468 *m, s32 id, u32 flags);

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

extern char gRoomNbdNameFmt[]; /* "R%03d%02d%02d.NBD" */
extern u8 D_0038E774[]; /* the object model's slot */
void load_room_nbd_bundle(u8 scenario, u8 room, u8 variant);
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base);

/* Loads a room's bundle (one .NBD file holding a room's pictures and models), from the room's archive. The file is
   named R, the scenario in three digits, the room and the variant in two each: R0010203.NBD is scenario 1, room 2,
   variant 3. Every texture (a picture laid over a model) has a number the drawing code finds it by. Two ranges of
   numbers take turns, 0x1800 and 0x1880, so the new room's textures do not overwrite the old room's while it is still
   on screen. Then the room's model, and its object model when it has one (textures from 0x2100 or 0x2130). Runs when
   the player enters a room. In: scenario, room and variant, the three numbers of the file's name. Name: worked out from
   what it does.
   Games: Both games.
   Versions: Japanese. */
void load_room_nbd_bundle(u8 scenario, u8 room, u8 variant) {
    s32 i;
    Slot1468 *m;
    Slot1468 *om;
    u8 *buf = (u8 *)gOptions.workMemory;
    u8 *packed;
    u8 *out;
    s32 *list;
    s32 n;
    s32 id;
    RoomNbdHeader hdr;
    char name[256];

    sprintf(name, gRoomNbdNameFmt, scenario, room, variant);
    if (read_room_file(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    /* Switch to the other texture range, then unpack and register each texture (file ids from the bundle's list). */
    gRoomAssetBank ^= 1;
    /* Each texture is read packed at 1.5 MB (0x180000 bytes) into the work memory and unpacked 768 KB (0xC0000 bytes)
       after that. */
    packed = (u8 *)(gOptions.workMemory + 0x180000);
    out = (u8 *)((s32)packed + 0xC0000);
    list = (s32 *)(buf + hdr.tex);
    n = *list++;
    id = (gRoomAssetBank << 7) + 0x1800;
    for (i = 0; i < n; i++) {
        read_partition_file(gRoomArchive, *list++, packed);
        lz_decompress_halfwords(packed, out);
        register_texture_bytes((u32)out, id);
        id++;
    }
    flCompact();
    set_current_asset_registry_key((gRoomAssetBank << 7) + 0x1800);
    /* The room's own model: build it and mark each of its parts shown. */
    /* D_00470090 is the room's record; its model slot sits 0x60 bytes in. The model gets 128 (0x80) records of the work
       memory, marked as owner 6. */
    m = (Slot1468 *)(D_00470090 + 0x60); /* the room's own model slot */
    m->buf = record_pool_reserve(0x80, 6);
    m->unk818 = NULL;
    build_model_from_raw_sections(m, 2, buf + hdr.model, buf + hdr.motion, NULL);
    flCompact();
    /* The room record's list of which parts are shown starts 0x8A0 bytes in. */
    for (i = 0; i < m->nparts; i++) {
        D_00470090[0x8A0 + i] = 1;
    }
    /* The room's object model, with plain drawing settings (no lighting, fog or shine). */
    if (hdr.objModel != 0) {
        set_current_asset_registry_key(gRoomAssetBank * 0x30 + 0x2100);
        flSetRenderState(RS_MATERIAL_STATE, 0);
        flSetRenderState(RS_LIGHTING, 0);
        flSetRenderState(RS_FOG_ON, 0);
        flSetRenderState(RS_UV_SCROLL, 0);
        flSetRenderState(RS_SCISSOR, 0);
        flSetRenderState(RS_FADE_ON, 1);
        flSetRenderState(RS_SPECULAR, 0);
        /* D_0038E774: the object model's slot; it gets 1024 (0x400) records, owner 7. */
        om = (Slot1468 *)D_0038E774;
        om->buf = record_pool_reserve(0x400, 7);
        om->unk818 = NULL;
        build_model_from_raw_sections(om, 2, buf + hdr.objModel, buf + hdr.objMotion, NULL);
    }
}

/* Loads a character's bundle from COMMON\\ in ROMDATA.AFS: its textures (numbers 0x1000 + 8 * slot, or 0x1100 + 8 *
   slot for form 1), its model and motion, its extra settings (0x1324 bytes) and what it holds. Runs when a character is
   set up for a room. The file's name comes from the character (numbers in two digits): a non-player character's
   NPC\\N05.NBD (model 5), a player's PL\\P03_01.NBD (character 3, costume 1), form 1's PL\\HP03.NBD, other forms'
   PL\\EP03_01.NBD. Things of kind 0x14 and up (not the player characters) first lose their old settings block. Name:
   worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_actor_nbd_textures_and_model(s32 slot, DrawObjFull *obj) {
    NbdBundleHeader hdr;
    char name[256];
    s32 i;
    u8 *buf;
    u8 *out;
    u8 *p;
    s32 id;
    s32 size;
    s32 n;
    u8 *held;
    s32 ntex;
    s32 tex;
    s32 cfg;
    s32 *motion;
    s32 *model;

    if (obj->kind >= 0x14) {
        ((Slot1468 *)obj->model)->unk1460 = NULL;
        ((Slot1468 *)obj->model)->unk1464 = NULL;
    }
    buf = gOptionsWorkMemory[0];
    /* Choose the file's name. */
    if (obj->npcModel != 0) {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->character);
            break;
        default:
            n = obj->npcModel - 1;
            if (n < 10) {
                sprintf(name, gNpcNbdFmt, gCommonFolder, n);
            } else {
                sprintf(name, gNpcNbdShortFmt, gCommonFolder, n);
            }
            break;
        }
    } else {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->character);
            break;
        case 0:
            sprintf(name, gPlayerNbdFmt, gCommonFolder, obj->character, obj->costume);
            break;
        default:
            sprintf(name, gPlayerExtraNbdFmt, gCommonFolder, obj->character, obj->costume);
            break;
        }
    }
    if (read_default_archive_member(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    /* The texture numbers, then unpack and register each texture. */
    if (obj->form == 1) {
        id = slot * 8 + 0x1100;
    } else {
        id = slot * 8 + 0x1000;
    }
    set_current_asset_registry_key(id);
    tex = hdr.tex;
    ntex = hdr.ntex;
    if (tex == 0) {
        return;
    }
    p = buf + tex;
    /* match: the (u32) sums keep the original's add order */
    out = (u8 *)((u32)gOptionsWorkMemory[0] + NBD_UNPACK_AT);
    for (i = 0; i < ntex; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = (u8 *)((u32)(p + 4) + size);
    }
    flCompact();
    /* match: the two offsets are tested and read through pointers, as the original does */
    /* The model and its motion (both needed). */
    model = &hdr.model;
    if (*model == 0) {
        return;
    }
    motion = &hdr.motion;
    if (*motion == 0) {
        return;
    }
    load_character_model(obj, obj->character, obj->costume);
    build_model_from_raw_sections(&gCharacterModelSlots[obj->kind], 2, buf + *model, buf + *motion, NULL);
    flCompact();
    func_638C00(obj, obj->character); /* a game function not named yet, run on the character once its model is built */
    if (obj->npcModel != 0) {
        return;
    }
    /* A player's extra settings block (0x1324 bytes), kept per character slot. */
    /* D_00306640: the memory for these blocks (D_0023BCD0 keeps a copy); hdr.unk44: where the block sits in the bundle,
       0 for none. The model keeps where the block is (unk1460) and a part 0x74 bytes into it (unk1464), both not named
       yet. */
    D_0023BCD0 = D_00306640[0];
    if (D_0023BCD0 != NULL) {
        cfg = hdr.unk44;
        if (cfg != 0) {
            p = D_0023BCD0 + obj->kind * 0x1324;
            flMemcpy(p, buf + cfg, 0x1324);
            ((Slot1468 *)obj->model)->unk1460 = p;
            ((Slot1468 *)obj->model)->unk1464 = p + 0x74;
        }
    }
    /* Form 1: the model of the item held. */
    if (obj->form == 1 && hdr.held != 0) {
        reserve_held_item_model_slot(obj, obj->character);
        held = D_003BB520[obj->kind];
        if (*(s8 *)held == 1) {
            build_model_from_raw_sections((Slot1468 *)(held + 4), 2, buf + hdr.held, NULL, NULL);
        }
    }
}

#ifdef VERSION_F2
/* The model viewer's load of a character's bundle: as load_actor_nbd_textures_and_model, but the textures go on from
   the current texture number, only the textures, model and motion are taken, and the character number is read from the
   character's record (its unk30, not named yet). Runs when the viewer (a File 2 extra) shows a character. Name: worked
   out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Viewer_LoadCharacterNbd(s32 file, DrawObjFull *obj) {
    NbdBundleHeader hdr;
    char name[256];
    s32 i;
    u8 *buf;
    u8 *out;
    u8 *p;
    s32 id;
    s32 size;
    s32 n;
    s32 ntex;
    s32 tex;
    s32 *motion;
    s32 *model;

    if (obj->kind >= 0x14) {
        ((Slot1468 *)obj->model)->unk1460 = NULL;
        ((Slot1468 *)obj->model)->unk1464 = NULL;
    }
    buf = gOptionsWorkMemory[0];
    if (obj->npcModel != 0) {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->unk30);
            break;
        default:
            n = obj->npcModel - 1;
            if (n < 10) {
                sprintf(name, gNpcNbdFmt, gCommonFolder, n);
            } else {
                sprintf(name, gNpcNbdShortFmt, gCommonFolder, n);
            }
            break;
        }
    } else {
        switch (obj->form) {
        case 1:
            sprintf(name, gPlayerHpNbdFmt, gCommonFolder, obj->unk30);
            break;
        case 0:
            sprintf(name, gPlayerNbdFmt, gCommonFolder, obj->unk30, obj->costume);
            break;
        default:
            sprintf(name, gPlayerExtraNbdFmt, gCommonFolder, obj->unk30, obj->costume);
            break;
        }
    }
    if (read_default_archive_member(name, buf) <= 0) {
        return;
    }
    memcpy(&hdr, buf, sizeof(hdr));
    id = get_current_asset_registry_key();
    tex = hdr.tex;
    ntex = hdr.ntex;
    if (tex != 0) {
        p = buf + tex;
        out = (u8 *)((u32)gOptionsWorkMemory[0] + NBD_UNPACK_AT);
        for (i = 0; i < ntex; i++) {
            size = *(s32 *)p;
            lz_decompress_halfwords(p + 4, out);
            register_texture_bytes((u32)out, id);
            id++;
            p = (u8 *)((u32)(p + 4) + size);
        }
        flCompact();
        model = &hdr.model;
        if (*model != 0) {
            motion = &hdr.motion;
            if (*motion != 0) {
                load_character_model(obj, obj->unk30, obj->costume);
                build_model_from_raw_sections(&gCharacterModelSlots[obj->kind], 2, buf + *model, buf + *motion, NULL);
            }
        }
    }
    flCompact();
}
#endif

/* The first 48 bytes of an NBD file's header, as load_nbd_bundle_by_name reads them. */
typedef struct {
    s32 unk0;
    s32 tex;
    s32 unk8;
    s32 ntex;
    s32 unk10;
    s32 model;
    s32 unk18[3];
    s32 motion;
    s32 unk28[2];       /* 0x30 bytes: the size its loader copies */
} NbdHeadShort;

#pragma push
#pragma optimization_level 4 /* match: level 4 (level 3 keeps the header's addresses in registers) */
// src: PAL-SERVER 0x001A1750 GUESS (confidence: medium)
/* Loads the bundle NAME.NBD (from the room's archive when flags holds the setting 0x10000, else from COMMON\\ in
   ROMDATA.AFS), or, with no name, the bundle of texture file id (its name built from the current texture number); then
   takes in its textures and model. Runs when a room's objects, a scenario's effects, a small model or the file list
   screen's model load (charload.c). Name: worked out from what it does.

   match: the no-name path ends in a jump (goto) over the named path, as the original's code does.

   Games: Both games.
   Versions: Japanese. */
void load_nbd_bundle_by_name(const char *name, Slot1468 *m, s32 id, u32 flags) {
    NbdHeadShort hdr;
    char path[256];
    u8 *buf;
    u8 *out;
    u8 *p;
    char *s;
    s32 size;
    s32 n;
    s32 i;
    s32 ntex;

    buf = gOptionsWorkMemory[0];
    /* With a name: nothing when id is -1. Without: build the file's name from the texture file. */
    if (name != NULL) {
        if (id == -1) {
            return;
        }
    } else {
        n = id;
        id = get_current_asset_registry_key();
        if (id == -1) {
            return;
        }
        s = build_texture_file_name(id, n, 0, 0);
        if (s == NULL) {
            return;
        }
        if (strlen(s) == 0) {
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
        strcat(path, gNbdExtension);
        path[0x10] = 0; /* names are cut to 16 letters */
        if (read_room_file(path, buf) <= 0) {
            return;
        }
        goto loaded;
    }
    if (flags & 0x10000) {
        sprintf(path, gNbdNameFmt, name);
        n = read_room_file(path, buf);
    } else {
        sprintf(path, gNbdPathFmt, gCommonFolder, name);
        n = read_default_archive_member(path, buf);
    }
    if (n <= 0) {
        return;
    }
/* Unpack and register each texture from the current number, then build the model when it has one. */
loaded:
    memcpy(&hdr, buf, 0x30);
    set_current_asset_registry_key(id);
    ntex = hdr.ntex;
    if (hdr.tex == 0) {
        return;
    }
    p = buf + hdr.tex;
    out = (u8 *)((u32)gOptionsWorkMemory[0] + NBD_UNPACK_AT);
    for (i = 0; i < ntex; i++) {
        size = *(s32 *)p;
        lz_decompress_halfwords(p + 4, out);
        register_texture_bytes((u32)out, id);
        id++;
        p = (u8 *)((u32)(p + 4) + size);
    }
    flCompact();
    if (hdr.model != 0 && hdr.motion != 0) {
        build_model_from_raw_sections(m, flags & 0x7FFFFFFF, buf + hdr.model, buf + hdr.motion, NULL);
        flCompact();
    }
}
#pragma pop

/* The head of a COMMON\\*.NBD picture bundle. */
typedef struct {
    s32 unk0;
    s32 off; /* 0x04: the first picture */
    s32 unk8;
    s32 n; /* 0x0C: how many pictures */
    s32 unk10[8];
} NbdTexHeader;

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* Loads the pictures of COMMON\\name.NBD as textures, each under the number written inside it; ids gets the numbers
   registered (up to 7, ended by -1). Nothing happens when base is -1. Runs when an enemy's model textures load
   (load_model_textures). Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_nbd_texture_bundle(const char *name, s16 *ids, s32 base) {
    NbdTexHeader hdr;
    char path[256];
    u8 *buf;
    s16 *out;
    s32 i;
    s32 size;
    u8 *tim;
    u8 *p;

    /* match: ids is walked through a copy and base is reused for the picture count, as the original does. */
    out = ids;
    ids[0] = -1;
    if (base == -1) {
        return;
    }
    buf = (u8 *)gOptions.workMemory;
    sprintf(path, gNbdPathFmt, gCommonFolder, name);
    if (read_default_archive_member(path, buf) > 0) {
        memcpy(&hdr, buf, 0x30);
        set_current_asset_registry_key(base);
        base = hdr.n;
        if (hdr.off == 0) {
            return;
        }
        p = buf + hdr.off;
        tim = (u8 *)(gOptions.workMemory + 0x180000);
        for (i = 0; i < base; i++) {
            s32 *id = (s32 *)(tim + 8);

            size = *(s32 *)p;
            lz_decompress_halfwords(p + 4, tim);
            if (register_texture_bytes((u32)tim, *id) != 0) {
                *out = *id;
            }
            out++;
            p = (u8 *)((u32)(p + 4) + size);
        }
        if (i < 7) {
            *out = -1;
        }
        flCompact();
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* Loads a model from COMMON\\name.NBD (its textures from number id): its parts, unless the number in the low part of
   flags (flags & 0x7F, 0 to 127) is below 2; its motion when motion is asked for and flags lacks the setting 0x80. Runs
   when an enemy's model loads (acquire_model_and_textures). Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_nbd_model_sections(const char *name, Slot1468 *m, s16 *tex, s32 id, s32 mode, u32 flags, s32 motion) {
    s32 hdr[12];        /* the header as 12 words ([5] the model, [9] the motion); kept as plain words so the code
                           builds the same bytes */
    char path[256];
    u8 *buf;

    if (id == -1) {
        return;
    }
    buf = (u8 *)gOptions.workMemory;
    sprintf(path, gNbdPathFmt, gCommonFolder, name);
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
        load_model_motion_by_id(id, m, buf + hdr[9]);
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* Builds the model of a bundle already in memory, without its motion. Nothing happens with no model slot or a bundle
   with no model or motion. Runs when a held item's model file loads (load_held_item_model_file). Name: worked out from
   what it does.
   Games: Both games.
   Versions: Japanese. */
void build_model_from_nbd_header(Slot1468 *m, void *buf, u8 mode, s16 *tex) {
    u8 *data;
    NbdBundleHeader hdr;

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
