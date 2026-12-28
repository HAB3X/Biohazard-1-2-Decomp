/* BOTH GAMES | engine > starting up > gameinit.c */
/* Game start-up: the memory for the game's systems (one 5.75 MB block, cut into named areas), the heap checkpoints that
   let a part of the game take memory and give it all back at once, the small arena (a simple memory area handed out in
   order, never given back piece by piece), and the build id. Sizes are in bytes.
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "sce.h"
#include "options.h"
#include "gamedecl.h"
#include "engine_memory_decls.h"
#include "engine_starting_up_decls.h"
#include "game.h"
#include "engine_starting_up_types.h"
#include "syssave.h"

/* Used by the US and PAL code below only. */
extern u32 gSpareArena;         /* what is left of the small arena; nothing reads it */

s32 flGetFrame(u32 *mark);
#define init_new_game_state func_001AE160 /* the symbol lists' name for it */
void init_new_game_state(void);
void Build_MakeStamp(void);

/* A simple arena carved from the big block. */
typedef struct {
    u32 base;
    u32 size;
    u32 used;
    u32 left;
} GameInitArena;

extern GameInitArena gSmallArena;
extern u8 gCharacterPads[8];
extern u8 gUpdatePatch[0x8000];
extern u8 gUpdatePatchWork[0x8000];

extern BuildInfo gUpdatePatchInfo;

extern s16 gFrameCounter;


/* Clears the eight heap checkpoints (the heap is the big pool of memory the game takes pieces from as it needs
   them) and their two "most used" counters. Runs at start-up (clear_session_settings).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_heap_checkpoints(void) {
    memset(gHeapCheckpoints, 0, sizeof(gHeapCheckpoints));
    gHeapDeepestMark = 0;
    gHeapMostUnderMark = 0;
}

/* Clears the game's settings (gOptions, 224 bytes, 0xE0) and the heap checkpoints, at start-up. Name: worked out from
   what it does (first given by a fan's label list).
   Runs once at start-up (allocate_game_system_memory).
   Games: File 1 only.
   Versions: Japanese. */
void clear_session_settings(void) {
#if defined(VERSION_F1_PAL)
    memset(&gOptions, 0, 0xF4);
#elif defined(VERSION_F1_US_V2_00)
    memset(&gOptions, 0, 0xF0);
#else
    memset(&gOptions, 0, 0xE0);
#endif
    clear_heap_checkpoints();
}

/* Marks the heap's position (how much of the game's memory pool is taken, flGetFrame) in the first free one of eight
   checkpoint slots, so everything taken after it can be given back at once (pop_front_arena_checkpoint). With all
   eight in use the game stops here for good (an endless loop). Runs at start-up and when a game or a viewer sets up
   its model memory; the player never sees it. Name: worked out from what it does (first given by a fan's label
   list).
   Games: Both games.
   Versions: Japanese. */
void push_front_arena_checkpoint(u32 *mark) {
    s32 i = 0;
    HeapMark *m = gHeapCheckpoints;

    for (; i < 8; i++, m++) {
        if (m->mark == NULL) {
            break;
        }
    }
    if (i == 8) {
        while (1) {
        }
    }
    flGetFrame(mark);
    if (gHeapDeepestMark < i) {
        gHeapDeepestMark = i;
    }
    m->mark = mark;
}

/* Takes size bytes from the heap (the game's memory pool) under the newest checkpoint, counts them against it, and
   answers their address. Name: worked out from what it does (first given by a fan's label list).
   Called at start-up and when sound streams or model memory are set up.
   Games: Both games.
   Versions: Japanese. */
u32 alloc_front_arena_bytes(u32 size) {
    s32 i = 7;
    HeapMark *m = &gHeapCheckpoints[7];

    for (; i >= 0; i--, m--) {
        if (m->mark != NULL) {
            break;
        }
    }
    m->size += size;
    if (gHeapMostUnderMark < m->size) {
        gHeapMostUnderMark = m->size;
    }
    return flAllocMemory(size);
}

/* Gives back to the heap (the game's memory pool) everything taken since checkpoint mark, and clears that checkpoint
   and the ones made after it. An unknown mark stops the game for good (an endless loop). Name: worked out from what
   it does (first given by a fan's label list).
   Called when model memory or the game's settings are cleared.
   Games: Both games.
   Versions: Japanese. */
