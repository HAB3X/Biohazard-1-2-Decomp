// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00349e30_2.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00349e30.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define SFD_SetOutVol CFT_MakeYcc422ColAdjTbl
#define func_0036CA38 sfxcnv_MakeYuv422ColAdjTbl

extern void SFD_SetOutVol(int a0, int a1);

/* Sets the volume of a movie's sound, by passing it to the movie decoder inside the player record.
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00349e30.c func_0036CA38
void func_0036CA38(int *a0, int a1)  { SFD_SetOutVol(*(int *)((char *)a0 + 0x3C), a1); }

void sfxcnv_CnvFrmRGB888(void);

/* Turns a decoded movie picture into 24-bit colour (8 bits each of red, green and blue).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00349e30.c SFX_CnvFrmRGB888
void SFX_CnvFrmRGB888(void) {
    sfxcnv_CnvFrmRGB888();
}

/* Would convert a picture stored as separate brightness and colour planes into 24-bit colour; empty in this build.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CallYcc420plnToRgb888(void) {
}

extern char D_00222F48[];
extern char D_00222F78[];

/* Builds the table that turns a movie's depth values into 16-bit screen depth. The depth range must have been set
   first; otherwise an error is reported.
   Games: Both games.
   Versions: Japanese. */
void SFX_MakeTblZ16(char *sfx, int a) {
    if (SFXZ_IsSetZclip(*(void **)(sfx + 0x24)) != 1) {
        SFXLIB_Error(sfx, a, D_00222F48);
        return;
    }
    sfxcnv_MakeZ16Tbl(sfx, a);
}

/* Builds the table that turns a movie's depth values into 32-bit screen depth. The depth range must have been set
   first; otherwise an error is reported.
   Games: Both games.
   Versions: Japanese. */
void SFX_MakeTblZ32(char *sfx, int a) {
    if (SFXZ_IsSetZclip(*(void **)(sfx + 0x24)) != 1) {
        SFXLIB_Error(sfx, a, D_00222F78);
        return;
    }
    sfxcnv_MakeZ32Tbl(sfx, a);
}
