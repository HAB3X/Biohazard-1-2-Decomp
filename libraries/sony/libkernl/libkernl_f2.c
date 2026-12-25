// cc: ee-gcc2.9-991111-01 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_f2.c */
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define setup setup_void_2
#include "sdk/sdk_libkernl.h"

/* Copies a block of memory four bytes (one word) at a time. It is made to run inside the console's built-in program,
   where the ordinary copy functions cannot be called. In: `dst`, to; `src`, from; `count`, how many bytes (divided by
   four to give the words; any last one to three bytes are not copied). Out: 0.
   No code calls it by name: Sony's start-up repair code installs it in the console's built-in program as a numbered
   request (see setup) and the built-in program runs it there.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c kCopy
s32 kCopy(u32 *dst, const u32 *src, u32 count)  {
    u32 i;

    count >>= 2;
    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
    return 0;
}

u32 *kFindAddress(u32 *start, const u32 *end, u32 instruction);

extern u32 *_SyscallEntry ;

typedef struct {
    u32 index;
    void (*entry)(void);
} kernelEntryPair_t;

extern kernelEntryPair_t SysEntry_initsys[2];

extern void setup(u32 index, void *entry);

extern u32 *FindAddress(u32 *start, const u32 *end, u32 instruction);

/* Outbreak's GetSystemCallTableEntry looks for the kCopy copy beside it (kCopy_void_2), not the TLB one */
extern s32 kCopy_syscalls(u32 *dst, const u32 *src, u32 count) __asm__("kCopy_void_2");

// src: DDS src/dds1/sdk/libkernl.c GetSystemCallTableEntry
void GetSystemCallTableEntry(void) __asm__("InitSystemCallTableAddress");

/* Finds where the console's built-in program keeps its table of request routines. The address differs between console
   models, so it is found by searching. Runs once at start-up. (File 2's copy of InitSystemCallTableAddress; the
   __asm__ line above links it under that name.)
   _InitSys calls it once at start-up.
   Name: Sony's InitSystemCallTableAddress, from Monster Hunter's symbol list; the C name is Digital Devil Saga's.
   Games: File 2 only.
   Versions: Japanese. */
void GetSystemCallTableEntry(void)  {
    u32 *searchEntry;
    u32 *copyEntry;
    u32 *searchBase;
    u32 *copyBase;

    /* Step 1. Install two small routines of our own as built-in requests: one that searches the built-in program's
       memory, one that copies from it. */
    setup(SysEntry_initsys[0].index, SysEntry_initsys[0].entry);
    setup(SysEntry_initsys[1].index, SysEntry_initsys[1].entry);
    /* Step 2. Search that memory for the addresses of those two routines. They now sit in the table, a known distance
       apart. */
    searchEntry = FindAddress((u32 *)0x80000000, (u32 *)0x80080000,
                              EE_ADDR(kFindAddress));
    copyEntry = FindAddress((u32 *)0x80000000, (u32 *)0x80080000,
                            EE_ADDR(kCopy_syscalls));
    /* Step 3. Each find suggests where the table starts: the search routine sits 131 entries (0x83, 524 bytes) into
       the table and the copy routine 90 entries (0x5A, 360 bytes). If the two disagree, a find was a chance match:
       search on from the lower one until they agree. */
    searchBase = searchEntry - 0x83;
    copyBase = copyEntry - 0x5A;
    while (searchBase != copyBase) {
        if (searchBase < copyBase) {
            searchEntry = FindAddress(searchEntry + 1, (u32 *)0x80080000,
                                      EE_ADDR(kFindAddress));
            searchBase = searchEntry - 0x83;
        } else {
            copyEntry = FindAddress(copyEntry + 1, (u32 *)0x80080000,
                                    EE_ADDR(kCopy_syscalls));
            copyBase = copyEntry - 0x5A;
        }
    }
    /* Step 4. Remember the table's address. */
    _SyscallEntry = searchBase;
}
