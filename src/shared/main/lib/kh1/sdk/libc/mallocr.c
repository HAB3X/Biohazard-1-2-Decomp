// cc: ee-gcc2.96 -O2 -G0 -DKH1_EN_TARGET
/* From Kingdom Hearts' decomp (ShayVD/kh1-decomp, MIT; its licence is in the LICENSE of this library's folder): src/sdk/libc/mallocr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define D_0046A9D0 __malloc_av_
#define D_0046ADE0 __malloc_top_pad
#define D_0046ADE8 __malloc_sbrk_base
#define D_0046ADF0 __malloc_max_sbrked_mem
#define D_0046ADF8 __malloc_max_total_mem
#define D_0046AE00 __malloc_current_mallinfo

#include "kh1/sdk/libc/reent.h"

#define INTERNAL_SIZE_T size_t
#define Void_t void
#define RARG struct _reent *reent_ptr,
#define RONEARG struct _reent *reent_ptr
#define RCALL reent_ptr,

void __malloc_lock(struct _reent *);
void __malloc_unlock(struct _reent *);
void *_sbrk_r(struct _reent *, int);
int _malloc_trim_r(struct _reent *, size_t);
void _free_r(struct _reent *, void *);

#define MALLOC_LOCK __malloc_lock(reent_ptr)
#define MALLOC_UNLOCK __malloc_unlock(reent_ptr)
#define MORECORE(size) _sbrk_r(reent_ptr, (size))
#define MORECORE_FAILURE (-1)
#define malloc_getpagesize (4096)

#define fREe(p) _free_r(reent_ptr, p)
#define malloc_trim(pad) _malloc_trim_r(reent_ptr, pad)

extern struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;  
    INTERNAL_SIZE_T size;       
    struct malloc_chunk *fd;    
    struct malloc_chunk *bk;
};

typedef struct malloc_chunk *mchunkptr;

#define SIZE_SZ (sizeof(INTERNAL_SIZE_T))
#define MALLOC_ALIGNMENT 16
#define MALLOC_ALIGN_MASK (MALLOC_ALIGNMENT - 1)
#define MINSIZE (sizeof(struct malloc_chunk))

#define chunk2mem(p) ((Void_t *) ((char *) (p) + 2 * SIZE_SZ))
#define mem2chunk(mem) ((mchunkptr) ((char *) (mem) - 2 * SIZE_SZ))

#define request2size(req)                                                      \
    (((long) ((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) < (long) (MINSIZE + MALLOC_ALIGN_MASK)) \
         ? MINSIZE                                                             \
         : (((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) & ~(MALLOC_ALIGN_MASK)))

#define long_sub_size_t(x, y) \
    (sizeof(long) > sizeof(INTERNAL_SIZE_T) && x < y ? -(long) (y - x) : (long) (x - y))

#define PREV_INUSE 0x1
#define IS_MMAPPED 0x2
#define SIZE_BITS (PREV_INUSE | IS_MMAPPED)

#define next_chunk(p) ((mchunkptr) (((char *) (p)) + ((p)->size & ~PREV_INUSE)))
#define prev_chunk(p) ((mchunkptr) (((char *) (p)) - ((p)->prev_size)))
#define chunk_at_offset(p, s) ((mchunkptr) (((char *) (p)) + (s)))

#define inuse_bit_at_offset(p, s) (((mchunkptr) (((char *) (p)) + (s)))->size & PREV_INUSE)
#define set_inuse_bit_at_offset(p, s) (((mchunkptr) (((char *) (p)) + (s)))->size |= PREV_INUSE)

#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr) ((char *) (p) + (s)))->prev_size = (s))

#define NAV 128 /* number of bins */
typedef struct malloc_chunk *mbinptr;

