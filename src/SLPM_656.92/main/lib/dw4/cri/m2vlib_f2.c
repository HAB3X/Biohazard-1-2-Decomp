// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define m2vlib_SearchFreeHn m2vlib_SearchFreeHn
#include "dw4/cri/m2v_ob.h" /* Outbreak's layout */
#include "dw4/cri/m2v.h"
#include "dw4/string.h"
#include "dw4/cri/mpv.h"

extern M2vLibWork m2vlib_libwork;

M2vObj *m2vlib_SearchFreeHn(void);

// src: DW4 src/cri/m2vlib.c m2vlib_SearchFreeHn
M2vObj *m2vlib_SearchFreeHn(void)  {
    M2vObj *hn = m2vlib_libwork.obj;
    int i;

    for (i = 0; i < m2vlib_libwork.nobj; i++, hn++) {
        if (hn->stat == 1) {
            return hn;
        }
    }
    return 0;
}
