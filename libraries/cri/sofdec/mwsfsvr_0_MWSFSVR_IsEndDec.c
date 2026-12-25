// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_IsEndDec.c */
/* CRI Sofdec server: whether decoding has ended.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Says whether no movie decoder is under way. It asks SFD_GetSvrStat for the decoders' overall state; state 1 counts
   every decoder in states 1 to 5 (getting ready, on standby or playing), not only playing ones. Out: 1 when none is
   under way (all stopped, ended or failed, or none made), 0 when one is. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_IsEndDec
int MWSFSVR_IsEndDec(void) {
    return SFD_GetSvrStat() != 1;
}