extern mbinptr D_0046A9D0[NAV * 2 + 2];
extern unsigned long D_0046ADD8;
extern unsigned long D_0046ADE0;
extern char *D_0046ADE8;
extern unsigned long D_0046ADF0;
extern unsigned long D_0046ADF8;
extern struct mallinfo {
    int arena;     
    int ordblks;   
    int smblks;    
    int hblks;     
    int hblkhd;    
    int usmblks;   
    int fsmblks;   
    int uordblks;  
    int fordblks;  
    int keepcost;  
};
extern struct mallinfo D_0046AE00;
#define av_ D_0046A9D0
#define trim_threshold D_0046ADD8
#define top_pad D_0046ADE0
#define sbrk_base D_0046ADE8
#define max_sbrked_mem D_0046ADF0
#define max_total_mem D_0046ADF8
#define current_mallinfo D_0046AE00
#define sbrked_mem current_mallinfo.arena

#define bin_at(i) ((mbinptr) ((char *) &(av_[2 * (i) + 2]) - 2 * SIZE_SZ))
#define next_bin(b) ((mbinptr) ((char *) (b) + 2 * sizeof(mbinptr)))
#define prev_bin(b) ((mbinptr) ((char *) (b) - 2 * sizeof(mbinptr)))

#define top (bin_at(0)->fd)            /* The topmost chunk */
#define last_remainder (bin_at(1))     /* remainder from last split */
#define initial_top ((mchunkptr) (bin_at(0)))

#define first(b) ((b)->fd)
#define last(b) ((b)->bk)

#define bin_index(sz)                                                                  \
    (((((unsigned long) (sz)) >> 9) == 0)      ? (((unsigned long) (sz)) >> 3)       \
     : ((((unsigned long) (sz)) >> 9) <= 4)    ? 56 + (((unsigned long) (sz)) >> 6)  \
     : ((((unsigned long) (sz)) >> 9) <= 20)   ? 91 + (((unsigned long) (sz)) >> 9)  \
     : ((((unsigned long) (sz)) >> 9) <= 84)   ? 110 + (((unsigned long) (sz)) >> 12) \
     : ((((unsigned long) (sz)) >> 9) <= 340)  ? 119 + (((unsigned long) (sz)) >> 15) \
     : ((((unsigned long) (sz)) >> 9) <= 1364) ? 124 + (((unsigned long) (sz)) >> 18) \
                                               : 126)

#define MAX_SMALLBIN 63
#define MAX_SMALLBIN_SIZE 512
#define SMALLBIN_WIDTH 8

#define smallbin_index(sz) (((unsigned long) (sz)) >> 3)
#define is_small_request(nb) (nb < MAX_SMALLBIN_SIZE - SMALLBIN_WIDTH)

#define BINBLOCKWIDTH 4 /* bins per block */
#define binblocks (bin_at(0)->size) /* bitvector of nonempty blocks */
#define idx2binblock(ix) ((unsigned long) 1 << (ix / BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define clear_binblock(ii) (binblocks &= ~(idx2binblock(ii)))

#define frontlink(P, S, IDX, BK, FD)                                   \
    {                                                                  \
        if (S < MAX_SMALLBIN_SIZE) {                                   \
            IDX = smallbin_index(S);                                   \
            mark_binblock(IDX);                                        \
            BK = bin_at(IDX);                                          \
            FD = BK->fd;                                               \
            P->bk = BK;                                                \
            P->fd = FD;                                                \
            FD->bk = BK->fd = P;                                       \
        } else {                                                       \
            IDX = bin_index(S);                                        \
            BK = bin_at(IDX);                                          \
            FD = BK->fd;                                               \
            if (FD == BK)                                              \
                mark_binblock(IDX);                                    \
            else {                                                     \
                while (FD != BK && S < chunksize(FD))                  \
                    FD = FD->fd;                                       \
                BK = FD->bk;                                           \
            }                                                          \
            P->bk = BK;                                                \
            P->fd = FD;                                                \
            FD->bk = BK->fd = P;                                       \
        }                                                              \
    }

#define unlink(P, BK, FD) \
    {                     \
        BK = P->bk;       \
        FD = P->fd;       \
        FD->bk = BK;      \
        BK->fd = FD;      \
    }

#define link_last_remainder(P)                                \
    {                                                         \
        last_remainder->fd = last_remainder->bk = P;          \
        P->fd = P->bk = last_remainder;                       \
    }

