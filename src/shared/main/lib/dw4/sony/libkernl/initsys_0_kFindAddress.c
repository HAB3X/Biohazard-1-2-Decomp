// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"

#define KSEG0_KERNEL ((int *)0x80000000)
#define KSEG0_KERNEL_END ((int *)0x80080000)

#define FIND_ADDRESS_SLOT_OFFSET 0x20c
#define COPY_SLOT_OFFSET 0x168

#define TIMER_CLOCK_BUSCLK_256 2

extern int __sce_eh_sema_id;
extern int *_SyscallEntry;
extern SyscallEntry SysEntry_initsys[2];

void supplement_crt0(void);

int __sce_eh_sema_id_get(void);

int Copy(void *dst, void *src, int size);

int kCopy(int *dst, int *src, unsigned int size);


/* the first word from `p` up to `end` that holds `value`, or 0 */
// src: DW4 src/sony/libkernl/initsys.c kFindAddress
int *kFindAddress(int *p, int *end, int value) {
    while (*p != value && p < end) {
        p++;
    }
    return p < end ? p : 0;
}

int *FindAddress(int *p, int *end, void *value);

void *GetSystemCallEntry(int number);

void setup(int number, void *handler);

void InitSystemCallTableAddress(void);

void setup(int number, void *handler);

void _InitSys(void);
