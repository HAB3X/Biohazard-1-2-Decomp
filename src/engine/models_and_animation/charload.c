/* BOTH GAMES | engine > models and animation > charload.c */
/* Loading what the game draws: a character's model (the 3D shape) and textures (the pictures wrapped on it), the model
   of what a character holds, the scenario's effects, and a room's objects, effects and collision (the walls and floor
   the characters bump into). Characters' textures are asset key 0x1000 + 8 * kind (0x1100 for the high detail ones),
   their models go in gCharacterModelSlots[kind] and what they hold in D_003BB520[kind]. An asset key is the number a
   loaded picture or model is filed under, so it can be found and freed later. The game reads either loose files or
   archives (one big file holding many: gOptions.useArchives).
   The drawing settings (flSetRenderState) each loader sets before it loads are taken into the model as it is built:
   the material mode (2 for most models), lights on (0x800) or off (0), fog on (0x8000) or off, the scissor (1:
   clip drawing to the whole screen), the fade colour, sliding textures, which faces are left out (cull: 0 none, 0x20
   one side) and shine (specular, always off here).
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "ver.h"
#include "effect_data.h"
#include "sce.h"
#include "options.h"
#include "object.h"
#include "model.h"
#ifdef VERSION_F1_PAL
#define MODEL_WORK 0x3FF000
#else
#define MODEL_WORK 0x2FF000
#endif
#include "collection_f2.h"
#include "game_setup.h"
#include "engine_controllers_and_keyboard_decls.h"
#include "engine_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_starting_up_decls.h"
#include "shared_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "partner_ai_file2.h"
#include "charload_decls.h"

s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags);

extern u8 D_003BB520[][0x824];      /* per character: what they hold (byte 0: loaded) */
extern Slot1468 gCharacterModelSlots[];

typedef struct {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[4];
} Unk3559A0;

extern Unk3559A0 D_003559A0[];
void load_model_motion_by_id(s32 id, Slot1468 *m, void *motion);
extern u8 *gTextureLoadBuffer;      /* the load buffer */
extern char D_00238098[];   /* ".AMO" */
extern char D_002380A0[];   /* ".AHI" */


extern Slot1468 D_00389750;
extern Slot1468 D_0039A3D0;
void *texset_find_by_key(u8 group, u16 id);
extern u8 *gOptionsWorkMemory;
void load_room_object_model(u8 room);
extern Slot1468 D_004700F0;     /* (Room + 0x60) */
extern u8 D_00470090[];         /* Room */
extern Slot1468 D_0038E774;

/* The room's effects (e%03d%02d%02d.bin): {n1, n1 * 8 bytes} {n2, n2 * 12} {n3, n3 * 0x30} and
   the rest for RoomData_CopyThreeTables; the object model (D_0038E774) draws them. */
typedef struct {
    u8 unk0[0x18];
    Slot1468 *model;    /* 0x18 */
    u8 unk1C[4];
    s32 n1;             /* 0x20 */
    s32 n3;             /* 0x24 */
    s32 n2;             /* 0x28 */
} RoomEffects;

extern RoomEffects D_0036397C;
extern u32 gCtrl[];        /* (pad 1: buttons) */
void RoomData_CopyThreeTables(void *data, RoomEffects *fx, u8 *out);
void load_room_effects(u8 room, u8 a, u8 b);
void initialize_and_relocate_collision_grid(u8 *walls);
void initialize_and_relocate_floor_grid_b(u8 *ground);
s32 load_room_collision_files(u8 room, u8 a, u8 b);

