/* BOTH GAMES | engine > starting up > gamedata.c */
/* The game's shared stores of models, cleared for each game, and freeing models. A model is drawn as parts; each part
   is a "packet group" (a clay handle: the drawing commands the graphics chip runs) with its materials (colours and
   texture). The stores: 1,152 blocks of 0x190 bytes lent out for models' bones ("node blocks"), 600 materials, the
   lists of packet groups (700) and motion handles (64) in use, and the motion sets (each character's motions). Also
   loading a model's materials and parts, and the clear-up when a game ends (clr_shell_work, return_to_front_end).
   Games: Both games.
   Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_341B20 MessageScreen_Start
#endif
#include "common.h"
#include "capcom/render_state.h"
#include "game.h"
#include "options.h"
#include "model.h"
#include "motion.h"
#include "ver.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "engine_decls.h"
#include "engine_files_and_disc_decls.h"
#include "engine_memory_decls.h"
#include "engine_models_and_animation_decls.h"
#include "engine_movies_decls.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_text_decls.h"
#include "online_lobby_menus_decls.h"
#include "shared_decls.h"
#include "capcom/model_2.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "engine_starting_up_types.h"
#include "world_state.h"

void release_char_motion_record(MotionSet *set);
void release_motion_family0(void);
void release_motion_families_one_and_two(void);

extern u16 D_48B9B8[], D_48B9BA[], D_48B9BC[], D_48B9BE[];

/* In the movie picture state (gMovieWork + 0x84, ipu.c).
   match: volatile makes both reads load from memory. */
extern volatile s32 D_00320A34[];
extern s32 gPacketGroupsInUse[0x2BC];   /* packet groups in use (-1: free) */
extern s32 gMemoryHandlesInUse[0x40];    /* memory handles in use (-1: free) */

extern MotionSet D_004BBA40;
extern MotionSet gCharacterMotionSets[8];     /* per character */
extern MotionSet gMotionStores[10];
extern u8 D_0048C030[VER(0x3E, 0x42)];


extern RosterMotions D_0048FDB0[6];
extern RosterMotions2 D_0048E620[6];

void release_all_motion_handles(u16 *anims);
void release_500_motion_tokens(u16 *anims);
extern u8 *D_360104[];
#ifdef VERSION_F2   /* File 2's names for these */
#define D_48C070 D_0048C070
#define D_48CD00 D_0048CD00
#define D_48D990 D_0048D990
#endif
extern RosterMotions D_48D990, D_48CD00, D_48C070;

/* 0x480 blocks of 0x190 bytes, handed out from a stack of pointers. */
extern u8 gNodeBlocks[0x480][0x190];

extern u8 *gFreeNodeBlockStack[0x480];   /* the stack (it grows down from its end) */
extern u8 **gFreeNodeBlockTop;         /* top */
extern s16 gFreeNodeBlockCount;          /* free */

extern Material gMaterials[0x258];
extern u8 gMaterialInUse[0x258];    /* which of them are in use */
void TexCache_FreeAll(void);
void release_cached_models(void);
void release_all_motion_cache_tokens(void);
void release_global_character_additional_and_scene_motion_stores_candidate(void);
void flSndAllStop(void);
void stop_three_stream_channels(void);
void Effect_ReleaseMovie(void);
void start_session_options(void);
extern s16 D_0048B9BC[];
extern s16 D_0048B9BE[];
extern u8 gRoomEnemyKinds[VER(0x400, 0x600)];
void clear_model_part_arena(void);
extern MotionRange D_00216910[];
void func_341B20(void);
void stop_pad0_vibration(void);
void clear_resident_callback_slots(void);
void func_001B69B0(void);
void reset_front_end_graphics(void);
void start_front_end_task(void);
extern s16 D_0023BB94, D_0023BB98;
s32 find_asset_handle_at_offset(s32 n);
s32 rescache_lookup_by_index_array(s16 *tex, s32 n);
extern u32 D_00218E30[];        /* packet layouts, by mode */
s32 plAMOGetMaterialList(void *p, u32 n, s32 *out);
s32 plAMOCreateClayFromImage(void *out, void *p, u32 n);
s32 flCreateClayHandle();
void add_packet_group_in_use(s32 group);
void write_part_render_commands(u32 *b, ModelPart *part);
s32 flGetFrame(u32 *mark);
extern s32 D_0023A0D0[2];
extern s32 D_0023A0D8[2];
extern s32 D_0023A0E0[2];
extern s32 D_0023A0E8[2];
extern s32 D_0023A0F0[2];
extern u32 D_00218EC0[];
extern u32 D_00218EF0[];
extern u32 D_00218F10[];

