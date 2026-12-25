/* BOTH GAMES | engine > models and animation > enemyload.c */
/* The enemy and NPC models, textures and motions, kept in shared slots so that all the zombies of one kind use one
   copy. Each slot counts its users ("refs") and notes who holds it: 1 the room, 2 a second holder (flag 0x40000000), 4
   the scenario (it stays from room to room). A slot is freed when nobody holds it. There are 16 model slots, 16 texture
   set slots (up to 6 textures each) and 4 motion slots. reconcile_enemy_asset_caches loads what the room's enemies need
   and lets go of the rest. Group 1 is enemies (asset keys 0x1200 on), group 2 NPCs (0x1400 on).
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "enemy_placement.h"
#include "engine_starting_up_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "enemyload_decls.h"

extern u8 *gTextureLoadBuffer;      /* the load buffer */

void init_model_caches(GameWork *w);

void texset_free_contained_handles(s16 *tex);
void load_model_textures(u8 group, u16 id, s16 *tex);
void load_nbd_texture_bundle(const char *name, s16 *tex, s32 base, s32 a);
static EnemyModel *modelcache_find_by_key(u8 group, u16 id);
void modelcache_decref_and_free(EnemyModel *m);
void load_cached_model_files(u16 id, Slot1468 *m, s16 *tex, u32 flags, s32 load, s32 shared, s32 group,
                             Slot1468 *owner);
void load_nbd_model_sections(const char *name, Slot1468 *m, s16 *tex, s32 base, u32 flags, s32 load, Slot1468 *owner);
void load_model_motion_by_id(s32 id, Slot1468 *m, void *motion);
extern char D_00238098[];   /* ".AMO" */
extern char D_002380A0[];   /* ".AHI" */
void decode_motion_file_8_groups(u16 *file, EnemyMotions *out, u32 size, s32 per, s32 base);
void reconcile_enemy_asset_caches(void);
void load_thing_slot_model(u8 kind, u8 slot, u8 n, u8 sub, s32 shared);

/* A 500-anim motion bank (an enemy type's extra motions). */
typedef struct {
    u8 count;
    u8 per;
    u8 unk2; /* 0x2: 2 once loaded */
    u8 unk3;
    u16 anims[500];
} EnemyMotions500; /* 0x3EC */

extern EnemyMotions D_0048FDB0[6];
extern EnemyMotions500 D_0048E620[6];
extern char *D_00358110[]; /* extra motion files (< 50) */
void assign_enemy_motion_banks(s32 unused, u8 type, u8 variant);
extern Slot1468 D_003F3090[]; /* the NPCs' models */
void load_slot_character_model(u8 slot, u8 model, u8 kind, u8 held);

/* Clears the texture, model and motion slots and gives each slot its memory in the game's work area (the block whose
   place is kept in w->unk14): 16 model slots with 0x1300 bytes of parts each, then 4 motion buffers of 0x1000 bytes.
   When the game runs it: as a game starts (initialize_model_part_record_arena).
   Name: worked out from what it does.
   Code note: the motion buffers are stepped through by a second place, set before the count, as the original does.
   Games: Both games.
   Versions: Japanese. */
void init_model_caches(GameWork *w) {
    s32 i;
    EnemyModel *ref;
    EnemyTex *info;
    Slot1468 *slot;
    u8 *buf;
    s32 j;
    u8 *mot;
    EnemyMotionSlot *b;

    /* Clear the texture and model slots. */
    memset(gTextureSetCache, 0, sizeof(gTextureSetCache));
    memset(gModelCache, 0, sizeof(gModelCache));
    ref = gModelCache;
    info = gTextureSetCache;
    i = 0;
    D_0023BC84 = (Slot1468 *)w->unk14;
    slot = D_0023BC84;
    buf = (u8 *)(w->unk14 + 0x14680);
    /* Each of the 16 model slots: its tables and parts memory; each texture set starts empty (-1). */
    do {
        memset(ref, 0, sizeof(EnemyModel));
        memset(slot, 0, sizeof(Slot1468));
        slot->blocks = (u32 *)slot->blockTable;
        slot->unk4 = (u32 *)slot->unkA20;
        slot->unk818 = slot->unkC20;
        slot->buf = buf;
        ref->index = i;
        buf += 0x1300;
        ref->model = slot;
        info->index = i;
        for (j = 0; j < 6; j++) {
            info->tex[j] = -1;
        }
        i++;
        ref++;
        slot++;
        info++;
    } while (i < 0x10);
    /* The four motion buffers. */
    memset(gMotionCache, 0, sizeof(gMotionCache));
    mot = (u8 *)(w->unk14 + 0x27680);
    b = gMotionCache;
    i = 0;
    do {
        b->buf = (EnemyMotions *)mot;
        memset(b->buf, 0, 0x1000);
        b->index = i;
        mot += 0x1000;
        i++;
        b++;
    } while (i < 4);
}

/* Texture slots. */

