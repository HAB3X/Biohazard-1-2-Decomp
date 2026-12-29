// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > 00349e30_2.c */
/* CRI SFX, a movie's picture converter: tables and conversions. From God Hand's decomp (god-hand-decomp, MIT):
   src/cod/00349e30.c.
   The words these comments use are explained in libraries/README.md. */


extern void CFT_MakeYcc422ColAdjTbl(int a0, int a1);

/* Builds the colour-adjustment table (CFT_MakeYcc422ColAdjTbl) for output where pairs of dots share one colour value
   (YUV422), in the first of the picture converter's table memories (its address is kept 60 bytes into the record `a0`).
   Runs when a movie's picture conversion builds its tables (sfxcnv_MakeTable).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: GODHAND src/cod/00349e30.c func_0036CA38 (the same bytes as this function, under the donor's name)
void sfxcnv_MakeYuv422ColAdjTbl(int *a0, int a1)  { CFT_MakeYcc422ColAdjTbl(*(int *)((char *)a0 + 0x3C), a1); }

void sfxcnv_CnvFrmRGB888(void);

/* Turns a decoded movie picture into full colour, three bytes a dot: one byte each (0 to 255) of red, green and blue
   (sfxcnv_CnvFrmRGB888 does the work). Runs when the movie player is asked for such a picture (mwPlyFxCnvFrmRGB888).
   Name: from Monster Hunter's symbol table (CRI's own name). */
// src: GODHAND src/cod/00349e30.c SFX_CnvFrmRGB888
void SFX_CnvFrmRGB888(void) {
    sfxcnv_CnvFrmRGB888();
}

/* Would turn a picture stored as "planes" (all the brightness values together, then the colour values) into full
   colour, three bytes a dot; empty in this build. Runs from sfxcnv_CnvYcc420plnToRgb888, which then does nothing.
   Name: from Monster Hunter's symbol table (CRI's own name). */
void sfxcnv_CallYcc420plnToRgb888(void) {
}

extern char D_00222F48[];
extern char D_00222F78[];

/* Builds the table that turns a movie's depth values into the graphics chip's depth values of two bytes each. The depth
   range (the "zclip") must have been set first on the converter's depth helper (SFXZ, kept 36 bytes into the
   converter's record); otherwise an error is reported (D_00222F48, the text "E202282: SFX_MakeTblZ16 : zclip is not
   set."). Runs when the movie player is asked for the table (MWSFD_MakeTblZ16).
   Name: from Monster Hunter's symbol table (CRI's own name). */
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
   Name: from Monster Hunter's symbol table (CRI's own name). */
void SFX_MakeTblZ32(char *sfx, int a) {
    if (SFXZ_IsSetZclip(*(void **)(sfx + 0x24)) != 1) {
        SFXLIB_Error(sfx, a, D_00222F78);
        return;
    }
    sfxcnv_MakeZ32Tbl(sfx, a);
}
