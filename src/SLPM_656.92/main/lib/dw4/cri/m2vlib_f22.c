// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mpvhook_MbCbFn invoke_installed_M2V_default_noop_hook_or_zero_candidate
#include "dw4/cri/m2v_ob.h" /* Outbreak's layout */
#include "dw4/cri/m2v.h"
#include "dw4/string.h"
#include "dw4/cri/mpv.h"

extern M2vLibWork m2vlib_libwork;

void m2vlib_SetCondAll(int no, M2vCondFn fn);

// src: DW4 src/cri/m2vlib.c M2V_Destroy
void M2V_Destroy(M2vObj *hn)  {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    hn->stat = 1;
}

// src: DW4 src/cri/m2vlib.c M2V_SetCond
void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn)  {
    M2vCondFn *cond;

    if (no == 8 && fn == 0) {
        fn = mpvhook_MbCbFn;
    }
    if (hn == 0) {
        m2vlib_SetCondAll(no, fn);
        cond = m2vlib_libwork.cond;
    } else {
        if (M2VLIB_CheckHn(hn) != 0) {
            M2VERR_SetCode(0, 0xFF030202);
            return;
        }
        cond = hn->cond;
    }
    cond[no] = fn;
}

void m2vlib_SetCondAll(int no, M2vCondFn fn);

int M2VLIB_CheckHn(M2vObj *hn);