/* The model part at a byte offset into the model's parts.
   match: the loops that use it keep the offset in a local; indexing the parts multiplies at every use. */
#define PART_AT(m, off) ((ModelPart *)((m)->buf + (off)))

/* Marks all 700 entries of the list of packet groups in use as free (-1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_packet_groups_in_use(void) {
    s32 *p = gPacketGroupsInUse;
    s32 i;

    for (i = 0; i < 700; i++) {
        *p++ = -1;
    }
}

/* Marks all 64 entries of the list of motion handles in use as free (-1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_memory_handles_in_use(void) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++) {
        *p++ = -1;
    }
}

/* Clears one of the six enemy motion stores (0x640 motions each).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_640_motion_store(void *p) {
    memset(p, 0, sizeof(RosterMotions));
}

/* Clears one motion set.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_motion_set(void *p) {
    memset(p, 0, sizeof(MotionSet));
}

/* Clears one of the six enemy extra motion stores (500 motions each).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_500_motion_store(void *p) {
    memset(p, 0, sizeof(RosterMotions2));
}

/* Clears every character, player, shared and enemy motion store, and marks every enemy type as having no motion bank
   (0xFF). When the game runs it: as a game starts.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void zero_motion_stores_reset_id_map(void) {
    s32 i;

    clear_motion_set(&D_004BBA40);
    clear_motion_set(&D_004B9AF0);
    clear_motion_set(&D_004B7BA0);
    for (i = 0; i < 8; i++) {
        clear_motion_set(&gCharacterMotionSets[i]);
    }
    for (i = 0; i < 10; i++) {
        clear_motion_set(&gMotionStores[i]);
    }
    for (i = 0; i < 6; i++) {
        clear_640_motion_store(&D_0048FDB0[i]);
    }
    for (i = 0; i < 6; i++) {
        clear_500_motion_store(&D_0048E620[i]);
    }
    for (i = sizeof(D_0048C030) - 1; i >= 0; i--) {
        D_0048C030[i] = 0xFF;
    }
}

/* Clears the 1,152 node blocks (0x190 bytes each) and puts them all on the free stack. When the game runs it: as a game
   starts.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void NodeBlocks_Reset(void) {
    u8 *p;
    s16 i;

    memset(gNodeBlocks, 0, sizeof(gNodeBlocks));
    p = gNodeBlocks[0x47F];
    gFreeNodeBlockTop = &gFreeNodeBlockStack[0x480];
    for (i = 0; i < 1152; i++) {
        *--gFreeNodeBlockTop = p;
        p -= 0x190;
    }
    gFreeNodeBlockCount = 0x480;
}

/* Takes a free node block off the stack. Out: the block, or NULL when none is left.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *take_node_block(void) {
    u8 *p;

    if (gFreeNodeBlockCount == 0) {
        return NULL;
    }
    p = *gFreeNodeBlockTop;
    *gFreeNodeBlockTop = NULL;
    gFreeNodeBlockTop++;
    gFreeNodeBlockCount--;
    return p;
}

/* Clears the 600 materials and marks them all free.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Materials_Clear(void) {
    s16 i;

    for (i = 0; i < 600; i++) {
        memset(&gMaterials[i], 0, sizeof(Material));
        gMaterialInUse[i] = 0;
    }
}

/* Takes the first free material of the 600. Out: its number, or 0 when none is free.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A9D30 GUESS (confidence: high)
u16 take_material_slot(void) {
    u16 i;

    for (i = 0; i < 600; i++) {
        if (gMaterialInUse[i] == 0) {
            gMaterialInUse[i] = 1;
            return i;
        }
    }
    return 0;
}

/* Stops and resets the game's shared parts: sound, the streams, the movie effect, the textures, the options, the fades,
   the movie's video memory and the text queue. When the game runs it: as a game ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_scene_subsystems(void) {
    flSndAllStop();
    stop_three_stream_channels();
    Effect_ReleaseMovie();
    TexCache_FreeAll();
    start_session_options();
    LevelFade_Stop();
    Movie_FreeGsMemory();
    clear_text_queue_and_unregister();
    Fade_ResetAll();
}

/* Clears the game's work when leaving a game (Capcom's name: "clear shell work"). First the game programs' own (when
   GAME.BIN, overlay 2, or overlay 3 is loaded), then the textures, models and motions, then the shared parts
   (release_scene_subsystems).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 frees its motions with its own function (release_all_motion_resources) and has no
   overlay 3 clear-up.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 (the name)
void clr_shell_work(void) {
    if (is_overlay_loaded(2, 0)) {
        func_005BB110(2, -1);
        release_all_enemy_motion_slots();
    }
    TexCache_FreeAll();
    release_cached_models();
#ifdef VERSION_F2
    release_all_motion_resources();    /* File 2's own function here */
