// cc: ee-gcc2.96 -O2 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/t9gxb): t9gxb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef signed char Sint8;

typedef int Sint32;

typedef Sint32 Bool;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

#ifndef MWPLY_DEFINED
#define MWPLY_DEFINED
#endif
#define MAX_SFXZ_HANDLES 0x8

typedef struct {
    /* 0x0  */ Bool used;
    /* 0x4  */ char _pad_0x4[0x28];
    /* 0x2C */ SJCK    sj_chunk;
    /* 0x34 */ char _pad_0x34[8];
    /* 0x3C */ float z_clip_near;
    /* 0x40 */ float z_clip_far;
} SFXZ_OBJ;

typedef struct {
    Sint32 num_handles_allocated;
    Sint32 zbuf_type;
    Sint32 num_handles;
    SFXZ_OBJ handles[MAX_SFXZ_HANDLES];
} SFXZ_LIBWORK;

extern SFXZ_LIBWORK sfxz_work;

// src: DECOMPME t9gxb.c sfxzmv_InitLibWork
void sfxzmv_InitLibWork(void)  {
    memset(&sfxz_work, 0, sizeof(SFXZ_LIBWORK));
    sfxz_work.num_handles = 8;
    SFXZ_SetZbufType(0);
}
