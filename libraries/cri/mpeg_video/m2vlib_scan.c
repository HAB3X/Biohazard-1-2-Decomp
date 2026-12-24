// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vlib_scan.c */
/* CRI M2V movie decoder: its table of handles.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern M2vLibWork m2vlib_libwork;

/* Marks every movie header reader as free.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2vlib_InitObjTbl
void m2vlib_InitObjTbl(void) {
    int i;
    int n = m2vlib_libwork.nobj;
    M2vObj *hn = m2vlib_libwork.obj;

    for (i = 0; i < n; i++) {
        hn->stat = 1;
        hn++;
    }
}

/* Finds a movie header reader that is not in use. Out: the reader, or 0.
   Games: Both games; File 2 also has its own copy in m2vlib_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c m2vlib_SearchFreeHn
M2vObj *m2vlib_SearchFreeHn(void) {
    M2vObj *hn = m2vlib_libwork.obj;
    int i;

    for (i = 0; i < m2vlib_libwork.nobj; i++, hn++) {
        if (hn->stat == 1) {
            return hn;
        }
    }
    return 0;
}

/* Sets one numbered setting in every movie header reader in use. In: `no`, which setting; `fn`.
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
        if (hn->stat == 2) {
            hn->cond[no] = fn;
        }
        hn++;
    }
}
