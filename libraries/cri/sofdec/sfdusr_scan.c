// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdusr_scan.c */
/* CRI Sofdec audio output: volume, pan and speed, and its ready flag.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdusr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Sets how far left or right one channel of a movie's sound plays, when the movie has sound. An invalid decoder
   record is reported as an error.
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

/* Gives how far left or right one channel of a movie's sound plays; 0 without sound. An invalid decoder record is
   reported as an error.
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

/* Sets a movie's volume, when it has sound. An invalid decoder record is reported as an error.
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

/* Gives a movie's volume; 0 without sound. An invalid decoder record is reported as an error.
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

/* Passes the playing speed on to the sound output, if that output is able to change speed.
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

/* Marks the sound-output stage as ready once its input area is.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdusr.c sfaoap_ChkPrepFlg
void sfaoap_ChkPrepFlg(SfdPly *h) {
    if (SFTRN_GetPrepFlg(h, 7) != 1 && SFBUF_GetPrepFlg(h, h->trn[7].bufIn) == 1) {
        SFTRN_SetPrepFlg(h, 7, 1);
    }
}
