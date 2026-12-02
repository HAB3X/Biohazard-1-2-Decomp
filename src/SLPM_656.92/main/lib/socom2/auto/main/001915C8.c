// cc: ee-gcc2.96 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/auto/main/001915C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define _calloc_r _memalign_r
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64;
typedef unsigned long u64;
typedef float f32;
typedef double f64;
typedef int M2C_UNK;
typedef int M2C_UNK32;
#define M2C_FIELD(expr, type, offset) (*(type)((char *)(expr) + (offset)))
#define SC_MEMBER(base, type, offset) (*(type)((base) + (offset)))
#define M2C_ERROR(x) 0
#define NULL 0
M2C_UNK __malloc_lock(s32);
M2C_UNK __malloc_unlock(s32);
s32 _calloc_r(s32, s32, s32);
extern s32 _impure_ptr;

// src: SOCOM2 src/auto/main/001915C8.c calloc
s32 calloc(s32 arg0, s32 arg1) __asm__("memalign");
s32 calloc(s32 arg0, s32 arg1) {
    s32 temp_s1;

    __malloc_lock(_impure_ptr);
    temp_s1 = _calloc_r(_impure_ptr, arg0, arg1);
    __malloc_unlock(_impure_ptr);
    return temp_s1;
}
