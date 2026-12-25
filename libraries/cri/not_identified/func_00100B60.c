// cc: mwcps2-3.0.3-020716 -O4,p -sdatathreshold 0 -char signed
/* BOTH GAMES | libraries > cri > not identified > func_00100B60.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/main/func_00100B60.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libgcc/types_7.h"
typedef void (*FuncListFn)(void);

/* Runs every start-up function in a list, in order. Programs written in C++ (a later form of the C language) keep such
   a list, to set up their shared data before the program proper starts. Runs as an overlay (a part of the game loaded
   into memory when needed) starts up (MWo3_Init). In: `begin`, `end`, the list.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/main/func_00100B60.c FunctionList_CallEach (the same bytes as this function, under the donor's name)
void __initialize_cpp_rts(FuncListFn* begin, FuncListFn* end) {
    FuncListFn* p;
    for (p = begin; p < end; p++) {
        (*p)();
    }
}
