// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00349e30_2.c */
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/00349e30.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* The code below calls CFT_MakeYcc422ColAdjTbl (builds a colour-adjustment table) by a leftover name from the donor,
   SFD_SetOutVol, a sound name; the next line swaps the real name in. */
#define SFD_SetOutVol CFT_MakeYcc422ColAdjTbl

extern void SFD_SetOutVol(int a0, int a1);

/* Builds one of a movie's picture-conversion tables, the colour-adjustment one for output where pairs of dots share one
   colour value (YUV422): it takes the value kept 60 bytes into the conversion record (`a0`) and hands it, with `a1`, to
   CFT_MakeYcc422ColAdjTbl. (The code calls that function by the leftover name SFD_SetOutVol, a sound name; the #define
   line above swaps the real name in.) Runs when a movie's picture conversion builds its tables (sfxcnv_MakeTable).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00349e30.c func_0036CA38 (the same bytes as this function, under the donor's name)
void sfxcnv_MakeYuv422ColAdjTbl(int *a0, int a1)  { SFD_SetOutVol(*(int *)((char *)a0 + 0x3C), a1); }

void sfxcnv_CnvFrmRGB888(void);

/* Turns a decoded movie picture into full colour, three bytes a dot: one byte each (0 to 255) of red, green and blue
   (sfxcnv_CnvFrmRGB888 does the work). Runs when the movie player is asked for such a picture (mwPlyFxCnvFrmRGB888).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: GODHAND src/cod/00349e30.c SFX_CnvFrmRGB888
void SFX_CnvFrmRGB888(void) {
    sfxcnv_CnvFrmRGB888();
}

/* Would turn a picture stored as "planes" (all the brightness values together, then the colour values) into full
   colour, three bytes a dot; empty in this build. Runs from sfxcnv_CnvYcc420plnToRgb888, which then does nothing.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CallYcc420plnToRgb888(void) {
}

extern char D_00222F48[];
extern char D_00222F78[];

/* Builds the table that turns a movie's depth values into the graphics chip's depth values of two bytes each. The depth
   range (the "zclip") must have been set first on the converter's depth helper (SFXZ, kept 36 bytes into the
   converter's record); otherwise an error is reported (D_00222F48, the text "E202282: SFX_MakeTblZ16 : zclip is not
   set."). Runs when the movie player is asked for the table (MWSFD_MakeTblZ16).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void SFX_MakeTblZ16(char *sfx, int a) {
    if (SFXZ_IsSetZclip(*(void **)(sfx + 0x24)) != 1) {
        SFXLIB_Error(sfx, a, D_00222F48);
        return;
    }
    sfxcnv_MakeZ16Tbl(sfx, a);
}

/* Builds the table that turns a movie's depth values into the graphics chip's depth values of four bytes each. The
   depth range (the "zclip") must have been set first on the converter's depth helper (SFXZ, kept 36 bytes into the
   converter's record); otherwise an error is reported (D_00222F78, the text "E202281: SFX_MakeTblZ32 : zclip is not
   set."). Runs when the movie player is asked for the table (MWSFD_MakeTblZ32).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void SFX_MakeTblZ32(char *sfx, int a) {
    if (SFXZ_IsSetZclip(*(void **)(sfx + 0x24)) != 1) {
        SFXLIB_Error(sfx, a, D_00222F78);
        return;
    }
    sfxcnv_MakeZ32Tbl(sfx, a);
}