/* Gives the first unused texture set slot of the 16, or nothing (NULL) when all are in use. In: mode, not read.
   Called by texset_alloc_or_incref, when an enemy's or NPC's textures load as a room's characters are set up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD470 GUESS (confidence: high)
static EnemyTex *texset_find_free_slot(s32 mode) {
    EnemyTex *t;
    s32 i;

    for (t = gTextureSetCache, i = 0; i < 16; i++, t++) {
        if (t->refs == 0) {
            return t;
        }
    }
    return NULL;
}

/* Drops one user of a texture set; when none is left it frees the set's textures.
   Runs when a room's enemies or NPCs let go of their textures (on a room change, or when a scenario ends).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD4C0 GUESS (confidence: high)
void texset_decref_and_free(EnemyTex *t) {
    if (--t->refs == 0) {
        t->group = 0;
        t->flags = 0;
        texset_free_contained_handles(t->tex);
    }
}

/* Finds the loaded texture set with the given group and id; nothing (NULL) when there is none.
   Used whenever an enemy's or NPC's textures are loaded, shared or let go (on a room change).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD500 GUESS (confidence: high)
static EnemyTex *texset_find_by_key(u8 group, u16 id) {
    EnemyTex *t;
    s32 i;

    for (t = gTextureSetCache, i = 0; i < 16; i++, t++) {
        if (t->group == group && t->refs != 0 && t->id == id) {
            return t;
        }
    }
    return NULL;
}

/* Gives the slot of texture set id, adding a user (and holder mode) when it is loaded, else loading it into a free
   slot. Out: the slot's number, or -1 when all are taken.
   Called by load_enemy_model_and_textures, as a room's enemies and NPCs are set up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD570 GUESS (confidence: high)
s32 texset_alloc_or_incref(u8 group, u16 id, s32 mode) {
    EnemyTex *t;

    if ((t = texset_find_by_key(group, id)) != NULL) {
        t->flags = mode | (t->flags & ~mode);
        t->refs++;
        return t->index;
    }
    t = texset_find_free_slot(mode);
    if (t == NULL) {
        return -1;
    }
    t->id = id;
    t->refs = 1;
    t->flags = mode;
    t->group = group;
    load_model_textures(group, id & 0x7FFF, t->tex);
    return t->index;
}

/* Lets go of a texture set for holder mode. When another holder still has it (the room letting go while 2 or the
   scenario holds it, or the scenario letting go while 2 holds it), it only drops one user and that holder's mark. Else
   it frees the set (one held by the scenario at once).
   Runs on a room change, when the enemies or NPCs of the old room let go of their textures
   (reconcile_enemy_asset_caches, release_unused_npc_models).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD620 GUESS (confidence: high)
void texset_deref_with_flags(s32 mode, u8 group, u16 id) {
    EnemyTex *t = texset_find_by_key(group, id);

    if (t == NULL) {
        return;
    }
    if (mode == 1 && ((t->flags & 2) || (t->flags & 4))) {
        t->refs--;
        t->flags &= ~mode;
        return;
    }
    if (mode == 4 && (t->flags & 2)) {
        t->refs--;
        t->flags &= ~mode;
        return;
    }
    if (t->flags & 4) {
        t->refs = 1;
    }
    texset_decref_and_free(t);
}

/* Lets go of every texture set of group (-1: all) for holder mode: a set nobody else holds is freed; else it drops one
   user (keeping at least one).
   Runs when the game lets go of all the enemy and NPC textures at once, such as when a scenario ends (func_005BB110 in
   model_release.c).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD6F0 GUESS (confidence: high)
void texset_bulk_clear_by_flags(s32 mode, s32 group) {
    EnemyTex *t;
    s32 i;

    for (t = gTextureSetCache, i = 0; i < 16; i++, t++) {
        if (t->refs != 0 && (group == -1 || t->group == group)) {
            t->flags &= ~mode;
            if (t->flags == 0) {
                t->refs = 1;
                texset_decref_and_free(t);
            } else {
                t->refs--;
                if (t->refs == 0) {
                    t->refs = 1;
                }
            }
        }
    }
}

/* Frees the textures of a texture set (up to six, ended by -1).
   Called by texset_decref_and_free when a texture set's last user lets go.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CD7C0 GUESS (confidence: high)
void texset_free_contained_handles(s16 *tex) {
    s32 i;

    for (i = 0; i < 6; tex++, i++) {
        if (*tex == -1) {
            return;
        }
        release_assets_by_key_range(*tex, 1);
    }
}

/* Loads a model's textures. From the archive in the release (useArchives): the model's texture bundle, named from its
   list file's name. Else from the list file itself: a texture file (.tm2) per line, up to 7. When the game runs it: as
   a model is loaded (texset_alloc_or_incref). The bundle's folder comes from the list file's name: after an optional
   leading H, a name starting with E (an enemy's) is read from EM\ (D_00238138), any other from NPC\ (D_00238140).
   Name: worked out from what it does.

   @bug: the texture array holds 6 entries, so a seventh id and the end mark -1 are written past its end.

   Games: Both games.
   Versions: Japanese. */
