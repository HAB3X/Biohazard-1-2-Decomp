// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > func_00198768.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/ntgui2eu/sdk/libusbkb/func_00198768.c. The functions below compile to the same bytes as Outbreak's,
   under the game's names for them. Everything else of the file is a declaration here. The answer area RDATA is in
   include/sdk/libusbkb.h. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libusbkb.h"

/* Finishes a "which USB port is this keyboard in" request (request 3; SetResult runs it, though nothing in the game
   sends that request): copies the driver's 7-byte answer to where sceUsbKbGetLocation was told to put it, unless the
   answer is marked as failed. Out: 0 when copied, -1 when the answer is a failure. Name: from Monster Hunter's symbol
   list.
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libusbkb/SetResult_GetLocation.c SetResult_GetLocation
int SetResult_GetLocation(void) {
    int left;
    unsigned char *from;
    unsigned char *to;
    unsigned char byte;

    from = RDATA;
    to = USBKB_result;
    /* A seventh byte (byte 6) other than 0 marks a failed answer. */
    if (RDATA[6] != 0) {
        return -1;
    }
    /* Copy the seven bytes, 0 to 6: `left` counts down from 6 and the copy stops after 0. */
    left = 6;
    do {
        byte = *from;
        left -= 1;
        from += 1;
        *to = byte;
        to += 1;
    } while (left >= 0);
    return 0;
}
