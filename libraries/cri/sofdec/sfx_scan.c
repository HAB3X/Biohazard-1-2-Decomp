// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfx_scan.c */
/* CRI SFX: a handle's settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

typedef struct SfxCbSlot {
    SfxErrFn fn;
    void *obj;
    int count;
} SfxCbSlot;

typedef struct SfxLib {
    int nhn;
    int maxhn;
    SfxCbSlot err;
    int ccirFx;
    SfxHn hn[8];
    int pad984[4];
} SfxLib;

extern SfxLib sfx_libwork;

/* Sets the library's switch for the television-standard colour range (the TV standard keeps brightness and colour
   inside a narrower range of values than 0 to 255), which the colour tables follow.
   Name: CRI's, from Monster Hunter's symbol list. Set when the picture converter starts, and by the movie player
   (MWSFD_SetCcirFx).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetCcirFx
void SFX_SetCcirFx(int value) {
    sfx_libwork.ccirFx = value;
}

/* Gives the library's switch for the television-standard colour range.
   Name: CRI's, from Monster Hunter's symbol list. The movie player and the colour copy step ask it while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetCcirFx
int SFX_GetCcirFx(void) {
    return sfx_libwork.ccirFx;
}

/* Sets the size, in dots across and lines down, of the memory a converter writes pictures to.
   Name: CRI's, from Monster Hunter's symbol list. The movie player sets it (MWSFSFX_SetOutBufSize), and the half-image
   copy steps while a movie plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetOutBufSize
void SFX_SetOutBufSize(SfxHn *hn, int width, int height) {
    hn->width = width;
    hn->height = height;
}

/* Gives the size, in dots across and lines down, of the memory a converter writes pictures to.
   Name: CRI's, from Monster Hunter's symbol list. The movie player and the half-image copy steps ask it while a movie
   plays.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetOutBufSize
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height) {
    int t = hn->width;
    *width = t;
    *height = hn->height;
    return t;
}

/* Gives one of a converter's four conversion tables.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. The movie player asks it through MWSFD_GetSfxCnvTbl.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetCnvTable
int SFX_GetCnvTable(SfxHn *hn, int index) {
    return (int)hn->tbl[index];
}

/* Sets the scale applied to the depth values a converter writes.
   Name: CRI's, from Monster Hunter's symbol list. The movie player sets it through mwPlyFxSetOutZscale.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetOutZscale
void SFX_SetOutZscale(SfxHn *hn, int value) {
    hn->zscale = value;
}

/* Sets the nearest and farthest depth for a converter's depth part.
   Name: CRI's, from Monster Hunter's symbol list. The movie player sets it through mwPlyFxSetZclip.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetZclip
void SFX_SetZclip(SfxHn *hn, float zmin, float zmax) {
    SFXZ_SetZclip(hn->zhn, zmin, zmax);
}

/* Gives the nearest and farthest depth of a converter's depth part.
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it through mwPlyFxGetZclip.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetZclip
void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax) {
    SFXZ_GetZclip(hn->zhn, zmin, zmax);
}

/* Gives the range of depths in one picture of a depth movie, from the movie's tagged information.
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it through MWSFD_GetZfrmRange.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetZfrmRange
void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *first, int *second) {
    SFXZ_GetZfrmRange(hn->zhn, frm->fno, first, second);
}

/* Gives a converter the extra data of the picture it is about to convert.
   Name: CRI's, from Monster Hunter's symbol list. The movie player calls it for each picture while a movie plays
   (MWSFSFX_SetPicUsrDat).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_SetPicUsrDat
void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size) {
    int *sud = hn->sud;
    sud[0] = (int)ud;
    sud[1] = size;
}

/* Says whether the picture to convert has extra data.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_IsEnablePicUsr
int SFX_IsEnablePicUsr(SfxHn *hn) {
    return hn->sud[0] != 0;
}