#else
    release_global_character_additional_and_scene_motion_stores_candidate();
#endif
    release_all_motion_cache_tokens();
    if (is_overlay_loaded(2, 0)) {
        func_005BA2B0();
    }
#ifndef VERSION_F2
    if (is_overlay_loaded(3, 0)) {
        func_00548CD0();
    }
#endif
    release_scene_subsystems();
}

/* Clears the running game's state (gGame) and the world state (gWorldState).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_two_scene_state_blocks(void) {
    memset(&gGame, 0, VER(sizeof(gGame), 0xD4));
    memset(&gWorldState, 0, sizeof(gWorldState));
}

/* Clears the options' byte unkD (0x3243CD).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void clear_session_byte_3243CD(void) {
    gOptions.unkD = 0;
}

/* Does nothing (left empty in the release; it took arguments).
   Games: Both games.
   Versions: Japanese. */
void func_001B69A0(void) {
}

/* Sets the options' byte unkD (0x3243CD) to 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_session_byte_3243CD(void) {
    gOptions.unkD = 1;
}

/* Does nothing (left empty in the release).
   Games: File 1 only.
   Versions: Japanese. */
void func_001CF590(void) {
}

/* Draws with the movie picture's texture from here on, and notes its handle in p[1].
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Movie_UseTexture(s16 *p) {
    p[1] = D_00320A34[0];
    flSetRenderState(RS_TEXTURE, D_00320A34[0]);
}

/* Forgets which enemy resources the room's slots hold: clears the counters and marks every room's enemy kinds empty
   (0xFF).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void clear_scene_resource_trackers(void) {
    D_0048B9BC[0] = 0;
    D_0048B9BE[0] = 0;
    memset(D_0048B9C0, 0, 4);
    memset(gRoomEnemyKinds, 0xFF, sizeof(gRoomEnemyKinds));
}

/* Clears the four resource counters and marks every room's enemy kinds empty (0xFF).
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2's table of room enemy kinds is 0x600 bytes (File 1: 0x400).

   Games: Both games.
   Versions: Japanese. */
void clear_resource_selectors_reset_ids(void) {
#ifdef VERSION_F2
    D_48B9BA[0] = 0;
    D_48B9BC[0] = 0;
    D_48B9BE[0] = 0;
    D_48B9B8[0] = 0;
    memset(gRoomEnemyKinds, 0xFF, 0x600);
#else
    D_48B9BC[0] = 0;
    D_48B9BE[0] = 0;
    D_48B9B8[0] = 0;
    D_48B9BA[0] = 0;
    memset(gRoomEnemyKinds, 0xFF, 0x400);
#endif
}


