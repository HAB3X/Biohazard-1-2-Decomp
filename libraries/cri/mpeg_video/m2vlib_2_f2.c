// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > m2vlib_2_f2.c */
/* CRI M2V movie decoder: freeing a handle and setting conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define mpvhook_MbCbFn invoke_installed_M2V_default_noop_hook_or_zero_candidate
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/mpv.h"

extern M2vLibWork m2vlib_libwork;

void m2vlib_SetCondAll(int no, M2vCondFn fn);

/* Gives a movie header reader back. A record that is not a valid reader is an error (0xFF030201).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2v_Destroy
void m2v_Destroy(M2vObj *hn) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    hn->stat = 1;
}

/* Sets one of a movie header reader's numbered settings, each of which is a function. With no reader given, the
   setting is changed for the library and every reader in use. In: `hn`, the reader or 0; `no`, which setting; `fn`.
   Setting 8 with no function gets the stand-in. A record that is not a valid reader is an error (0xFF030202).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2v_SetCond
void m2v_SetCond(M2vObj *hn, int no, M2vCondFn fn) {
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
