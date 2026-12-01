// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6018.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002B5160 sceMc2UnformatAsync
#include "syphon/status_report_wrapper.h"


// src: SYPHON src/lib/func_002B6018.c sceMc2Unformat
DEFINE_STATUS_REPORT_WRAPPER(sceMc2Unformat, func_002B5160)
