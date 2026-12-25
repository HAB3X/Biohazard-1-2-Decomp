/* FILE 2 ONLY | engine > starting up > sys_f2.c */
/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/engine/starting_up/sys.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's.
   Games: File 2 only.
   Versions: Japanese. */
#include "system.h"

/* Gs_FinishInitPhaseF2: notes that the graphics have finished being set up: File 2's copy of File 1's
   flInitPhaseFinished. It stores 2 in the graphics state (bufState), which is "set-up done"; the drawing code checks
   it before drawing. Gs_InitRenderState calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 0x0018D890
void Gs_FinishInitPhaseF2(void) {
    flPs2State.bufState = 2;
}