/* Frees every packet group in use, then clears the materials, the node blocks and the model parts' memory.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_cached_models(void) {
    s32 *p = gPacketGroupsInUse;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p != -1 && *p != 0) {
            flReleaseClayHandle(*p);
            *p = -1;
        }
    }
    Materials_Clear();
    NodeBlocks_Reset();
    clear_model_part_arena();
}

/* Frees every motion handle in use.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_all_motion_cache_tokens(void) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p != -1) {
            flReleaseInitMotionSetHandle(*p);
            *p = -1;
        }
    }
}

/* Notes a packet group as in use, in the first free entry of the list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A99C0 GUESS (confidence: high)
void add_packet_group_in_use(s32 group) {
    s32 *p = gPacketGroupsInUse;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p == -1) {
            *p = group;
            return;
        }
    }
}

/* Takes a packet group off the list of those in use.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void remove_packet_group_in_use(s32 group) {
    s32 *p = gPacketGroupsInUse;
    s32 i;

    for (i = 0; i < 700; i++, p++) {
        if (*p == group) {
            *p = -1;
        }
    }
}

/* Notes a motion handle as in use, in the first free entry of the list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A9A90 GUESS (confidence: high)
void add_memory_handle_in_use(s32 handle) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p == -1) {
            *p = handle;
            return;
        }
    }
}

/* Takes a motion handle off the list of those in use.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A9AE0 GUESS (confidence: high)
void remove_memory_handle_in_use(s32 handle) {
    s32 *p = gMemoryHandlesInUse;
    s32 i;

    for (i = 0; i < 64; i++, p++) {
        if (*p == handle) {
            *p = -1;
        }
    }
}

/* Says whether a node block is already on the free stack (so it must not be given back twice): 1 yes, 0 no.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static s32 is_block_free(u8 *block) {
    u8 **p = gFreeNodeBlockStack;
    s32 i;

    for (i = 0; i < 1152; i++, p++) {
        if (*p == block) {
            return 1;
        }
    }
    return 0;
}

/* Gives a node block back to the free stack and clears it, unless it is there already.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void return_node_block(u8 *block) {
    if (is_block_free(block) != 1) {
        gFreeNodeBlockCount++;
        *--gFreeNodeBlockTop = block;
        memset(block, 0, 0x190);
    }
}

/* Gives a model's node blocks back to the stack and clears the model's tables of them: the bone blocks, then the second
   table (unless it is shared, unk81C 1).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void recycle_model_node_arrays(Slot1468 *m) {
    u32 *p;
    s32 i;
    u32 *q;
    s32 k;

    for (i = 0, p = m->blocks; i < m->nblocks; i++, p++) {
        return_node_block((u8 *)*p);
        *p = 0;
    }
    m->blocks = NULL;
    q = m->unk4;
    if (q != NULL && m->unk81C != 1) {
        for (k = 0; k < m->nblocks; k++, q++) {
            if (*q != 0) {
                return_node_block((u8 *)*q);
            }
            *q = 0;
        }
    }
    m->unk4 = NULL;
    m->nblocks = 0;
}

/* Frees the materials a model owns.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void release_model_materials(Slot1468 *m) {
    s32 i;

    for (i = 0; i < m->nids; i++) {
        gMaterialInUse[m->ids[i]] = 0;
        memset(&gMaterials[m->ids[i]], 0, sizeof(Material));
        m->ids[i] = 0;
    }
    m->nids = 0;
}

/* Clears the parts memory that starts at buf (0x98 bytes a part) and frees its owner mark, when buf is one of the 100
   spans the pool lent out.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_model_part_span(u8 *buf) {
    GameWork *w = &gModelPartPool;
    s32 i;

    for (i = 0; i < 100; i++) {
        if (w->bufs[i] == buf) {
            break;
        }
    }
    if (i != 100) {
        if (w->counts[i] != 0) {
            memset(w->bufs[i], 0, w->counts[i] * 0x98);
            w->owner[i] = 0;
        }
    }
}

/* Clears the game's work as clr_shell_work does, but keeps the options (it does not start them again).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void release_scene_caches_variant(void) {
    if (is_overlay_loaded(2, 0)) {
        func_005BB110(2, -1);
        release_all_enemy_motion_slots();
    }
    TexCache_FreeAll();
    release_cached_models();
    release_global_character_additional_and_scene_motion_stores_candidate();
    release_all_motion_cache_tokens();
    if (is_overlay_loaded(2, 0)) {
        func_005BA2B0();
    }
    if (is_overlay_loaded(3, 0)) {
        func_00548CD0();
    }
    flSndAllStop();
    stop_three_stream_channels();
    Effect_ReleaseMovie();
    TexCache_FreeAll();
    LevelFade_Stop();
    Movie_FreeGsMemory();
    clear_text_queue_and_unregister();
    Fade_ResetAll();
}

/* Ends a game and goes back to the title's front end. When the game runs it: as the player leaves a game. It stops the
   sound and vibration, runs three frames to let things finish, clears the game's work and the shared parts, then starts
   the front end.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void return_to_front_end(void) {
    /* Stop the sound and the pad's vibration; let three frames run. */
    D_0023BB94 = 0;
    func_341B20();
    stop_three_stream_channels();
    flSndAllStop();
    Frame_RunSystemFrames(3);
    stop_pad0_vibration();
    clear_resident_callback_slots();
    /* Clear the game's work (GAME.BIN while in a game, or overlay 3). */
    if (is_overlay_loaded(2, 0)) {
        if (gOptions.inGame != 0 || D_0023BB98 == 1) {
            clear_two_scene_state_blocks();
            clr_shell_work();
        }
    }
    if (is_overlay_loaded(3, 0)) {
        clr_shell_work();
    }
    /* The shared parts, then start the front end. */
    release_scene_subsystems();
    D_0023BB98 = 0;
    empty_room_archive_hook();
    func_001B69B0();
    reset_front_end_graphics();
    start_front_end_task();
}

