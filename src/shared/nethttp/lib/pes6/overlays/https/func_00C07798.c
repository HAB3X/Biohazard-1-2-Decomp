// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C07798.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00C07798 sceHTTPFreeURI
#define func_00C0B7D0 xfree
#include "pes6/https/client_state.h"

// src: PES6 src/overlays/https/func_00C07798.c func_00C07798
s32 func_00C07798(HttpAddress *address) {
    if (!address)
        return 0;
    if (address->component[0])
        func_00C0B7D0(address->component[0]);
    if (address->component[1])
        func_00C0B7D0(address->component[1]);
    if (address->component[2])
        func_00C0B7D0(address->component[2]);
    if (address->component[3])
        func_00C0B7D0(address->component[3]);
    if (address->suffix[0])
        func_00C0B7D0(address->suffix[0]);
    if (address->suffix[1])
        func_00C0B7D0(address->suffix[1]);
    func_00C0B7D0(address);
    return 0;
}