void load_model_textures(u8 group, u16 id, s16 *tex) {
    char dir[256];
    char path[256];
    char line[256];
    s32 size;
    s32 pos;
    s32 n;
    s32 base;
    char *s;
    char *list;
    char *p;
    char *q;

    *tex = -1;
    base = gAssetKeyBase;
    /* The model's texture list file; none: no textures. */
    list = build_texture_file_name(base, id, 0, 0);
    if (list == NULL) {
        return;
    }
    /* From the archive: the bundle's name, with an E (enemy) or other prefix and no extension. */
    if (gOptions.useArchives != 0) {
        p = strrchr(list, '\\');
        if (p != NULL) {
            p++;
        }
        if (*p == 'H') {
            q = p + 1;
        } else {
            q = p;
        }
        if (*q == 'E') {
            sprintf(path, D_00238138, p);
        } else {
            sprintf(path, D_00238140, p);
        }
        q = strrchr(path, '.');
        if (q != NULL) {
            *q = 0;
        }
        load_nbd_texture_bundle(path, tex, base, 0);
        return;
    }
    /* Else read the list file from its folder. */
    strcpy(dir, list);
    strrchr(dir, '\\')[1] = 0;
    s = (char *)gTextureListBuffer;
    size = gfx_decode_image_dispatch(list, s, 1, 0);
    if (size <= 0) {
        return;
    }
    pos = 0;
    n = 0;
    /* Each line: take its name (up to a '.' or ','), stop at an empty line; load that texture from the folder. */
    do {
        strcpy(path, dir);
        p = line;
        while (*s != '\n' && *s != 0) {
            pos++;
            *p = *s;
            s++;
            p++;
            if (pos >= size) {
                goto end;
            }
        }
        *p = 0;
        s++;
        pos++;
        q = strrchr(line, '.');
        if (q == NULL) {
            q = strrchr(line, ',');
            if (q != NULL) {
                *q = 0;
            }
        } else {
            *q = 0;
        }
        if (strlen(line) == 0) {
            break;
        }
        q = strrchr(line, '/');
        if (q != NULL) {
            strcat(path, q + 1);
        } else {
            strcat(path, line);
        }
        strcat(path, gTm2Suffix);
        *tex = load_texture_file_by_id(path, base, 4);
        n++;
        tex++;
    } while (n <= 6);
/* Fewer than 7: end the list with -1. */
end:
    if (n < 7) {
        *tex = -1;
    }
}

/* Model slots. */

/* Lets go of a model slot for holder mode. When another holder still has it, it only drops one user and that holder's
   mark. Else it frees the model.
   Runs on a room change, when the enemies or NPCs of the old room let go of their models.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CDA90 GUESS (confidence: high)
void modelcache_deref_with_flags(s32 mode, s32 group, s32 id) {
    EnemyModel *m = modelcache_find_by_key(group, id);

    if (m == NULL) {
        return;
    }
    if (mode == 1 && ((m->flags & 2) || (m->flags & 4))) {
        m->refs--;
        m->flags &= ~mode;
        return;
    }
    if (mode == 4 && (m->flags & 2)) {
        m->refs--;
        m->flags &= ~mode;
        return;
    }
    m->refs = 1;
    modelcache_decref_and_free(m);
}

/* Gives the first unused model slot of the 16, or nothing (NULL) when all are in use. In: mode, not read.
   Called by load_enemy_model_and_textures, as a room's enemies and NPCs are set up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CDB60 GUESS (confidence: high)
static EnemyModel *modelcache_find_free_slot(s32 mode) {
    EnemyModel *m;
    s32 i;

    for (m = gModelCache, i = 0; i < 16; i++, m++) {
        if (m->refs == 0) {
            return m;
        }
    }
    return NULL;
}

/* Drops one user of a model slot; when none is left it frees the model's parts and motions.
   Runs when a model slot's last user lets go (on a room change, or when a scenario ends).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CDBB0 GUESS (confidence: high)
void modelcache_decref_and_free(EnemyModel *m) {
    if (--m->refs == 0) {
        release_model_parts_and_motion(m->model);
        m->flags = 0;
        m->group = 0;
    }
}

/* Finds the loaded model with the given group and id; nothing (NULL) when there is none.
   Used whenever an enemy's or NPC's model is loaded or let go.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CDC00 GUESS (confidence: high)
static EnemyModel *modelcache_find_by_key(u8 group, u16 id) {
    EnemyModel *m;
    s32 i;

    for (m = gModelCache, i = 0; i < 16; i++, m++) {
        if (m->refs != 0 && m->group == group && m->id == id) {
            return m;
        }
    }
    return NULL;
}

/* Gives an object's model a copy of a slot's model: the parts, counts and motion. With shared 0 it also copies the bone
   tables, ids and matrices; with shared the object keeps its own. The slot's motion handle passes to the object. The
   sizes copied: 0x1300 (4,864) bytes of parts; when not shared also 0x200 (512) bytes of each bone table, 0x800
   (2,048) of ids and 0x840 (2,112) of matrices.
   Called by load_enemy_model_and_textures, when a zombie or NPC takes a model already loaded for another of its kind.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CDC70 GUESS (confidence: high)
void copy_model_state_buffer(Slot1468 *src, Slot1468 *dst, s32 shared) {
    if (shared == 0) {
        memcpy(dst->blocks, src->blocks, 0x200);
        if (src->unk81C == 0) {
            memcpy(dst->unk4, src->unk4, 0x200);
        }
        memcpy(dst->ids, src->ids, 0x800);
        memcpy(dst->unk818, src->unk818, 0x840);
    }
    memcpy(dst->buf, src->buf, 0x1300);
    dst->motionHandle = src->motionHandle;
    dst->unk810 = src->unk810;
    dst->nparts = src->nparts;
    dst->nids = src->nids;
    dst->nblocks = src->nblocks;
    dst->unk81C = src->unk81C;
    src->motionHandle = 0;
}

/* Lets go of every model slot of group (-1: all) for holder mode: a model nobody else holds is freed; else it drops one
   user (keeping at least one).
   Runs when the game lets go of all the enemy and NPC models at once, such as when a scenario ends (func_005BB110 in
   model_release.c).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CDD30 GUESS (confidence: high)
void modelcache_bulk_clear_by_flags(s32 mode, s32 group) {
    EnemyModel *m;
    s32 i;

    for (m = gModelCache, i = 0; i < 16; i++, m++) {
        if (m->refs != 0 && (group == -1 || m->group == group)) {
            m->flags &= ~mode;
            if (m->flags == 0) {
                m->refs = 1;
                modelcache_decref_and_free(m);
            } else {
                m->refs--;
                if (m->refs == 0) {
                    m->refs = 1;
                }
            }
        }
    }
}

/* Loads model id with texture set texId, or takes the slots that have them, for owner (NULL: only keep them loaded).
   When the game runs it: as a room's enemies and NPCs are set up. In: flags: 0x80000000 the scenario holds them,
   0x40000000 holder 2, else the room; 0x20000000 the model's _N variant; the low bits go to the loader. Out: 1, or 0
   when the asset key is not an enemy's or NPC's, no slot is free, or the scenario asks for a model not loaded yet.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 load_enemy_model_and_textures(Slot1468 *owner, u16 id, u16 texId, u32 flags, s32 shared) {
    EnemyModel *m;
    EnemyTex *t;
    s16 *tex;
    s32 group = 0;
    s32 mode;
    s32 key;
    s32 load;
    s32 alt;
    u16 n;
    s32 i;

    /* The group from the asset key: 1 enemies, 2 NPCs. */
    if (gAssetKeyBase >= 0x1200 && gAssetKeyBase < 0x1400) {
        group = 1;
    }
    if (gAssetKeyBase >= 0x1400 && gAssetKeyBase < 0x1800) {
        group = 2;
    }
    if (group == 0) {
        return 0;
    }
    /* The holder, and the _N variant (bit 15 of the key). */
    if (flags & 0x80000000) {
        mode = 4;
    } else if (flags & 0x40000000) {
        mode = 2;
    } else {
        mode = 1;
    }
    alt = (flags & 0x20000000) != 0;
    load = 0;
    n = alt << 15;
    key = id | n;
    /* The model: loaded already (add the holder, and a user for an owner), or a free slot. */
    m = modelcache_find_by_key(group, key);
    if (m != NULL) {
        m->flags = mode | (m->flags & ~mode);
        if (owner != NULL) {
            m->refs++;
        }
    } else {
        load = 2;
        if (mode == 4 && owner != NULL) {
            return 0;
        }
        m = modelcache_find_free_slot(mode);
        if (m == NULL) {
            return 0;
        }
        m->flags = mode;
        m->id = key;
        m->refs = 1;
        m->group = group;
    }
    /* The texture set the same way. */
    if ((t = texset_find_by_key(group, texId | n)) == NULL) {
        load++;
        i = texset_alloc_or_incref(group, texId | n, mode);
        if (i == -1) {
            return 0;
        }
        tex = gTextureSetCache[i].tex;
    } else {
        t->flags = mode | (t->flags & ~mode);
        if (owner != NULL) {
            t->refs++;
        }
        tex = t->tex;
    }
    if (group == 1) {
        alt = 0;
    }
    /* Load what is new; give the owner a copy. */
    load_cached_model_files(id, m->model, tex, flags & 0x1FFFFFFF, load | (alt << 7), shared, group, owner);
    if (owner != NULL) {
        copy_model_state_buffer(m->model, owner, alt);
    }
    return 1;
}

