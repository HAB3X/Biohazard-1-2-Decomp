// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdana_scan2.c */
/* CRI Sofdec stream analysis: trying the kinds of stream in turn.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfd_ob.h" /* Outbreak's layout */

void sfcre_SetDflCreInf(SfdAnaInf *inf);
int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);
int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);

/* Describes a stretch of data by trying it, in turn, as a full movie file, a bare picture stream, ADX sound and MPEG
   sound.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyCreInf
void sfcre_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf) {
    sfcre_SetDflCreInf(inf);
    if (sfcre_AnalyMps(buf, size, inf) != 0) {
        return;
    }
    if (sfcre_AnalyMpv(buf, size, inf) != 0) {
        return;
    }
    if (sfcre_AnalyAdx(buf, size, inf) != 0) {
        return;
    }
    if (sfana_ChkMpa(buf, size, inf) != 0) {    /* match: without this test the call becomes a jump */
        return;
    }
}
