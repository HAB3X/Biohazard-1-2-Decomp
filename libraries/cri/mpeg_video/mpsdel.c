// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpsdel.c */
/* Written from Outbreak's code; the start code kinds are those of dw4/cri/mps.h.
   Words used here: a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a
   header is the short description in front of each part of a movie (the whole movie, a group of pictures, one picture).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/mps.h"

/* Says what kind of marker stands at a place in a movie file. Every marker is the bytes 0, 0, 1 and a kind byte. Out:
   a code for a pack header, a system header, the end of the file, or a packet (private data, padding, sound or
   pictures); 0 for anything else.
   Games: Both games.
   Versions: Japanese. */
int MPSDEL_CheckDelim(unsigned char *p) {
    unsigned int code;

    code = p[0];
    code <<= 8;
    code |= p[1];
    code <<= 8;
    code |= p[2];
    code <<= 8;
    code |= p[3];
    switch (code) {
    case 0x1BA:
        return MPS_SC_PACK;
    case 0x1BB:
        return MPS_SC_SYSHDR;
    case 0x1B9:
        return MPS_SC_END;
    case 0x1BD:
    case 0x1BE:
    case 0x1BF:
        return MPS_SC_PES;
    }
    return (code - 0x1C0 < 0x30) << 18;
}
