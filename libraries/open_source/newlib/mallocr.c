// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > mallocr.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/mallocr.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_mallocr.h"
#include "libc/newlib_stdio.h"
#define RARG struct _reent *reent_ptr,
#define RCALL reent_ptr,
#define MALLOC_LOCK __malloc_lock(reent_ptr)
#define MALLOC_UNLOCK __malloc_unlock(reent_ptr)
#define check_malloced_chunk(P, N)
#define next_bin(b) ((mbinptr)((char *)(b) + 2 * sizeof(mbinptr)))
#define prev_bin(b) ((mbinptr)((char *)(b) - 2 * sizeof(mbinptr)))
#define first(b) ((b)->fd)
#define last(b) ((b)->bk)
#define SMALLBIN_WIDTH 8
#define MAX_SMALLBIN (MAX_SMALLBIN_SIZE / SMALLBIN_WIDTH) - 1
#define is_small_request(nb) (nb < MAX_SMALLBIN_SIZE - SMALLBIN_WIDTH)

#define clear_last_remainder \
  (last_remainder->fd = last_remainder->bk = last_remainder)

void malloc_extend_top(struct _reent *, INTERNAL_SIZE_T);

#define long_sub_size_t(x, y) ( (x < y) ? -((long)(y - x)) : (x - y) );

void malloc_extend_top(RARG INTERNAL_SIZE_T nb);

