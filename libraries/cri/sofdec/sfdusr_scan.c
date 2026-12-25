// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr_scan.c */
/* CRI Sofdec audio output: volume, pan and speed, and its ready flag.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets how far left or right one channel of a movie's sound plays, from -15 (left) to 15 (right), as the sound player
   (ADXT_SetOutPan) takes it. It does this only when setting 6 ("has sound") is on, through stage 7, the sound output.
   An invalid decoder record is reported as CRI's error 0xFF0001A1.
   Nothing in either game calls it; it came with CRI's library.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFD_SetOutPan
void SFD_SetOutPan(void *sfd, int ch, int pan) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        SFLIB_SetErr(0, 0xFF0001A1);
        return;
    }
    if (SFSET_GetCond(h, 6) != 0) {
        h->trn[7].hn.aoap->setOutPan(h, ch, pan);
    }
}

/* Gives how far left or right one channel of a movie's sound plays, from -15 (left) to 15 (right); 0 without sound
   (setting 6 off). It asks stage 7, the sound output. An invalid decoder record is reported as CRI's error 0xFF0001A2.
   Called by the movie library's MWSFRNA_GetOutPan, which nothing in the games' own code calls.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFD_GetOutPan
int SFD_GetOutPan(void *sfd, int ch) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        SFLIB_SetErr(0, 0xFF0001A2);
        return 0;
    }
    if (SFSET_GetCond(h, 6) == 0) {
        return 0;
    }
    return h->trn[7].hn.aoap->getOutPan(h, ch);
}

/* Sets a movie's volume, in tenths of a decibel (0 is full volume; below 0 is quieter), as the sound player takes it.
   It does this only when setting 6 ("has sound") is on, through stage 7, the sound output. An invalid decoder record is
   reported as CRI's error 0xFF0001A3.
   Called by the movie library's MWSFRNA_SetOutVol, which nothing in the games' own code reaches.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFD_SetOutVol
void SFD_SetOutVol(void *sfd, int vol) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        SFLIB_SetErr(0, 0xFF0001A3);
        return;
    }
    if (SFSET_GetCond(h, 6) != 0) {
        h->trn[7].hn.aoap->setOutVol(h, vol);
    }
}

/* Gives a movie's volume, in tenths of a decibel (0 is full volume; below 0 is quieter); 0 without sound (setting 6
   off). An invalid decoder record is reported as CRI's error 0xFF0001A4.
   Called by the movie library's MWSFRNA_GetOutVol, which nothing in the games' own code reaches.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFD_GetOutVol
int SFD_GetOutVol(void *sfd) {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        SFLIB_SetErr(0, 0xFF0001A4);
        return 0;
    }
    if (SFSET_GetCond(h, 6) == 0) {
        return 0;
    }
    return h->trn[7].hn.aoap->getOutVol(h);
}

/* Passes the playing speed on to the sound output (stage 7), when setting 6 ("has sound") is on and that output is able
   to change speed. The speed goes on unchanged, in the units SFD_SetSpeed was given.
   Runs when the movie's speed is set (SFD_SetSpeed), which nothing in the games' own code does.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c SFAOAP_SetSpeed
void SFAOAP_SetSpeed(void *sfd, int speed) {
    SfdPly *h = sfd;
    void (*fn)(SfdPly *, int);
    if (SFSET_GetCond(h, 6) != 0) {
        fn = h->trn[7].hn.aoap->setSpeed;
        if (fn != 0) {
            fn(h, speed);
        }
    }
}

/* Marks the sound-output stage (stage 7) as ready once its input area is.
   Runs over and over while a movie gets ready and plays (sfaoap_OutputServer).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_ChkPrepFlg
void sfaoap_ChkPrepFlg(SfdPly *h) {
    if (SFTRN_GetPrepFlg(h, 7) != 1 && SFBUF_GetPrepFlg(h, h->trn[7].bufIn) == 1) {
        SFTRN_SetPrepFlg(h, 7, 1);
    }
}