/* Loads a model and its textures as load_enemy_model_and_textures; with no owner the scenario holds them. In: unused,
   not read.
   Runs as a room's NPCs are set up (load_room_npc_models, load_slot_character_model).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void acquire_model_and_textures(Slot1468 *owner, u16 id, u16 texId, u32 flags, s32 shared, s32 unused) {
    if (owner == NULL) {
        flags |= 0x80000000;
    }
    load_enemy_model_and_textures(owner, id, texId, flags, shared);
}

#pragma push
#pragma opt_propagation off
/* Loads a model's files into slot m. From the archive in the release: the model's bundle. Else from loose files: the
   mesh (.AMO, or the _N variant) when the model is new (load & 0x7F at least 2), then the skeleton and motion (.AHI)
   when it is for an object (owner), but not for the _N variant (load & 0x80).
   Called by load_enemy_model_and_textures when a model is not loaded yet, as a room's enemies and NPCs are set up.
   Name: worked out from what it does.

   match: the setting above (#pragma) is the original's for this function; the order of the local names and the
   two-way choice for q also follow it. (func_001B1D30, called between two steps, does nothing.)

   Games: Both games.
   Versions: Japanese. */
void load_cached_model_files(u16 id, Slot1468 *m, s16 *tex, u32 flags, s32 load, s32 shared, s32 group,
                             Slot1468 *owner) {
    char name[256];
    char *path;
    char *p;
    char *q;
    u8 *buf;
    s32 alt = (load & 0x80) != 0;
    s32 base = gAssetKeyBase;

    /* The model's file name; none: nothing. */
    path = build_texture_file_name(base, id, 1, 0);
    if (path == NULL) {
        return;
    }
    /* From the archive: the bundle, named as in load_model_textures. */
    if (gOptions.useArchives != 0) {
        p = strrchr(path, '\\');
        if (p != NULL) {
            p++;
        }
        if (*p == 'H') {
            q = p + 1;
        } else {
            q = p;
        }
        if (*q == 'E') {
            sprintf(name, D_00238138, p);
        } else {
            sprintf(name, D_00238140, p);
        }
        if (alt != 1) {
            m->unk81C = shared;
        }
        load_nbd_model_sections(name, m, tex, base, flags, load, owner);
        return;
    }
    /* Loose files: the mesh when the model is new. */
    if ((load & 0x7F) < 2) {
        if (owner == NULL) {
            return;
        }
    } else {
        strcpy(name, path);
        if (alt == 0) {
            strcat(name, D_00238098);
        } else {
            strcat(name, D_00238148);
        }
        buf = gTextureLoadBuffer;
        if (gfx_decode_image_dispatch(name, buf, 1, 0) > 0) {
            load_model_materials(m, buf, tex);
            func_001B1D30(m);
            load_model_parts(m, buf, flags);
        }
    }
    /* The skeleton and motion for an object. */
    if (owner != NULL && alt != 1) {
        strcpy(name, path);
        strcat(name, D_002380A0);
        buf = gTextureLoadBuffer;
        if (gfx_decode_image_dispatch(name, buf, 1, 0) > 0) {
            m->unk81C = shared;
            load_model_motion_by_id(base, m, buf);
        }
    }
}
#pragma pop

