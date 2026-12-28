/* BOTH GAMES | engine > models and animation > motionload.c */
/* Loads the characters' and the room's animations ("motions") and the models' skeletons from the disc. Words used here:
     - a motion is one stored animation (walking, a door opening...). A motion set is the table of motions one
       character or room uses, in rows of `per` motions (one row per action, one motion per part).
     - a motion file lists up to 20 (or 8) groups: {count, offset of count motion offsets}. Each motion is turned
       into the engine's own form (plCreateMotionSetFromAAN) and stored under a handle (the number the memory system
       gives a loaded piece) the first time; its place in the file then holds {-1, handle}, so a second load reuses it.
     - a skeleton is a model's bones; each bone has matrices (tables of numbers that turn and place it): its place in
       the world and its rest pose (bind pose).
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "game.h"
#include "motion.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "collection_f2.h"
#include "engine_decls.h"
#include "engine_models_and_animation_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "game_setup.h"
#ifdef VERSION_F1_PAL
#define MODEL_WORK 0x3FF000
#else
#define MODEL_WORK 0x2FF000
#endif

#ifdef VERSION_F2   /* File 2's name */
#define D_48C070 D_0048C070
#endif
extern u8 D_48C070[];

typedef struct {
    u32 count;
    s32 offs;           /* 0x04: offset of count motion offsets (-1: none) */
} MotionGroup;

typedef struct {
    u8 unk0[0x14];
    void *data;         /* 0x14 */
    u8 unk18[0x20 - 0x18];
} MotionTmp;

extern u8 *gOptionsWorkMemory[];     /* (one pointer; an array so it is not gp-addressed) */
typedef struct {
    u16 index;
    u16 anim;
} MotionBase;
extern MotionBase D_00218E40[];
s32 flCreateMotionSetHandle(MotionTmp *tmp);
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src);
void plCreateMotionSetFromAAN(MotionTmp *tmp, u8 *work, s32 *src);

void decode_motion_groups_20(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode);

extern MotionSet D_0048D990;
extern MotionSet D_0048CD00;
void decode_motion_file_8_groups(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base);
void load_common_player_motion_once(void);
void load_scenario_motion_table(u8 room);
extern MotionSet gMotionStores;
extern Mat44 D_00470BB0[];
s32 plCreateInitMotionSetFromAHI(void *hdr, void *out, void *motion, s32 root);
void load_door_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose);
void load_effects_bone_matrices(Slot1468 *m, void *motion);
void load_object_model_skeletons(Slot1468 *m, void *motion);
void load_body_part_bone_ids(Slot1468 *m, void *motion, s32 kind);
extern RoomObjModel D_0039A3D0;
s32 plAHIGetTreeNum(void *f);
s32 plAHIGetTreeRootModel(void *f, u32 n);
s32 build_bone_run_maya(FlBone *bones, s32 skel);

/* A character's body parts (one skeleton root each): for each, its root bone's id and the ids
   (unk174) of the bones it holds; kind 0 into D_00389750, else work memory. */
typedef struct {
    u8 unk0[0x820];
    s16 nroots;         /* 0x820 */
    u8 unk822[2];
    u16 rootId[0x200];  /* 0x824 */
    s16 count[0x200];   /* 0xC24 */
    s16 bones[1][16];   /* 0x1024 */
} BodyParts;

extern u8 D_00389750[];
/* Per-door results of load_door_skeleton_matrices, inside the room work area. */
typedef struct {
    u8 unk0[3];
    u8 nroots;                /* 0x003 */
    u8 count[0x2B1C];         /* 0x004: numbered bones per door */
    u8 firstBone[0x18];       /* 0x2B20 */
    u8 scale[0x18];           /* 0x2B38 */
    f32 pos[8][3];            /* 0x2B50 */
} DoorWork;
extern DoorWork D_00470090;

#ifndef VERSION_F2
/* Reads a motion file's groups (up to 20) into a motion set (a store of a character's or enemy's motions, the
   animations it plays), starting at the place the start table (D_00218E40, one start index and slot per mode) gives
   for mode. Each motion becomes a handle (a number that names its memory) the first time; an old handle in its slot is
   freed first. Each row with any motion takes the next `per` slots of the set, and the set's index (100 entries a
   group) points at it. Runs while a room, a character or a message scene loads its motions; you then see the
   characters move with them.
   Name: worked out from what it does.

   How the games differ: File 2's copy (below) fills the set from the front (mode 0) or from the end, skips the first
   motion of a row already set, and counts how many slots it used.

   Code note: the order of the locals and the way the index place is written keep the program the same as the
   original.

   Games: File 1 only.
   Versions: Japanese. */
