// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmpeg > _sceMpegError1_f2.c */
/* Sony's MPEG library (libmpeg): an error message with one number in it.
   From Dark Ages of the Rose's decomp (kira-502/dotr-decomp, CC0): src/sdk/libcdvd_1.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/common_4.h"

void _sceMpegError(void *dec, char *msg);

/* Reports a movie decoding error whose message has one number in it. In: `dec`, the decoder; the message with a place
   for the number; the number.
   Games: File 2 only.
   Versions: Japanese. */
// src: DOTR src/sdk/libcdvd_1.c _Error1
void _sceMpegError1(void *dec, const char *fmt, s32 detail) {
    char msg[0x100];
    sprintf(msg, fmt, detail);
    _sceMpegError(dec, msg);
}
