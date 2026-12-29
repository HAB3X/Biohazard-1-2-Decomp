// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdfrm.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdfrm.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/mwply_2.h"

typedef struct SFHHandle SFHHandle;

extern int SFD_GetSofdecHeader(SfdHandle *sfd, void **data, u32 *size);
extern SFHHandle *SFH_Create(const void *data, u32 size);
extern void SFH_Destroy(SFHHandle *header);
extern int SFH_IsSfdHeader(SFHHandle *header, int *result);

int mwsffrm_AnalyTotalFrm(SFHHandle *header);

/* Gives how many pictures the movie being played has, read from the header at the start of its data. Out: the count; -1
   when the header is not there yet or is not readable. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: FZERO src/rel/movie_module/mwsfdfrm.c fn_12_3379C (the same bytes as this function, under the donor's name)
int mwPlyGetTotalFrmNum(MwsPlayer *player) {
    u32 size;
    void *data;
    int is_header;
    int result;
    SFHHandle *header;

    /* Where the decoder keeps the movie's header, and its length in bytes. */
    if (SFD_GetSofdecHeader(player->sfd, &data, &size) != 0) {
        return -1;
    }
    /* A header is at least 0x800 bytes (2,048, one disc block). */
    if (size < 0x800 || data == 0) {
        return -1;
    }
    /* A header reader over it. */
    header = SFH_Create(data, size);
    if (header == 0) {
        return -1;
    }
    /* Check it is a movie header; if not, free the reader again. */
    if (SFH_IsSfdHeader(header, &is_header) == 0 || is_header == 0) {
        SFH_Destroy(header);
        return -1;
    }
    /* Count the pictures; then free the reader. */
    result = mwsffrm_AnalyTotalFrm(header);
    SFH_Destroy(header);
    return result;
}