/* Frees all of a model: its packet groups, materials, node blocks, motion handle and parts memory.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void destroy_model_nodes_and_parts(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        g = PART_AT(m, off)->group;
        if (g != -1 && g != 0) {
            flReleaseClayHandle(g);
            remove_packet_group_in_use(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_materials(m);
    recycle_model_node_arrays(m);
    if (m->motionHandle != 0) {
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* Frees a model's packet groups, materials and motion handle; keeps its parts memory and node blocks.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_model_parts_and_motion(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        g = PART_AT(m, off)->group;
        if (g != -1 && g != 0) {
            flReleaseClayHandle(g);
            remove_packet_group_in_use(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_materials(m);
    if (m->motionHandle != 0) {
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
    m->nparts = 0;
}

/* Frees a model's parts, motion handle and parts memory. Its packet groups are freed only when no model the scenario
   holds shares them. Out: 1 when one does share them (or there are no parts), else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 release_model_storage_by_status(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;

    if (m->buf == NULL) {
        return 1;
    }
    shared = scenario_model_shares_part_group(m) == 1;
    for (i = 0; i < m->nparts; i++) {
        g = ((ModelPart *)m->buf)[i].group;
        if (g != -1 && g != 0) {
            if (!shared) {
                flReleaseClayHandle(g);
                remove_packet_group_in_use(((ModelPart *)m->buf)[i].group);
            }
            ((ModelPart *)m->buf)[i].group = 0;
        }
    }
    if (m->motionHandle != 0) {
        flReleaseInitMotionSetHandle(m->motionHandle);
        remove_memory_handle_in_use(m->motionHandle);
        m->motionHandle = 0;
    }
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
    return shared;
}

/* Frees a model's parts and node blocks, and its materials unless a scenario model shares its packet groups.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_model_and_node_ownership(Slot1468 *m) {
    if (release_model_storage_by_status(m) != 1) {
        release_model_materials(m);
    }
    recycle_model_node_arrays(m);
}

/* The same as release_model_and_node_ownership, asking the second copy of the test
   (scenario_model_shares_part_group_twin).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_model_alt_status_gate(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 shared;

    if (m->buf == NULL) {
        shared = 1;
    } else {
        if (scenario_model_shares_part_group_twin(m) == 1) {
            shared = 1;
        } else {
            shared = 0;
        }
        for (i = 0; i < m->nparts; i++) {
            g = ((ModelPart *)m->buf)[i].group;
            if (g != -1 && g != 0) {
                if (!shared) {
                    flReleaseClayHandle(g);
                    remove_packet_group_in_use(((ModelPart *)m->buf)[i].group);
                }
                ((ModelPart *)m->buf)[i].group = 0;
            }
        }
        if (m->motionHandle != 0) {
            flReleaseInitMotionSetHandle(m->motionHandle);
            remove_memory_handle_in_use(m->motionHandle);
            m->motionHandle = 0;
        }
        clear_model_part_span(m->buf);
        m->buf = NULL;
        m->nparts = 0;
    }
    if (shared != 1) {
        release_model_materials(m);
    }
    recycle_model_node_arrays(m);
}

/* Frees a model's packet groups, materials and parts memory; keeps its motion handle and node blocks.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_model_parts_keep_motion(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        g = PART_AT(m, off)->group;
        if (g != -1 && g != 0) {
            flReleaseClayHandle(g);
            remove_packet_group_in_use(PART_AT(m, off)->group);
            PART_AT(m, off)->group = 0;
        }
    }
    release_model_materials(m);
    clear_model_part_span(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* Frees the model of what a character holds, when it holds something, and marks it empty.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_active_model_record(s8 *held) {
    if (*held != 0) {
        release_model_parts_keep_motion((Slot1468 *)(held + 4));
    }
    *held = 0;
}


/* Frees the motions first to first + n - 1 of a motion list and clears them.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_motion_token_halfword_range(u16 *anims, s32 first, s32 n) {
    s32 end = first + n;

    for (; first < end; first++) {
        if (anims[first] != 0) {
            flReleaseMotionSetHandle(anims[first]);
            anims[first] = 0;
        }
    }
}

#ifdef VERSION_F2
/* Lets go of a motion set: frees its 2000 motions and clears its table and counts.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 also clears its two used counts.

   Games: File 2 only.
   Versions: Japanese. */
