// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf.c */
/* CRI Sofdec user output element: up to three outputs for a movie's user data.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
/* likely: SFUO_Create (high; DW4's code) */
#define SFUO_Create Sofdec_bind_component_eight_child_workspace_and_three_descriptors_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */

#define SFAINF_NOUT 3

void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size);
void sfuo_InitUoch(SfainfOut *out);

/* The extra-output stage has nothing to wait for before it is ready: always 1.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_IsPrepEnd
int sfuo_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* The extra-output stage's round: nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_OutputServer
int sfuo_OutputServer(SfdPly *hn) {
    return 0;
}

/* Clears the extra-output stage's outputs and connects each to the area it is fed from. (This stage passes other
   data found in the movie file, such as tagged information, on to the game.)
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_InitInf
void sfuo_InitInf(SfdPly *hn, SfainfList *list, int from) {
    int i;

    list->nout = 0;
    for (i = 0; i < SFAINF_NOUT; i++) {
        sfuo_InitUoch(&list->out[i]);
        SFBUF_SetUoch(hn, from, i, &list->out[i]);
    }
}

/* Clears one extra output.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_InitUoch
void sfuo_InitUoch(SfainfOut *out) {
    sfuo_SetUoch(out, 0, 0, 0, 0);
}

/* Fills in one extra output: its kind, the pipe the data goes to, and a memory area with its size.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_SetUoch
void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size) {
    out->kind = kind;
    out->sj = sj;
    out->buf = buf;
    out->size = size;
}

/* The extra-output stage's "free": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Destroy
int SFUO_Destroy(void) {
    return 0;
}

/* The extra-output stage's "standby": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Standby
int SFUO_Standby(void) {
    return 0;
}

/* The extra-output stage's "start": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Start
int SFUO_Start(void) {
    return 0;
}

/* The extra-output stage's "stop": nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Stop
int SFUO_Stop(void) {
    return 0;
}

/* Makes the extra-output stage: points it at its record inside the decoder and sets up its outputs. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Create
int SFUO_Create(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[8];

    trn->hn.uo = &hn->uo;
    sfuo_InitInf(hn, trn->hn.uo, trn->bufIn);
    return 0;
}
