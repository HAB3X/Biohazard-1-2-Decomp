// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > m2vlib_2_f2.c */
/* CRI M2V movie decoder: freeing a handle and setting conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   Words used here: error numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/mpv.h"

extern M2vLibWork m2vlib_libwork;

void m2vlib_SetCondAll(int no, M2vCondFn fn);

/* Gives a movie decoder's record back, when a movie ends. A record that is not a valid decoder is reported as error
   0xFF030201 (CRI's code for "bad decoder record"). The picture decoder reaches it through its hook table (filled by
   mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2v_Destroy
void m2v_Destroy(M2vObj *hn) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    hn->stat = 1; /* free */
}

/* File 2's copy of m2v_SetCond (m2vlib.c): sets one of a movie decoder's numbered hooks, functions the decoder runs at
   set moments while it unpacks a picture. In: `hn`, the decoder's record, or 0 for the library and every decoder in
   use; `no`, which hook (0 to 15); `fn`, the function, or 0. Hook 8 gets mpvhook_MbCbFn when 0 is given. A bad record
   is reported as error 0xFF030202. The picture decoder reaches it through its hook table (filled by mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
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