void release_char_motion_record(MotionSet *set) {
    release_motion_token_halfword_range(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->usedBack = 0;
    set->count = set->per = set->usedFront = 0;
}
#else
/* Lets go of a motion set: frees its 2000 motions and clears its table and counts.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 also clears its two used counts.

   Games: File 1 only.
   Versions: Japanese. */
void release_char_motion_record(MotionSet *set) {
    release_motion_token_halfword_range(set->anims, 0, 2000);
    memset(set->index, 0, sizeof(set->index));
    set->per = 0;
    set->count = 0;
}
#endif

/* Frees a 500-motion list.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_500_motion_tokens(u16 *anims) {
    release_motion_token_halfword_range(anims, 0, 0x1F4);
}

#ifdef VERSION_F2
/* Lets go of the three shared motion sets (D_004BBA40, the player's D_004B9AF0, the shared D_004B7BA0) and the eight
   characters', and marks the player's motions not loaded.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CharMotions_ReleaseAll(void) {
    s32 i;

    release_char_motion_record(&D_004BBA40);
    release_char_motion_record(&D_004B9AF0);
    release_char_motion_record(&D_004B7BA0);
    for (i = 0; i < 8; i++) {
        release_char_motion_record(&gCharacterMotionSets[i]);
    }
    gGame.playerMotionsLoaded = 0;
}
#else
/* Lets go of the three shared motion sets (D_004BBA40, the player's D_004B9AF0, the shared D_004B7BA0) and marks the
   player's motions not loaded.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void release_global_motion_stores(void) {
    release_char_motion_record(&D_004BBA40);
    release_char_motion_record(&D_004B9AF0);
    release_char_motion_record(&D_004B7BA0);
    gGame.playerMotionsLoaded = 0;
}
#endif

#ifdef VERSION_F2
/* Lets go of character i's motion set.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CharMotionSet_Release(s32 i) {
    release_char_motion_record(&gCharacterMotionSets[i]);
}
#else
/* Lets go of the eight characters' motion sets.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void release_char_motion_stores(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        release_char_motion_record(&gCharacterMotionSets[i]);
    }
}
#endif

/* Lets go of the ten extra motion sets.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_extra_motion_stores(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        release_char_motion_record(&gMotionStores[i]);
    }
}

/* Lets go of the six enemy motion banks. A bank whose motions no motion slot holds is freed; else it is only cleared
   (the slot still owns them). The extra motion banks are freed, and every enemy type is marked as having no bank.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_motion_store_pairs(void) {
    RosterMotions2 *set2;
    s32 i;
    s32 j;
    RosterMotions *set;

    for (i = 0; i < 6; i++) {
        /* Does any motion slot hold one of the bank's motions? */
        for (j = 0, set = &D_0048FDB0[i]; j < 1600; j++) {
            if (enemy_motion_is_cached(set->anims[j]) == 1) {
                break;
            }
        }
        /* No: free them; yes: only clear the bank. */
        if (j == 0x640) {
            release_all_motion_handles(set->anims);
        } else {
            memset(set->anims, 0, sizeof(set->anims));
        }
        set->unk0 = 0;
        set->unk1 = 0;
        /* The extra motions. */
        set2 = &D_0048E620[i];
        release_500_motion_tokens(set2->anims);
        set2->unk0 = 0;
        set2->unk1 = 0;
    }
    for (i = sizeof(D_0048C030) - 1; i >= 0; i--) {
        D_0048C030[i] = 0xFF;
    }
}

/* While a message plays (msgPlaying): frees the motion of each of the 16 scene characters (0x11A0 bytes each) and the
   three scene motion tables.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_scene_motion_resources(void) {
    s32 i;
    u8 *c;

    if (gGame.msgPlaying != 0) {
        c = D_360104[0];
        if (c != NULL) {
            for (i = 0; i < 16; i++, c += 0x11A0) {
                s32 h = *(u16 *)(c + 0x1170);

                if (h != 0) {
                    flReleaseMotionSetHandle((u16)h);
                }
            }
        }
        release_all_motion_handles(D_48D990.anims);
        D_48D990.unk0 = 0;
        D_48D990.unk1 = 0;
        release_all_motion_handles(D_48CD00.anims);
        D_48CD00.unk0 = 0;
        D_48CD00.unk1 = 0;
        release_all_motion_handles(D_48C070.anims);
        D_48C070.unk0 = 0;
        D_48C070.unk1 = 0;
    }
}

/* Frees a 0x640-motion list.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001AA580 GUESS (confidence: high)
void release_all_motion_handles(u16 *anims) {
    release_motion_token_halfword_range(anims, 0, 0x640);
}

#ifdef VERSION_F2
/* Frees one part of a motion set. Mode 1: the motions at the end (usedBack) go, and only the index entries marked
   0x8000 stay; any other mode: the motions from 5 (usedFront of them) go, and the marked entries are cleared.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MotionSet_FreePart(MotionSet *set, u8 mode) {
    u32 i;

    if (mode != 1) {
        for (i = 0; i < 2000; i++) {
            if (set->index[i] & 0x8000) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range(set->anims, 5, set->usedFront);
    } else {
        for (i = 0; i < 2000; i++) {
            if (!(set->index[i] & 0x8000)) {
                set->index[i] = 0;
            }
        }
        release_motion_token_halfword_range(set->anims, 2000 - set->usedBack, set->usedBack);
    }
}
#else
/* Frees the motions and clears the index entries that motion family mode uses in a motion set (by D_00216910's ranges).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void release_char_motion_subranges(MotionSet *set, u8 mode) {
    memset(&set->index[D_00216910[mode].index], 0, D_00216910[mode].nindex * 2);
    release_motion_token_halfword_range(set->anims, D_00216910[mode].anim, D_00216910[mode].nanim);
}
#endif

#ifdef VERSION_F2
/* Frees one motion family in the player's and the shared motion set.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 1 also frees it in the eight characters' sets (and family 0 with family 1).

   Games: File 2 only.
   Versions: Japanese. */