/* Sets the drawing settings a character's model is loaded under: material mode 2, lights on (0x800), fog on
   (0x8000), no scissor, the fade colour on, sliding textures on, no faces left out, no shine. Runs just before a
   character, an NPC or an enemy model loads (load_character_model and the enemy loaders).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CF360 GUESS (confidence: high)
void set_model_load_render_state(void) {
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0x800);
    flSetRenderState(RS_FOG_ON, 0x8000);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 1);
    flSetRenderState(RS_UV_SCROLL, 1);
    flSetRenderState(RS_CULL, 0);
    flSetRenderState(RS_SPECULAR, 0);
}

/* Loads the textures for character obj's model, filed under the character's asset key (0x1000 + 8 * kind; 0x1100 +
   8 * kind for the high detail form, form 1). A computer-run character with its own model (npcModel, counted from
   1) loads that model's textures, marked with the top bit (0x8000); a player loads its costume's textures (the
   costume number goes in the top half of the file number). Runs when a character's model slot is loaded
   (CharModel_LoadSlot), as a room or scenario starts.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void select_actor_texture_list(DrawObjFull *obj, u8 kind, u8 costume) {
    u32 arg;

    if (obj->npcModel != 0) {
        arg = (obj->npcModel - 1) | 0x8000;
        if (obj->form == 1) {
            load_texture_list_file(kind, obj->kind * 8 + 0x1100);
            return;
        }
        load_texture_list_file(arg, obj->kind * 8 + 0x1000);
        return;
    }
    if (obj->form == 1) {
        load_texture_list_file(kind, obj->kind * 8 + 0x1100);
        return;
    }
    load_texture_list_file((costume << 16) | kind, obj->kind * 8 + 0x1000);
}

/* Makes room for the model of what a character holds, for the character kinds that have one: the kind's entry in
   D_003559A0 (a table of 0x14-byte entries, one a kind) says so in its fourth number. It marks the held model's slot
   loaded, sets the drawing settings (as set_model_load_render_state's) and takes the slot's parts buffer
   (record_pool_reserve: 0x20 records for owner 1). Runs while a character's high detail model loads.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CF570 GUESS (confidence: medium)
void reserve_held_item_model_slot(DrawObjFull *obj, u8 kind) {
    Slot1468 *m;

    D_003BB520[obj->kind][0] = 0;
    /* Code note: the fourth number (unkC) is read as the entry's fourth whole number; read by name, the rebuilt code
       differs. */
    if (((s32 *)&D_003559A0[kind])[3] != 0) {
        flSetRenderState(RS_MATERIAL_STATE, 2);
        flSetRenderState(RS_LIGHTING, 0x800);
        flSetRenderState(RS_FOG_ON, 0x8000);
        flSetRenderState(RS_UV_SCROLL, 1);
        flSetRenderState(RS_SCISSOR, 0);
        flSetRenderState(RS_FADE_ON, 1);
        flSetRenderState(RS_SPECULAR, 0);
        flSetRenderState(RS_CULL, 0);
        D_003BB520[obj->kind][0] = 1;
        m = (Slot1468 *)&D_003BB520[obj->kind][4];
        m->buf = record_pool_reserve(0x20, 1);
        m->unk818 = NULL;
    }
}