void decode_motion_groups_20(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    MotionTmp tmp;
    u16 h;
    u32 count;
    s32 *offs;
    u8 *end;
    s32 index;
    u8 used;
    u8 *work;
    s32 row;
    u16 *slot;
    s32 anim;
    s32 *m;
    u16 grp;
    u16 k;
    u16 j;
    u32 old; /* Code note: kept wider than the slot and cast at the call, as in decode_motion_groups_8 */

    set->loaded = 1;
    end = (u8 *)(g->offs + (u32)base);
    work = (u8 *)(((u32)gOptionsWorkMemory[0] + size + 0x3F) & ~0x3F);
    index = D_00218E40[mode].index;
    anim = D_00218E40[mode].anim;
    grp = 0;
    /* Each group, until the groups end; empty groups are skipped. */
    for (; grp < 20; g++, grp++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        offs = (s32 *)(g->offs + (u32)base);
        row = grp * 100;
        /* Each motion of the group (k): j is its place in its row. */
        for (k = 0; k < count; k++) {
            j = k % set->per;
            if (j == 0) {
                used = 0;
            }
            if (offs[k] != -1) {
                m = (s32 *)(base + offs[k]);
                used = 1;
                /* Loaded before: reuse its handle. Else make it, freeing the slot's old one. */
                if (m[0] == -1) {
                    set->anims[anim + j] = m[1];
                } else {
                    convert_raw_curve_set(&tmp, work, m);
                    h = flCreateMotionSetHandle(&tmp);
                    slot = &set->anims[anim + j];
                    old = *slot;
                    if (old != 0) {
                        flReleaseMotionSetHandle((u16)old);
                    }
                    *slot = h;
                    m[0] = -1;
                    m[1] = h;
                }
                /* Point the row's index entry at its slots. */
                set->index[row + k / set->per + index] = anim;
            }
            /* End of a row: a row with any motion uses up its `per` slots. */
            if (j == set->per - 1) {
                if (used) {
                    anim += set->per;
                }
            }
        }
    }
}
#else
/* Reads a motion file's groups (up to 20) into a motion set (a store of motions, the animations a character plays),
   from the front of the set (mode 0) or from its end (slot 2000 down). The slots start at 5 (slots 0 to 4 are left
   free; what for is not known yet). Each of the groups has a row of 100 index entries; an empty group still takes its
   row. For a row already set, its first motion is skipped (see @bug). At the end the set notes how many slots it used
   at the front or the back. Runs while a room, a character or a message scene loads its motions; you then see the
   characters move with them.
   @bug: only a row's first motion checks whether the row is set already. The row's other motions are still loaded
   into new slots and the row's index entry is pointed at those slots, whose first slot was never filled. Whether any
   file the game loads has such a row is not known.
   Name: worked out from what it does.

   How the games differ: File 1's copy (above) starts at a fixed place for each mode and fills every row.

   Code note: no locals for the row's start or the handle's place, so the program comes out the same as the original.

   Games: File 2 only.
   Versions: Japanese. */
void decode_motion_groups_20(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    MotionTmp tmp;
    u16 h;
    u32 count;
    s32 *offs;
    u8 *end;
    u8 used;
    u8 *work;
    s32 anim;
    u16 k;
    s32 j;
    s32 *m;
    s32 at;
    u16 grp;
    s32 o;
    u32 old;

    anim = 5;
    set->loaded = 1;
    grp = 0;
    end = (u8 *)(g->offs + (u32)base);
    work = (u8 *)(((u32)gOptionsWorkMemory[0] + size + 0x3F) & ~0x3F);
    /* Each group, until the groups end; empty groups are skipped. */
    for (; grp < 20; grp++) {
        if ((u8 *)g >= end) {
            break;
        }
        count = g->count;
        if (count == 0) {
            g++;
            continue;
        }
        offs = (s32 *)(g->offs + (u32)base);
        /* Each motion of the group (k): j is its place in its row. */
        for (k = 0; k < count; k++) {
            j = k % set->per;
            if (j == 0) {
                used = 0;
            }
            o = offs[k];
            if (o != -1) {
                used = 1;
                /* The row's first motion is skipped when the row is set already (later ones are not; see @bug).
                   Pick the slot, from the front or from the end. */
                if (j != 0 || set->index[grp * 100 + k / set->per] == 0) {
                    m = (s32 *)(base + o);
                    if (mode == 0) {
                        at = anim + j;
                    } else {
                        at = 2000 - anim + j;
                    }
                    /* Loaded before: reuse its handle. Else make it, freeing the slot's old one. */
                    if (m[0] == -1) {
                        set->anims[at] = m[1];
                    } else {
                        convert_raw_curve_set(&tmp, work, m);
                        h = flCreateMotionSetHandle(&tmp);
                        old = set->anims[at];
                        if (old != 0) {
                            flReleaseMotionSetHandle((u16)old);
                        }
                        set->anims[at] = h;
                        m[0] = -1;
                        m[1] = h;
                    }
                    /* Point the row's index entry at its slots (0x8000 marks a front slot). */
                    if (mode == 0) {
                        set->index[grp * 100 + k / set->per] = anim | 0x8000;
                    } else {
                        set->index[grp * 100 + k / set->per] = 2000 - anim;
                    }
                }
            }
            /* End of a row: a row with any motion uses up its `per` slots. */
            if (j == set->per - 1) {
                if (used) {
                    anim += set->per;
                }
            }
        }
        g++;
    }
    if (mode == 0) {
        /* Note how many slots this load used. */
        set->usedFront = anim - 5;
    } else {
        set->usedBack = anim - 5;
    }
}
#endif

