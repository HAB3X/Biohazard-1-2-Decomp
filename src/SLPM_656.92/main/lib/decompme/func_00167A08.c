// cc: ee-gcc2.96 -O2
/* From a matched decomp.me scratch (decomp.me/scratch/yBF2f): yBF2f.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define SFBUF_RingGetDataSiz func_00167A08
#define SFBUF_RingGetRead SFBUF_RingGetWrite

typedef signed char Sint8;

typedef int Sint32;

typedef struct {
	Sint8 *data;
	Sint32 len;
} SJCK;

typedef void* SFPLY;

typedef struct {
    /* 0x0  */ SJCK cur_chunk;
    /* 0x8  */ SJCK next_chunk;
    /* 0x10 */ Sint32 field_0x10;
    /* 0x14 */ Sint32 field_0x14;
    /* 0x18 */ Sint32 field_0x18;
} SfdBufRingSub;

// src: DECOMPME yBF2f.c SFBUF_RingGetDataSiz
Sint32 SFBUF_RingGetDataSiz(SFPLY sfd, Sint32 buf_index)  {
    SfdBufRingSub ring_sub;
    SFBUF_RingGetRead(sfd, buf_index, &ring_sub);
    return ring_sub.cur_chunk.len + ring_sub.next_chunk.len;
}
