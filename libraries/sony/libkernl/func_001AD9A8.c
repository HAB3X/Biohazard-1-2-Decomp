// cc: ee-gcc2.96 -O2 -G0 -g
/* BOTH GAMES | libraries > sony > libkernl > func_001AD9A8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libkernel/func_001AD9A8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001AA7E8 __umoddi3
#define func_001AD9A8 _memalign_r
#define func_001ADE68 _malloc_r
#define func_001AE898 __malloc_lock
#define func_001AE918 __malloc_unlock
#define func_001B2EB8 _free_r

typedef unsigned int u32;
typedef unsigned long u64;
typedef int s32;
typedef struct mc {
    u32 prev_size;
    u32 size;
    struct mc *fd;
    struct mc *bk;
} *mchunkptr;
extern void func_001AE898(s32);
extern void func_001AE918(s32);
extern void *func_001ADE68(s32, u32);
extern void func_001B2EB8(s32, void *);
extern u64 func_001AA7E8(u64, u64);


/* Hands out a block of memory that starts on a chosen boundary (newlib's memalign). Some hardware needs its data to
   start on a multiple of 16 or 64 bytes.
   In: `reent_ptr`, the library's state; `alignment`, the boundary; `bytes`, the size. Out: the block, or 0 when there
   is no memory.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libkernel/func_001AD9A8.c func_001AD9A8
void *func_001AD9A8(s32 reent_ptr, u32 alignment, u32 bytes) {
    u32 nb;
    char *m;
    mchunkptr p;
    char *brk;
    mchunkptr newp;
    u32 newsize;
    u32 leadsize;
    mchunkptr remainder;
    long remainder_size;
    /* Step 1. Every block already starts on a 16-byte boundary, so for 16 or less the ordinary routine does. */
    if (alignment <= 16) {
        return func_001ADE68(reent_ptr, bytes);
    }
    if (alignment < 16) {
        alignment = 16;
    }
    /* Step 2. Round the size up, and ask for a block big enough to hold it wherever the boundary falls inside. */
    nb = ((bytes + 19) < 31) ? (16) : ((bytes + 19) & (~15));
    m = (char *)func_001ADE68(reent_ptr, (nb + alignment) + 16);
    if (m == 0) {
        return 0;
    }
    /* Step 3. Take the heap's lock. */
    func_001AE898(reent_ptr);
    p = (mchunkptr)(m - 8);
    /* Step 4. If the block does not start on the boundary, find the first boundary inside it, far enough in to leave a
       usable piece in front. Split there and give the front piece back. */
    if (func_001AA7E8((u64)m, alignment) == 0) {
    } else {
        brk = ((char *)(((u32)((m + alignment) - 1)) & (-((s32)alignment)))) - 8;
        if (((long)(brk - ((char *)p))) < 16) {
            brk = brk + alignment;
        }
        newp = (mchunkptr)brk;
        leadsize = brk - ((char *)p);
        newsize = (p->size & (~3)) - leadsize;
        newp->size = newsize | 1;
        ((mchunkptr)(((char *)newp) + newsize))->size |= 1;
        p->size = (p->size & 1) | leadsize;
        func_001B2EB8(reent_ptr, ((char *)p) + 8);
        p = newp;
    }
    /* Step 5. If what is left is more than needed by a usable amount, split off the end and give that back too. */
    remainder_size = ((p->size & (~3)) < nb) ? (-((long)((u32)(nb - (p->size & (~3))))))
                                             : ((long)((u32)((p->size & (~3)) - nb)));
    if (remainder_size >= 16) {
        remainder = (mchunkptr)(((char *)p) + nb);
        remainder->size = remainder_size | 1;
        p->size = (p->size & 1) | nb;
        func_001B2EB8(reent_ptr, ((char *)remainder) + 8);
    }
    /* Step 6. Let go of the lock and return the block. */
    func_001AE918(reent_ptr);
    return ((char *)p) + 8;
}
