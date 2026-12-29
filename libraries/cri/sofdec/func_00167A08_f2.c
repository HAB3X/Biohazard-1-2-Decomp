// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00167A08_f2.c */
/* CRI Sofdec buffers: the room of a ring buffer.
   From a matched decomp.me scratch (decomp.me/scratch/yBF2f).
   The words these comments use are explained in libraries/README.md. */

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

Sint32 SFBUF_RingGetWrite(SFPLY sfd, Sint32 buf_index, SfdBufRingSub* ring_sub);

/* Says how many bytes can be written to one of a movie decoder's ring areas. (A ring area is memory used round and
   round: after its end, writing goes on from its start again. So the free room can be in two pieces, one up to the
   end and one back at the start; this adds them up.) No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name), by way of File 1's copy of the same code. */
// src: DECOMPME yBF2f.c SFBUF_RingGetDataSiz (the same bytes as this function, under the donor's name)
Sint32 SFBUF_RingGetFreeSiz(SFPLY sfd, Sint32 buf_index) {
    SfdBufRingSub ring_sub;
    SFBUF_RingGetWrite(sfd, buf_index, &ring_sub);
    return ring_sub.cur_chunk.len + ring_sub.next_chunk.len;
}