/* Says whether two models share a part group (one of their parts has the same nonzero group number): 1 yes, 0 no.
   Each part's record is 0x98 (152) bytes.
   Used by the two scenario tests below.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE360 GUESS (confidence: high)
static s32 models_share_part_group(Slot1468 *a, Slot1468 *b) {
    u32 *p;
    u32 *q;
    s32 na;
    s32 nb;
    s32 i;
    s32 j;
    u32 *qs;

    p = (u32 *)a->buf;
    if (p == NULL) {
        return 0;
    }
    na = a->nparts;
    if (na <= 0) {
        return 0;
    }
    qs = (u32 *)b->buf;
    if (qs == NULL) {
        return 0;
    }
    nb = b->nparts;
    if (nb <= 0) {
        return 0;
    }
    for (i = 0; i < na; i++, p += 0x98 / 4) {
        if (*p != 0) {
            for (q = qs, j = 0; j < nb; j++, q += 0x98 / 4) {
                if (*q != 0 && *p == *q) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Says whether any model the scenario holds shares a part group with m: 1 yes, 0 no.
   Asked when the game lets go of a model's memory (release_model_storage_by_status), so that parts the scenario's
   models share are kept.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE420 GUESS (confidence: high)
s32 scenario_model_shares_part_group(Slot1468 *m) {
    EnemyModel *e;
    s32 i;

    if (m == NULL) {
        return 0;
    }
    for (e = gModelCache, i = 0; i < 16; i++, e++) {
        if (e->refs != 0 && (e->flags & 4) && e->model != NULL && models_share_part_group(e->model, m) != 0) {
            return 1;
        }
    }
    return 0;
}

/* The same test as scenario_model_shares_part_group (a second copy in the original), for its own caller.
   Asked by the other model release step (release_model_alt_status_gate), for the same reason.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 scenario_model_shares_part_group_twin(Slot1468 *m) {
    EnemyModel *e;
    s32 i;

    if (m == NULL) {
        return 0;
    }
    for (e = gModelCache, i = 0; i < 16; i++, e++) {
        if (e->refs != 0 && (e->flags & 4) && e->model != NULL && models_share_part_group(e->model, m) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Frees the motion slot of enemy type and kind: its motions are let go and the slot is unused.
   Runs on a room change, when the new room's enemies no longer need a kind's motions (reconcile_enemy_asset_caches).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE4B0 GUESS (confidence: high)
void free_enemy_motion_slot(u16 type, u16 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = gMotionCache, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->kind == kind && s->type == type) {
            release_all_motion_handles(s->buf->anims);
            memset(s->buf->anims, 0, sizeof(s->buf->anims));
            s->used = 0;
            s->unkA = 0;
            return;
        }
    }
}

/* Frees every motion slot in use (there are four).
   Runs when the game lets go of the room's or scenario's enemy data at once (release_room_resources, clr_shell_work and
   the scenario's end).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE550 GUESS (confidence: high)
void release_all_enemy_motion_slots(void) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = gMotionCache, i = 0; i < 4; i++, s++) {
        if (s->used != 0) {
            free_enemy_motion_slot(s->type, s->kind);
        }
    }
}

/* Gives the first unused motion slot, or nothing (NULL) when all four are in use.
   Called by load_enemy_motion_variant, on a room change.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE5B0 GUESS (confidence: high)
static EnemyMotionSlot *find_empty_enemy_motion_slot(void) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = gMotionCache, i = 0; i < 4; i++, s++) {
        if (s->used == 0) {
            return s;
        }
    }
    return NULL;
}

/* Finds the loaded motion slot of enemy type and kind; nothing (NULL) when there is none.
   Called by load_enemy_motion_variant, on a room change.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE600 GUESS (confidence: high)
static EnemyMotionSlot *find_enemy_motion_slot(u16 type, u16 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = gMotionCache, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->kind == kind && s->type == type) {
            return s;
        }
    }
    return NULL;
}

/* Finds a loaded motion slot of enemy type, whatever its kind; nothing (NULL) when there is none. In: kind, not read.
   Called by copy_enemy_motion_slot, when an enemy is placed in a room.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE670 GUESS (confidence: high)
static EnemyMotionSlot *find_enemy_motion_slot_by_type(u16 type, s32 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = gMotionCache, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->type == type) {
            return s;
        }
    }
    return NULL;
}

/* Copies a loaded motion slot of enemy type into dst and notes a in the slot (unkA): a is the motion bank the type is
   given (assign_enemy_motion_banks passes it). Out: 1, or 0 when none is loaded.
   Called by assign_enemy_motion_banks, when an enemy is placed in a room.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE6D0 GUESS (confidence: medium)
s32 copy_enemy_motion_slot(EnemyMotions *dst, u16 type, s32 kind, u16 a) {
    EnemyMotionSlot *s = find_enemy_motion_slot_by_type(type, kind);

    if (s == NULL) {
        return 0;
    }
    memcpy(dst, s->buf, sizeof(EnemyMotions));
    s->unkA = a;
    return 1;
}

/* Loads enemy type's motion file kind into a free motion slot, unless it is loaded already. In: sub, the type's
   variant, kept with it. The file is data\rom\motion\enemy\e<type>_<kind>.bin: the name is built with "..\" in front
   and read from its fourth letter on (name + 3), so the "..\" is dropped. Its motions are read in groups of 200.
   Called by reconcile_enemy_asset_caches, when you go into a room.
   Name: worked out from what it does (first given by a fan's label list).
   Code note: kind is marked as never changing (const), so File 2 trims it to its two bytes once on entry, as the
   original does.

   Games: Both games.
   Versions: Japanese. */