/* Loads a character's model, by kind and costume, into its model slot (gCharacterModelSlots[kind]); the high detail
   model also gets room for the held item's model. It sets the slot up whatever the archive switch says: its parts
   buffer (record_pool_reserve: 0x20 records) and its three lists (blockTable, unkA20 and unkC20, each kept inside the
   slot). It loads the model itself only from loose files: with archives on, nothing is loaded here (the archive
   loader fills the slot). Runs when a character's model slot loads (CharModel_LoadSlot) and in the model viewer.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_character_model(DrawObjFull *obj, u8 kind, u8 costume) {
    s32 n;
    Slot1468 *m;
    s32 high = obj->form;
    u32 arg = kind;

    /* File its textures under the character's asset key (high detail: 0x1100 + 8 * kind); a computer-run character
       (npcModel) uses its own model number. */
    if (gOptions.useArchives == 0) {
        if (obj->npcModel != 0) {
            n = 0;
            if (high == 1) {
                set_current_asset_registry_key(obj->kind * 8 + 0x1100);
            } else {
                set_current_asset_registry_key(obj->kind * 8 + 0x1000);
                arg = (obj->npcModel - 1) | 0x8000;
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
    set_model_load_render_state();
    if (high == 1) {
        n++;
    }
    n |= kind << 16;
    /* The character's model slot: set its tables up, then load the model. */
    m = &gCharacterModelSlots[obj->kind];
    m->buf = record_pool_reserve(0x20, n);
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name((costume << 16) | arg, -1, m, ((high & 7) << 29) | 2);
        if (high == 1) {
            reserve_held_item_model_slot(obj, kind);
        }
    }
}

/* Loads a model by its file name (build_texture_file_name; id -1: the current texture id base): the .AMO file sets the
   model up (1), the .AHI file its motion (2). Answers the sum of what was loaded (0 to 3). Every loose-file model
   loader here calls it: characters, room objects, effects, message scenes. (func_001B1D30, called between two steps,
   does nothing.)
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 load_model_by_file_name(u32 arg, s32 id, Slot1468 *m, u32 flags) {
    char path[256];
    s32 loaded = 0;
    char *name;
    u8 *buf;
    char *file;

    if (id == -1) {
        id = gAssetKeyBase;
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
    buf = gTextureLoadBuffer;
    file = path;
    if (gfx_decode_image_dispatch(file, buf, 1, 0) > 0) {
        load_model_materials(m, buf, 0);
        func_001B1D30(m);
        load_model_parts(m, buf, flags);
        loaded = 1;
    }
    strcpy(path, name);
    strcat(path, D_002380A0);
    buf = gTextureLoadBuffer;
    if (gfx_decode_image_dispatch(file, buf, 1, 0) > 0) {
        m->unk81C = 0;
        load_model_motion_by_id(id, m, buf);
        loaded += 2;
    }
    return loaded;
}

/* Sets a model up from its data already in memory (and its motion, when there is one): its materials and pictures,
   then its parts. Answers 1, or 3 when it also set up a motion. (func_001B1D30, called between two steps, does
   nothing.) The archive loaders (nbd_loading.c) and the avatar scene call it once they have read a model's bundle.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 build_model_from_raw_sections(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex) {
    load_model_materials(m, model, tex);
    func_001B1D30(m);
    load_model_parts(m, model, mode);
    if (motion == NULL) {
        return 1;
    }
    load_model_motion_by_id(gAssetKeyBase, m, motion);
    return 3;
}

#ifdef VERSION_F2
extern u8 D_4AD501[];       /* per set (0x1F48 bytes apart): filled */
extern u8 gCharacterMotionSets[];     /* the motion sets, 0x1F48 bytes each */
extern char D_002476E0[];
void decode_motion_file_20_groups(u16 *file, void *set, s32 size, s32 a);

/* Loads character kind's motion set file (data\rom\motion\player\pl%02d_pc_000.bin) into its place unless it is
   already filled (the place's second byte, D_4AD501, is set once it is). The file is read into the work memory
   (read setting 0x20001, passed on to the file reader as it is), then unpacked into the sets. Runs when a character's
   motions load, except before a message scene (CharModel_LoadMotionsUnlessMsg).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_character_motion_set_if_empty(u8 kind) {
    char name[128];
    u8 *buf;
    s32 size;

    if (D_4AD501[kind * 0x1F48] == 0) {
        buf = (u8 *)gOptions.workMemory;
        sprintf(name, D_002476E0, kind);
        size = gfx_decode_image_dispatch(name, buf, 0x20001, 0);
        decode_motion_file_20_groups((u16 *)buf, &gCharacterMotionSets[kind * 0x1F48], size, 0);
    }
}
#else
/* Left empty in the release.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_character_motion_set_if_empty(u8 kind) {
}
#endif

/* Loads the scenario's effects model (ef%02d) and data file (efdata%02d.bin) into the effects slot (key 0x2000), so
   sparks, blood and the like can be drawn. Runs once as a scenario starts (Scenario_LoadPlayerAndRoomAssets).
   Steps: set the drawing settings (material mode 2, lights, fog and fade off, sliding textures on); take the effects
   slot's parts buffer (0x400 records); load the model from loose files or from the archive; then point the effect
   data (D_00363950) at the model and read the data file into it, through the work memory 0x2FF000 bytes in.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D0040 GUESS (confidence: high)
void load_scenario_effects(void) {
    char name[32];
    void *p;
    u8 *buf;
    s32 n;

    set_current_asset_registry_key(0x2000);
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0);
    flSetRenderState(RS_FOG_ON, 0);
    flSetRenderState(RS_UV_SCROLL, 1);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 0);
    flSetRenderState(RS_SPECULAR, 0);
    flSetRenderState(RS_FOG_ON, 0);
    flSetRenderState(RS_CULL, 0);
    p = &D_00389750;
    D_00389750.buf = record_pool_reserve(0x400, 4);
    D_00389750.unk818 = NULL;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(gOptions.scenario, -1, p, 2);
    } else {
        memset(name, 0, 0x20);
        sprintf(name, D_002382D0, gOptions.scenario);
        load_nbd_bundle_by_name(name, p, 0x2000, 0x10002);
    }
    /* The effect data: no entries yet, drawn with the effects model; read its file and copy it in, then link its
       table (unk1C) to the copy's (unk460). */
    p = &D_00363950;
    D_00363950.unk20 = 0;
    D_00363950.unk24 = 0;
    D_00363950.model = &D_00389750;
    buf = (u8 *)(gOptions.workMemory + MODEL_WORK);
    memset(name, 0, 0x20);
    sprintf(name, D_002382E0, gOptions.scenario);
    if (gOptions.useArchives != 0) {
        sprintf(name, D_00238300, gOptions.scenario);
    }
    n = gfx_decode_image_dispatch(name, buf, 0x10001, 0);
    if (n != 0) {
        memcpy(D_00363950.data, buf, n);
        ((EffectData *)p)->unk1C = D_00363950.unk460;
    }
}