/* Reads a motion file with 20 groups into a motion set: the file starts with the motion count and the row length (per),
   then the groups from byte 8. Runs while a room, a character or an NPC loads its motions.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D09C0 GUESS (confidence: high)
void decode_motion_file_20_groups(u16 *file, MotionSet *set, s32 size, u8 mode) {
    u8 per = file[2];

    set->count = file[0];
    set->per = per;
    decode_motion_groups_20((u8 *)file, set, (MotionGroup *)(file + 4), size, mode);
}

#pragma push
#pragma opt_propagation off
/* Reads the player motion file into the two player motion sets: the player's own groups (from byte 8, into
   D_004B9AF0) and the groups every character shares (from byte 168, 0xA8, into D_004B7BA0). Runs when a scenario
   or room loads the player motions; you then see the players walk, run and fight with them.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D0A50 GUESS (confidence: high)
void decode_player_motion_file(s32 *file, s32 size, u8 mode) {
    s32 count = file[0];
    s32 per = file[1];
    MotionSet *g;

    g = &D_004B9AF0;
    g->count = (u16)count;
    g->per = (u16)per;
    decode_motion_groups_20((u8 *)file, g, (MotionGroup *)(file + 2), size, mode);
    g = &D_004B7BA0;
    g->count = (u16)count;
    g->per = (u16)per;
    decode_motion_groups_20((u8 *)file, g, (MotionGroup *)((u8 *)file + 0xA8), size, mode);
}
#pragma pop

#ifdef VERSION_F2
extern char D_00247680[];

/* Loads the player motions every character shares, the first time they are needed (File 2's file is named by the
   scenario). Runs when a scenario starts and when a room reloads its data; you then see the players move. Steps: free
   the old player motions (motion family 0, which also marks them not loaded), load and read the file, forget which
   player motion set was loaded (f2_func_001B29F0, so the next room loads its own), and mark them loaded.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void load_common_player_motion_once(void) {
    char name[128];
    u8 *buf;

    if (gGame.playerMotionsLoaded == 0) {
        release_motion_family0();
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_00247680, gOptions.scenario);
        decode_player_motion_file((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        f2_func_001B29F0();
        gGame.playerMotionsLoaded = 1;
    }
}
#else
/* Loads the player motions every character shares, the first time they are needed. Runs when a scenario starts and
   when a room reloads its data; you then see the players move. Steps: free the old player motions (motion family 0,
   which also marks them not loaded), load and read the file, clear the record of which player motion set is loaded
   (so the next room loads the scenario's set), and mark them loaded.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_common_player_motion_once(void) {
    char name[128];
    u8 *buf;

    if (gGame.playerMotionsLoaded == 0) {
        release_motion_family0();
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_00238350);
        decode_player_motion_file((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 0);
        clear_two_shared_motion_bank_cursors();
        gGame.playerMotionsLoaded = 1;
    }
}
#endif

#ifdef VERSION_F2
extern char D_002476B0[];

/* Loads one player motion file (its file name holds the number id) and reads it into the player motion sets. Nothing
   for id 0. Runs when the players change rooms and the room needs other motions (reload_motion_banks_on_room_change).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void load_character_motion_banks(u16 id) {
    char name[128];
    u8 *buf;

    if (id != 0) {
        buf = gOptionsWorkMemory[0];
        sprintf(name, D_002476B0, id);
        decode_player_motion_file((s32 *)buf, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 1);
    }
}
#else
/* Loads the player motion file whose name holds the number id, then each player character's own motion file into
   that character's motion set. Runs when the players change rooms and the room needs other motions
   (reload_motion_banks_on_room_change).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_character_motion_banks(u16 id) {
    char name[128];
    s32 size;
    u8 *buf = (u8 *)gOptions.workMemory;
    s32 i;
    char *n;
    u8 *kind;
    DrawObjFull *obj;

    sprintf(name, D_00238380, id);
    n = name;
    size = gfx_decode_image_dispatch(n, buf, 0x20001, 0);
    decode_player_motion_file((s32 *)buf, size, 1);
    /* Each of the 8 players in the game: load their character's own motions. */
    for (i = 0; i < 8; i++) {
        obj = &gPlayers[i];
        if (obj->active != 0) {
            kind = &obj->character;
            sprintf(name, D_002383B0, *kind);
            size = gfx_decode_image_dispatch(n, buf, 0x20001, size);
            decode_motion_file_20_groups((u16 *)buf, &gCharacterMotionSets[*kind], size, 1);
        }
    }
}
#endif

