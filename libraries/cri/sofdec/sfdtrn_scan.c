// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdtrn_scan.c */
/* CRI Sofdec elements (SFTRN): building a handle's chain of elements and calling them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config);
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to);
void sftrn_ConnBufTrn(SfdPly *hn, int from, int to);

/* Joins a movie decoder's stages into a chain, starting from the input, by what comes first in this decoder: stage 1,
   the splitter (a full movie file: input to area 0); else stage 2, the picture decoder alone (input to area 1); else
   stage 3, the sound alone (input to area 2); else stage 8, the extra output alone (input to area 7). What the chain
   lacks is switched off (settings 5, pictures, and 6, sound). Out: 0, or -1 when there is no stage to start from.
   Runs when the game sets up a movie player (SFTRN_InitHn).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildAll
int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config) {
    if (config->fns[1] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 0);
        sftrn_BuildSystem(hn, config);
    } else if (config->fns[2] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 1);
        sftrn_BuildVideo(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    } else if (config->fns[3] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 2);
        sftrn_BuildAudio(hn, config);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else if (config->fns[8] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 7);
        sftrn_BuildUsr(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else {
        return -1;
    }
    return 0;
}

/* Joins the splitter (stage 1, fed from area 0) to the picture side (area 1), the sound side (area 2) and the extra
   output (area 7), for whichever of them this decoder has; pictures or sound it lacks are switched off.
   Runs when the game sets up a movie player (sftrn_BuildAll).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildSystem
void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 0, 1);
    if (config->fns[2] != 0) {
        sftrn_ConnTrnBufV(hn, 1, 1);
        sftrn_BuildVideo(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    }
    if (config->fns[3] != 0) {
        sftrn_ConnTrnBufA(hn, 1, 2);
        sftrn_BuildAudio(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    }
    if (config->fns[8] != 0) {
        sftrn_ConnTrnBufU(hn, 1, 7);
        sftrn_BuildUsr(hn, config);
    }
}

/* Calls one numbered function of every stage a movie decoder has, stopping at the first that fails. The numbers are the
   places in each stage's table of steps (listed at sftrn_CallTrEntry in sfdtrn.c); callers use 2 (a turn of work), 3
   (Create), 4 (Destroy) and 13 (Seek). Out: 0, or its error.
   Runs while a movie plays (2), and when a movie player is made (3) or freed (4).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_CallTrSetup
int SFTRN_CallTrSetup(void *sfd, int k) {
    SfdPly *hn = sfd;
    int i;
    int r = 0;
    SfdTrnSlot *s = hn->trn;
    for (i = 0; i < 9; i++) {
        SfdTrnFn *t = (s++)->fns;
        if (t == 0) {
            continue;
        }
        r = t[k](hn, 0, 0, 0);
        if (r != 0) {
            break;
        }
    }
    return r;
}

/* Calls one numbered function of one stage of a movie decoder, with two values. The numbers are the places in each
   stage's table of steps (listed at sftrn_CallTrEntry in sfdtrn.c), such as 6 Start, 7 Stop, 8 Pause, 11 GetRead. Out:
   the function's answer; 0 when the decoder has no such stage.
   Runs while a movie plays: to start, stop or pause the sound, and to take each new picture to show.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_CallTrtTrif
int SFTRN_CallTrtTrif(void *sfd, int index, int k, int a, int b) {
    SfdPly *hn = sfd;
    SfdTrnSlot *slot = &hn->trn[index];
    SfdTrnFn *fns = slot->fns;

    if (fns == 0) {
        return 0;
    }
    return fns[k](hn, a, b, 0);
}
