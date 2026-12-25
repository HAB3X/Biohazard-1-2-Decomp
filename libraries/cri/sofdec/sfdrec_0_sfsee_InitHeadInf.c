// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdrec_0_sfsee_InitHeadInf.c */
/* CRI Sofdec seeking (SFSEE): clearing the analysis.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Clears the part of a jump record that holds what was read from the movie: its header, and the rates of the file, the
   pictures and the sound. For the file: the counts of picture and sound tracks in its header, its first clock reading
   and time stamp, and its first picture and sound track numbers all go to 0. The pictures' first time stamp starts at
   0x7FFFFFFF, the largest number, as "none seen yet". The sound's time unit starts at 1, not 0, so later sums never
   divide by 0.
   Runs from sfsee_InitSeekInf, which nothing in either game reaches.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdrec.c sfsee_InitHeadInf
void sfsee_InitHeadInf(SfdRec *rec) {
    SfdRecSys *sys = &rec->sys;
    SfdRecAudio *audio = &rec->audio;
    SfdRecVideo *video = &rec->video;
    rec->state = 0;
    rec->time = 0;
    rec->unit = 0;
    SFHDS_InitFhd(&rec->hdrInf);
    sys->valid = 0;
    sys->time = 0;
    sys->unit = 0;
    sys->nvid = 0;
    sys->naud = 0;
    sys->scrBase = 0;
    sys->ptsMin = 0;
    sys->stmidVid = 0;
    sys->stmidAud = 0;
    video->valid = 0;
    video->time = 0;
    video->unit = 0;
    SFTIM_InitTtu(&rec->video.stamp, 0x7FFFFFFF);
    audio->valid = 0;
    audio->time = 0;
    audio->nch = 0;
    audio->sfreq = 0;
    audio->nsmpl = 0;
    audio->unit = 1;
}
