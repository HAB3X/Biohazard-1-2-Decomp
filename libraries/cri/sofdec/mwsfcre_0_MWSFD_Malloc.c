// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfcre_0_MWSFD_Malloc.c */
/* CRI Sofdec player, creation: taking memory.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

#define MWSFD_MALLOC_MAX 32

extern char E2053001_MWSFD_Malloc_cnt_over[];
void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);
void *mwsfcre_UsrMalloc(int size);
int mwsfcre_IncMallocCnt(MwsfdPly *ply);

/* Takes a block of memory for a movie player, from its work area if it has one, otherwise through the game's
   function, and notes the block so it can be given back later. `size` is in bytes. Out: the block, or 0 when there is
   none, the size is negative, or the player already holds its limit of blocks (reported). mwsfcre_CreateSfd and the
   other set-up steps call it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfcre.c MWSFD_Malloc
void *MWSFD_Malloc(MwsfdPly *ply, int size) {
    void *block;

    if (ply->mallocCnt >= MWSFD_MALLOC_MAX) {
        MWSFSVM_Error(E2053001_MWSFD_Malloc_cnt_over);
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    if (ply->pool.base != 0) {
        block = mwsfcre_OrgMalloc(ply, size);
    } else {
        block = mwsfcre_UsrMalloc(size);
    }
    if (block != 0) {
        ply->mallocBlk[ply->mallocCnt] = block;
        mwsfcre_IncMallocCnt(ply);
    }
    return block;
}