/* Loads the scenario's motion file into the shared motion store (gMotionStores). The parameter is called room, but
   its one caller passes the scenario number, which the file name holds. Runs when a scenario loads its player and
   room data (Scenario_LoadPlayerAndRoomAssets).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_scenario_motion_table(u8 room) {
    char name[128];
    u8 *buf = gOptionsWorkMemory[0];

    sprintf(name, D_002383E0, room);
    decode_motion_file_20_groups((u16 *)buf, &gMotionStores, gfx_decode_image_dispatch(name, buf, 0x20001, 0), 2);
}

/* Turns one motion from the file into the form the game plays, ready in memory (Capcom's library function
   plCreateMotionSetFromAAN does it). Runs for each motion as a motion file is read.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void convert_raw_curve_set(MotionTmp *tmp, u8 *work, s32 *src) {
    plCreateMotionSetFromAAN(tmp, work, src);
}

/* Loads the sounds of the room's enemy kinds (types), step by step until done, then installs them as one sound bank
   (bank slot 12). Runs while a room's enemies are put in place; you then hear the enemies' groans and attacks. Steps:
   clear sound port 12 (0xC) and the enemy sound state, load piece by piece, and when no step failed, merge the
   pieces into the work memory 16 KB (0x4000 bytes) in and send them as the bank.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D3130 GUESS (confidence: medium)
void load_enemy_type_sounds(u8 *types) {
    u8 *buf = (u8 *)gOptions.workMemory;
    s32 r;

    cmdring_push_byte(0xC);
    clear_enemy_sound_state();
    while (!(r = load_enemy_sounds_step(types))) {
    }
    if (r >= 0) {
        install_merged_sound_bank_and_wait(buf, (u8 *)gOptions.workMemory + 0x4000, 0xC);
    }
}

/* Reads the skeleton of one root (one tree of bones; a model can have several) of a model's skeleton file. Capcom's
   library function plCreateInitMotionSetFromAHI does it. Runs while a model's skeleton loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 create_init_motion_set(void *hdr, void *out, void *motion, s32 root) {
    return plCreateInitMotionSetFromAHI(hdr, out, motion, root);
}

/* Loads a model's skeleton from its skeleton file (kept under a handle of its own) and gives each bone a block of 400
   bytes (0x190, the size of one bone's record: its links, its pose and its matrices) from the store of node blocks,
   then links the bones into a list. Runs when a character's, enemy's or object's model loads. Steps: read the
   skeleton's first tree, copy it under a handle, note that handle in the list of handles in use, take one block per
   bone, link them.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D1D90 GUESS (confidence: high)
void load_model_skeleton(Slot1468 *m, void *motion) {
    u32 hdr[4];
    s32 i;
    u32 *blocks = m->blocks;

    create_init_motion_set(hdr, (void *)(gOptions.workMemory + 0x200000), motion, 0);
    m->motionHandle = flCreateInitMotionSetHandle(hdr);
    add_memory_handle_in_use(m->motionHandle);
    m->nblocks = get_skeleton_bone_count(m->motionHandle);
    for (i = 0; i < m->nblocks; i++) {
        *blocks++ = (u32)take_node_block();
    }
    build_bone_list_maya((FlBone **)m->blocks, m->motionHandle);
}

/* Gives each bone of a model's second set of bone blocks (a second copy of its pose, unk4) a block too, and links
   them, when the model has one. What the second copy is used for is not known yet. Runs when a model loads, after
   load_model_skeleton.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D2900 GUESS (confidence: high)
void load_model_skeleton_second_set(Slot1468 *m) {
    s32 i;
    u32 *blocks = m->unk4;

    if (blocks != NULL) {
        for (i = 0; i < m->nblocks; i++) {
            *blocks++ = (u32)take_node_block();
        }
        build_bone_list_maya((FlBone **)m->unk4, m->motionHandle);
    }
}

/* Sets up a model's bones by its model number (id, the number its file is listed under; the ranges are written in
   hex): body parts 0x2000-0x20FF (kind 0) and 0x2400-0x24FF (kind 1), room objects 0x2A00-0x2FFF, doors
   0x1800-0x1FFF, effects 0x2100-0x23FF, and any other model the plain way: its skeleton, and a second set of bone
   blocks when it has one and its unk81C is not 1 (what unk81C holds is not known yet). Runs whenever a model loads.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CCD50 GUESS (confidence: high)
void load_model_motion_by_id(s32 id, Slot1468 *m, void *motion) {
    if (id >= 0x2000 && id < 0x2100) {
        load_body_part_bone_ids(m, motion, 0);
        return;
    }
    if (id >= 0x2400 && id < 0x2500) {
        load_body_part_bone_ids(m, motion, 1);
        return;
    }
    if (id >= 0x2A00 && id < 0x3000) {
        load_object_model_skeletons(m, motion);
        return;
    }
    if (id >= 0x1800 && id < 0x2000) {
        load_door_skeleton_matrices(m, motion, D_00470BB0, D_00474DC0);
        return;
    }
    if (id >= 0x2100 && id < 0x2400) {
        load_effects_bone_matrices(m, motion);
        return;
    }
    load_model_skeleton(m, motion);
    if (m->unk4 != NULL && m->unk81C != 1) {
        load_model_skeleton_second_set(m);
    }
}

#ifdef VERSION_F2
#pragma push
/* match: built at a higher optimisation level (4), as the controller readers are; the normal level gives a
   different program. */
