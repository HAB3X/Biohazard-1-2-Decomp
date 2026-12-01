/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/lobby_client_cnet_small.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, lobby client (cnet)). */
#include "mh1/lbnet.h"

s32 func_005592E0(u16 *arg0);

s32 func_005592E0(u16 *arg0) {
    *arg0 = CNET_F1(u16, 0x488C);
    return 0;
}
