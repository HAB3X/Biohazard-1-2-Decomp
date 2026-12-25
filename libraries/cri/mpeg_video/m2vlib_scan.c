// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vlib_scan.c */
/* CRI M2V movie decoder: its table of handles.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   Words used here: the MPEG-2 decoder (M2V) is the picture decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern M2vLibWork m2vlib_libwork;

/* Marks every MPEG-2 decoder as free. m2v_Init calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2vlib_InitObjTbl
void m2vlib_InitObjTbl(void) {
    int i;
    int n = m2vlib_libwork.nobj;
    M2vObj *hn = m2vlib_libwork.obj;

    for (i = 0; i < n; i++) {
        hn->stat = 1; /* free */
        hn++;
    }
}

/* Finds an MPEG-2 decoder record that is not in use. Out: the decoder, or 0. M2V_Create calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 2 also has its own copy in m2vlib_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2vlib_SearchFreeHn
M2vObj *m2vlib_SearchFreeHn(void) {
    M2vObj *hn = m2vlib_libwork.obj;
    int i;

    for (i = 0; i < m2vlib_libwork.nobj; i++, hn++) {
        if (hn->stat == 1) { /* free */
            return hn;
        }
    }
    return 0;
}

/* Sets one numbered hook in every MPEG-2 decoder in use (a hook is a function the decoder runs at a set moment; see
   m2v_SetCond). In: `no`, which hook (0 to 15); `fn`, the function. m2v_SetCond calls it when no decoder is given.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2vlib_SetCondAll
void m2vlib_SetCondAll(int no, M2vCondFn fn) {
    M2vObj *hn;
    int n;
    int i;

    n = m2vlib_libwork.nobj;
    hn = m2vlib_libwork.obj;
    for (i = 0; i < n; i++) {
        if (hn->stat == 2) { /* in use */
            hn->cond[no] = fn;
        }
        hn++;
    }
}
