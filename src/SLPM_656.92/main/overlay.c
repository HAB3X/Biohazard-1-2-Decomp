/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/overlay.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "cri.h"
#include "sce.h"
#include "ps2mem.h"
extern u8 D_0030665A[];     /* (Options) overlay to come back to */

void func_001A8990(u32 ovl);
void func_001A9080(void);

/* Loads SINGLE.BIN/NETAQ.BIN's slot (overlay 4). */
void func_001A9080(void) {
    func_001A8990(5);
    D_0030665A[0] = 5;
}
