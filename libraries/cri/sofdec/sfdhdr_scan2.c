// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdhdr_scan2.c */
/* CRI Sofdec headers (SFHDS): reading the movie's header.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"

void sfhds_SetHdrSeek(SfdPly *hn);
void sfhds_SetMvInf(SfdPly *hn);

/* Stores a movie's header in the decoder the first time one is seen: copies up to 2,048 bytes, reads the values out,
   copies the track counts into the decoder's movie details and keeps a copy for jumping. Out: 1 when stored, 0 when the
   decoder already had one. SFHDS_SetHdr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhdr_SetHdr
int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size) {
    int len;
    SfdHdrInf *hdr;

    hdr = &hn->hdr;
    if (hdr->valid != 0) {
        return 0;
    }
    len = size > 2048 ? 2048 : size;
    MEM_Copy(hn->hdr.data, (char *)data, len);
    hdr->size = len;
    SFHDS_ProcessHdr(hdr);
    sfhds_SetMvInf(hn);
    sfhds_SetHdrSeek(hn);
    return 1;
}
