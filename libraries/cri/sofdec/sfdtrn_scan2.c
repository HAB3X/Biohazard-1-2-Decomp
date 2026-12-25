// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdtrn_scan2.c */
/* CRI Sofdec elements (SFTRN): their places in a handle, and the prepared and ended marks.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* The symbol lists still call SFTRN_SetTermFlg by a long made-up name; this line lets the code use CRI's name. */
#define SFTRN_SetTermFlg Sofdec_set_component_cached_status_word_four_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Joins one output of a stage to an area, noting the link on both sides.
   Runs when the game sets up a movie player (from the sftrn_ConnTrnBuf0/V/A/U functions).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBuf
void sftrn_ConnTrnBuf(SfdPly *hn, int from, int slot, int to) {
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *buf = hn->buf;

    trn[from].bufOut[slot] = to;
    buf[to].inTr = from;
}

/* Joins an area to the input of a stage, noting the link on both sides.
   Runs when the game sets up a movie player (from the sftrn_Build functions).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnBufTrn
void sftrn_ConnBufTrn(SfdPly *hn, int from, int to) {
    SfdTrnSlot *trn = hn->trn;
    SfdBufEnt *buf = hn->buf;

    trn[to].bufIn = from;
    buf[from].outTr = to;
}

/* Marks whether a stage is ready (1) or not (0).
   Runs while a movie gets ready, as each output stage finds it has enough to start.
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_SetPrepFlg
void SFTRN_SetPrepFlg(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    slot->prepFlg = value;
}

/* Says whether a stage is marked as ready (1) or not (0).
   Runs while a movie gets ready (sfply_IsPrepEnd and the output stages' checks).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_GetPrepFlg
int SFTRN_GetPrepFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    return slot->prepFlg;
}

/* Says whether a stage is marked as finished (1) or not (0).
   Runs while a movie plays, to see whether its outputs have ended (sfply_IsEtrg and others).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_GetTermFlg
int SFTRN_GetTermFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    return slot->termFlg;
}

/* Says whether a movie decoder has a given stage (1) or not (0).
   Runs while a movie is set up and plays (sfset_IsCondValid, sfply_IsBpaOn and others).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_IsSetup
int SFTRN_IsSetup(void *sfd, int index) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    return slot->fns != 0;
}

/* Marks whether a stage has finished (1) or not (0).
   Runs while a movie plays, as an output stage finds its track has ended (sfaoap_ChkTermFlg, sfvom_ChkTermFlg).
   Name: CRI's, from Digimon World 4's decomp, which takes it from the Resident Evil 4 GameCube symbol table by its
   place among the stage functions. The symbol lists still give this function a long made-up name; the #define at the
   top lets the code use CRI's.
   Games: Both games.
   Versions: Japanese. */
void SFTRN_SetTermFlg(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];

    slot->termFlg = value;
}
