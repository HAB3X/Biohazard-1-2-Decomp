// cc: mwcps2-3.0.3-020716 -O4,p -sdatathreshold 0 -char signed
/* BOTH GAMES | libraries > cri > not identified > func_00100B60.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/main/func_00100B60.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "libgcc/types_7.h"
typedef void (*FuncListFn)(void);

/* Runs every start-up function in a list, in order. C++ programs use this to set up their global objects before the
   program proper starts. In: `begin`, `end`, the list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/main/func_00100B60.c FunctionList_CallEach (the same bytes as this function, under the donor's name)
void __initialize_cpp_rts(FuncListFn* begin, FuncListFn* end) {
    FuncListFn* p;
    for (p = begin; p < end; p++) {
        (*p)();
    }
}
