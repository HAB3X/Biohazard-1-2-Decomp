// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec.c */
/* CRI Sofdec seeking (SFSEE): the state of the analysis a seek needs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gets a movie ready only far enough to read its header and data rates (bytes a second) into the jump record, without
   going on to play: it turns on setting 47 ("stop after the header") and puts the decoder on standby. The jump record
   holds the notes CRI's library needs to start a movie part-way through. An invalid decoder record is reported as CRI's
   error 0xFF000153.
   Nothing in either game calls it; neither game starts a movie part-way.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c SFD_StartHeadAnaly
void SFD_StartHeadAnaly(SfdPly *h) {
    if (SFLIB_CheckHn(h) != 0) {
        SFLIB_SetErr(0, 0xFF000153);
        return;
    }
    SFSET_SetCond(h, 47, 1);
    SFPL2_Standby(h);
}

/* Says, through `finished`, whether the reading of a movie's header and rates into the jump record has finished: 1 when
   the record's state is 1 (read), else 0.
   Called by SFD_IsHeadAnalyEnd and sfsee_IsSeekAble, which nothing in either game uses.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_IsHeadAnalyEnd
void sfsee_IsHeadAnalyEnd(SfdRec *record, int *finished) {
    int state = record->state;

    if (state != 1) {
        state = 0;
    }
    *finished = state;
}

/* Says whether the sound's data rate (bytes a second) is still to come. `status` is set to whether the movie has sound
   at all: stage 3, the sound decoder, is set up and setting 6 ("has sound") is on. Out: 1 while the rate is still to
   come, else 0.
   Runs from sfsee_ExecHeadAnaly, only for a movie with a jump record; neither game gives one.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_IsAudioAnalyzing
int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status) {
    int result;
    if (SFTRN_IsSetup(hn, 3) != 0) {
        result = SFSET_GetCond(hn, SFD_COND_AUDIO);
        if (result == 1) {
            *status = result;
            return rate->valid == 0;
        }
    }
    *status = 0;
    return 0;
}

/* Says whether the pictures' data rate (bytes a second) is still to come. `status` is set to whether the movie has
   pictures at all: stage 2, the picture decoder, is set up and setting 5 ("has pictures") is on. Out: 1 while the rate
   is still to come, else 0.
   Runs from sfsee_ExecHeadAnaly, only for a movie with a jump record; neither game gives one.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_IsVideoAnalyzing
int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status) {
    int result;
    if (SFTRN_IsSetup(hn, 2) != 0) {
        result = SFSET_GetCond(hn, SFD_COND_VIDEO);
        if (result == 1) {
            *status = result;
            return rate->valid == 0;
        }
    }
    *status = 0;
    return 0;
}

/* Says whether the movie is a full movie file (pictures and sound mixed), which needs stage 1, the splitter. Out: 1 for
   a full movie file, else 0.
   Runs from sfsee_ExecHeadAnaly, only for a movie with a jump record; neither game gives one.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_IsMpsStream
int sfsee_IsMpsStream(SfdPly *hn) {
    return SFTRN_IsSetup(hn, 1) != 0;
}

/* Would look a time up in a game-supplied table of file positions; this build has no code for it and answers 0.
   Runs from sfsee_CnvTimeToPos, which nothing in either game reaches.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_SearchTimeToPos
void sfsee_SearchTimeToPos(int table, int scale, int divisor, int *out) {
    *out = 0;
}

/* Would look a file position up in a game-supplied table of times; this build has no code for it. It answers the time 0
   in thousandths of a second (the scale it sets is 1,000 to a second).
   Runs from sfsee_CnvPosToTime, which nothing in either game reaches.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_SearchPosToTime
void sfsee_SearchPosToTime(int table, int value, int *out, int *out_scale) {
    *out = 0;
    *out_scale = 1000;
}
