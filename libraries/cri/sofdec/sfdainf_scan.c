// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf_scan.c */
/* CRI Sofdec user output element: where its outputs go.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFAINF_SLOT 8

void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size);

/* Sends one of a movie's 3 extra outputs (`index`, 0 to 2) into a memory area the caller gives (`buf`, `size` bytes)
   rather than a pipe. `kind` says what sort of data the output carries. Out: 0; error 0xFF000192 (part 0x00, the movie
   decoder) for a decoder record that is not real or not in use; error 0xFF000602 when the extra-output stage has no
   input area. Each error is recorded and given back. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFD_SetSystemUsrSj
int SFD_SetSystemUsrSj(SfdPly *hn, int index, int kind, void *buf, int size) {
    SfdTrnSlot *trn;
    int from;
    SfainfOut *out;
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
    sfuo_SetUoch(out, kind, 0, buf, size);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}

/* Sends one of a movie's 3 extra outputs (`index`, 0 to 2) into a pipe (`sj`). `kind` says what sort of data the output
   carries. Out: 0; error 0xFF000191 (part 0x00, the movie decoder) for a decoder record that is not real or not in use;
   error 0xFF000602 when the extra-output stage has no input area. Each error is recorded and given back.
   MWSFTAG_SetAinfSj and MWSFTAG_ClearUsrSj call it when the movie player starts or stops collecting a movie's tagged
   information.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFD_SetUsrSj
int SFD_SetUsrSj(void *sfd, int index, int kind, void *sj) {
    SfdPly *hn = sfd;
    SfdTrnSlot *trn = &hn->trn[SFAINF_SLOT];
    int from;
    SfainfOut *out;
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
    sfuo_SetUoch(out, kind, sj, 0, 0);
    SFBUF_SetUoch(hn, from, index, out);
    return 0;
}
