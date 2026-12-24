// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > ps2_rna_scan2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/structs_ob.h" /* Outbreak's layout */
#include "cri/common_11.h"
#include "cri/dtr_2.h"
#include "cri/dtx_2.h"
#include "cri/ps2_rna.h"
#include "cri/rna_crs.h"
#include "cri/sjr_clt.h"
#include "cri/sjx.h"
#include "cri/structs_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/eekernel_7.h"
#include "cri/sifdev_2.h"
#include "cri/string_5.h"

extern ;

/* Tells the second processor's sound program (the console's smaller chip, which plays the sound) to get ready:
   request 12, sent through DTX_CallUrpc. PS2RNA_Init runs it when the sound output starts; PS2RNA_FinishIopSnd
   (ps2_rna.c) sends 13 to shut it down. The name is MH1's for the function at this place in CRI's file.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_FinishIopSnd (the same code, with another number)
void PS2RNA_InitIopSnd()  {
    DTX_CallUrpc(PS2RNA_RPC_INIT_SND, NULL, 0, NULL, 0);
}