void load_slot_small_model(u8 *t, u8 slot, u16 id);
/* Loads model number slot (filed under asset key 0x3000 + 8 * slot) into the model kept inside the block t: the model
   at t + 0x70 bytes, its parts list at t + 0x890 and its second list at t + 0x910. The drawing settings: material
   mode 2, lights and fog on, scissor on, no sliding textures, no fade, no faces left out. Runs when a message scene
   loads its resources (Msg_LoadResources) and with the scenario's effects.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_slot_small_model(u8 *t, u8 slot, u16 id) {
    Slot1468 *m;
    s32 i = slot;

    set_current_asset_registry_key(0x3000 + i * 8);
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0x800);
    flSetRenderState(RS_FOG_ON, 0x8000);
    flSetRenderState(RS_UV_SCROLL, 0);
    flSetRenderState(RS_SCISSOR, 1);
    flSetRenderState(RS_FADE_ON, 0);
    flSetRenderState(RS_SPECULAR, 0);
    flSetRenderState(RS_CULL, 0);
    m = (Slot1468 *)(t + 0x70);
    m->buf = record_pool_reserve(8, 0xB);
    m->blocks = (u32 *)(t + 0x890);
    m->unk818 = t + 0x910;
    /* Code note: the loose-file branch passes slot and the archive branch i (the same number), as the original does;
       written the same way the rebuilt code differs. */
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(slot, -1, m, 3);
    } else {
        load_nbd_bundle_by_name(NULL, m, i, 3);
    }
}

