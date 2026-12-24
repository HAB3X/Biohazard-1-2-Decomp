// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_00198768.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libusbkb/func_00198768.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "http/m2c.h"

extern u8 *D_00322818;
extern char RDATA[];


/* Copies a 7-byte answer from the keyboard driver into the library's own memory, unless the answer is marked as
   failed. Out: 0 when copied, -1 when the answer is a failure.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/SetResult_GetLocation.c SetResult_GetLocation
s32 SetResult_GetLocation(void) {
    s32 var_a1;
    u8 *var_a0;
    u8 *var_v1;
    u8 temp_v0;

    var_a0 = ((void *)RDATA);
    var_v1 = D_00322818;
    /* A non-zero seventh byte marks a failed answer. */
    if (M2C_FIELD(((void *)RDATA), u8 *, 6) != 0) {
        return -1;
    }
    /* Copy the seven bytes. */
    var_a1 = 6;
    do {
        temp_v0 = *var_a0;
        var_a1 -= 1;
        var_a0 += 1;
        *var_v1 = temp_v0;
        var_v1 += 1;
    } while (var_a1 >= 0);
    return 0;
}