void pop_front_arena_checkpoint(u32 *mark) {
    s32 i = 0;
    HeapMark *m = gHeapCheckpoints;

    for (; i < 8; i++, m++) {
        if (m->mark == mark) {
            break;
        }
    }
    if (i == 8) {
        while (1) {
        }
    }
    flReleaseFrame(mark);
    for (; i < 8; i++, m++) {
        m->mark = NULL;
        m->size = 0;
    }
}

/* Does nothing; start-up calls it (allocate_game_system_memory). Its name is its address and two notes for
   programmers: it calls nothing ("leaf") and leaves the answer register as it was ("preserving v0"). Name: worked out
   from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void empty_leaf_1AF900_preserving_v0(void) {
}

/* Sets up the small arena over size bytes from base: nothing used yet. The arena is a block that is handed out piece
   after piece, in order and with no lining up ("unaligned bump arena"). Start-up gives it the first 2.25 MB
   (0x240000) of the systems' block. Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void initialize_small_unaligned_bump_arena(u32 base, u32 size) {
    memset(&gSmallArena, 0, sizeof(GameInitArena));
    gSmallArena.base = base;
    gSmallArena.size = size;
    gSmallArena.left = size;
}

/* Takes size bytes from the small arena, in order, and answers their address, or 0 when too little is left. Start-up
   uses it to cut the systems' block into areas. Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 alloc_small_arena_bytes(u32 size) {
    GameInitArena *a = &gSmallArena;
    u32 p = 0;

#ifdef VERSION_F1_PAL
    if (size == -1) {
        size = a->left;
        if (size != 0) {
            p = a->base + a->used;
            a->used += size;
            a->left = 0;
        }
    } else
#endif

    if (a->left >= size) {
        p = a->base + a->used;
        a->used += size;
        a->left -= size;
    }
    return p;
}

/* Sets the eight characters' pad numbers (gCharacterPads) to 0xFF: no pad yet. Runs at start-up. Name: worked out from
   what it does.
   Games: Both games.
   Versions: Japanese. */
void CharPads_Clear(void) {
    memset(gCharacterPads, 0xFF, sizeof(gCharacterPads));
}

/* Answers 1, whatever it is given; File 1's start-up calls it (allocate_game_system_memory). Its name is still its
   address, as it holds nothing to name it by.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_001A85B0(s32 unused) {
    return 1;
}

/* Writes the build id, "YYMMDDhhmm", into gVersionStamp from the date and time the program was built (the compiler's
   "Mon DD YYYY" and "hh:mm:ss" texts): the year's last two digits, the month's number, then day, hour and minute, each
   two digits. This build's texts are "Nov 17 2003" and "22:18:28" (D_00217248, D_00217258), so the id is
   0311172218. The split marks are space, colon, tab and new line (D_00239FA0), the month names "Jan" to "Dec"
   (D_00217270), and the number patterns "%02d", "0%s", "%s" and "%s%s%s%s%s" (D_00232020 to D_00232038). Runs at
   start-up; the update-patch record keeps it and the online front end sends it. Name: worked out from what it does.
   Code note: the text buffers are written in the order the original keeps them, and the split marks are copied in
   as one block, as the original was built.

   Games: Both games.
   Versions: Japanese. */
