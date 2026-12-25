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

/* Says whether the extra-output stage is ready. (A stage is one part in the movie decoder's chain; the extra-output
   stage, SFUO, passes data other than pictures and sound found in the movie file, such as tagged information, on to the
   game.) It has nothing to wait for, so the answer is always 1 (ready). sfuo_ChkPrepFlg asks it while a movie gets
   ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_IsPrepEnd
int sfuo_IsPrepEnd(SfdPly *hn) {
    return 1;
}

/* The extra-output stage's round (its share of the decoder's regular work). It has nothing to do: the data goes out as
   the splitter hands it over. Out: always 0. SFUO_ExecServer calls it on each round while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_OutputServer
int sfuo_OutputServer(SfdPly *hn) {
    return 0;
}

/* Clears the extra-output stage's 3 outputs and plugs each into the decoder area it is fed from (`from`). SFUO_Create
   runs it when a movie player is made.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Clears one extra output: no kind, no pipe, no memory area. sfuo_InitInf calls it for each of the 3 outputs.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_InitUoch
void sfuo_InitUoch(SfainfOut *out) {
    sfuo_SetUoch(out, 0, 0, 0, 0);
}

/* Fills in one extra output: its kind, the pipe (CRI's holder for data passing from one part to the next) the data goes
   to, and a memory area with its size in bytes. A pipe and a memory area are two ways to receive it, so callers give
   one and leave the other 0. sfuo_InitUoch, SFD_SetSystemUsrSj and SFD_SetUsrSj call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_SetUoch
void sfuo_SetUoch(SfainfOut *out, int kind, void *sj, void *buf, int size) {
    out->kind = kind;
    out->sj = sj;
    out->buf = buf;
    out->size = size;
}

/* The extra-output stage's "free" step. It keeps nothing of its own to free. Out: always 0. The decoder calls it
   through the stage's table of steps (the list of functions each stage gives for start, stop, read and so on) when a
   movie player is freed.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Destroy
int SFUO_Destroy(void) {
    return 0;
}

/* The extra-output stage's "standby" step. It has nothing to get ready. Out: always 0. The decoder calls it through the
   stage's table of steps when a movie is put on standby.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Standby
int SFUO_Standby(void) {
    return 0;
}

/* The extra-output stage's "start" step. It has nothing to start. Out: always 0. The decoder calls it through the
   stage's table of steps when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Start
int SFUO_Start(void) {
    return 0;
}

/* The extra-output stage's "stop" step. It has nothing to stop. Out: always 0. The decoder calls it through the stage's
   table of steps when a movie stops.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Stop
int SFUO_Stop(void) {
    return 0;
}

/* Makes the extra-output stage for a new movie decoder: points stage 8 (the last of the decoder's 9 stages, 0 to 8) at
   its record inside the decoder and sets up its outputs. Out: always 0. The decoder calls it through the stage's table
   of steps when a movie player is made.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c SFUO_Create
int SFUO_Create(SfdPly *hn) {
    SfdTrnSlot *trn = &hn->trn[8];

    trn->hn.uo = &hn->uo;
    sfuo_InitInf(hn, trn->hn.uo, trn->bufIn);
    return 0;
}
