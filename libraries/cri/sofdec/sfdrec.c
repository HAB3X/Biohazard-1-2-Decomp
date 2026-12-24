// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec.c */
/* CRI Sofdec seeking (SFSEE): the state of the analysis a seek needs.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Gets a movie ready only so far as to read its header and data rates, without going on to play. Used with the jump
   record. An invalid decoder record is an error.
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

/* Says whether the reading of a movie's header and rates into the jump record has finished.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_IsHeadAnalyEnd
void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running) {
    int state = record->state;

    if (state != 1) {
        state = 0;
    }
    *running = state;
}

/* Says whether the sound's data rate is still to come. `status` is set to whether the movie has sound at all.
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

/* Says whether the pictures' data rate is still to come. `status` is set to whether the movie has pictures at all.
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

/* Says whether the movie is a full movie file (pictures and sound mixed), which needs the splitter stage.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_IsMpsStream
int sfsee_IsMpsStream(SfdPly *hn) {
    return SFTRN_IsSetup(hn, 1) != 0;
}

/* Would look a time up in a game-supplied table of file positions; this build has no code for it and answers 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_SearchTimeToPos
void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out) {
    *out = 0;
}

/* Would look a file position up in a game-supplied table of times; this build has no code for it and answers 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_SearchPosToTime
void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale) {
    *out = 0;
    *out_scale = 1000;
}