void load_enemy_motion_variant(u16 type, u16 sub, const EnemyMotionKind kind) {
    EnemyMotionSlot *s;
    char name[256];
    s32 size;

    s = find_enemy_motion_slot(type, kind);
    if (s != NULL) {
        return;
    }
    s = find_empty_enemy_motion_slot();
    if (s == NULL) {
        return;
    }
    sprintf(name, D_00238150, D_00238170, type, kind);
    size = gfx_decode_image_dispatch(name + 3, gTextureListBuffer, 1, 0);
    if (size > 0) {
        decode_motion_file_8_groups((u16 *)gTextureListBuffer, s->buf, size, 200, 0);
        s->used = 1;
        s->sub = sub;
        s->type = type;
        s->kind = kind;
    }
}

/* Says whether a motion is in any loaded motion slot (each slot holds up to 1,600 motions): 1 yes, 0 no.
   Asked when the game lets go of motion stores (release_motion_store_pairs), so motions still in a slot are kept.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE810 GUESS (confidence: high)
s32 enemy_motion_is_cached(u16 anim) {
    EnemyMotionSlot *s;
    EnemyMotions *b;
    s32 i;
    s32 j;

    for (s = gMotionCache, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && (b = s->buf) != NULL) {
            for (j = 0; j < 1600; j++) {
                if (b->anims[j] != 0 && b->anims[j] == anim) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Lists what the scenario holds for enemies: the model ids, the texture set ids and the motion slots' type and kind.
   @bug: a texture set is listed when it is an enemy set in use and model slot i (not the texture set itself) is held
   by the scenario: the test reads m->flags where t->flags was meant. The original does the same.
   Called by reconcile_enemy_asset_caches, when you go into a room.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CE890 GUESS (confidence: high)
void collect_enemy_cache_ids(u16 *models, u16 *texs, u16 *motions) {
    EnemyModel *m = gModelCache;
    EnemyTex *t = gTextureSetCache;
    EnemyMotionSlot *s = gMotionCache;
    s32 i;

    for (i = 0; i < 16; i++, m++, t++) {
        if (m->refs != 0 && m->group == 1 && (m->flags & 4)) {
            *models++ = m->id;
        }
        if (t->refs != 0 && t->group == 1 && (m->flags & 4)) {
            *texs++ = t->id;
        }
        if (i < 4) {
            if (s->used != 0) {
                motions[0] = s->type;
                motions[1] = s->kind;
                motions += 2;
            }
            s++;
        }
    }
}

/* Lists the model and texture set ids loaded for NPCs (group 2).
   Called by release_unused_npc_models, before a room change.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void collect_npc_cache_ids(u16 *models, u16 *texs) {
    EnemyModel *m = gModelCache;
    EnemyTex *t = gTextureSetCache;
    s32 i;

    for (i = 0; i < 16; i++, m++, t++) {
        if (m->refs != 0 && m->group == 2) {
            *models++ = m->id;
        }
        if (t->refs != 0 && t->group == 2) {
            *texs++ = t->id;
        }
    }
}

#pragma push
/* Code note: the next line is the original's setting for this function (with the usual one the code differs). */
#pragma optimization_level 4 /* match: level 4 (level 3 gives 68 differences) */
/* Loads what the room's enemy groups need and lets go of what they no longer do. When the game runs it: as a room is
   entered. Not while a message plays (msgPlaying 1): then everything the scenario held is let go.
   Name: worked out from what it does.

   How the games differ: File 1 has 2 enemy groups a room, File 2 has 3.

   Code note: one name, n, holds a group's type in the first three passes and its sub-type in the last, as the
   original's code needs; type and sub-type are kept as whole numbers and trimmed where they are passed on.

   Games: Both games.
   Versions: Japanese. */
