// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdtrn.c */
/* CRI Sofdec elements (SFTRN): starting, ending and connecting them.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sftrn_CallTrEntry(SfdTrnModules *modules, int k);
void sftrn_InitTrData(SfdTrnSlot *slot, SfdTrnFn *fns);
int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config);
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBuf(SfdPly *hn, int from, int slot, int to);
void sftrn_ConnBufTrn(SfdPly *hn, int from, int to);

/* Keeps the list of the kinds of stage this library was built with, and starts each (function 0, "Init", of every
   kind). Out: 0, or the first error.
   Runs once at start-up, when the game starts the movie library (init_movie_player, through SFD_Init).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_Init
int SFTRN_Init(SfdTrnModules *dst, SfdTrnModules *src) {
    *dst = *src;
    return sftrn_CallTrEntry(src, 0);
}

/* Shuts down each kind of stage (function 1, "Finish", of every kind). Out: 0, or the first error.
   Runs when the game shuts the movie library down (end_movie_playback, through SFD_Finish).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_Finish
int SFTRN_Finish(SfdTrnModules *modules) {
    return sftrn_CallTrEntry(modules, 1);
}

/* Calls one numbered function of every kind of stage in the library, stopping at the first that fails or at the end of
   the list (at most 15 kinds). Each kind's table of steps is in this order: 0 Init, 1 Finish, 2 ExecServer (a turn of
   work), 3 Create, 4 Destroy, 5 Standby, 6 Start, 7 Stop, 8 Pause, 9 GetWrite, 10 AddWrite, 11 GetRead, 12 AddRead, 13
   Seek. Out: 0, or its error.
   Runs when the movie library starts up and shuts down (SFTRN_Init, SFTRN_Finish).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_CallTrEntry
int sftrn_CallTrEntry(SfdTrnModules *modules, int k) {
    SfdTrnFn **tbl = modules->fns;
    int i;
    int r = 0;
    for (i = 0; i < 15; i++) {
        SfdTrnFn *t = *tbl++;
        if (t == 0) {
            break;
        }
        r = t[k](0, 0, 0, 0);
        if (r != 0) {
            break;
        }
    }
    return r;
}

/* Gives a new movie decoder its 9 stages and joins them into a chain. The stages: 0 the input, 1 the splitter (sorts a
   movie file into pictures and sound), 2 the picture decoder, 3 the sound decoder, 4 and 5 extra stages between the
   picture or sound decoder and its output (when the build has them), 6 the picture output, 7 the sound output, 8 the
   extra-data output. A set of stages that cannot form a chain is CRI's error 0xFF000302.
   Runs when the game sets up a movie player (sfply_InitHn).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c SFTRN_InitHn
void SFTRN_InitHn(void *sfd, SfdTrnSlot *s, SfdCrePrm *prm, int arg) {
    SfdPly *hn = sfd;
    SfdTrnConfig *config = prm->trnConfig;
    int i;
    for (i = 0; i < 9; i++) {
        s[i].hn.obj = 0;
        sftrn_InitTrData(&s[i], config->fns[i]);
    }
    if (sftrn_BuildAll(hn, config) != 0) {
        SFLIB_SetErr(hn, 0xFF000302);
    }
}

/* Clears one stage's place in a movie decoder: its function table is noted, and it is not yet joined to any area (area
   number 8 stands for "none"). Its read count starts at -1 ("not known").
   Runs when the game sets up a movie player, for each of the 9 stages (SFTRN_InitHn).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_InitTrData
void sftrn_InitTrData(SfdTrnSlot *slot, SfdTrnFn *fns) {
    int i;
    slot->termFlg = 0;
    slot->prepFlg = 0;
    slot->fns = fns;
    slot->bufIn = 8;
    for (i = 2; i >= 0; i--) {
        slot->bufOut[i] = 8;
    }
    slot->readTot = -1;
}

/* Joins up the picture side of a movie decoder: area 1 (picture data) into stage 2 (the picture decoder), out to area 3
   (decoded pictures). With extra stage 4: area 3 into stage 4, out to area 5, then into stage 6 (the picture output).
   Without it, area 3 goes straight into stage 6.
   Runs when the game sets up a movie player (sftrn_BuildAll, sftrn_BuildSystem).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildVideo
void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 1, 2);
    sftrn_ConnTrnBuf0(hn, 2, 3);
    if (config->fns[4] != 0) {
        sftrn_ConnBufTrn(hn, 3, 4);
        sftrn_ConnTrnBuf0(hn, 4, 5);
        sftrn_ConnBufTrn(hn, 5, 6);
        return;
    }
    sftrn_ConnBufTrn(hn, 3, 6);
}

/* Joins up the sound side of a movie decoder: area 2 (sound data) into stage 3 (the sound decoder), out to area 4
   (decoded sound). With extra stage 5: area 4 into stage 5, out to area 6, then into stage 7 (the sound output).
   Without it, area 4 goes straight into stage 7.
   Runs when the game sets up a movie player (sftrn_BuildAll, sftrn_BuildSystem).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildAudio
void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 2, 3);
    sftrn_ConnTrnBuf0(hn, 3, 4);
    if (config->fns[5] != 0) {
        sftrn_ConnBufTrn(hn, 4, 5);
        sftrn_ConnTrnBuf0(hn, 5, 6);
        sftrn_ConnBufTrn(hn, 6, 7);
        return;
    }
    sftrn_ConnBufTrn(hn, 4, 7);
}

/* Joins area 7 (extra data carried in the movie file, such as subtitles) to stage 8, the extra-data output.
   Runs when the game sets up a movie player (sftrn_BuildAll, sftrn_BuildSystem).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_BuildUsr
void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn(hn, 7, 8);
}

/* Joins a stage's only output (output 0) to an area.
   Runs when the game sets up a movie player (from the sftrn_Build functions).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBuf0
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 0, to);
}

/* Joins the splitter's picture output (output 0) to an area.
   Runs when the game sets up a movie player (sftrn_BuildSystem).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufV
void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 0, to);
}

/* Joins the splitter's sound output (output 1) to an area.
   Runs when the game sets up a movie player (sftrn_BuildSystem).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufA
void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 1, to);
}

/* Joins the splitter's extra-data output (output 2) to an area.
   Runs when the game sets up a movie player (sftrn_BuildSystem).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufU
void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf(hn, from, 2, to);
}
