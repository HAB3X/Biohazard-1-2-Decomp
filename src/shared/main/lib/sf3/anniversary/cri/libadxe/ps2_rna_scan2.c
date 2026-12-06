// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define PS2RNA_FinishIopSnd initialize_remote_PS2RNA_service_through_RPC_0c_candidate
#include "sf3/private/libadxe/structs_ob.h" /* Outbreak's layout */
#include "sf3/common.h"
#include "sf3/private/libadxe/dtr.h"
#include "sf3/private/libadxe/dtx.h"
#include "sf3/private/libadxe/ps2_rna.h"
#include "sf3/private/libadxe/rna_crs.h"
#include "sf3/private/libadxe/sjr_clt.h"
#include "sf3/private/libadxe/sjx.h"
#include "sf3/private/libadxe/structs.h"
#include "sf3/cri_adxt.h"
#include "sf3/eekernel.h"
#include "sf3/sifdev.h"
#include "sf3/string.h"

extern ;

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_FinishIopSnd
void PS2RNA_FinishIopSnd()  {
    DTX_CallUrpc(12, /* Outbreak's request number */  NULL, 0, NULL, 0);
}