#pragma optimization_level 4
/* Reads the room objects' bones (one skeleton root, a tree of bones, each): the world and rest pose matrices (where
   each bone sits and faces, now and at rest) of the bones under each root, into the room object store (D_39B740, in
   the room work area). Runs when a room object's model loads (model numbers 0x2A00 to 0x2FFF); the room's moving
   parts then sit where the file puts them.
   Name: worked out from what it does.

   How the games differ: unlike File 1's copy (below), File 2's keeps neither the number of roots nor their ids.

   Games: File 2 only.
   Versions: Japanese. */
void load_object_model_skeletons(Slot1468 *m, void *motion) {
    u16 first[97];
    u32 hdr[4];
    f32 ident[4][4];
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;
    s32 nroots;

    m->nblocks = plAHIGetModelNum(motion);
    nroots = plAHIGetTreeNum(motion);
    /* Where each root's bones start in the model. */
    for (r = 0; r < nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(gOptions.workMemory + 0x200000);
    flmatInit((f32 *)ident);
    /* Each root: read its skeleton, work out its matrices, keep its bones' (not the root's), then free it. */
    for (r = 0; r < nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
        flCalcTransSI(buf, (f32 *)ident);
        D_39B740.count[r] = 0;
        b = buf;
        for (k = first[r]; k < first[r + 1]; k++, b++) {
            if (k != first[r]) {
                D_39B740.world[r][D_39B740.count[r]] = *(Mat44 *)b->world;
                D_39B740.pose[r][D_39B740.count[r]] = *(Mat44 *)b->pose;
                D_39B740.count[r]++;
            }
        }
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}
#pragma pop
#else
/* Reads the room objects' bones (one skeleton root, a tree of bones, each): for each, its root bone's id and the world
   and rest pose matrices (where each bone sits and faces, now and at rest) of the bones under it, into the room
   object store (D_0039A3D0, in the room work area). Runs when a room object's model loads (model numbers 0x2A00 to
   0x2FFF); the room's moving parts then sit where the file puts them.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_object_model_skeletons(Slot1468 *m, void *motion) {
    u16 first[97];
    u32 hdr[4];
    f32 ident[4][4];
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;

    m->nblocks = plAHIGetModelNum(motion);
    D_0039A3D0.nroots = plAHIGetTreeNum(motion);
    /* Where each root's bones start in the model. */
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(gOptions.workMemory + 0x200000);
    flmatInit((f32 *)ident);
    /* Each root: read its skeleton, work out its matrices, keep its id and its bones', then free it. */
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
        flCalcTransSI(buf, (f32 *)ident);
        D_0039A3D0.count[r] = 0;
        b = buf;
        for (k = first[r]; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                D_0039A3D0.rootId[r] = b->layer;
            } else {
                D_0039A3D0.world[r][D_0039A3D0.count[r]] = *(Mat44 *)b->world;
                D_0039A3D0.pose[r][D_0039A3D0.count[r]] = *(Mat44 *)b->pose;
                D_0039A3D0.count[r]++;
            }
        }
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}
#endif
#ifdef VERSION_F2_PAL
#define BONE_COUNT bp->count[r]
#define ROOT_START first[r]
#define ROOT_ID bp->rootId[r]
#define ROOT_END first[r + 1]
#else
#define BONE_COUNT (*boneCount)
#define ROOT_START (*rootStart)
#define ROOT_ID (*rootId)
#define ROOT_END (*(u16 *)((u8 *)&first[1] + (r << 1)))
#endif

