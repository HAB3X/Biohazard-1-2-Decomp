/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netaq/aq_leaf.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* Small functions of the AQ session layer (netaq), decompiled by hand. */
#include "mh1/types.h"
void *memcpy(void *, const void *, int);
extern u8 D_00306390[];

/* Copies the 0x10 saved option bytes to dst. */
void copy_saved_option_bytes(void *dst) {
    memcpy(dst, D_00306390, 0x10);
}
