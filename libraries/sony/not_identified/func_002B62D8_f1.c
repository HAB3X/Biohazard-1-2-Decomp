// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B62D8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B62D8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "other/status_report_wrapper.h"

/* Runs sceMc2GetEntSpaceAsync and waits for its result. */
// src: SYPHON src/lib/func_002B62D8.c sceMc2GetEntSpace
DEFINE_STATUS_REPORT_WRAPPER(sceMc2GetEntSpace, sceMc2GetEntSpaceAsync)
