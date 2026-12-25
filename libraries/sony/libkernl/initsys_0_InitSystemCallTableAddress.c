// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0_InitSystemCallTableAddress.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define kCopy D_0011D478
#define setup setup_void_2
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#define KSEG0_KERNEL ((int *)0x80000000)
#define KSEG0_KERNEL_END ((int *)0x80080000)
#define FIND_ADDRESS_SLOT_OFFSET 0x20c
#define COPY_SLOT_OFFSET 0x168

extern int *_SyscallEntry;

extern SyscallEntry SysEntry_initsys[2];

int kCopy(int *dst, int *src, unsigned int size);

int *kFindAddress(int *p, int *end, int value);

int *FindAddress(int *p, int *end, void *value);

void setup(int number, void *handler);

/* Finds where the console's built-in program keeps its table of request routines. The address differs between console
   models, so it is found by searching. Runs once at start-up.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/initsys.c InitSystemCallTableAddress
void InitSystemCallTableAddress(void)  {
    int *find;
    int *copy;
    unsigned int find_table;
    unsigned int copy_table;
    /* Step 1. Install two small routines of our own as built-in requests: one that searches the built-in program's
       memory, one that copies from it. */
    setup(SysEntry_initsys[0].number, SysEntry_initsys[0].handler);
    setup(SysEntry_initsys[1].number, SysEntry_initsys[1].handler);
    /* Step 2. Search that memory for the addresses of those two routines. They now sit in the table, a known distance
       apart. */
    find = FindAddress(KSEG0_KERNEL, KSEG0_KERNEL_END, kFindAddress);
    copy = FindAddress(KSEG0_KERNEL, KSEG0_KERNEL_END, kCopy);
    /* Step 3. Each find suggests where the table starts. If the two disagree, a find was a chance match: search on
       from the lower one until they agree. */
    find_table = (unsigned int)find - FIND_ADDRESS_SLOT_OFFSET;
    copy_table = (unsigned int)copy - COPY_SLOT_OFFSET;
    while (find_table != copy_table) {
        if (find_table < copy_table) {
            find = FindAddress(find + 1, KSEG0_KERNEL_END, kFindAddress);
            find_table = (unsigned int)find - FIND_ADDRESS_SLOT_OFFSET;
        } else {
            copy = FindAddress(copy + 1, KSEG0_KERNEL_END, kCopy);
            copy_table = (unsigned int)copy - COPY_SLOT_OFFSET;
        }
    }
    /* Step 4. Remember the table's address. */
    _SyscallEntry = (int *)find_table;
}

void setup(int number, void *handler);