/* Reads, for each body part of a character (one skeleton root, a tree of bones, each), its root bone's id and the list
   of bone ids (unk174, each bone's own number) it holds. Kind 0 (model numbers 0x2000 to 0x20FF) writes them to the
   body part store D_00389750, which the scenario set-up clears; kind 1 (0x2400 to 0x24FF) to the work memory, 3 MB
   (0x2FF000 bytes) in. Which body parts each kind is in the game is not known yet. Runs when such a model loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_body_part_bone_ids(Slot1468 *m, void *motion, s32 kind) {
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;
    u16 *rootStart;
    u16 *rootId;
    BodyParts *bp;
    u16 first[520];
    s16 *boneCount;
    u32 hdr[4];

    if (kind == 0) {
        bp = (BodyParts *)D_00389750;
    } else {
        bp = (BodyParts *)((u32)gOptionsWorkMemory[0] + MODEL_WORK);
    }
    m->nblocks = plAHIGetModelNum(motion);
    bp->nroots = plAHIGetTreeNum(motion);
    /* Where each part's bones start in the model. */
    for (r = 0; r < bp->nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(gOptions.workMemory + 0x200000);
    /* Each part: read its skeleton, keep its root's id and its other bones' ids, then free it. */
    for (r = 0; r < bp->nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
#ifndef VERSION_F2_PAL
        boneCount = &bp->count[r];
        rootStart = &first[r];
        rootId = &bp->rootId[r];
#endif
        BONE_COUNT = 0;
        /* Code note: the end of the part is read from first[1] plus a byte count, as the original program does. */
        for (k = ROOT_START, b = buf; k < ROOT_END; k++, b++) {
            if (k == ROOT_START) {
                ROOT_ID = b->layer;
            } else if (b->modelDataId >= 0) {
                bp->bones[r][BONE_COUNT] = b->modelDataId;
                BONE_COUNT++;
            }
        }
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}

#pragma push
#pragma optimization_level 4
#ifdef VERSION_F2_PAL
#define NEXT_BONE b
#define BONE_NO j
#else
#define NEXT_BONE c
#define BONE_NO k
#endif
/* Reads the room's door models (model numbers 0x1800 to 0x1FFF), one skeleton root (tree of bones) a door. For each
   door it keeps: its first bone's number less 2 for each door before it (why 2 is not known yet), a number taken from
   the scale of its first bone without an id, its place, and the matrices (where each bone sits and faces) of its
   bones with an id, into world and pose. Runs when a room's door model loads; the doors you open then sit and swing
   where the file puts them.

   @bug: the pose matrices get the world matrix again, not b->pose: both tables get the same values.
   Name: worked out from what it does.

   match: built at optimisation level 4, with the loop starts, the order of the set-up lines and the byte-count
   reads of first[] written as they are, so the program comes out the same as the original.

   Games: Both games.
   Versions: Japanese. */
void load_door_skeleton_matrices(Slot1468 *m, void *motion, Mat44 *world, Mat44 *pose) {
    u16 first[32];
    FlBone *buf;
    u32 hdr[4];
    f32 ident[4][4];
    u16 r;
    Mat44 *poseOut;
    u16 k;
    u16 j;
    FlBone *b;
#ifndef VERSION_F2_PAL
    FlBone *c;
#endif
    u16 *start;
    u8 *count;
    f32 *pos;
    Mat44 *worldOut;

    m->nblocks = plAHIGetModelNum(motion);
    D_00470090.nroots = plAHIGetTreeNum(motion);
#ifdef VERSION_F2_PAL
    for (r = 0; r < D_00470090.nroots; r++) {
        first[r] = plAHIGetTreeRootModel(motion, r);
        D_00470090.firstBone[r] = first[r] - r * 2;
    }
    first[r] = m->nblocks;
#else
    /* Where each door's bones start in the model. */
    for (k = 0; k < D_00470090.nroots; k++) {
        first[k] = plAHIGetTreeRootModel(motion, k);
        D_00470090.firstBone[k] = first[k] - k * 2;
    }
    first[k] = m->nblocks;
#endif
    buf = (FlBone *)(gOptions.workMemory + 0x200000);
    flmatInit((f32 *)ident);
    worldOut = world;
    poseOut = pose;
    /* Each door: read its skeleton. */
    for (r = 0; r < D_00470090.nroots; r++) {
        create_init_motion_set(hdr, buf, motion, r);
        m->motionHandle = flCreateInitMotionSetHandle(hdr);
        add_memory_handle_in_use(m->motionHandle);
        build_bone_run_maya(buf, m->motionHandle);
        /* The first bone without an id gives the door's number (its scale). */
        for (NEXT_BONE = buf + 1, j = first[r] + 1; j < ROOT_END; j++, NEXT_BONE++) {
            if (NEXT_BONE->modelDataId < 0) {
                D_00470090.scale[r] = (u32)NEXT_BONE->bind[0][0];
                break;
            }
        }
        /* Work out the matrices; keep the door's place and its bones' matrices; then free it. */
        flCalcTransSI(buf, (f32 *)ident);
#ifdef VERSION_F2_PAL
        D_00470090.count[r] = 0;
#else
        count = &D_00470090.count[r];
        *count = 0;
#endif
        b = buf;
        start = &first[r];
#ifndef VERSION_F2_PAL
        pos = (f32 *)D_00470090.pos[r];
#endif
        for (BONE_NO = first[r]; BONE_NO < ROOT_END; BONE_NO++, b++) {
            if (BONE_NO == *start) {
#ifdef VERSION_F2_PAL
                flmatGetTrans((f32 *)D_00470090.pos[r], b);
#else
                flmatGetTrans(pos, b);
#endif
            }
            if (b->modelDataId >= 0) {
                worldOut[b->modelDataId] = *(Mat44 *)b->world;
                /* @bug: the world matrix again, not b->pose: both outputs get the same 64 bytes */
                poseOut[b->modelDataId] = *(Mat44 *)b->world;
#ifdef VERSION_F2_PAL
                D_00470090.count[r]++;
#else
                (*count)++;
#endif
            }
        }
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
}
#pragma pop

/* Reads an effects model (model numbers 0x2100 to 0x23FF): the world matrices (where each bone sits and faces) of the
   bones with an id in its first tree of bones (root 0), into the work memory gOptions.unk68 points at. Runs when an
   effects model loads.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D2170 GUESS (confidence: high)
void load_effects_bone_matrices(Slot1468 *m, void *motion) {
    u32 hdr[4];
    f32 ident[4][4];
    s32 i;
    s32 n;
    FlBone *b;
    Mat44 *out;

    out = (Mat44 *)gOptions.unk68;
    n = plAHIGetModelNum(motion);
    b = (FlBone *)(gOptions.workMemory + 0x200000);

    flmatInit((f32 *)ident);
    create_init_motion_set(hdr, b, motion, 0);
    m->motionHandle = flCreateInitMotionSetHandle(hdr);
    add_memory_handle_in_use(m->motionHandle);
    build_bone_run_maya(b, m->motionHandle);
    flCalcTransSI(b, (f32 *)ident);
    for (i = 0; i < n; i++, b++) {
        if (b->modelDataId >= 0) {
            out[b->modelDataId] = *(Mat44 *)b->world;
        }
    }
    flReleaseInitMotionSetHandle(m->motionHandle);
    remove_memory_handle_in_use(m->motionHandle);
    m->motionHandle = 0;
}

/* Reads a motion file's groups (up to 8) into a motion set. Each group has its own run of slots, stride slots long:
   the first group's motions go from slot base, the next group's from base + stride, and so on, one slot a motion.
   Each motion becomes a handle the first time (an old handle in its slot is freed first). Runs when an enemy's
   motions, an event scene's motions or File 2's model viewer's motions load.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D0510 GUESS (confidence: medium)
void decode_motion_groups_8(u8 *file, MotionSet *set, s32 stride, MotionGroup *g, s32 size, s32 base) {
    MotionTmp tmp;
    s32 *offs;
    u8 *end;
    u16 h;
    u8 *work;
    u32 count;
    s32 row;
    u16 *slot;
    s32 *m;
    u16 k;
    u16 i;
    u32 old; /* Code note: kept wider than the slot and cast at the call, as the original masks it there */

    end = (u8 *)(g->offs + (u32)file);
    work = (u8 *)(((u32)gOptionsWorkMemory[0] + size + 0x3F) & ~0x3F);
    /* Each group, until the groups end; empty groups are skipped. */
    for (k = 0; k < 8; k++, g++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        offs = (s32 *)(g->offs + (u32)file);
        row = k * stride;
        for (i = 0; i < count; i++) {
            if (offs[i] == -1) {
                continue;
            }
            m = (s32 *)(file + offs[i]);
            /* Loaded before: reuse its handle. Else make it, freeing the slot's old one. */
            if (m[0] == -1) {
                set->anims[i + row + base] = m[1];
            } else {
                convert_raw_curve_set(&tmp, work, m);
                h = flCreateMotionSetHandle(&tmp);
                slot = &set->anims[i + row + base];
                old = *slot;
                if (old != 0) {
                    flReleaseMotionSetHandle((u16)old);
                }
                *slot = h;
                m[0] = -1;
                m[1] = h;
            }
        }
    }
}

/* Reads a motion file with 8 groups into a motion set: the file starts with the motion count and the row length (per),
   then the groups from byte 8. It also marks the set not loaded (loaded = 0). Runs when an enemy's motions, an event
   scene's motions or File 2's model viewer's motions load.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D09E0 GUESS (confidence: high)
void decode_motion_file_8_groups(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base) {
    u8 per = file[2];
    u8 count = file[0];

    set->count = count;
    set->per = per;
    set->loaded = 0;
    decode_motion_groups_8((u8 *)file, set, stride, (MotionGroup *)(file + 4), size, base);
}

/* Loads the three motion files of an event scene's characters into three motion sets (D_0048D990, D_0048CD00 and the
   player's own set, D_004B9AF0); a file that is not there is skipped. Each file name holds two numbers: room (its
   caller passes the scenario number) and a (the scene's first number, gMsgWork.a). Runs when a message scene (a story
   scene played with the game's own models) loads; you then see the characters act it out. It first marks the player
   motions not loaded, because the third file overwrites them, so they load again after the scene.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_demo_motions(s32 room, s32 a) {
    char name[128];
    u8 *buf;
    s32 n;
    char *path;

    gGame.playerMotionsLoaded = 0;
    buf = gOptionsWorkMemory[0];
    sprintf(name, D_00238400, room, a);
    path = name;
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, &D_0048D990, n, 0xC8, 0);
    }
    sprintf(name, D_00238430, room, a);
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, &D_0048CD00, n, 0xC8, 0);
    }
    sprintf(name, D_00238460, room, a);
    n = gfx_decode_image_dispatch(path, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, &D_004B9AF0, n, 0xC8, 0);
    }
}

/* Does nothing (a place left for loading enemy pictures). Called when an enemy is made (Enemy_Alloc) and when a room's
   enemies are saved as the players leave (Enemy_SaveRoomToSets).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_TexLoadHook(void) {
}

/* Does nothing (a place left for loading other characters' models). Called when an NPC's model slot loads
   (Npc_LoadModelSlot).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npc_ModelLoadHook(void) {
}

/* Loads the motion file of an event scene's background (its moving scenery) into the background motion set
   (D_48C070), when the file is there. Its file name holds two numbers: a (its caller passes the scenario number) and
   b (the scene's first number, gMsgWork.a). Runs when a message scene loads.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void load_demo_bg_motion(s32 a, s32 b) {
    char name[128];
    u8 *buf = (u8 *)gOptionsWorkMemory[0];
    s32 n;

    sprintf(name, D_00238490, a, b);
    n = gfx_decode_image_dispatch(name, buf, 1, 0);
    if (n > 0) {
        decode_motion_file_8_groups((u16 *)buf, (MotionSet *)D_48C070, n, 0xC8, 0);
    }
}

#ifdef VERSION_F2
extern Material gMaterials[];

/* Reads a model's picture sets from data (a count, then from byte 16 one 8-byte record a set: id, part, number of
   materials, where its colours are) and makes a copy of each listed material with the set's two colours. A material is
   how a part of the model is drawn (its picture and colours). The material copied is one the room object store
   (D_39B740) already lists: its parts table (152 bytes a part) gives the material's number. Runs when File 2 loads
   an object model with pictures or the file list screen's model;
 you see the model in its set's colours.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void load_model_picture_sets(u8 *data) {
    Slot1468 *slot;
    u8 *rec;
    s32 i;
    s32 j;
    f32 *col;
    Material *m;

    D_39B740.nsets = *(u32 *)data;
    rec = data + 0x10;
    slot = (Slot1468 *)&D_39B740;
    for (i = 0; i < D_39B740.nsets; rec += 8, i++) {
        D_39B740.sets[i].id = *(s16 *)rec;
        D_39B740.sets[i].mat = rec[2];
        D_39B740.sets[i].n = rec[3];
        if (D_39B740.sets[i].n != 0) {
            /* Code note: the colours' address as a (u32) sum, as its neighbours in nbd_loading.c add offsets */
            col = (f32 *)((u32)data + *(s32 *)(rec + 4));
            for (j = 0; j < D_39B740.sets[i].n; j++, col += 8) {
                D_39B740.mats[i][j] = take_material_slot();
                m = &gMaterials[D_39B740.mats[i][j]];
                *m = gMaterials[slot->ids[*(s32 *)(slot->buf
                        + D_39B740.sets[i].mat * 0x98 + j * 4 + 8)]];
#ifdef VERSION_F2_PAL
                m->col1[0] = *col++;
                m->col1[1] = *col++;
                m->col1[2] = *col++;
                m->col1[3] = *col++;
                m->col2[0] = *col++;
                m->col2[1] = *col++;
                m->col2[2] = *col++;
                m->col2[3] = *col++;
#else
                m->col1[0] = col[0];
                m->col1[1] = col[1];
                m->col1[2] = col[2];
                m->col1[3] = col[3];
                m->col2[0] = col[4];
                m->col2[1] = col[5];
                m->col2[2] = col[6];
                m->col2[3] = col[7];
#endif
            }
        }
    }
}
#endif
