// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_0015F998_f2.c */
/* CRI Sofdec player: the sound channel.
   From a matched decomp.me scratch (decomp.me/scratch/84ZQM).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define OK		(0)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    /* 0x00 */ struct MwsfdIf *vtbl;
    /* 0x04 */ char _pad[0x3C];
    /* 0x40 */ void* sfply;
} MW_PLY_OBJ;

typedef MW_PLY_OBJ *MWPLY;

extern char D_00227C50[];
extern char f2_D_00227C80[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
Sint32 SFD_SetAudioCh(void* sfply, Sint32 channel);

/* Chooses which of a movie's sound tracks plays (a movie file can carry several). An invalid player is reported as an
   error, as is a track number the movie does not have. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME 84ZQM.c mwPlySetVideoCh (the same bytes as this function, under the donor's name)
void mwPlySetAudioCh(MWPLY mwply, Sint32 channel) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00227C50 /* "E1122616 mwPlySetAudioCh: handle is invalid." */);
        return;
    }

    if (SFD_SetAudioCh(mwply->sfply, channel) != OK) {
        MWSFSVM_Error(f2_D_00227C80 /* "E10911A mwPlySetAudioCh: Invalid ch no." */);
        return;
    }
}