/* Loads the room's object textures (asset key 0x2A00) when the game reads loose files, not archives. Runs as a
   scenario starts (Scenario_LoadPlayerAndRoomAssets), before the objects' model loads.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D1640 GUESS (confidence: medium)
void load_room_object_textures(u16 room) {
    if (gOptions.useArchives == 0) {
        load_texture_list_file(room << 16, 0x2A00);
    }
}

/* Loads the model of the room's objects (the items and things lying about), file objS%02d, with its textures filed
   under 0x2A00, into the room's object model (D_0039A3D0), from loose files or the archive. The drawing settings:
   material mode 2, lights and fog on, fade on, sliding textures on, one side of each face left out (cull 0x20). Runs
   as a scenario starts (Scenario_LoadPlayerAndRoomAssets).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_room_object_model(u8 room) {
    char name[256];
    Slot1468 *m;

    set_current_asset_registry_key(0x2A00);
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0x800);
    flSetRenderState(RS_FOG_ON, 0x8000);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 1);
    flSetRenderState(RS_UV_SCROLL, 1);
    flSetRenderState(RS_CULL, 0x20);
    flSetRenderState(RS_SPECULAR, 0);
    m = &D_0039A3D0;
    m->buf = record_pool_reserve(0x240, 8);
    m->unk818 = NULL;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(room << 16, -1, m, 3);
        return;
    }
    sprintf(name, D_00238218, room);
    load_nbd_bundle_by_name(name, m, 0x2A00, 0x10003);
}

/* Loads the room's texture list from loose files. room, a and b together make the room's file number. It flips
   gRoomAssetBank to the other of its two banks (0 and 1), so the new room's textures go under the other bank's asset
   key (0x1800 or 0x1880) while the old room's stay. With archives on it does nothing; load_room_objects loads the
   rest. Runs when you go into a new room (Room_LoadResourcesIfChanged).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_room_texture_list(u8 room, u8 a, u8 b) {
    u8 old;

    if (gOptions.useArchives == 0) {
        old = gRoomAssetBank;
        gRoomAssetBank = old ^ 1;
        load_texture_list_file((room << 16) | (a << 8) | b, (gRoomAssetBank << 7) + 0x1800);
    }
}

#pragma push
#pragma opt_propagation off
/* Loads the models of a room's objects. With archives on (gOptions.useArchives) it loads the room's archive bundle
   instead (load_room_nbd_bundle). Else it loads the room's model (room, a and b make its file number) into the room's
   model slot (D_004700F0), under the bank's asset key, and marks each of its parts as shown (the bytes 0x8A0 into the
   room's data, D_00470090, one a part). Runs when you go into a new room (Room_LoadResourcesIfChanged).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_room_objects(u8 room, u8 a, u8 b) {
    s32 i;
    Slot1468 *m;

    if (gOptions.useArchives != 0) {
        load_room_nbd_bundle(gOptions.scenario, gOptions.room, gOptions.roomVariant);
        return;
    }
    set_current_asset_registry_key((gRoomAssetBank << 7) + 0x1800);
    m = &D_004700F0;
    m->buf = record_pool_reserve(0x80, 6);
    m->unk818 = NULL;
    load_model_by_file_name((room << 16) | (a << 8) | b, -1, m, 2);
    for (i = 0; i < m->nparts; i++) {
        D_00470090[0x8A0 + i] = 1;
    }
}
#pragma pop

#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
/* Loads the room's effects (the room's own sparks, drips and lights): its effects model, from loose files, then its
   effects file (e%03d%02d%02d.bin), whose three tables go into the RoomEffects block (D_0036397C). Runs when you go
   into a new room (Room_LoadResourcesIfChanged).
   With the debug checks on (D_0023BB98), a third table of more than 32 (0x20) entries or a file too big stops the
   game on a warning screen ("ROOM EFFECT OVER!!", "ARE U OK?", "PUSH START") until START is pressed.
   Name: worked out from what it does.

   How the games differ: the size limit is 0x8000 bytes (32 KB) in File 1, 0x5000 (20 KB) in File 2.

   match: the two settings above (#pragma) are the original's for this function; with the usual ones the
   rebuilt code differs. The model's place is stored twice, once by name and once through e, as the original does.
   Games: Both games.
   Versions: Japanese. */
