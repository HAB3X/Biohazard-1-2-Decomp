// cc: ee-gcc2.96 -O2 -g2 -G0
/* From a matched decomp.me scratch (decomp.me/scratch/UxkfP): UxkfP.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_40045AD4 m2vapi_SetCond
#define iStart f2_func_00150000
typedef char s8;
typedef short s16;
typedef int s32;
typedef long s64;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

typedef float f32;

#define UNK_TYPE s32
#define UNK_PTR void *
#define UNK_RET void
#define UNK_FUN_ARG void (*)(void)
#define UNK_FUN_PTR(name) void (*name)(void)
#define UNK_ARGS

#define NULL 0
#define TRUE 1
#define FALSE 0

#define IN_RODATA __attribute__((section(".rodata")))
#define IN_DATA __attribute__((section(".data")))
#define IN_SDATA __attribute__((section(".sdata")))
#define IN_SBSS __attribute__((section(".sbss")))
#define IN_BSS __attribute__((section(".bss")))

#define CONST_ARR_NRE(a) ((const)(sizeof((a)) / sizeof(*(a))))

#define CONST_ARR_ENTSZ(a) (sizeof(*(a)))

#define ALIGN(v, a) (((v) + (a - 1)) & ~(a - 1))

extern void iosJumpRecoverPoint(char* fmt, ...);

extern void (*D_40045AD4)();
// src: DECOMPME UxkfP.c iStart
void iStart(void) {
    if (D_40045AD4 != NULL)
        D_40045AD4();
}
