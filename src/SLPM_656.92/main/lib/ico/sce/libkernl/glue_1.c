// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define close func_001149D0
#include "ico/eeregs.h"
#include "ico/eekernel.h"
#include "ico/errno.h"
#include "ico/signal.h"
#include "ico/stat.h"
#include "ico/unistd.h"
#include "ico/libkernl_internal.h"

// src: ICO sce/libkernl/glue.c close
int close(int fd)  {
    return -1;
}

// src: ICO sce/libkernl/glue.c getpid
int f2_func_00178840(void)  {
    return 1;
}
