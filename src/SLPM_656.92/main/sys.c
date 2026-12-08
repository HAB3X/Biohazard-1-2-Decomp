/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/sys.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "sce.h"
#include "kernel.h"
#include "libgraph.h"
#include "ps2mem.h"
#include "cri.h"
#include "system.h"

/* Marks the end of the loading phase of the graphics system. */
// src: MH1 0x0018D890
void func_001A0970(void) {
    flPs2State.bufState = 2;
}
