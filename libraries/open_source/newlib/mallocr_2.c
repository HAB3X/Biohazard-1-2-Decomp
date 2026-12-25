// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > mallocr_2.c */
/* From Kingdom Hearts' decomp (ShayVD/kh1-decomp, MIT; its licence is in the LICENSE of this library's folder): src/sdk/libc/mallocr.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/reent_3.h"
#define INTERNAL_SIZE_T size_t
#define Void_t void
#define RARG struct _reent *reent_ptr,

void *_sbrk_r(struct _reent *, int);

void _free_r(struct _reent *, void *);

#define MORECORE(size) _sbrk_r(reent_ptr, (size))
#define MORECORE_FAILURE (-1)
#define malloc_getpagesize (4096)
#define fREe(p) _free_r(reent_ptr, p)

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
#define PREV_INUSE 0x1
#define IS_MMAPPED 0x2
#define SIZE_BITS (PREV_INUSE | IS_MMAPPED)
#define chunk_at_offset(p, s) ((mchunkptr) (((char *) (p)) + (s)))
#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define set_head(p, s) ((p)->size = (s))
#define NAV 128 /* number of bins */

typedef struct malloc_chunk *mbinptr;

extern mbinptr __malloc_av_[NAV * 2 + 2];

extern unsigned long __malloc_top_pad;

extern char *__malloc_sbrk_base;

extern unsigned long __malloc_max_sbrked_mem;

extern unsigned long __malloc_max_total_mem;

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

extern struct mallinfo __malloc_current_mallinfo;

#define av_ __malloc_av_
#define top_pad __malloc_top_pad
#define sbrk_base __malloc_sbrk_base
#define max_sbrked_mem __malloc_max_sbrked_mem
#define max_total_mem __malloc_max_total_mem
#define current_mallinfo __malloc_current_mallinfo
#define sbrked_mem current_mallinfo.arena
#define bin_at(i) ((mbinptr) ((char *) &(av_[2 * (i) + 2]) - 2 * SIZE_SZ))
#define top (bin_at(0)->fd)            /* The topmost chunk */
#define initial_top ((mchunkptr) (bin_at(0)))

/* Asks the system for more memory to add to the unused top of the C library's pool, when no free block is big enough
   for a request. In: the library's working record; `nb`, the size needed. Nothing is returned; the caller looks at the
   top again.
   Name: newlib's own name, as Kingdom Hearts' decomp has it. _malloc_r calls it when the pool has no free block big
   enough.
   Games: Both games.
   Versions: Japanese. */
// src: KH1 src/sdk/libc/mallocr.c malloc_extend_top
void malloc_extend_top(RARG INTERNAL_SIZE_T nb)  {
    /* sbrk is the system call that hands the pool more memory at the end of what it already has. */
    char *brk;                      /* where the new memory starts */
    INTERNAL_SIZE_T front_misalign; /* bytes at its start before the first 16-byte line */
    INTERNAL_SIZE_T correction;     /* bytes asked for in the second call */
    char *new_brk;                  /* where that second piece starts */
    INTERNAL_SIZE_T top_size;       /* the top block's new size in bytes */

    mchunkptr old_top = top; /* the top block as it was */
    INTERNAL_SIZE_T old_top_size = chunksize(old_top);
    char *old_end = (char *) (chunk_at_offset(old_top, old_top_size));


    /* Step 1. Ask for the size needed plus some spare, rounded up to whole pages (except the first time, which is
       corrected in step 4). */
    INTERNAL_SIZE_T sbrk_size = nb + top_pad + MINSIZE;
    unsigned long pagesz = malloc_getpagesize;

    if (sbrk_base != (char *) (-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);

    brk = (char *) (MORECORE(sbrk_size));

    /* Step 2. The system refused, or the memory is not where it should be: give up. */
    if (brk == (char *) (MORECORE_FAILURE) || (brk < old_end && old_top != initial_top))
        return;

    sbrked_mem += sbrk_size;

    /* Step 3. The new memory follows straight on from the old top: just make the top bigger. */
    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | PREV_INUSE);
    /* Step 4. Otherwise the new memory starts a new top. Line its start up, ask for a little more so that it ends on a
       page boundary, and set its size. Lining up: every block must start on a 16-byte line (MALLOC_ALIGNMENT). */
    } else {
        /* The first time: note where the pool starts. Otherwise some other code took memory in between: count
           those bytes as taken too. */
        if (sbrk_base == (char *) (-1))
            sbrk_base = brk;
        else
            sbrked_mem += brk - (char *) old_end;

        /* Move the start up to the next 16-byte line (MALLOC_ALIGNMENT), as every block must start on one. */
        front_misalign = (unsigned long) chunk2mem(brk) & MALLOC_ALIGN_MASK;
        if (front_misalign > 0) {
            correction = (MALLOC_ALIGNMENT) - front_misalign;
            brk += correction;
        } else
            correction = 0;

        /* Ask for enough more that the end lands on a page boundary (a page is 4,096 bytes). */
        correction += pagesz - ((unsigned long) (brk + sbrk_size) & (pagesz - 1));

        new_brk = (char *) (MORECORE(correction));
        if (new_brk == (char *) (MORECORE_FAILURE))
            return;

        sbrked_mem += correction;

        top = (mchunkptr) brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | PREV_INUSE);

        /* Step 5. The old top is now cut off from the new one. Put two small marker blocks at its end, so that it is
           never joined across the gap, and free what is left of it. */
        if (old_top != initial_top) {
            /* No room for the markers: mark the new top empty, so the request fails. */
            if (old_top_size < MINSIZE) {
                set_head(top, PREV_INUSE);
                return;
            }

            /* Shrink the old top to a whole number of 16-byte steps, leaving room for the two markers. */
            old_top_size = (old_top_size - 3 * SIZE_SZ) & ~MALLOC_ALIGN_MASK;
            set_head_size(old_top, old_top_size);
            chunk_at_offset(old_top, old_top_size)->size = SIZE_SZ | PREV_INUSE;
            chunk_at_offset(old_top, old_top_size + SIZE_SZ)->size = SIZE_SZ | PREV_INUSE;
            /* Free what is left of it, when it is big enough to be a block. */
            if (old_top_size >= MINSIZE)
                fREe(chunk2mem(old_top));
        }
    }

    /* Step 6. Keep the records of the most memory ever taken. */
    if ((unsigned long) sbrked_mem > (unsigned long) max_sbrked_mem)
        max_sbrked_mem = sbrked_mem;
    if ((unsigned long) (sbrked_mem) > (unsigned long) max_total_mem)
        max_total_mem = sbrked_mem;
}

void _free_r(RARG Void_t *mem);
