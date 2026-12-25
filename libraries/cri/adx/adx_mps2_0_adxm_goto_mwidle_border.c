// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_goto_mwidle_border.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_mps2.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names; where Outbreak's name differs, a #define line near the top swaps it in. The donor file's other parts
   are only declared here (named, without their code). The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define adxm_id_mwidle adxm_id_usridle
#define adxm_save_tprm D_001F29E4
#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#if defined(TARGET_PS2)

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

#else

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

#endif
#if defined(TARGET_PS2)
#else
#endif

void adxm_goto_svr_border(Sint32 tid, Sint32 priority);


/* Lets the game's idle job inside the sound library (the "user idle" job) run up to its next handover point: the place
   in its loop where it reports that it has got there (see adxm_goto_svr_border, which does the work). No function in
   the game calls it by name.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_goto_mwidle_border (the same bytes as this function, under the donor's name)
void adxm_goto_usridle_border()  {
    adxm_goto_svr_border(adxm_id_mwidle, adxm_save_tprm[6]);
}

#if defined(TARGET_PS2)
#else
#endif