void release_motion_resource_family(u8 mode) {
    MotionSet_FreePart(&D_004B9AF0, mode);
    MotionSet_FreePart(&D_004B7BA0, mode);
}
#else
/* Frees one motion family in the player's, the shared and the eight characters' motion sets; with family 1, also family
   0 in the characters' sets.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 frees it in the player's and the shared set only.

   Games: File 1 only.
   Versions: Japanese. */
void release_motion_resource_family(u8 mode) {
    MotionSet *set;
    s32 i;

    release_char_motion_subranges(&D_004B9AF0, mode);
    release_char_motion_subranges(&D_004B7BA0, mode);
    for (i = 0; i < 8; i++) {
        set = &gCharacterMotionSets[i];
        release_char_motion_subranges(set, mode);
        if (mode == 1) {
            release_char_motion_subranges(set, 0);
        }
    }
}
#endif

/* Frees motion family 0 and marks the player's motions not loaded.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void release_motion_family0(void) {
    release_motion_resource_family(0);
    gGame.playerMotionsLoaded = 0;
}

#ifdef VERSION_F2
/* Frees motion family 1.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 1 also frees family 2; File 2 has none.

   Games: File 2 only.
   Versions: Japanese. */
void release_motion_families_one_and_two(void) {
    release_motion_resource_family(1);
}
#else
/* Frees motion families 1 and 2.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 has no family 2.

   Games: File 1 only.
   Versions: Japanese. */
void release_motion_families_one_and_two(void) {
    release_motion_resource_family(1);
    release_motion_resource_family(2);
}
#endif

#ifdef VERSION_F2
/* Frees every motion family, clears the player's and the shared sets' counts, and lets go of the eight characters'
   sets.
   Name: worked out from what it does (first given by a fan's label list).

   match: one chain across both sets gives the original's store order and widths.

   Games: File 2 only.
   Versions: Japanese. */
void release_all_char_motion_families(void) {
    u32 i;

    release_motion_family0();
    release_motion_families_one_and_two();
    /* match: one chain across both sets gives the original's store order and widths */
    D_004B7BA0.usedBack = 0;
    D_004B9AF0.count = D_004B9AF0.per = D_004B9AF0.usedFront =
        D_004B9AF0.usedBack = D_004B7BA0.count = D_004B7BA0.per =
        D_004B7BA0.usedFront = 0;
    for (i = 0; i < 8; i++) {
        CharMotionSet_Release(i);
    }
}
#else
/* Frees every motion family and clears the counts of the player's, the shared and the eight characters' sets.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void release_all_char_motion_families(void) {
    u32 i;

    release_motion_family0();
    release_motion_families_one_and_two();
    D_004B7BA0.per = 0;
    D_004B7BA0.count = 0;
    D_004B9AF0.per = 0;
    D_004B9AF0.count = 0;
    for (i = 0; i < 8; i++) {
        gCharacterMotionSets[i].count = 0;
        gCharacterMotionSets[i].per = 0;
    }
}
#endif

/* Sets up a model's materials from its file: each gets a free material, its three colours and shine. Its texture comes
   from the model's own texture list (tex), else by number from the asset key base; a texture not found uses texture
   0xFF0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D1740 GUESS (confidence: high)
void load_model_materials(Slot1468 *m, void *model, s16 *tex) {
    FileMaterial *fm;
    Material *mt;
    u16 *id;
    s32 i;

    /* For each material in the file: take a free one. */
    m->nids = plAMOGetMaterialNum(model);
    for (i = 0; i < m->nids; i++) {
        fm = plAMOGetMaterialData(model, i);
        id = &m->ids[i];
        *id = take_material_slot();
        mt = &gMaterials[*id];
        /* A textured material: find its texture, then copy the colours. */
        if (fm->textured != 0) {
            s32 n = *(s32 *)plAMOGetTextureData(model, fm->tex);

            if (tex == NULL) {
                mt->tex = find_asset_handle_at_offset(n);
                if (mt->tex == 0) {
                    mt->tex = rescache_lookup_current(0xFF0);
                }
            } else {
                /* Untextured: the colours only. */
                mt->tex = rescache_lookup_by_index_array(tex, n);
            }
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
        } else {
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
            mt->tex = 0;
        }
    }
}

