// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125368.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00489738 _impure_ptr
#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock

extern int D_00489738;
extern void Newlib_MallocLock(int);
extern int _malloc_r(int, int);
extern void Newlib_MallocUnlock(int);

// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
int Libc_Malloc(int a) __asm__("malloc");
int Libc_Malloc(int a) {
    int r;
    Newlib_MallocLock(D_00489738);
    r = _malloc_r(D_00489738, a);
    Newlib_MallocUnlock(D_00489738);
    return r;
}

extern void _free_r(int, int);

// src: SYPHON src/lib/libc/libc_125368.c Libc_Free
void Libc_Free(int a) __asm__("free");
void Libc_Free(int a) {
    Newlib_MallocLock(D_00489738);
    _free_r(D_00489738, a);
    Newlib_MallocUnlock(D_00489738);
}

#define INTERNAL_SIZE_T unsigned int
extern struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;
extern mbinptr D_00489748[];
#if 0 /* merge_units */
extern void Newlib_MallocLock(void *);
#endif /* merge_units */
#define Newlib_MallocLock(a0) (Newlib_MallocLock((int)(a0))) /* merge_units */

#if 0 /* merge_units */
extern void Newlib_MallocUnlock(void *);
#endif /* merge_units */
#define Newlib_MallocUnlock(a0) (Newlib_MallocUnlock((int)(a0))) /* merge_units */

#define av_ D_00489748
#define SIZE_SZ 4
#define PREV_INUSE 0x1
#define SIZE_BITS 3
#define MAX_SMALLBIN_SIZE 512
#define BINBLOCKWIDTH 4
#define bin_at(i) ((mbinptr)((char *)&(av_[2 * (i) + 2]) - 2 * SIZE_SZ))
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define mem2chunk(mem) ((mchunkptr)((char *)(mem) - 2 * SIZE_SZ))
#define chunk_at_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))
#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_size = (s))
#define inuse_bit_at_offset(p, s) (((mchunkptr)(((char *)(p)) + (s)))->size & PREV_INUSE)
#define unlink(P, BK, FD) { BK = P->bk; FD = P->fd; FD->bk = BK; BK->fd = FD; }
#define link_last_remainder(P) { last_remainder->fd = last_remainder->bk = P; P->fd = P->bk = last_remainder; }
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define idx2binblock(ix) ((unsigned long)1 << (ix / BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define bin_index(sz) \
(((((unsigned long)(sz)) >> 9) ==    0) ?       (((unsigned long)(sz)) >>  3): \
 ((((unsigned long)(sz)) >> 9) <=    4) ?  56 + (((unsigned long)(sz)) >>  6): \
 ((((unsigned long)(sz)) >> 9) <=   20) ?  91 + (((unsigned long)(sz)) >>  9): \
 ((((unsigned long)(sz)) >> 9) <=   84) ? 110 + (((unsigned long)(sz)) >> 12): \
 ((((unsigned long)(sz)) >> 9) <=  340) ? 119 + (((unsigned long)(sz)) >> 15): \
 ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18): \
                                          126)
#define frontlink(P, S, IDX, BK, FD) \
{ \
  if (S < MAX_SMALLBIN_SIZE) \
  { \
    IDX = smallbin_index(S); \
    mark_binblock(IDX); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
  else \
  { \
    IDX = bin_index(S); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    if (FD == BK) mark_binblock(IDX); \
    else \
    { \
      while (FD != BK && S < chunksize(FD)) FD = FD->fd; \
      BK = FD->bk; \
    } \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
}
extern struct mallinfo { int arena; int ordblks; };
extern struct mallinfo D_00489B78;
extern unsigned long D_00489B58;
extern char *D_00489B60;
extern unsigned long D_00489B68;
extern unsigned long D_00489B70;
extern char *Newlib_SbrkR(void *, int);
#if 0 /* merge_units */
extern void _free_r(void *, void *);
#endif /* merge_units */
#define _free_r(a0, a1) (_free_r((int)(a0), (int)(a1))) /* merge_units */

#define sbrked_mem (D_00489B78.arena)
#define initial_top ((mchunkptr)(bin_at(0)))
#define MINSIZE 16
#define MALLOC_ALIGNMENT 16
#define MALLOC_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define chunk2mem(p) ((void *)((char *)(p) + 2 * SIZE_SZ))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
void Newlib_MallocExtendTop(void *reent_ptr, INTERNAL_SIZE_T nb);
#undef Newlib_MallocLock /* merge_units */
#undef Newlib_MallocUnlock /* merge_units */
#undef _free_r /* merge_units */

