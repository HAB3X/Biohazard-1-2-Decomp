// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > reallocr.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/reallocr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libc/newlib_mallocr.h"
#include "libc/newlib_stdio.h"

#define long_sub_size_t(x, y) ( (long)(x - y) )


/* Changes the size of a block from the C library's memory pool (the worker behind realloc). It tries hard not to move
   the data: it grows the block into free space after it, then before it, and only as a last resort gets a new block
   and copies.
   In: `reent_ptr`, the library's working record; `oldmem`, the block (0 just gets a new one); `bytes`, the new size.
   Out: the block, which may have moved, or 0 when there is no memory (the old block is then untouched).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/reallocr.c _realloc_r
void *_realloc_r(struct _reent *reent_ptr, void *oldmem, unsigned int bytes) {
  INTERNAL_SIZE_T    nb;      /* padded request size */
  mchunkptr oldp;             /* chunk corresponding to oldmem */
  INTERNAL_SIZE_T    oldsize; /* its size */
  mchunkptr newp;             /* chunk to return */
  INTERNAL_SIZE_T    newsize; /* its size */
  void *   newmem;           /* corresponding user mem */
  mchunkptr next;             /* next contiguous chunk after oldp */
  INTERNAL_SIZE_T  nextsize;  /* its size */
  mchunkptr prev;             /* previous contiguous chunk before oldp */
  INTERNAL_SIZE_T  prevsize;  /* its size */
  mchunkptr remainder;        /* holds split off extra space from newp */
  INTERNAL_SIZE_T  remainder_size;   /* its size */
  mchunkptr bck;              /* misc temp for linking */
  mchunkptr fwd;              /* misc temp for linking */
  /* realloc of null is supposed to be same as malloc */
  /* No old block: this is a plain request for memory. */
  if (oldmem == 0) return _malloc_r(reent_ptr, bytes);
  /* Step 1. Lock the pool and look up the block's present size. */
  __malloc_lock(reent_ptr);
  newp    = oldp    = mem2chunk(oldmem);
  newsize = oldsize = chunksize(oldp);
  nb = request2size(bytes);
  /* Step 2. The block must grow. First look at what follows it. */
  if ((long)(oldsize) < (long)(nb))  
  {
    /* Try expanding forward */
    next = chunk_at_offset(oldp, oldsize);
    if (next == top || !inuse(next)) 
    {
      nextsize = chunksize(next);
      /* Forward into top only if a remainder */
      /* The unused top of the pool follows: take what is needed from it and finish. */
      if (next == top)
      {
        if ((long)(nextsize + newsize) >= (long)(nb + MINSIZE))
        {
          newsize += nextsize;
          top = chunk_at_offset(oldp, nb);
          set_head(top, (newsize - nb) | PREV_INUSE);
          set_head_size(oldp, nb);
	  __malloc_unlock(reent_ptr);
          return chunk2mem(oldp);
        }
      }
      /* Forward into next chunk */
      /* A free block follows, and the two together are big enough: join them. */
      else if (((long)(nextsize + newsize) >= (long)(nb)))
      { 
        unlink(next, bck, fwd);
        newsize  += nextsize;
        goto split;
      }
    }
    else
    {
      next = 0;
      nextsize = 0;
    }
    /* Try shifting backwards. */
    /* Step 3. Next look at the block before. If it is free: join it with the block after too, or use it alone, and
       slide the data down to the new start. */
    if (!prev_inuse(oldp))
    {
      prev = prev_chunk(oldp);
      prevsize = chunksize(prev);
      /* try forward + backward first to save a later consolidation */
      if (next != 0)
      {
        /* into top */
        if (next == top)
        {
          if ((long)(nextsize + prevsize + newsize) >= (long)(nb + MINSIZE))
          {
            unlink(prev, bck, fwd);
            newp = prev;
            newsize += prevsize + nextsize;
            newmem = chunk2mem(newp);
            MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
            top = chunk_at_offset(newp, nb);
            set_head(top, (newsize - nb) | PREV_INUSE);
            set_head_size(newp, nb);
	    __malloc_unlock(reent_ptr);
            return newmem;
          }
        }
        /* into next chunk */
        else if (((long)(nextsize + prevsize + newsize) >= (long)(nb)))
        {
          unlink(next, bck, fwd);
          unlink(prev, bck, fwd);
          newp = prev;
          newsize += nextsize + prevsize;
          newmem = chunk2mem(newp);
          MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
          goto split;
        }
      }
      /* backward only */
      if (prev != 0 && (long)(prevsize + newsize) >= (long)nb)  
      {
        unlink(prev, bck, fwd);
        newp = prev;
        newsize += prevsize;
        newmem = chunk2mem(newp);
        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
        goto split;
      }
    }
    /* Must allocate */
    /* Step 4. No room either side: get a new block. */
    newmem = _malloc_r(reent_ptr, bytes);
    if (newmem == 0)  /* propagate failure */
    {
      __malloc_unlock(reent_ptr);
      return 0;
    }
    /* Avoid copy if newp is next chunk after oldp. */
    /* (This can only happen when new chunk is sbrk'ed.) */
    /* If the new block happens to follow the old one directly, just join them. */
    if ( (newp = mem2chunk(newmem)) == next_chunk(oldp)) 
    {
      newsize += chunksize(newp);
      newp = oldp;
      goto split;
    }
    /* Otherwise copy, free, and exit */
    /* Otherwise copy the data across and free the old block. */
    MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
    _free_r(reent_ptr, oldmem);
    __malloc_unlock(reent_ptr);
    return newmem;
  }
 split:  /* split off extra room in old or expanded chunk */
  /* Step 5. Whatever the block now is, cut off any spare room at its end and free that. Unlock. */
  remainder_size = long_sub_size_t(newsize, nb);
  if (remainder_size >= (long)MINSIZE) /* split off remainder */
  {
    remainder = chunk_at_offset(newp, nb);
    set_head_size(newp, nb);
    set_head(remainder, remainder_size | PREV_INUSE);
    set_inuse_bit_at_offset(remainder, remainder_size);
    _free_r(reent_ptr, chunk2mem(remainder)); /* let free() deal with it */
  }
  else
  {
    set_head_size(newp, newsize);
    set_inuse_bit_at_offset(newp, newsize);
  }
  __malloc_unlock(reent_ptr);
  return chunk2mem(newp);
}