/* Sets up a model's parts from its file: each part's materials, its drawing settings and its packet group (the drawing
   commands built from its mesh). In: mode, the packet layout (D_00218E30).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001D1960 GUESS (confidence: high)
void load_model_parts(Slot1468 *m, void *model, u8 mode) {
    u32 mark[2];
    u8 mesh[40];
    u32 light[20];
    s32 i;
    s32 j;
    u32 *layout;
    s32 off;

    m->nparts = plAMOGetModelNum(model);
    layout = &D_00218E30[mode];
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        /* The part's materials, set as drawing states 0x3A on. */
        PART_AT(m, off)->nmats = plAMOGetMaterialListNum(model, i);
        plAMOGetMaterialList(model, i, PART_AT(m, off)->mats);
        /* match: here the original adds the offset first */
        for (j = 0; j < ((ModelPart *)(off + (s32)m->buf))->nmats; j++) {
            flSetRenderState((j + 0x3A) & 0xFF,
                             (u32)&gMaterials[m->ids[((ModelPart *)(off + (s32)m->buf))->mats[j]]]);
        }
        /* The part's drawing settings, when it has them (lit). */
        if (plAMOGetModelAttribute(light, model, i) >= 0) {
            write_part_render_commands(light, PART_AT(m, off));
            PART_AT(m, off)->lit = 1;
        } else {
            PART_AT(m, off)->lit = 0;
        }
        /* Build the packet group from the mesh (in borrowed memory, given back after); -1 when there is none. */
        flGetFrame(mark);
        if (plAMOCreateClayFromImage(mesh, model, i) != 0) {
            PART_AT(m, off)->group = flCreateClayHandle(mesh, *layout);
            if (PART_AT(m, off)->group != 0) {
                add_packet_group_in_use(PART_AT(m, off)->group);
            }
        } else {
            PART_AT(m, off)->group = -1;
        }
        /* The part's bone list. */
        if (m->unk818 != NULL) {
            ModelFile_GetPartList((s16 *)(m->unk818 + i * 0x42), model, i);
        }
        flReleaseFrame(mark);
    }
}

/* Turns a part's drawing settings (0x48 bytes from the file, plAMOGetModelAttribute) into drawing states: material,
   shine, fog, lighting, fade, texture scroll, scissor, culling and shader, and keeps a few in the part.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void write_part_render_commands(u32 *b, ModelPart *part) {
    flSetRenderState(RS_MATERIAL_STATE, D_0023A0D0[b[1]]);
    if (D_0023A0D0[b[1]] == 2) {
        flSetRenderState(RS_SPECULAR, D_00218EF0[b[2]]);
        part->unk8D = 0;
        part->unk90 = b[5];
    } else {
        flSetRenderState(RS_SPECULAR, 0);
        part->unk90 = 0;
        if (b[2] & 1) {
            part->unk8D = 1;
        } else {
            part->unk8D = 0;
        }
    }
    flSetRenderState(RS_FOG_ON, D_0023A0D8[b[8]]);
    flSetRenderState(RS_LIGHTING, D_00218EC0[b[5]]);
    flSetRenderState(RS_FADE_ON, D_0023A0E0[b[9]]);
    flSetRenderState(RS_UV_SCROLL, D_0023A0E8[b[7]]);
    flSetRenderState(RS_SCISSOR, D_0023A0F0[b[4]]);
    flSetRenderState(RS_CULL, D_00218F10[b[3]]);
    switch (b[10]) {
    case 6:
        flSetRenderState(RS_SHADER, 0x06000000);
        break;
    case 5:
        flSetRenderState(RS_SHADER, 0x05000000);
        break;
    default:
    case 0:
        flSetRenderState(RS_SHADER, 0);
        break;
    }
    part->unk89 = b[11];
    part->unk8A = b[12];
    part->unk8B = b[13];
    part->unk8C = (s32)b[16] >> 16;
    part->unk8F = b[15];
}