void reconcile_enemy_asset_caches(void) {
    u16 models[16];
    u16 texs[16];
    u16 motions[4][2];
    ThingDef *defs;
    s32 i;
    ThingDef *d;
    s32 g;
    s32 *kinds;
    s32 j;
    s32 k;
    s32 n;
    s32 type;
    u16 model;
    u16 tex;
    s32 id;

    memset(models, 0xFF, sizeof(models));
    memset(texs, 0xFF, sizeof(texs));
    memset(motions, 0xFF, sizeof(motions));
    /* List what the scenario holds now. */
    collect_enemy_cache_ids(models, texs, (u16 *)motions);
    if (gGame.msgPlaying != 1) {
        /* Cross off each model and texture set a group still needs. */
        for (g = 0; g < VER(2, 3); g++) {
            if (gWorldState.type[g] == 0xFFFF) {
                continue;
            }
            defs = gThingKinds[gWorldState.type[g]].defs;
            kinds = gRoomEnemyKinds.kinds[g];
            for (i = 0; i < 32; i++) {
                k = *kinds++;
                if (k == -1) {
                    continue;
                }
                d = &defs[k];
                model = d->model;
                tex = d->tex;
                for (j = 0; j < 16; j++) {
                    if (model == models[j]) {
                        models[j] = 0xFFFF;
                        break;
                    }
                }
                for (j = 0; j < 16; j++) {
                    if (tex == texs[j]) {
                        texs[j] = 0xFFFF;
                        break;
                    }
                }
            }
        }
        for (g = 0; g < VER(2, 3); g++) {
            if (gWorldState.type[g] == 0xFFFF) {
                continue;
            }
            /* Cross off each motion slot a group still needs. */
            n = gWorldState.type[g];
            kinds = gRoomEnemyKinds.models[g];
            for (i = 0; i < 32; i++) {
                k = *kinds++;
                if (k == -1) {
                    continue;
                }
                for (j = 0; j < 4; j++) {
                    if ((u16)n == motions[j][0] && (u16)k == motions[j][1]) {
                        motions[j][0] = 0xFFFF;
                        motions[j][1] = 0xFFFF;
                        break;
                    }
                }
            }
        }
    }
    /* Let go of the models and texture sets left on the lists. */
    for (j = 0; j < 16; j++) {
        if (models[j] != 0xFFFF) {
            modelcache_deref_with_flags(4, 1, models[j]);
        }
        id = texs[j];
        if (id != 0xFFFF) {
            texset_deref_with_flags(4, 1, id);
        }
    }
    /* And the motion slots (their banks are marked free). */
    for (j = 0; j < 4; j++) {
        if (motions[j][0] != 0xFFFF) {
            free_enemy_motion_slot(motions[j][0], motions[j][1]);
            D_0048C030[motions[j][0]] = 0xFF;
        }
    }
    /* Tidy the memory, then load what the groups need: models and textures, then motions. */
    flCompact();
    if (gGame.msgPlaying != 1) {
        set_current_asset_registry_key(0x1200);
        set_model_load_render_state();
        for (g = 0; g < VER(2, 3); g++) {
            n = gWorldState.type[g];
            if (n == 0xFFFF) {
                continue;
            }
            defs = gThingKinds[n].defs;
            kinds = gRoomEnemyKinds.kinds[g];
            for (i = 0; i < 32; i++) {
                k = *kinds++;
                if (k != -1) {
                    d = &defs[k];
                    load_enemy_model_and_textures(NULL, d->model, d->tex, 0x80000002, d->shared);
                }
            }
        }
        for (g = 0; g < VER(2, 3); g++) {
            type = gWorldState.type[g];
            if (type == 0xFFFF) {
                continue;
            }
            n = gWorldState.sub[g];
            kinds = gRoomEnemyKinds.models[g];
            for (i = 0; i < 32; i++) {
                k = *kinds++;
                if (k != -1) {
                    load_enemy_motion_variant(type, n, k);
                }
            }
        }
        flCompact();
    }
}
#pragma pop

/* Lets go of the NPC models and texture sets that the next room's characters do not need. When the game runs it: before
   a room change (Npcs_ReleaseModels). Each of the next room's four characters has a model number and a second number
   (unk2, not known yet); a character with neither is skipped. A texture set to let go has its user count set to 1
   first, so letting go frees it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void release_unused_npc_models(void) {
    u16 models[16];
    u16 texs[16];
    u16 *tex;
    u8 *texEntry;
    s32 i;
    s32 j;
    s32 model;
    s32 key;
    NpcModel *m;
    u16 keep;
    u16 more;

    memset(models, 0xFF, sizeof(models));
    memset(texs, 0xFF, sizeof(texs));
    /* List the loaded NPC models and texture sets. */
    collect_npc_cache_ids(models, texs);
    /* Cross off what the next room's four characters use. */
    for (i = 0, m = D_0048A010[gOptions.nextRoom]; i < 4; i++) {
        keep = m->model;
        more = m->unk2;
        m++;
        if (keep == 0xFFFF && more == 0) {
            continue;
        }
        if (keep != 0xFFFF) {
            for (j = 0; j < 16; j++) {
                if (keep == models[j]) {
                    models[j] = 0xFFFF;
                }
                if (keep == texs[j]) {
                    texs[j] = 0xFFFF;
                }
            }
        }
    }
    /* Let go of the rest. */
    for (i = 0; i < 16; i++) {
        model = models[i];
        if (model != 0xFFFF) {
            modelcache_deref_with_flags(4, 2, model);
        }
        tex = &texs[i];
        key = *tex;
        if (key != 0xFFFF) {
            texEntry = (u8 *)texset_find_by_key(2, key);
            if (texEntry != NULL) {
                *texEntry = 1;
            }
            texset_deref_with_flags(4, 2, *tex);
        }
    }
}

