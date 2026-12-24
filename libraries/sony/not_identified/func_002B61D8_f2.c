// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B61D8_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B61D8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceMc2Chdir func_00182068
#define sceMc2Sync2 func_00181D30
#include "other/status_report_wrapper.h"

/* Runs sceMc2ChdirAsync and waits for its result. */
// src: SYPHON src/lib/func_002B61D8.c sceMc2Chdir
DEFINE_STATUS_REPORT_WRAPPER(sceMc2Chdir, func_00181710)