/* The main routine of the C library's memory pool (the worker behind malloc): finds a free block big enough for a
   request. Free blocks are kept in lists by size ("bins"), so a block of the right size is found without searching
   everything.
   In: the library's working record; `bytes`, the size wanted. Out: the block, or 0 when there is no memory.
   Step map: 1 a free block of exactly the right size; 2 the piece left over from the last split; 3 the smallest bigger
   block, split in two; 4 the unused top of the pool, grown from the system if need be.
   Name: newlib's own name, as Digimon World 4's decomp has it. malloc, calloc and realloc call it, so it runs
   whenever the game asks this pool for memory.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/mallocr.c _malloc_r
void *_malloc_r(RARG size_t bytes)  {

  mchunkptr victim;                  /* the free block being looked at or chosen */
  INTERNAL_SIZE_T victim_size;       /* its size in bytes */
  int       idx;                     /* which size list ("bin") is being looked at */
  mbinptr   bin;                     /* that list */
  mchunkptr remainder;               /* the piece left over when a block is split */
  long      remainder_size;          /* its size in bytes */
  int       remainder_index;         /* the list it belongs in */
  unsigned long block;               /* one bit (binary digit) per group of lists; set: the group may have blocks */
  int       startidx;                /* the first list of the group being looked at */
  mchunkptr fwd;                     /* working places for linking a block into a list */
  mchunkptr bck;
  mbinptr q;                         /* a working place */

  /* The request plus the block's size header, rounded up to the pool's step (request2size). */
  INTERNAL_SIZE_T nb  = request2size(bytes);

  MALLOC_LOCK;


  /* Step 1. Look in the list for the request's own size. A small request takes any block there. A large one walks its
     list: an exact fit is taken; a block that is too big ends the walk. */
  if (is_small_request(nb))
  {
    idx = smallbin_index(nb); 


    q = bin_at(idx);
    victim = last(q);

    if (victim != q)
    {
      victim_size = chunksize(victim);
      unlink(victim, bck, fwd);
      set_inuse_bit_at_offset(victim, victim_size);
      check_malloced_chunk(victim, nb);
      MALLOC_UNLOCK;
      return chunk2mem(victim);
    }

    idx += 2;

  }
  else
  {
    idx = bin_index(nb);
    bin = bin_at(idx);

    for (victim = last(bin); victim != bin; victim = victim->bk)
    {
      victim_size = chunksize(victim);
      remainder_size = long_sub_size_t(victim_size, nb);
      
      if (remainder_size >= (long)MINSIZE)
      {
        --idx;
        break;   
      }

      else if (remainder_size >= 0)
      {
        unlink(victim, bck, fwd);
        set_inuse_bit_at_offset(victim, victim_size);
        check_malloced_chunk(victim, nb);
	MALLOC_UNLOCK;
        return chunk2mem(victim);
      }
    }

    ++idx; 

  }


  /* Step 2. Try the piece left over from the last split: split it again if it is big enough, take it whole if it just
     fits, otherwise file it in its list. */
  if ( (victim = last_remainder->fd) != last_remainder)
  {
    victim_size = chunksize(victim);
    remainder_size = long_sub_size_t(victim_size, nb);

    if (remainder_size >= (long)MINSIZE)
    {
      remainder = chunk_at_offset(victim, nb);
      set_head(victim, nb | PREV_INUSE);
      link_last_remainder(remainder);
      set_head(remainder, remainder_size | PREV_INUSE);
      set_foot(remainder, remainder_size);
      check_malloced_chunk(victim, nb);
      MALLOC_UNLOCK;
      return chunk2mem(victim);
    }

    clear_last_remainder;

    if (remainder_size >= 0)
    {
      set_inuse_bit_at_offset(victim, victim_size);
      check_malloced_chunk(victim, nb);
      MALLOC_UNLOCK;
      return chunk2mem(victim);
    }


    frontlink(victim, victim_size, remainder_index, bck, fwd);
  }

  /* Step 3. Go through the lists of bigger blocks, smallest first, skipping groups of lists known to be empty. The
     first block found is split (the rest becomes the new leftover piece), or taken whole when the rest would be too
     small to stand alone. */
  if ( (block = idx2binblock(idx)) <= binblocks)  
  {

    /* Jump to the first group of lists marked as possibly holding blocks. */
    if ( (block & binblocks) == 0) 
    {
      /* force to an even block boundary */
      idx = (idx & ~(BINBLOCKWIDTH - 1)) + BINBLOCKWIDTH;
      block <<= 1;
      while ((block & binblocks) == 0)
      {
        idx += BINBLOCKWIDTH;
        block <<= 1;
      }
    }
      
    for (;;)  
    {
      startidx = idx;
      q = bin = bin_at(idx);

      do
      {

        for (victim = last(bin); victim != bin; victim = victim->bk)
        {
          victim_size = chunksize(victim);
          remainder_size = long_sub_size_t(victim_size, nb);

          if (remainder_size >= (long)MINSIZE)
          {
            remainder = chunk_at_offset(victim, nb);
            set_head(victim, nb | PREV_INUSE);
            unlink(victim, bck, fwd);
            link_last_remainder(remainder);
            set_head(remainder, remainder_size | PREV_INUSE);
            set_foot(remainder, remainder_size);
            check_malloced_chunk(victim, nb);
	    MALLOC_UNLOCK;
            return chunk2mem(victim);
          }

          else if (remainder_size >= 0)
          {
            set_inuse_bit_at_offset(victim, victim_size);
            unlink(victim, bck, fwd);
            check_malloced_chunk(victim, nb);
	    MALLOC_UNLOCK;
            return chunk2mem(victim);
          }

        }

       bin = next_bin(bin);

       if (idx < MAX_SMALLBIN)
         {
           bin = next_bin(bin);
           ++idx;
         }
      } while ((++idx & (BINBLOCKWIDTH - 1)) != 0);

      /* Nothing fitted in this group: when every list of the group is empty, clear the group's mark. */
      do
      {
        if ((startidx & (BINBLOCKWIDTH - 1)) == 0)
        {
          binblocks &= ~block;
          break;
        }
        --startidx;
       q = prev_bin(q);
      } while (first(q) == q);

      /* Move on to the next marked group, or stop when there is none. */
      if ( (block <<= 1) <= binblocks && (block != 0) ) 
      {
        while ((block & binblocks) == 0)
        {
          idx += BINBLOCKWIDTH;
          block <<= 1;
        }
      }
      else
        break;
    }
  }


  /* Step 4. Nothing free fits: cut the block from the unused top of the pool, first asking the system for more memory
     if the top is too small. */
  remainder_size = long_sub_size_t(chunksize(top), nb);
  if (chunksize(top) < nb || remainder_size < (long)MINSIZE)
  {

    malloc_extend_top(RCALL nb);
    remainder_size = long_sub_size_t(chunksize(top), nb);
    if (chunksize(top) < nb || remainder_size < (long)MINSIZE)
    {
      MALLOC_UNLOCK;
      return 0; /* still too small: no memory */
    }
  }

  victim = top;
  set_head(victim, nb | PREV_INUSE);
  top = chunk_at_offset(victim, nb);
  set_head(top, remainder_size | PREV_INUSE);
  check_malloced_chunk(victim, nb);
  MALLOC_UNLOCK;
  return chunk2mem(victim);

}
