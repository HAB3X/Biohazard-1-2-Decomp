// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf_scan.c */
/* CRI Sofdec user output element: where its outputs go.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The words these comments use are explained in libraries/README.md. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFAINF_SLOT 8

void sfuo_SetUoch(SfdUoch *out, SfdSj *sj, void (*begin)(void *hn, int id), void (*end)(void *arg, int id),
                  void *arg);

/* Sends one of a movie's 3 extra outputs (`index`, 0 to 2) into a pipe (`sj`), with a function to call as each piece
   ends (`end`) and a value for it (`arg`). Out: 0; error 0xFF000192 (part 0x00, the movie decoder) for a decoder record
   that is not real or not in use; error 0xFF000602 when the extra-output stage has no input area. Each error is
   recorded and given back. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/sfdainf.c SFD_SetSystemUsrSj
int SFD_SetSystemUsrSj(SfdPly *hn, int index, SfdSj *sj, void (*end)(void *arg, int id), void *arg) {
    SfdTrnSlot *trn;
    int from;
    SfdUoch *out;
    SfainfList *list;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000192);
    }
    trn = &hn->trn[SFAINF_SLOT];
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFD_BUF_NONE) {
        return SFLIB_SetErr(hn, 0xFF000602);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, sj, 0, end, arg);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}

/* Sends one of a movie's 3 extra outputs (`index`, 0 to 2) into a pipe (`sj`), with a function to call as each piece
   begins (`begin`). Out: 0; error 0xFF000191 (part 0x00, the movie decoder) for a decoder record that is not real or
   not in use; error 0xFF000602 when the extra-output stage has no input area. Each error is recorded and given back.
   MWSFTAG_SetAinfSj and MWSFTAG_ClearUsrSj call it when the movie player starts or stops collecting a movie's tagged
   information.
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: DW4 src/cri/sfdainf.c SFD_SetUsrSj
int SFD_SetUsrSj(void *sfd, int index, SfdSj *sj, void (*begin)(void *hn, int id)) {
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    int from;
    SfdUoch *out;
    SfainfList *list;

    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000191);
    }
    from = trn->bufIn;
    list = trn->hn.uo;
    if (from == SFD_BUF_NONE) {
        return SFLIB_SetErr(hn, 0xFF000602);
    }
    out = &list->out[index];
    sfuo_SetUoch(out, sj, begin, 0, 0);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}
