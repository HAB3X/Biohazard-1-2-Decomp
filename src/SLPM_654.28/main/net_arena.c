/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_arena.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Net_DebugLog InetDbgPrint
#define Path_ToBackslashes SlashToBackslash

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/arena.h"
#include "mh2/libkernl.h"

extern s32 gNetSema;

void *memmove(void *dst, void *src, u32 n);
s32 Arena_AllocBlock(Arena *arena, s32 size);
void Arena_FreeBlock(Arena *arena, s32 addr);


/* Turns every '/' of a path into a backslash. */
// src: MH2 0x0030E420
// src: MH1 0x0022FE10
s32 Path_ToBackslashes(char *path) {
    while (*path != 0) {
        if (*path == '/') {
            *path = '\\';
        }
        path++;
    }
    return 0;
}


/* The network code's log, compiled out: it does nothing. Its callers pass three numbers
 * before the format and its arguments (seen: 1, 26 or 27, 1). */
// src: MH2 0x0030E460
// src: MH1 0x0022FE50
void Net_DebugLog(s32 level, s32 id, s32 flags, char *format, ...) {
}

u16 Swap16(s32 x);

void *memset(void *dst, s32 c, u32 n);

void Arena_InitSema(Arena *arena);

void Arena_Lock(Arena *arena);

void Arena_Unlock(Arena *arena);

void Arena_Init(Arena *arena);

ArenaBlk *Arena_NewRecord(Arena *arena);

ArenaBlk *Arena_FindBlock(Arena *arena, s32 addr);

s32 Arena_AllocBlock(Arena *arena, s32 size);

void *Arena_Alloc(Arena *arena, s32 size);

void Arena_FreeBlock(Arena *arena, s32 addr);

void Arena_Free(Arena *arena, void *addr);

void *Arena_Realloc(Arena *arena, void *addr, s32 size);