/* Loads the models of the room's four characters (asset keys from 0x1400), held by the scenario. A character with
   no model number (0xFFFF) loads nothing; its second number (unk2, not known yet) is read but changes nothing here.
   Runs at the end of a room's loading (Room_FinishLoading).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CEF80 GUESS (confidence: medium)
void load_room_npc_models(void) {
    NpcModel *m;
    s32 i;
    u16 id;
    u16 b;

    set_current_asset_registry_key(0x1400);
    set_model_load_render_state();
    for (i = 0, m = D_0048A010[gOptions.room]; i < 4; i++) {
        id = m->model;
        b = m->unk2;
        m++;
        if (id == 0xFFFF && b == 0) {
            continue;
        }
        if (id != 0xFFFF) {
            acquire_model_and_textures(NULL, id, id, 3, 0, -1);
        }
    }
}

/* Loads a model into one of the object slots: enemy type n (kind 0) or NPC type n (kind 1, its _N variant), variant
   sub. Textures from asset key 0x1200 (enemies) or 0x1300 (NPCs) + slot * 4. A shared model is held by the scenario,
   unless the debug checks are on (D_0023BB98 is 1). When the model cannot be loaded the slot's parts memory is given
   back.
   Runs when an enemy is placed in a room or a room's enemies are saved into their sets (Enemy_Alloc,
   Enemy_SaveRoomToSets).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_thing_slot_model(u8 kind, u8 slot, u8 n, u8 sub, s32 shared) {
    ThingDef *list;
    Slot1468 *m;
    u32 flags;

    /* Shared: held by the scenario. */
    flags = 0;
    if (D_0023BB98 != 1 && shared != 0) {
        flags = 0x80000000;
    }
    /* The kind's list and asset key. */
    switch (kind) {
    default:
        list = gThingKinds[n].defs;
        set_current_asset_registry_key(slot * 4 + 0x1200);
        break;
    case 1:
        list = D_00357E60[n].defs;
        set_current_asset_registry_key(slot * 4 + 0x1300);
        flags |= 0x20000000;
        break;
    }
    set_model_load_render_state();
    /* The slot's parts memory and tables, then load. */
    m = &D_0042A2C0[slot];
    m->buf = record_pool_reserve(0x20, 9);
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (load_enemy_model_and_textures(m, list[sub].model, list[sub].tex, flags | 2, list[sub].shared) == 0) {
        clear_model_part_span(m->buf);
        m->buf = NULL;
    }
}

/* Reads an enemy's extra motion file (500 motions) into out and marks it loaded (2).
   Called by assign_enemy_motion_banks, when an enemy is placed in a room.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D0A10 GUESS (confidence: medium)
void decode_enemy_extra_motions(u16 *file, EnemyMotions500 *out, s32 size) {
    decode_motion_file_8_groups(file, (EnemyMotions *)out, size, 500, 0);
    out->unk2 = 2;
}

/* Gives enemy type a motion bank (one of six), unless it has one: its motions (copied from a loaded motion slot, or
   read from its file) and its extra motions. In: unused, not read; variant, which of the type's kinds.
   Runs when an enemy is placed in a room (Enemy_Alloc).
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 1 has 50 extra motion files, File 2 has 27.

   The type's motion file is picked by a number in its description (unk2), a place in the motion file list
   (D_00358050).
   Code note: the order of the local names was found by trying orders until the code matched.

   Games: Both games.
   Versions: Japanese. */
void assign_enemy_motion_banks(s32 unused, u8 type, u8 variant) {
    s32 size;
    u8 *bank = &D_0048C030[type];
    s32 i;
    s32 k;
    u8 *buf;
    EnemyMotions *m;
    ThingDef *defs;

    /* The type has a bank already. */
    if (*bank != 0xFF) {
        return;
    }
    /* Find a free bank (none: nothing). */
    for (i = 0; i < 6; i++) {
        if (D_0048FDB0[i].per == 0) {
            break;
        }
    }
    if (i == 6) {
        return;
    }
    *bank = i;
    defs = gThingKinds[type].defs;
    m = &D_0048FDB0[i];
    /* Copy the motions from a loaded slot, else read the file. */
    if (copy_enemy_motion_slot(m, type, variant, i) != 1) {
        buf = (u8 *)gOptions.workMemory;
        decode_motion_file_8_groups((u16 *)buf, m,
                                 gfx_decode_image_dispatch(D_00358050[defs[variant].unk2], buf, 0x20001, 0), 200, 0);
    }
    buf = (u8 *)gOptions.workMemory;
    /* The extra motions, when the type has a file. */
    k = defs[variant].unk2;
#ifdef VERSION_F2
    if (k < 27) {
#else
    if (k < 50) {
#endif
        size = gfx_decode_image_dispatch(D_00358110[k], buf, 1, 0);
        if (size > 0) {
            decode_enemy_extra_motions((u16 *)buf, &D_0048E620[i], size);
        }
    }
}

/* Builds the owner number record_pool_reserve files a model's parts under: the owner kind in the low two bytes and the
   model number above them.
   Used by load_slot_character_model.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 owner_with_model(s32 owner, u8 model) {
    return owner | (model << 16);
}

/* Loads a character's model into NPC slot slot. Textures from asset key 0x1400 + slot * 8, or 0x1600 for kind 1, which
   also gets the item it holds (held). When the game runs it: as a room's characters are set up.
   Runs when an NPC's model slot is loaded (Npc_LoadModelSlot), as a room's characters are set up.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CF7C0 GUESS (confidence: medium)
void load_slot_character_model(u8 slot, u8 model, u8 kind, u8 held) {
    Slot1468 *m;
    s32 t;

    if (kind == 1) {
        set_current_asset_registry_key(slot * 8 + 0x1600);
    } else {
        set_current_asset_registry_key(slot * 8 + 0x1400);
    }
    set_model_load_render_state();
    t = 2;
    if (kind == 1) {
        t++;
    }
    t = owner_with_model(t, model);
    m = &D_003F3090[slot];
    m->buf = record_pool_reserve(0x20, t);
    m->blocks = (u32 *)m->blockTable;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (kind != 1) {
        held = 0xFF;
    }
    acquire_model_and_textures(m, model, model, 3, 0, (s8)held);
    if (kind == 1) {
        load_held_item_model(held, model);
    }
}