void Build_MakeStamp(void) {
    Delims delim = D_00239FA0;
    char year[8];
    char mon[8];
    char dd[8];
    char hh[8];
    char mi[8];
    char year2[8];
    char month[8];
    char day[8];
    char hour[8];
    char minute[8];
    char date[32];
    char time[32];
    s32 i;

    strcpy(date, D_00217248);
    strcpy(time, D_00217258);
    /* Split the date into month name, day and year. */
    strcpy(mon, strtok(date, delim.s));
    strcpy(dd, strtok(NULL, delim.s));
    strcpy(year, strtok(NULL, delim.s));
    strcpy(year2, year + 2);
    /* The month's number from its name. */
    for (i = 0; i < 12; i++) {
        if (strcmp(D_00217270[i], mon) == 0) {
            sprintf(month, D_00232020, i + 1);
            break;
        }
    }
    if (strlen(dd) == 1) {
        sprintf(day, D_00232028, dd);
    } else {
        sprintf(day, D_00232030, dd);
    }
    /* Then the hour and minute. */
    strcpy(hh, strtok(time, delim.s));
    strcpy(mi, strtok(NULL, delim.s));
    sprintf(hour, D_00232030, hh);
    sprintf(minute, D_00232030, mi);
    sprintf(gVersionStamp, D_00232038, year2, month, day, hour, minute);
}

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
/* Clears the update-patch buffers (two of 32 KB) and fills in the patch record's build id (8 letters of gVersionStamp)
   and version text (4 letters: "1000", D_00239B90), and clears its last value (unk14, not named yet). Runs at
   start-up, after Build_MakeStamp, and when the update patch fails to decode. Name: from Monster Hunter 1's decomp
   (the code is 93 percent the same as its PatchInitCS).
   match: built with two compiler settings off (propagation and common subexpressions), as the original was.

   Games: Both games.
   Versions: Japanese. */
void PatchInitCS(void) {
    BuildInfo *info = &gUpdatePatchInfo;

    memset(gUpdatePatch, 0, sizeof(gUpdatePatch));
    memset(gUpdatePatchWork, 0, sizeof(gUpdatePatchWork));
    strncpy(info->build, gVersionStamp, 8);
    strncpy(info->version, D_00239B90, 4);
    info->unk14 = 0;
}
#pragma pop

#ifndef VERSION_F2
/* Clears the system save (unlocks and records) and sets a new game's starting values: four first unlock values (what
   each one unlocks is not named yet), the flags in the list D_002167D0 (flag numbers, ended by -1), and each
   scenario's name in its slot (the slot list D_00239F58, ended by 0xFF; the count goes in unlockBytes[4]). Runs at
   start-up. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void init_new_game_state(void) {
    s32 i;
    s32 bit;
    s32 n;
    u8 slot;

    memset(&gSystemSave, 0, sizeof(SystemSave));
    gSystemSave.unlockBytes[0] = 1;
    gSystemSave.file[1].unk1CC8[0] |= 1;
    gSystemSave.file[0].unk1CC8[0] |= 1;
    gSystemSave.unlockBytes[7] |= 3;
    /* Set each listed flag: bit (flag mod 32) of word (flag / 32). Code note: the end test reads the list entry
       again, as a whole number, as the original was built. */
    for (i = 0; (s32)D_002167D0[i] != -1; i++) {
        bit = D_002167D0[i];
        gSystemSave.unk4094[bit >> 5] |= 1 << (bit & 0x1F);
    }
    for (n = 0; (slot = D_00239F58[n]) != 0xFF; n++) {
        sprintf(gSystemSave.names[slot], D_00231C70, gScenarioNamesJapanese[n]);
    }
    gSystemSave.unlockBytes[4] = n;
}
#endif

#ifdef VERSION_F2
extern u32 gOptionsWorkMemory[];
extern u32 D_00306618[];
extern u32 gScreenWorkMem[];
extern u32 D_003065FC[];
extern u32 D_0030662C[];
extern u32 D_0030663C[];
extern u32 gMsgPack[];
extern u32 D_003065F8[];
extern u32 D_00306640[];
extern u32 gMainLoadBuffer[];
extern u32 D_00306638[];
extern u32 D_0031383C[];
extern u32 gDictionaryBuffer[];
void func_001A8A90(s32 a);
void reset_session_state(void);
void func_001AF180(void);
void Options_SetFrameWait(s32 wait);
void func_001A0990(s32 value);
void func_001AC0C0(void);
void start_new_game_state(void);      /* new game state (init_new_game_state in File 1) */

