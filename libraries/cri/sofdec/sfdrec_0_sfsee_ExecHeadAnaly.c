// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_ExecHeadAnaly.c */
/* CRI Sofdec seeking (SFSEE): ending the analysis.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/uty.h"

int sfsee_IsAudioAnalyzing(SfdPly *hn, SfdRecAudio *rate, int *status);
int sfsee_IsVideoAnalyzing(SfdPly *hn, SfdRecVideo *rate, int *status);
int sfsee_IsMpsStream(SfdPly *hn);
int sfsee_UpdateEByteRate(SfdPly *hn);

/* Finishes the reading of a movie's rates into the jump record. It waits until the sound's and the pictures' rates are
   known. Then it settles the movie's overall data rate (bytes a second), from the best source there is:
   For a full movie file (pictures and sound mixed): with no header read, the rate the splitter saw in the file. With a
   header that states a rate: the file size divided by the length, when the game has given the size (SFD_SetFileSize)
   and the header gives the length; else the header's own rate. With a header that states none: the rate seen in the
   file, scaled by 2,048/2,018 when the file was made by CRI's tool before version 1.08 (number 108).
   For pictures only or sound only: that track's own rate.
   Runs from SFSEE_ExecServer, only for a movie with a jump record; neither game gives one.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_ExecHeadAnaly
void sfsee_ExecHeadAnaly(SfdPly *hn) {
    SfdRec *record = hn->see.rec;
    SfdHdrInf *hdr = &record->hdrInf;
    SfdRecSys *sys = &record->sys;
    SfdRecVideo *video = &record->video;
    SfdRecAudio *audio = &record->audio;
    int audioStatus;
    int videoStatus;
    int time;
    int unit;

    /* Step 1. Only while the rates are still being read, and only once both tracks' rates are in. */
    if (record->state != 0) {
        return;
    }
    if (sfsee_IsAudioAnalyzing(hn, audio, &audioStatus) != 0) {
        return;
    }
    if (sfsee_IsVideoAnalyzing(hn, video, &videoStatus) != 0) {
        return;
    }
    /* Step 2. A full movie file: pick the best rate (see above). */
    if (sfsee_IsMpsStream(hn) != 0) {
        sys->valid = 1;
        if (hdr->valid == 0) {
            time = sys->time;
        } else if (hdr->muxRate > 0) {
            int headerRate = hdr->muxRate;
            int fileSize = record->fsize;
            int totalTime = hdr->mux.totalTime;
            if (fileSize > 0 && totalTime > 0) {
                time = UTY_MulDiv(fileSize, 1000, totalTime);
            } else {
                time = headerRate;
            }
        } else if (SFHDS_GetMuxVerNum(hn) < 108) {
            time = (sys->time << 11) / 2018;
        } else {
            time = sys->time;
        }
        unit = sys->unit;
    /* Step 3. Pictures only or sound only: that track's rate. */
    } else if (videoStatus != 0) {
        time = video->time;
        unit = video->unit;
    } else if (audioStatus != 0) {
        time = audio->time;
        unit = audio->unit;
    } else {
        return;
    }
    /* Step 4. Store it, mark the reading finished, and work out the rate used for jumping. */
    record->time = time;
    record->unit = unit;
    record->state = 1;
    sfsee_UpdateEByteRate(hn);
}