void load_room_effects(u8 room, u8 a, u8 b) {
    char name[272];
    RoomEffects *e;
    u8 *p;
    s32 n1;
    s32 n3;
    u32 size;
    Slot1468 *m;

    set_current_asset_registry_key(gRoomAssetBank * 0x30 + 0x2100);
    flSetRenderState(RS_MATERIAL_STATE, 0);
    flSetRenderState(RS_LIGHTING, 0);
    flSetRenderState(RS_FOG_ON, 0);
    flSetRenderState(RS_UV_SCROLL, 0);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 1);
    flSetRenderState(RS_SPECULAR, 0);
    m = &D_0038E774;
    if (gOptions.useArchives == 0) {
        m->buf = record_pool_reserve(0x400, 7);
        m->unk818 = NULL;
        load_model_by_file_name((room << 16) | (a << 8) | b, -1, m, 2);
    }
    D_0036397C.model = &D_0038E774;
    e = &D_0036397C;
    e->model = &D_0038E774;
    p = (u8 *)(gOptions.workMemory + 0x200000);
    e->n1 = 0;
    e->n3 = 0;
    e->n2 = 0;
    memset(name, 0, 0x100);
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238230, D_0023A0F8[0], gOptions.scenario, gOptions.scenario,
            gOptions.room, gOptions.roomVariant);
        size = gfx_decode_image_dispatch(name, p, 1, 0);
    } else {
        sprintf(name, D_00238250, gOptions.scenario, gOptions.room, gOptions.roomVariant);
        size = read_room_file(name, p);
    }
    if (size == 0) {
        return;
    }
    n1 = *(s32 *)p;
    p += 4;
    memcpy(D_00363910, p, n1 * 8);
    p += (n1 * 8) & ~3;
    e->n2 = *(s32 *)p;
    p += 4;
    memcpy(D_003632F0, p, e->n2 * 12);
    p += (e->n2 * 12) & ~3;
    n3 = *(s32 *)p;
    p += 4;
    if (D_0023BB98 != 0) {
        if (n3 > 0x20 || size > VER(0x8000, 0x5000)) {
            while (!(gCtrl[0] & 0x8000)) {
                update_player_ctrls();
                set_background_colour(1);
                if (n3 > 0x20) {
                    printf_at_in_color(0xD, 0xA, 2, -1, D_00238270, n3);
                } else {
                    printf_at_in_color(0xD, 0xA, 2, -1, D_00238290, size);
                }
                printf_at_in_color(0xD, 0xB, 2, -1, D_002382B0);
                printf_at_in_color(0xD, 0xD, 2, -1, D_002382C0);
                Frame_RunSystemFrames(1);
            }
        }
        set_background_colour(VER(0, 0xC));
    }
    memcpy(D_00363310, p, n3 * 0x30);
    p += (n3 * 0x30) & ~3;
    RoomData_CopyThreeTables(p, e, D_0037B9B0);
    e->n1 = n1;
    e->n3 = n3;
}
#pragma pop

/* The model slot of what a character holds. */
typedef struct {
    u8 ready;           /* 0x000 */
    u8 unk1[3];
    Slot1468 slot;      /* 0x004 */
    u8 unk146C[0x2090 - 0x146C];
} HeldModel;

typedef struct {
    u8 unk0[0xC];
    s32 packets;        /* 0x0C: nonzero when the held model has something to draw */
    u8 unk10[4];
} HeldEntry;

extern u8 D_003B9490[][0x824];      /* per character: what they hold (byte 0: loaded) */
extern HeldEntry D_00355A40[];      /* (SUBMAIN.BIN) */

