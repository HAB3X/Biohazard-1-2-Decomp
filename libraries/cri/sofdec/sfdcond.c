// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond.c */
/* CRI Sofdec: a handle's state, conditions and information.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

void sfset_SetCondAll(int index, int value);
void sfset_SetUsrCond(SfdPly *hn, int index, int value);
void SFSET_GetTrHn(SfdPly *hn, int index, int *out);

/* Gives the state of the movie decoders as a whole: 0 none in use, 1 at least one playing, 2 all ended or failed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetSvrStat
int SFD_GetSvrStat(void) {
    return SFPLY_DecideSvrStat();
}

/* Gives a decoder's state: stopped, getting ready, on standby, playing, ended, or failed (negative). An invalid
   record is reported, then read all the same.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetHnStat
int SFD_GetHnStat(void *sfd) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        SFLIB_SetErr(0, 0xFF000111);
    }
    return hn->stat;
}

/* Sets one of a decoder's numbered settings. With no decoder given, it is set for every decoder in use and becomes
   the starting value for those made later. Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_SetCond
int SFD_SetCond(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        sfset_SetCondAll(index, value);
        sfd_lib.cond[index] = value;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, 0xFF000112);
        }
        SFSET_SetCond(hn, index, value);
        sfset_SetUsrCond(hn, index, value);
    }
    return 0;
}

/* Sets one numbered setting for every decoder in use.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c sfset_SetCondAll
void sfset_SetCondAll(int index, int value) {
    SfdPly **slots = sfd_lib.hn;
    int i;
    for (i = 0; i < 8; i++) {
        if (slots[i] != 0) {
            SFSET_SetCond(slots[i], index, value);
        }
    }
}

/* Checks a setting before it is stored: sound or pictures can only be switched on in a decoder that has the stage
   for them. Out: 1 when allowed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c sfset_IsCondValid
int sfset_IsCondValid(SfdPly *hn, int index, int value) {
    if (index == SFD_COND_AUDIO && value == 1 && SFTRN_IsSetup(hn, 3) == 0) {
        return 0;
    }
    if (index == SFD_COND_VIDEO && value == 1 && SFTRN_IsSetup(hn, 2) == 0) {
        return 0;
    }
    return 1;
}

/* Reads one of a decoder's numbered settings; with no decoder given, the starting value new decoders get. Out: 0. An
   invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetCond
int SFD_GetCond(void *sfd, int index, int *out) {
    SfdPly *hn = sfd;
    if (hn == 0) {
        *out = sfd_lib.cond[index];
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, 0xFF000113);
        }
        *out = SFSET_GetCond(hn, index);
    }
    return 0;
}

/* Gives what a decoder knows about its movie. Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetMvInf
int SFD_GetMvInf(void *sfd, SfdMvInf *out) {
    SfdPly *hn = sfd;
    int r = SFLIB_CheckHn(hn);
    if (r != 0) {
        return SFLIB_SetErr(0, 0xFF000114);
    }
    *out = hn->mvInf;
    return r;
}

/* Gives the record of the library underneath one of a decoder's stages (for the sound stage, its sound player). Out:
   0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetTrHn
int SFD_GetTrHn(void *sfd, int index, int *out) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000117);
    }
    SFSET_GetTrHn(hn, index, out);
    return 0;
}

/* Gives the movie's own header as read from the file: where it is and how long; nothing before one has been read.
   Out: 0. An invalid decoder record is an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetSofdecHeader
int SFD_GetSofdecHeader(SfdPly *hn, char **data, int *size) {
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF00011C);
    }
    if (hn->hdr.valid != 0) {
        *data = hn->hdr.data;
        *size = hn->hdr.size;
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
