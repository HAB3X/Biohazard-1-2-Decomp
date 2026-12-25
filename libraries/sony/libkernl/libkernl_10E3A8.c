// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > libkernl_10E3A8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libkernl/libkernl_10E3A8.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */
#if 0 /* merge_units */
#endif /* merge_units */
#undef Deci2Call /* merge_units */

typedef struct { int size; int count; unsigned char* rd; unsigned char* wr; unsigned char buf[1]; } Ring_0010E4E8;

extern Ring_0010E4E8 D_0023CF80;

/* Sets up the empty ring-shaped waiting line that holds debug text typed by a developer. In: `size`, how many
   characters it holds. Out: the line's record.
   sceTtyInit calls it once, when the debug text channel is first used.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libkernl/libkernl_10E3A8.c QueueInit
Ring_0010E4E8* QueueInit(int size)  {
    Ring_0010E4E8* r = &D_0023CF80;
    r->count = 0;
    r->wr = r->buf;
    r->rd = r->buf;
    r->size = size;
    return r;
}