#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)

#define check_malloced_chunk(P, N)
#define check_chunk(P)
#define check_inuse_chunk(P)

// src: KH1 src/sdk/libc/mallocr.c malloc_extend_top
void malloc_extend_top(RARG INTERNAL_SIZE_T nb) {
    char *brk;                      /* return value from sbrk */
    INTERNAL_SIZE_T front_misalign; /* unusable bytes at front of sbrked space */
    INTERNAL_SIZE_T correction;     /* bytes for 2nd sbrk call */
    char *new_brk;                  /* return of 2nd sbrk call */
    INTERNAL_SIZE_T top_size;       /* new size of top chunk */

    mchunkptr old_top = top; /* Record state of old top */
    INTERNAL_SIZE_T old_top_size = chunksize(old_top);
    char *old_end = (char *) (chunk_at_offset(old_top, old_top_size));

    /* Pad request with top_pad plus minimal overhead */

    INTERNAL_SIZE_T sbrk_size = nb + top_pad + MINSIZE;
    unsigned long pagesz = malloc_getpagesize;

    /* If not the first time through, round to preserve page boundary */
    /* Otherwise, we need to correct to a page size below anyway. */
    /* (We also correct below if an intervening foreign sbrk call.) */

    if (sbrk_base != (char *) (-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);

    brk = (char *) (MORECORE(sbrk_size));

    /* Fail if sbrk failed or if a foreign sbrk call killed our space */
    if (brk == (char *) (MORECORE_FAILURE) || (brk < old_end && old_top != initial_top))
        return;

    sbrked_mem += sbrk_size;

    if (brk == old_end) { /* can just add bytes to current top */
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | PREV_INUSE);
    } else {
        if (sbrk_base == (char *) (-1)) /* First time through. Record base */
            sbrk_base = brk;
        else /* Someone else called sbrk().  Count those bytes as sbrked_mem. */
            sbrked_mem += brk - (char *) old_end;

        /* Guarantee alignment of first new chunk made from this space */
        front_misalign = (unsigned long) chunk2mem(brk) & MALLOC_ALIGN_MASK;
        if (front_misalign > 0) {
            correction = (MALLOC_ALIGNMENT) - front_misalign;
            brk += correction;
        } else
            correction = 0;

        /* Guarantee the next brk will be at a page boundary */
        correction += pagesz - ((unsigned long) (brk + sbrk_size) & (pagesz - 1));

        /* Allocate correction */
        new_brk = (char *) (MORECORE(correction));
        if (new_brk == (char *) (MORECORE_FAILURE))
            return;

        sbrked_mem += correction;

        top = (mchunkptr) brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | PREV_INUSE);

        if (old_top != initial_top) {
            /* There must have been an intervening foreign sbrk call. */
            /* A double fence post is necessary to prevent consolidation */

            /* If not enough space to do this, then user did something very wrong */
            if (old_top_size < MINSIZE) {
                set_head(top, PREV_INUSE); /* will force null return from malloc */
                return;
            }

            /* Also keep size a multiple of MALLOC_ALIGNMENT */
            old_top_size = (old_top_size - 3 * SIZE_SZ) & ~MALLOC_ALIGN_MASK;
            set_head_size(old_top, old_top_size);
            chunk_at_offset(old_top, old_top_size)->size = SIZE_SZ | PREV_INUSE;
            chunk_at_offset(old_top, old_top_size + SIZE_SZ)->size = SIZE_SZ | PREV_INUSE;
            /* If possible, release the rest. */
            if (old_top_size >= MINSIZE)
                fREe(chunk2mem(old_top));
        }
    }

    if ((unsigned long) sbrked_mem > (unsigned long) max_sbrked_mem)
        max_sbrked_mem = sbrked_mem;
    if ((unsigned long) (sbrked_mem) > (unsigned long) max_total_mem)
        max_total_mem = sbrked_mem;
}

Void_t *_malloc_r(RARG size_t bytes);

void _free_r(RARG Void_t *mem);

int _malloc_trim_r(RARG size_t pad);
