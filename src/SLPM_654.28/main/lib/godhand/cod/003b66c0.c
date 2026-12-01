// cc: ee-gcc2.9-991111 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003b66c0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_003B7C08 _SetTLBEntry

#include "godhand/eesyscall.h"

__attribute__((section(".text.func_003B66C0")))
void func_003B66C0(void);

#include "godhand/eesyscall.h"

__attribute__((section(".text.func_003B6850")))
void func_003B6850(void);

#include "godhand/eesyscall.h"

__attribute__((section(".text.func_003B6860")))
void func_003B6860(void);

#include "godhand/eesyscall.h"

__attribute__((section(".text.func_003B68A8")))
void func_003B68A8(void);

#include "godhand/eesyscall.h"

__attribute__((section(".text.func_003B7AD8")))
void func_003B7AD8(void);

#include "godhand/eesyscall.h"

__attribute__((section(".text.func_003B7B20")))
void func_003B7B20(void);

#include "godhand/eesyscall.h"

__attribute__((section(".text.func_003B7B30")))
void func_003B7B30(void);

#include "godhand/eesyscall.h"


// src: GODHAND src/cod/003b66c0.c func_003B7C08
void func_003B7C08(void) {
    EE_SYSCALL(0x56);
}
