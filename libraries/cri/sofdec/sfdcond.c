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

/* Gives the state of all the movie decoders together (SFPLY_DecideSvrStat works it out): 1 when any decoder is under
   way (decoder states 1 to 5: getting ready, on standby or playing); otherwise 2 when at least one has ended (state 6)
   or failed (below 0); otherwise 0 (no decoders, or all stopped). MWSFSVR_IsEndDec asks it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetSvrStat
int SFD_GetSvrStat(void) {
    return SFPLY_DecideSvrStat();
}

/* Gives a movie decoder's state: 0 stopped, 1 getting ready, 2 ready, 3 on standby (ready to start), 4 playing, 6
   ended, below 0 failed (the failed state is the old state made negative). A decoder record that is not real or not in
   use is reported (error 0xFF000111, part 0x00, the movie decoder) and then read all the same. The movie player asks it
   on every round while a movie plays (mwsfsvr_StartSfd, mwlSfdExecDecSvrPlaying and others), and mwSfdGetStat when the
   game asks.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Sets one of a decoder's numbered settings (`index`: for example 5 "has pictures", 6 "has sound", 29 picture track, 30
   sound track) to `value`. With no decoder given (`sfd` 0), it is set for every decoder in use and becomes the starting
   value for those made later. Out: 0; error 0xFF000112 (part 0x00, the movie decoder) for a decoder record that is not
   real or not in use, recorded and given back. MWSFD_SetCond and the movie player's other setting functions pass the
   game's settings on.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Sets one numbered setting for every decoder in use, in all 8 of the library's decoder places (the most it can have at
   once). SFD_SetCond calls it when no decoder is given.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Checks a setting before it is stored: "has sound" (setting 6) or "has pictures" (setting 5) can only be switched on
   in a decoder that has the stage for them (stage 3 sound, stage 2 pictures). Out: 1 when allowed, 0 when not.
   SFSET_SetCond and sfset_SetUsrCond ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Reads one of a decoder's numbered settings into `out`; with no decoder given (`sfd` 0), the starting value new
   decoders get. Out: 0; error 0xFF000113 (part 0x00, the movie decoder) for a decoder record that is not real or not in
   use, recorded and given back. MWSFD_GetCond, mwPlyGetSyncMode and mwSfdPause ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Copies what a decoder knows about its movie: the picture size in pixels and in 16-by-16 squares, the data rates, the
   pictures-a-second code, the picture holding store's size and how many sound, picture and other tracks it has. Out: 0;
   error 0xFF000114 (part 0x00, the movie decoder) for a decoder record that is not real or not in use, recorded and
   given back. MWSFD_GetMvInf passes it on to the game.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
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

/* Gives the record of the library underneath one of a decoder's stages (for the sound stage, its ADX sound player); 0
   when the stage has none. Out: 0; error 0xFF000117 (part 0x00, the movie decoder) for a decoder record that is not
   real or not in use, recorded and given back. mwPlyCreateSofdec calls it when the game makes its movie player, to find
   the sound player.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Gives where the movie's own header (Sofdec's labelled block at the start of the file) is and its length in bytes, as
   read from the file; 0 and 0 before one has been read. Out: 0; error 0xFF00011C (part 0x00, the movie decoder) for a
   decoder record that is not real or not in use, recorded and given back. mwsffrm_CheckColAdj and
   mwsffrm_CheckColAdjByFrm read it to find the movie's colour settings.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
