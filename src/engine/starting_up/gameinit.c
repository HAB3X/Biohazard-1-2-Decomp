/* BOTH GAMES | engine > starting up > gameinit.c */
/* Game start-up: heaps for the game's systems, the build id. */
#include "system.h"
#include "sce.h"
#include "options.h"
#include "gamedecl.h"
#include "engine_memory_decls.h"
#include "engine_starting_up_decls.h"
#include "game.h"
#include "engine_starting_up_types.h"
#include "syssave.h"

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


/* Clears the table of heap checkpoints and its two counters.
   Games: Both games.
   Versions: Japanese. */
void clear_heap_checkpoints(void) {
    memset(gHeapCheckpoints, 0, sizeof(gHeapCheckpoints));
    gHeapDeepestMark = 0;
    gHeapMostUnderMark = 0;
}

/* Clears the session settings and the heap checkpoints.
   Games: File 1 only.
   Versions: Japanese. */
void clear_session_settings(void) {
    memset(&gOptions, 0, 0xE0);
    clear_heap_checkpoints();
}

/* Records a heap position in the first free of eight checkpoint slots (hangs when all are used).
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

/* Take memory under the innermost mark.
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

/* Gives back everything taken since a mark (and the marks inside it).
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

/* Empty function.
   Games: File 1 only.
   Versions: Japanese. */
void empty_leaf_1AF900_preserving_v0(void) {
}

/* Sets up the small bump allocator over the given memory range.
   Games: Both games.
   Versions: Japanese. */
void initialize_small_unaligned_bump_arena(u32 base, u32 size) {
    memset(&gSmallArena, 0, sizeof(GameInitArena));
    gSmallArena.base = base;
    gSmallArena.size = size;
    gSmallArena.left = size;
}

/* Takes size bytes from the small bump allocator and returns their address, or 0 when it is full.
   Games: Both games.
   Versions: Japanese. */
u32 alloc_small_arena_bytes(u32 size) {
    GameInitArena *a = &gSmallArena;
    u32 p = 0;

    if (a->left >= size) {
        p = a->base + a->used;
        a->used += size;
        a->left -= size;
    }
    return p;
}

/* Fills a table with 0xFF bytes.
   Games: Both games.
   Versions: Japanese. */
void CharPads_Clear(void) {
    memset(gCharacterPads, 0xFF, sizeof(gCharacterPads));
}

/* Returns 1.
   Games: File 1 only.
   Versions: Japanese. */
s32 func_001A85B0(s32 unused) {
    return 1;
}

/* The build id, from the date and time the executable was built: "YYMMDDhhmm".
   Games: Both games.
   Versions: Japanese. */
/* match: the buffers are declared in the order the original's stack holds them. The delimiters are a
   char array initialised with " :\t\n" in the original; its bytes stay in the data assembly (the build takes
   no data from C yet), so they are copied from there as one struct. */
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
    strcpy(mon, strtok(date, delim.s));
    strcpy(dd, strtok(NULL, delim.s));
    strcpy(year, strtok(NULL, delim.s));
    strcpy(year2, year + 2);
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
    strcpy(hh, strtok(time, delim.s));
    strcpy(mi, strtok(NULL, delim.s));
    sprintf(hour, D_00232030, hh);
    sprintf(minute, D_00232030, mi);
    sprintf(gVersionStamp, D_00232038, year2, month, day, hour, minute);
}

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
/* Clears the update-patch buffers and fills in the build and version text of the patch record.
   Games: Both games.
   Versions: Japanese. */
/* match: common-subexpression removal off, so field addresses are not kept in saved registers.
   Both games. */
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
/* Clears the game state and sets the starting flags of a new game.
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
    /* match: the test reads the bit as an int (the cast) and the body reads it again; with `(bit = D[i]) != -1` the
       table and the bit swap registers, and without the cast the body's read is sign-extended again */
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

/* Memory for the game's systems: a 5.75 MiB block from the heap, split into named areas.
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
    push_front_arena_checkpoint(D_0024AD70);
    D_00313800[0] = alloc_front_arena_bytes(0x5C0000);
    memset((void *)D_00313800[0], 0, 0x5C0000);
    D_003137F8[0] = D_00313800[0];
    gOptionsWorkMemory[0] = D_00313800[0] + 0x240000;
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
    D_00313840[0] = 0x20000;
    D_0031383C[0] = alloc_small_arena_bytes(D_00313840[0]);
    D_0031388C[0] = D_0031383C[0];
    D_00313824[0] = gScreenWorkMem[0] + 0x8000;
    D_003065F0[0] = gOptionsWorkMemory[0];
    D_00313820[0] = D_003065F0[0] + 0x180000;
    gDictionaryBuffer[0] = ((u32)malloc(0x110000 + 0x3F) + 0x3F) & ~0x3F;
    start_new_game_state();
    Build_MakeStamp();
    PatchInitCS();
    func_001AC0C0();
}
#else
/* Memory for the game's systems: a 5.75 MiB block from the heap, split into named areas.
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
    push_front_arena_checkpoint(D_0023BB68);
    D_003065D8.a3065E0 = alloc_front_arena_bytes(0x5C0000);
    memset((void *)D_003065D8.a3065E0, 0, 0x5C0000);
    D_003065D8.a3065D8 = D_003065D8.a3065E0;
    D_003065D8.a3065DC = D_003065D8.a3065E0 + 0x240000;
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
    D_003065D8.a306604 = D_003065D8.a3065F4 + 0x8000;
    D_003065D8.a3065F0 = D_003065D8.a3065DC;
    D_003065D8.a306600 = D_003065D8.a3065F0 + 0x180000;
    D_003065D8.a306610 = D_003065D8.a3065DC + 0xA0000;
    D_003065D8.a306630 = ((u32)malloc(0x110000 + 0x3F) + 0x3F) & ~0x3F;
    D_003065D8.a306620 = (u32)((u8 *)D_003065D8.a306610 + 0x18000);
    init_new_game_state();
    Build_MakeStamp();
    PatchInitCS();
}
#endif