/* Loads the model of what a character holds (model, a number) into that character's held-model place (held, in
   D_003B9490: one 0x824-byte place a character, byte 0 set once loaded). The model's entry in D_00355A40 (a table in
   SUBMAIN.BIN) says whether it has anything to draw; nothing to draw: nothing loads. The drawing settings are
   set_model_load_render_state's. Runs when an enemy's or NPC's character model loads (load_slot_character_model).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_held_item_model(u8 held, u8 model) {
    Slot1468 *dst;
    u8 *slot = D_003B9490[held];
    HeldEntry *entry;

    entry = &D_00355A40[model];
    slot[0] = 0;
    if (entry->packets != 0) {
        flSetRenderState(RS_MATERIAL_STATE, 2);
        flSetRenderState(RS_LIGHTING, 0x800);
        flSetRenderState(RS_FOG_ON, 0x8000);
        flSetRenderState(RS_UV_SCROLL, 1);
        flSetRenderState(RS_SCISSOR, 0);
        flSetRenderState(RS_FADE_ON, 1);
        flSetRenderState(RS_SPECULAR, 0);
        flSetRenderState(RS_CULL, 0);
        slot[0] = 1;
        dst = (Slot1468 *)(slot + 4);
        dst->buf = record_pool_reserve(0x20, 3);
        dst->unk818 = NULL;
        load_held_item_model_file(model, -1, dst, 3);
    }
}

/* Loads a room's two collision files, the walls (w...) and then the floor (g...), from loose files or the archive,
   into the room's collision buffer (the first of the buffers D_003065FC lists), the floor just after the walls
   (rounded up to 64 bytes), and sets each up; returns 1 for the walls plus 2 for the floor. Runs when you go into a
   new room (through room_collision_load_adapter).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD160 GUESS (confidence: high)
s32 load_room_collision_files(u8 room, u8 a, u8 b) {
    char id[256];
    char name[256];
    u8 *walls;
    s32 r;
    u32 off;
    u8 *floor;
    s32 n;

    sprintf(id, D_002380C0, room, a, b);
    r = 0;
    off = 0;
    walls = D_003065FC[0];
    /* Code note: each pair of branches ends in one shared piece of code, which the other jumps to (goto), as in the
       original. */
    if (gOptions.useArchives == 0) {
        sprintf(name, D_002380E0, room, id);
        n = gfx_decode_image_dispatch(name, walls, 1, 0);
        if (n > 0) {
            off = (n + 0x3F) & ~0x3F;
            goto set_up_walls;
        }
    } else {
        sprintf(name, D_00238100, id);
        n = read_room_file(name, walls);
        if (n > 0) {
            off = (n + 0x3F) & ~0x3F;
        set_up_walls:
            initialize_and_relocate_collision_grid(walls);
            r = 1;
        }
    }
    floor = walls + off;
    if (gOptions.useArchives == 0) {
        sprintf(name, D_00238110, room, id);
        n = gfx_decode_image_dispatch(name, floor, 1, 0);
        if (n > 0) {
            goto set_up_floor;
        }
    } else {
        sprintf(name, D_00238130, id);
        n = read_room_file(name, floor);
        if (n > 0) {
        set_up_floor:
            initialize_and_relocate_floor_grid_b(floor);
            r += 2;
        }
    }
    return r;
}

/* Loads a room's two collision files (load_room_collision_files) and drops its answer. Runs when you go into a new
   room (Room_LoadResourcesIfChanged).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void room_collision_load_adapter(u8 room, u8 a, u8 b) {
    load_room_collision_files(room, a, b);
}

/* Loads the model of a held item, model, from its file (COMMON\<name>_N.NBD; the name is the texture file name
   without its first 15 letters, the folder part), with the textures already loaded for it (texture sets 1 for keys
   0x1200 to 0x13FF, 2 for 0x1400 to 0x17FF). kind -1 uses the current asset key. Returns 1 when it loaded, else 0.
   Called by load_held_item_model, when an enemy's or NPC's model loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 load_held_item_model_file(s32 model, s32 kind, Slot1468 *slot, s32 flags) {
    char path[256];
    char *file;
    u8 *texSet;
    u8 *buf;
    s32 group;
    s32 loaded;

    loaded = 0;
    if (kind == -1) {
        kind = gAssetKeyBase;
        if (kind == -1) {
            return 0;
        }
    }
    /* Build the file's name and read it. */
    file = build_texture_file_name(kind, model, 1, 0);
    if (file == NULL) {
        return 0;
    }
    sprintf(path, D_002380A8, file + 0xF);
    strcat(path, D_002380B8);
    buf = gTextureLoadBuffer;
    if (gfx_decode_image_dispatch(path, buf, 1, 0) > 0) {
        /* Which texture set its key belongs to; set the model up with that set's textures. */
        group = 0;
        if (kind >= 0x1200 && kind < 0x1400) {
            group = 1;
        }
        if (kind >= 0x1400 && kind < 0x1800) {
            group = 2;
        }
        if (group != 0) {
            texSet = texset_find_by_key(group, model);
            if (texSet != NULL) {
                build_model_from_nbd_header(slot, buf, flags, (s16 *)(texSet + 2));
                loaded = 1;
            }
        }
    }
    return loaded;
}

