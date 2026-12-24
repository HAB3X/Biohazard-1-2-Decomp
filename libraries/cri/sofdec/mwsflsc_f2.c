// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsflsc_f2.c */
/* CRI Sofdec player: what its list of files to play (LSC) is doing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define MWSFLSC_GetStat func_001626B8
#define MWSFLSC_GetStmRdSct func_00162718
#define MWSFLSC_GetStmStat func_00162700
#include "cri/mwply.h"
#include "cri/lsc.h"

/* Gives the state of a player's file queue.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStat
int MWSFLSC_GetStat(MwsfdPly *ply) {
    return LSC_GetStat(ply->lsc);
}

/* Gives the name of the queue entry with a given number.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmFname
char *MWSFLSC_GetStmFname(MwsfdPly *ply, int id) {
    return LSC_GetStmFname(ply->lsc, id);
}

/* Says whether one queue entry is waiting, being read or finished.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmStat
int MWSFLSC_GetStmStat(MwsfdPly *ply, int id) {
    return LSC_GetStmStat(ply->lsc, id);
}

/* Gives how many disc blocks of one queue entry have been read.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetStmRdSct
int MWSFLSC_GetStmRdSct(MwsfdPly *ply, int id) {
    return LSC_GetStmRdSct(ply->lsc, id);
}

/* Gives how low the queue's stock of data may fall before reading carries on.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c MWSFLSC_GetFlowLimit
void MWSFLSC_GetFlowLimit(MwsfdPly *ply, int *min) {
    *min = LSC_GetFlowLimit(ply->lsc);
}
