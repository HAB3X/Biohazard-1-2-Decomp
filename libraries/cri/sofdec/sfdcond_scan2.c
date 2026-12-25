// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdcond_scan2.c */
/* CRI Sofdec: the conditions a reset goes back to, reading a condition, the playback counts.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdcond.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

int sfset_IsCondValid(SfdPly *hn, int index, int value);

/* Stores one numbered setting in the set a decoder goes back to when it is reset, if sfset_IsCondValid allows the
   value. SFD_SetCond calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c sfset_SetUsrCond
void sfset_SetUsrCond(SfdPly *hn, int index, int value) {
    if (sfset_IsCondValid(hn, index, value) != 0) {
        hn->cond2[index] = value;
    }
}

/* Gives one numbered setting from a decoder's working set. Most parts of the decoder ask it as they work (the clock,
   the sound stage, the ready checks).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFSET_GetCond
int SFSET_GetCond(void *sfd, int index) {
    SfdPly *hn = sfd;
    return hn->cond[index];
}

/* Copies a decoder's running counts for the movie it is playing: how many pictures it has locked for showing, and byte
   counts for each step of the data's way (bytes split out of the file, bytes handed to the picture and sound decoders,
   bytes skipped). Out: 0; error 0xFF000119 (part 0x00, the movie decoder) for a decoder record that is not real or not
   in use, recorded and given back. MWSFD_GetPlyInf, mwPlyGetNumSkipDec and mwPlyGetPlyInf pass it on to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdcond.c SFD_GetPlyInf
int SFD_GetPlyInf(void *sfd, SfdPlyInf *out) {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return SFLIB_SetErr(0, 0xFF000119);
    }
    *out = hn->plyInf;
    return 0;
}