/* Start-up of the game's systems: resets the frame counter, the pads and the session, takes the systems' 5.75 MB block
   (0x5C0000) from the heap and clears it, cuts its first 2.25 MB into the named areas (the clay buffer, the screen
   work, the message pack, the main load buffer and the rest), puts the work memory after them, takes the dictionary's
   buffer (1.06 MB, 64-byte aligned), then sets up a new game's state, the build id and the update patch. It also sets
   the frame rate: Options_SetFrameWait(1), 30 frames a second. Runs once when the game starts. Name: worked out from
   what it does.
   Steps: 1 counters, pads, session, frame rate; 2 the 5.75 MB block; 3 cut its first 2.25 MB into areas (sizes in
   hex bytes: 0x3C000 is 240 KB, 0x10000 64 KB, 0x80000 512 KB); 4 the places inside them; 5 the dictionary buffer;
   6 a new game's state, the build id, the update patch.

   How the games differ: File 2 also sets a 128 KB area (D_0031383C) and calls func_001AC0C0 at the end.

   Games: File 2 only.
   Versions: Japanese. */
void allocate_game_system_memory(void) {
    func_001A8A90(0);
    gFrameCounter = 0;
    CharPads_Clear();
    reset_session_state();
    D_0023BB94 = 0;
    func_001AF180();
    Options_SetFrameWait(1);
    /* Step 2: the systems' block, taken under a checkpoint and cleared. */
    push_front_arena_checkpoint(D_0024AD70);
    D_00313800[0] = alloc_front_arena_bytes(0x5C0000);
    memset((void *)D_00313800[0], 0, 0x5C0000);
    D_003137F8[0] = D_00313800[0];
    gOptionsWorkMemory[0] = D_00313800[0] + 0x240000;
    /* Step 3: cut the first 2.25 MB into areas, one after the other (the first is the clay buffer, the models'
       drawing commands). */
    initialize_small_unaligned_bump_arena(D_003137F8[0], 0x240000);
    D_00313844[0] = alloc_small_arena_bytes(0x3C000);
    func_001A0990(D_00313844[0]);
    D_00306618[0] = alloc_small_arena_bytes(0xC000);
    D_0030661C[0] = alloc_small_arena_bytes(0xC000);
    gScreenWorkMem[0] = alloc_small_arena_bytes(0x18000);
    D_003065FC[0] = alloc_small_arena_bytes(0x20000);
    D_0030662C[0] = alloc_small_arena_bytes(0x18000);
    D_0030663C[0] = alloc_small_arena_bytes(0x10000);
    gMsgPack[0] = alloc_small_arena_bytes(0x10000);
    D_003065F8[0] = alloc_small_arena_bytes(0x80000);
    D_00313830[0] = alloc_small_arena_bytes(0x10000);
    D_00306640[0] = alloc_small_arena_bytes(0x18000);
    gMainLoadBuffer[0] = alloc_small_arena_bytes(0x90000);
    D_00313848[0] = alloc_small_arena_bytes(0x4000);
    D_00306634[0] = alloc_small_arena_bytes(0xC000);
    D_00306638[0] = alloc_small_arena_bytes(0x5400);
    /* Step 4: the 128 KB area, and places inside the areas already cut. */
    D_00313840[0] = 0x20000;
    D_0031383C[0] = alloc_small_arena_bytes(D_00313840[0]);
    D_0031388C[0] = D_0031383C[0];
    D_00313824[0] = gScreenWorkMem[0] + 0x8000;
    D_003065F0[0] = gOptionsWorkMemory[0];
    D_00313820[0] = D_003065F0[0] + 0x180000;
#ifdef VERSION_F2_PAL
    gDictionaryBuffer[0] = ((u32)malloc(0xF7000 + 0x3F) + 0x3F) & ~0x3F;
#else
    /* Step 5: the dictionary buffer, its start moved up to a 64-byte boundary. Step 6: the rest. */
    gDictionaryBuffer[0] = ((u32)malloc(0x110000 + 0x3F) + 0x3F) & ~0x3F;
#endif
    start_new_game_state();
#ifndef VERSION_F2_PAL
    Build_MakeStamp();
#endif
    PatchInitCS();
#if !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
    func_001AC0C0();
#endif
}
#else
#ifdef VERSION_F1_PAL
#define MAIN_ARENA_SIZE 0x6C0000
#define DICTIONARY_SIZE 0x100000
#else
#define MAIN_ARENA_SIZE 0x5C0000
#define DICTIONARY_SIZE 0x110000
#endif
/* Start-up of the game's systems: resets the frame counter, the pads and the session, takes the systems' 5.75 MB block
   (0x5C0000) from the heap and clears it, cuts its first 2.25 MB into areas (each kept in a field of the record
   D_003065D8, named by its address: the clay buffer, the screen work, the message pack, the main load buffer and the
   rest), puts the work memory after them, takes the dictionary's buffer (1.06 MB, 64-byte aligned), then sets up a
   new game's state, the build id and the update patch. It also sets the frame rate: flSetFPS(1), 30 frames a second.
   Runs once when the game starts. Name: worked out from what it does.
   Steps: 1 counters, pads, settings, frame rate; 2 the 5.75 MB block; 3 cut its first 2.25 MB into areas (sizes in
   hex bytes: 0x3C000 is 240 KB, 0x10000 64 KB, 0x80000 512 KB); 4 the places inside them; 5 the dictionary buffer;
   6 a new game's state, the build id, the update patch.
   Games: File 1 only.
   Versions: Japanese. */
