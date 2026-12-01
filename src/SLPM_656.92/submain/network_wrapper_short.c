/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/network_wrapper_short.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, network wrapper). */
#include "mh1/types.h"
int flPS2DmaWait();
int func_001B9140();
int flPS2DeleteAllVramList();

void func_0034C200(void);

void func_0034C200(void) {
    flPS2DmaWait();
    func_001B9140(1);
    flPS2DeleteAllVramList();
}
