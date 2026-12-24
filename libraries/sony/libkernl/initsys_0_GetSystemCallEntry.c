// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > initsys_0_GetSystemCallEntry.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/initsys.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

extern int *_SyscallEntry;

int Copy_kernel_wrapper_candidate_0011D468(void *dst, void *src, int size);

/* Reads, from the console's built-in program, the address of the routine that handles one of its numbered requests.
   The start-up repairs use it. In: `number`, the request. Out: the routine's address.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/initsys.c GetSystemCallEntry
void *GetSystemCallEntry(int number)  {
    void *entry;
    Copy_kernel_wrapper_candidate_0011D468(&entry, _SyscallEntry + number, 4);
    return entry;
}