void allocate_game_system_memory(void) {
    func_001A85B0(0);
    gFrameCounter = 0;
    CharPads_Clear();
    clear_session_settings();
    D_0023BB94 = 0;
    empty_leaf_1AF900_preserving_v0();
    flSetFPS(1);
    /* Step 2: the systems' block, taken under a checkpoint and cleared; the work memory starts 2.25 MB in. */
    push_front_arena_checkpoint(D_0023BB68);
    D_003065D8.a3065E0 = alloc_front_arena_bytes(MAIN_ARENA_SIZE);
    memset((void *)D_003065D8.a3065E0, 0, MAIN_ARENA_SIZE);
    D_003065D8.a3065D8 = D_003065D8.a3065E0;
    D_003065D8.a3065DC = D_003065D8.a3065E0 + 0x240000;
    /* Step 3: cut the first 2.25 MB into areas, one after the other (the first is the clay buffer, the models'
       drawing commands). */
    initialize_small_unaligned_bump_arena(D_003065D8.a3065D8, 0x240000);
    D_003065D8.a306624 = alloc_small_arena_bytes(0x3C000);
    set_clay_buffer_address(D_003065D8.a306624);
    D_003065D8.a306618 = alloc_small_arena_bytes(0xC000);
    D_003065D8.a30661C = alloc_small_arena_bytes(0xC000);
    D_003065D8.a3065F4 = alloc_small_arena_bytes(0x18000);
    D_003065D8.a3065FC = alloc_small_arena_bytes(0x20000);
    D_003065D8.a30662C = alloc_small_arena_bytes(0x18000);
    D_003065D8.a30663C = alloc_small_arena_bytes(0x10000);
    D_003065D8.a30660C = alloc_small_arena_bytes(0x10000);
    D_003065D8.a3065F8 = alloc_small_arena_bytes(0x80000);
    D_003065D8.a306614 = alloc_small_arena_bytes(0x10000);
    D_003065D8.a306640 = alloc_small_arena_bytes(0x18000);
    D_003065D8.a306608 = alloc_small_arena_bytes(0x80000);
    D_003065D8.a306628 = alloc_small_arena_bytes(0x4000);
    D_003065D8.a306634 = alloc_small_arena_bytes(0xC000);
    D_003065D8.a306638 = alloc_small_arena_bytes(0x5400);
#ifdef VERSION_F1_PAL
    gSpareArena = alloc_small_arena_bytes(-1);
#endif
    /* Step 4: places inside the areas already cut. */
    D_003065D8.a306604 = D_003065D8.a3065F4 + 0x8000;
    D_003065D8.a3065F0 = D_003065D8.a3065DC;
    D_003065D8.a306600 = D_003065D8.a3065F0 + 0x180000;
    D_003065D8.a306610 = D_003065D8.a3065DC + 0xA0000;
    /* Step 5: the dictionary buffer, its start moved up to a 64-byte boundary (and one more place). Step 6: the
       rest. */
    D_003065D8.a306630 = ((u32)malloc(DICTIONARY_SIZE + 0x3F) + 0x3F) & ~0x3F;
    D_003065D8.a306620 = (u32)((u8 *)D_003065D8.a306610 + 0x18000);
    init_new_game_state();
#ifndef VERSION_F1_PAL
    Build_MakeStamp();
    PatchInitCS();
#endif
}
#endif