/* Loads a model (def%02d) and its data file (defdat%02d.bin) for a message scene, both numbered by
   gOptionsScenario[0]; the local called language holds that number (nothing here shows it is a language). The model
   goes in the work memory 0x2FF000 bytes in and its data 0x301000 in, filed under asset key 0x2400. Runs when a
   message scene loads its resources (Msg_LoadResources). The name says "file list screen"; nothing here shows which
   screen it is.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_file_list_screen_model(void) {
    char model[32];
    char picture[32];
    EffectData *screen;
    Slot1468 *slot;
    s32 language;

    set_current_asset_registry_key(0x2400);
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0);
    flSetRenderState(RS_FOG_ON, 0);
    flSetRenderState(RS_UV_SCROLL, 1);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 0);
    flSetRenderState(RS_SPECULAR, 0);
    flSetRenderState(RS_FOG_ON, 0);
    flSetRenderState(RS_CULL, 0);
    memset(model, 0, sizeof(model));
    language = gOptionsScenario[0];
    sprintf(model, D_00238310, language);
    sprintf(picture, D_00238320, language);
    /* The model's slot, and the data's block that draws with it (no entries yet; its table at 0x301100 in). */
    slot = (Slot1468 *)(gOptions.workMemory + MODEL_WORK);
    slot->buf = record_pool_reserve(0x200, 0xA);
    slot->unk818 = NULL;
    screen = (EffectData *)(gOptions.workMemory + 0x301000);
    screen->model = slot;
    screen->unk20 = 0;
    screen->unk24 = 0;
    screen->unk1C = (u8 *)(gOptions.workMemory + 0x301100);
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(gOptionsScenario[0], -1, slot, 2);
    } else {
        load_nbd_bundle_by_name(model, slot, 0x2400, 0x10002);
        sprintf(picture, D_00238340, language);
    }
    /* Read the data file, then move the table's start 0x400 bytes further on (to 0x301500). */
    gfx_decode_image_dispatch(picture, screen->unk1C, 0x10001, 0);
    screen->unk1C = (u8 *)(gOptions.workMemory + 0x301500);
}



#ifdef VERSION_F2
extern char D_00247528[];
extern char D_00247540[];
extern char D_00247550[];
extern u8 *gOptionsWorkMemory;          /* the load buffer (Options) */
void load_model_picture_sets(u8 *data);

/* Loads object model n into the room's object model (D_39B740): from loose files by number, or with archives on
   (gOptions.useArchives) from the archive by its name, objS%02d. Then it reads the model's picture file
   (data\rom\tex\it\objs%02d.mat) and takes its picture sets in. The drawing settings are load_room_object_model's.
   Called from File 2's asm only (not turned into C yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_object_model_with_pictures(u8 n) {
    char path[256];
    Slot1468 *m;
    u8 *load;

    set_current_asset_registry_key(0x2A00);
    flSetRenderState(RS_MATERIAL_STATE, 2);
    flSetRenderState(RS_LIGHTING, 0x800);
    flSetRenderState(RS_FOG_ON, 0x8000);
    flSetRenderState(RS_SCISSOR, 0);
    flSetRenderState(RS_FADE_ON, 1);
    flSetRenderState(RS_UV_SCROLL, 1);
    flSetRenderState(RS_CULL, 0x20);
    flSetRenderState(RS_SPECULAR, 0);
    m = (Slot1468 *)&D_39B740;
    ((Slot1468 *)&D_39B740)->buf = record_pool_reserve(0x240, 8);
    ((Slot1468 *)&D_39B740)->unk818 = NULL;
    if (gOptions.useArchives == 0) {
        load_model_by_file_name(n << 16, -1, m, 2);
    } else {
        sprintf(path, D_00247528, n);
        load_nbd_bundle_by_name(path, m, 0x2A00, 0x10002);
    }
    load = (u8 *)gOptions.workMemory;
    sprintf(path, D_00247540, D_00247550, n);
    if (gfx_decode_image_dispatch(path, load, 1, 0) > 0) {
        load_model_picture_sets(load);
    }
}
#endif
