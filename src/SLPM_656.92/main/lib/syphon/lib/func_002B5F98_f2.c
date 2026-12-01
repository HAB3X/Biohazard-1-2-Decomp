// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B5F98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define sceMc2Sync2 func_00181D30
#include "syphon/status_report_wrapper.h"


// src: SYPHON src/lib/func_002B5F98.c sceMc2GetInfo
DEFINE_STATUS_REPORT_WRAPPER(sceMc2GetInfo, sceMc2GetInfoAsync)
