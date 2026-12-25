// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6218_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6218.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "other/status_report_wrapper.h"

/* Runs sceMc2GetDirAsync and waits for its result. */
// src: SYPHON src/lib/func_002B6218.c sceMc2GetDir
DEFINE_STATUS_REPORT_WRAPPER(sceMc2GetDir, sceMc2GetDirAsync)
