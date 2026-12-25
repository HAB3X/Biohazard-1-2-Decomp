// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdfrm.c */
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdfrm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define fn_12_2D470 SFD_GetSofdecHeader
#define fn_12_32EAC SFH_IsSfdHeader
#define fn_12_330E0 SFH_Destroy
#define fn_12_3310C SFH_Create
#define mwsffrm_AnalyMaxFrmNum mwsffrm_AnalyTotalFrm
#include "cri/mwply_2.h"

typedef struct SFHHandle SFHHandle;

extern int fn_12_2D470(SfdHandle *sfd, void **data, u32 *size);
extern SFHHandle *fn_12_3310C(const void *data, u32 size);
extern void fn_12_330E0(SFHHandle *header);
extern int fn_12_32EAC(SFHHandle *header, int *result);

int mwsffrm_AnalyMaxFrmNum(SFHHandle *header);

/* Gives how many pictures the movie being played has, read from the header at the start of its data. Out: the count;
   -1 when the header is not there yet or is not readable. (The fn_12_ names are the donor's; the #define lines at the
   top give them CRI's names, shown in each step.) No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdfrm.c fn_12_3379C (the same bytes as this function, under the donor's name)
int mwPlyGetTotalFrmNum(MwsPlayer *player) {
    u32 size;
    void *data;
    int is_header;
    int result;
    SFHHandle *header;

    /* SFD_GetSofdecHeader: where the decoder keeps the movie's header, and its length in bytes. */
    if (fn_12_2D470(player->sfd, &data, &size) != 0) {
        return -1;
    }
    /* A header is at least 0x800 bytes (2,048, one disc block). */
    if (size < 0x800 || data == 0) {
        return -1;
    }
    /* SFH_Create: a header reader over it. */
    header = fn_12_3310C(data, size);
    if (header == 0) {
        return -1;
    }
    /* SFH_IsSfdHeader: check it is a movie header; SFH_Destroy frees the reader again. */
    if (fn_12_32EAC(header, &is_header) == 0 || is_header == 0) {
        fn_12_330E0(header);
        return -1;
    }
    /* mwsffrm_AnalyTotalFrm: count the pictures; then free the reader. */
    result = mwsffrm_AnalyMaxFrmNum(header);
    fn_12_330E0(header);
    return result;
}
