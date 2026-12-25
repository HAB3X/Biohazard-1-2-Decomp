// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_scan3.c */
/* CRI SFX: the conversion entries. Each picks the conversion for the stream's composition mode (0x11 opaque; 0x21,
   0x31, 0x41 and 0xF1 with alpha; 0x101 and 0x1001) or frame format and calls it. Written from Outbreak's code, with
   the structure names of the Digimon World 4 SFX files. In its own object so File 2 can use these while it holds back
   sfxcnv_MakeTable (its code differs there).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these messages */
#define D_00222BD0 f2_D_002297D0
#define D_00222C08 D_00229808
#define D_00222FA8 D_00229BA8
#define D_00222B88 D_00229788
#endif
#include "cri/sfx_ob.h" /* Outbreak's layout */

void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int compo);

extern char D_00222AF0[];
extern char D_00222BD0[];
void CFT_Argb8888mbToA256V(CftArgb8888mb *src, CftArgb8888mb *dst);
void sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst);

extern char D_00222AB0[];
extern char D_00222AB8[];
extern char D_00222C08[];
extern char D_00222FA8[];
extern char D_00222CA8[];
extern char D_00222FE0[];
extern char D_00222C40[];
extern char D_00222B88[];
extern char D_00222B50[];
extern char D_00222C70[];
void sfxcnv_CnvFrmYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvFrmYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvFrmYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvFrmYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvOpeqYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf);
void sfxcnv_CnvYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst);
void SFX_SetMaxRowToYccPln(SfxFrame *frm, int height);
void SFX_ShiftYccPtrByLine(SfxFrame *frm, int lines);
void CFT_Ycc420plnToA256UserTable(CftYccPln *src, CftOutPic *out, void *table);
void CFT_Ycc420plnToA256V(CftYccPln *src, CftOutPic *out);
int sfxcnv_IsCnvUpHalf();
void sfxcnv_CallYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, void *table);
void sfxcnv_CallYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, void *table);
void sfxcnv_CallYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, void *table);
void CFT_Argb420ToArgb8(char *y, void *dst, int pitch, int height);
void CFT_Ycc420mbToArgb8888(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888UserTable(SfxPlane *src, CftOutPic *out, void *table);
void CFT_Ycc420mbToA256UserTable(SfxPlane *src, CftOutPic *out, void *table);
void CFT_Ycc420mbToA256mbUserTable(SfxPlane *src, CftOutPic *out, void *table);
void CFT_Ycc420mbToArgb8888mb(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888mbUserTable(SfxPlane *src, CftOutPic *out, void *table);
void CFT_Ycc420plnToY84C44(CftYccPln *src, void *dst, void *cbuf, int stride,
                                                              int height);

/* Finishes a picture that the movie chip already delivered as 32-bit colour in blocks. Plain pictures need nothing;
   with a mask in the other half, the mask is merged in. A mode with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmARGB8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmArgb8888mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        break;
    case 0x21:
        sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(hn, frm, dst);
        break;
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x101:
    case 0x1001:
    default:
        SFXLIB_Error(hn, frm, D_00222AF0 /* "E201182: CnvToArgb8888 : compo is not support." */);
        break;
    }
}

/* Merges the see-through mask from the other half of a block-ordered 32-bit picture into the picture's see-through
   bytes.
   Code note: the stores are in the order that rebuilds the original program.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each masked picture while a movie plays.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftArgb8888mb src;
    CftArgb8888mb out;

    src.pitch = frm->width;
    out.pitch = frm->width;
    out.addr = (int)dst;
    src.addr = frm->plane[0].addr;
    src.height = frm->height;
    out.height = frm->height;
    CFT_Argb8888mbToA256V(&src, &out);
}

/* Finishes a block-ordered 32-bit picture for block-ordered output: nothing for plain pictures, the mask merged in
   for masked ones. A mode with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   SFX_CnvFrmARGB8888Mb.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        break;
    case 0x21:
        sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(hn, frm, dst);
        break;
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x101:
    case 0x1001:
    default:
        SFXLIB_Error(hn, frm, D_00222BD0 /* "E212182: CnvToArgb8888mb : compo is not support." */);
        break;
    }
}

/* Converts a decoded picture into 32-bit colour, by the layout it was decoded in: separate brightness and colour
   parts, brightness-and-colour blocks, or 32-bit colour blocks. If the combining mode has not been set, it is read
   from the movie's tagged information first. An unknown layout is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays: the movie player's 32-bit
   colour copies come here.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToArgb8888(hn, frm, dst);
        return;
    case 1:
        sfxcnv_CnvFrmYcc420mbToArgb8888(hn, frm, dst);
        return;
    case 2:
        sfxcnv_CnvFrmArgb8888mbToArgb8888(hn, frm, dst);
        return;
    default:
        SFXLIB_Error(hn, frm, D_00222AB8 /* "E201181: SFX_CnvFrmArgb8888 : frmfmt is not support." */);
        return;
    }
}

/* Converts a decoded picture into the half-width-colour layout. Only pictures decoded as separate brightness and
   colour parts can be; other layouts are reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays: the movie player's
   half-width-colour copies come here.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToYuv422(hn, frm, dst);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222C08 /* "E201183: SFX_CnvFrmYUV422 : frmfmt is not support." */);
        return;
    }
}

/* Converts a decoded picture into 24-bit colour. Only pictures decoded as separate brightness and colour parts can
   be; other layouts are reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture that is copied as 24-bit colour while a movie
   plays.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmRGB888(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToRgb888(hn, frm, dst);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222FA8 /* "E301281: SFX_CnvFrmRgb888 : frmfmt is not support." */);
        return;
    }
}

/* Converts a picture in separate parts into 8-bit brightness plus 4-bit colour, for plain and depth movies. A mode
   with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through SFX_CnvFrmY84C44.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    switch (hn->compo) {
    case 0x11:
    case 0x101:
        sfxcnv_CnvOpeqYcc420plnToY84C44(hn, frm, ybuf, cbuf);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x1001:
    default:
        SFXLIB_Error(hn, frm, D_00222CA8 /* "E201192: CnvToY84C44 : compo is not support." */);
        break;
    }
}

/* Converts a picture in separate parts into 24-bit colour, by the combining mode, building the colour correction
   table first when that is wanted. A mode with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmRGB888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420plnToRgb888(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420plnToRgb888(hn, frm, dst, 1);
        }
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420plnToRgb888(hn, frm, dst, 1);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x101:
    default:
        SFXLIB_Error(hn, frm, D_00222FE0 /* "E301282: CnvToRgb888 : compo is not support." */);
        break;
    }
}

/* Sets up and calls the conversion of a picture in separate parts into 24-bit colour: the three parts' addresses and
   line lengths, the output size (half height when the other half is a mask), and the table if one is used.
   Code note: the output place is stored first and kept as a byte address, like the three parts' addresses, as the
   original program does.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmYcc420plnToRgb888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    if (hn->width != 0) {
        out.stride = hn->width;
    } else {
        out.stride = luma->pitch * 3;
    }
    {
        void *table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToRgb888(hn, frm, &src, &out, table);
    }
}

/* Converts a picture in separate parts into the half-width-colour layout, by the combining mode, building the colour
   correction table first when that is wanted. A mode with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmYUV422.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x16);
            sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 1);
        }
        break;
    case 0x101:
        sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 0);
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420plnToYuv422(hn, frm, dst, 1);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xF1:
    default:
        SFXLIB_Error(hn, frm, D_00222C40 /* "E201182: CnvToYuv422 : compo is not support." */);
        break;
    }
}

/* Sets up and calls the conversion of a picture in separate parts into the half-width-colour layout: the three
   parts' addresses and line lengths, the output size, and the table if one is used.
   Code note: the output place is stored first and kept as a byte address, like the three parts' addresses, as the
   original program does.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmYcc420plnToYuv422.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    if (hn->width != 0) {
        out.stride = hn->width;
    } else {
        out.stride = luma->pitch;
    }
    if (hn->height != 0) {
        out.planeHeight = hn->height;
    } else {
        out.planeHeight = luma->height;
    }
    {
        void *table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToYuv422(hn, frm, &src, &out, table);
    }
}

/* Converts a picture in separate parts into 32-bit colour, by the combining mode, building whichever table the mode
   needs first. The combining modes are: 0x11 plain; 0x21 the see-through mask is in the other half of the picture;
   0x31 see-through by brightness; 0x41 three levels of see-through; 0xF1 a second kind of full mask; 0x101 depth
   movie; 0x1001 colour corrected. A mode with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmARGB8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        }
        break;
    case 0x101:
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 0);
        break;
    case 0xF1:
        sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(hn, frm, dst);
        break;
    case 0x21:
        sfxcnv_MakeTable(hn, frm, 1);
        sfxcnv_CnvAlphFulYcc420plnToArgb8888(hn, frm, dst);
        break;
    case 0x31:
        sfxcnv_MakeTable(hn, frm, 2);
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        break;
    case 0x41:
        sfxcnv_MakeTable(hn, frm, 3);
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 1);
        break;
    default:
        SFXLIB_Error(hn, frm, D_00222AF0 /* "E201182: CnvToArgb8888 : compo is not support." */);
        break;
    }
}

/* Sets up and calls the conversion of a picture in separate parts into 32-bit colour: the three parts' addresses and
   line lengths, the output size (half height when the other half is a mask), and the table if one is used.
   Code note: the output place is stored first and kept as a byte address, like the three parts' addresses, as the
   original program does.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmYcc420plnToArgb8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    out.addr = dst;
    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.width = frm->width;
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    {
        void *table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToArgb8888(hn, frm, &src, &out, table);
    }
}

/* Converts a picture of the second full-mask kind into 32-bit colour with the colour converter's own routine for
   that layout.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture of that kind while a movie plays, through
   sfxcnv_CnvFrmYcc420plnToArgb8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];

    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.addr = dst;
    out.width = frm->width;
    out.height = frm->height;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    CFT_Argb420ToArgb8(luma->addr, dst, luma->pitch, luma->height);
}

/* Converts a picture in brightness-and-colour blocks into ordinary line-by-line 32-bit colour, by the combining
   mode, building whichever table the mode needs first. A mode with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmARGB8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        }
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        break;
    case 0x31:
        sfxcnv_MakeTable(hn, frm, 2);
        sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        break;
    case 0x41:
        sfxcnv_MakeTable(hn, frm, 3);
        sfxcnv_CnvYcc420mbToArgb8888(hn, frm, dst, 1);
        break;
    case 0x21:
        sfxcnv_MakeTable(hn, frm, 1);
        sfxcnv_CnvAlphFulYcc420mbToArgb8888(hn, frm, dst);
        break;
    case 0xF1:
    case 0x101:
    default:
        SFXLIB_Error(hn, frm, D_00222AF0 /* "E201182: CnvToArgb8888 : compo is not support." */);
        break;
    }
}

/* Sets up and calls the conversion of a block-ordered picture into line-by-line 32-bit colour, with the converter's
   table or the library's own.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmYcc420mbToArgb8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    out.addr = dst;
    src.pitch = frm->width;
    src.height = frm->height;
    out.width = frm->width;
    src.addr = luma->addr;
    if (sfxcnv_IsCnvUpHalf() == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    if (useTable == 1) {
        CFT_Ycc420mbToArgb8888UserTable(&src, &out, hn->tbl[0]);
    } else {
        CFT_Ycc420mbToArgb8888(&src, &out);
    }
}

/* Converts a block-ordered picture whose other half is a see-through mask into line-by-line 32-bit colour: first the
   colour from the picture half, then the see-through bytes from the mask half.
   Code note: both halves set the three parts in the same order, and the output place is a byte address, as the original
   program does.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each masked picture while a movie plays, through
   sfxcnv_CnvFrmYcc420mbToArgb8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvAlphFulYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    src.addr = luma->addr;
    src.pitch = frm->width;
    out.width = frm->width;
    src.height = frm->height;
    out.addr = dst;
    out.height = frm->height / 2;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    CFT_Ycc420mbToArgb8888(&src, &out);
    src.addr = luma->addr;
    src.pitch = frm->width;
    out.width = frm->width;
    src.height = frm->height;
    out.addr = dst;
    out.height = frm->height;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    CFT_Ycc420mbToA256UserTable(&src, &out, hn->tbl[0]);
}

/* Converts a picture in brightness-and-colour blocks into 32-bit colour kept in block order, by the combining mode,
   building whichever table the mode needs first. A mode with no conversion here is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   SFX_CnvFrmARGB8888Mb.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvFrmYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    switch (hn->compo) {
    case 0x11:
        if (SFX_GetColAdj(hn) != 1) {
            sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 0);
        } else {
            sfxcnv_MakeTable(hn, frm, 0x15);
            sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        }
        break;
    case 0x1001:
        sfxcnv_MakeTable(hn, frm, 0x15);
        sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        break;
    case 0x31:
        sfxcnv_MakeTable(hn, frm, 2);
        sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        break;
    case 0x41:
        sfxcnv_MakeTable(hn, frm, 3);
        sfxcnv_CnvYcc420mbToArgb8888mb(hn, frm, dst, 1);
        break;
    case 0x21:
        sfxcnv_MakeTable(hn, frm, 1);
        sfxcnv_CnvAlphFulYcc420mbToArgb8888mb(hn, frm, dst);
        break;
    case 0xF1:
    case 0x101:
    default:
        /* "E212173: sfxcnv_CnvFrmYcc420mbToArgb8888mb() : compo is not support." */
        SFXLIB_Error(hn, frm, D_00222B88);
        break;
    }
}

/* Sets up and calls the conversion of a block-ordered picture into block-ordered 32-bit colour, with the converter's
   table or the library's own.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmYcc420mbToArgb8888mb.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    out.addr = dst;
    src.pitch = frm->width;
    src.height = frm->height;
    out.width = frm->width;
    src.addr = luma->addr;
    if (sfxcnv_IsCnvUpHalf() == 1) {
        out.height = frm->height / 2;
    } else {
        out.height = frm->height;
    }
    out.stride = hn->width != 0 ? hn->width : luma->pitch << 2;
    if (useTable == 1) {
        CFT_Ycc420mbToArgb8888mbUserTable(&src, &out, hn->tbl[0]);
    } else {
        CFT_Ycc420mbToArgb8888mb(&src, &out);
    }
}

/* Converts a block-ordered picture whose other half is a see-through mask into block-ordered 32-bit colour: first
   the colour, then the see-through bytes from the mask half.
   Code note: the table and the output place are read as addresses (a byte address for the output), as the original
   program does.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each masked picture while a movie plays, through
   sfxcnv_CnvFrmYcc420mbToArgb8888mb.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvAlphFulYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    src.pitch = frm->width;
    src.height = frm->height;
    src.addr = luma->addr;
    out.height = frm->height / 2;
    out.addr = dst;
    out.width = frm->width;
    CFT_Ycc420mbToArgb8888mb(&src, &out);
    src.pitch = frm->width;
    src.height = frm->height;
    out.addr = dst;
    src.addr = luma->addr;
    out.width = frm->width;
    out.height = frm->height;
    CFT_Ycc420mbToA256mbUserTable(&src, &out, hn->tbl[0]);
}

/* Converts a picture stored as two separate half-images into 32-bit colour, weaving them: each half-image is
   converted on its own into every second line of the output.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmARGB8888FromDivField(SfxHn *hn, SfxFrame *frm, char *buf) {
    int size[2];
    int height = frm->height;
    int half;

    SFX_GetOutBufSize(hn, &size[0], &size[1]);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    half = height / 2;
    frm->height /= 2;
    SFX_SetMaxRowToYccPln(frm, half);
    sfxcnv_CnvFrmARGB8888(hn, frm, buf);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    SFX_SetMaxRowToYccPln(frm, height);
    SFX_ShiftYccPtrByLine(frm, half);
    sfxcnv_CnvFrmARGB8888(hn, frm, buf + size[0]);
}

/* Converts a picture stored as two separate half-images into 24-bit colour, weaving them: each half-image is
   converted on its own into every second line of the output.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmRGB888FromDivField(SfxHn *hn, SfxFrame *frm, char *buf) {
    int size[2];
    int height = frm->height;
    int half;

    SFX_GetOutBufSize(hn, &size[0], &size[1]);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    half = height / 2;
    frm->height /= 2;
    SFX_SetMaxRowToYccPln(frm, half);
    sfxcnv_CnvFrmRGB888(hn, frm, buf);
    SFX_SetOutBufSize(hn, size[0] * 2, height);
    SFX_SetMaxRowToYccPln(frm, height);
    SFX_ShiftYccPtrByLine(frm, half);
    sfxcnv_CnvFrmRGB888(hn, frm, buf + size[0]);
}

/* Converts a decoded picture into 32-bit colour kept in block order, by the layout it was decoded in. Pictures in
   separate parts cannot be; that is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. The movie player calls it through mwPlyFxCnvFrmMbARGB8888.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmARGB8888Mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 1:
        sfxcnv_CnvFrmYcc420mbToArgb8888mb(hn, frm, dst);
        return;
    case 2:
        sfxcnv_CnvFrmArgb8888mbToArgb8888mb(hn, frm, dst);
        return;
    case 3:
    default:
        SFXLIB_Error(hn, frm, D_00222B50 /* "E212172: SFX_CnvFrmMbARGB8888 : frmfmt is not support." */);
        return;
    }
}

/* Converts a decoded picture into 8-bit brightness plus 4-bit colour. Only pictures decoded as separate parts can
   be; other layouts are reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. The movie player calls it through mwPlyFxCnvFrmY84C44.
   Games: Both games.
   Versions: Japanese. */
void SFX_CnvFrmY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToY84C44(hn, frm, ybuf, cbuf);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222C70 /* "E201193: SFX_CnvFrmY84C44 : frmfmt is not support." */);
        return;
    }
}

/* Converts a picture in separate parts whose lower half is a see-through mask into 32-bit colour: first the colour
   from the upper half, then the see-through bytes from the brightness of the lower half.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each masked picture while a movie plays, through
   sfxcnv_CnvFrmYcc420plnToArgb8888.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvAlphFulYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftYccPln src;
    CftOutPic out;
    SfxPlane *luma;
    SfxPlane *cb;
    SfxPlane *cr;
    int half;

    sfxcnv_CnvYcc420plnToArgb8888(hn, frm, dst, 0);
    luma = &frm->plane[0];
    cb = &frm->plane[1];
    cr = &frm->plane[2];
    half = luma->pitch * luma->height / 2;
    src.y = (char *)luma->addr + half;
    src.u = (char *)cb->addr + half / 2;
    src.v = (char *)cr->addr + half / 2;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    out.addr = dst;
    out.width = frm->width;
    out.height = frm->height / 2;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    if (SFX_GetCcirFx() == 1) {
        CFT_Ycc420plnToA256UserTable(&src, &out, hn->tbl[0]);
    } else {
        CFT_Ycc420plnToA256V(&src, &out);
    }
}

/* Sets up the conversion of a picture in separate parts into 8-bit brightness plus 4-bit colour. In this build the
   conversion it calls is empty.
   Name: CRI's, from Monster Hunter's symbol list. Runs for each picture while a movie plays, through
   sfxcnv_CnvFrmYcc420plnToY84C44.
   Games: Both games.
   Versions: Japanese. */
void sfxcnv_CnvOpeqYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    CftYccPln src;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];
    int stride;
    int height;

    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    if (hn->width == 0) {
        stride = luma->pitch;
    } else {
        stride = hn->width;
    }
    if (hn->height == 0) {
        height = luma->height;
    } else {
        height = hn->height;
    }
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        height /= 2;
    }
    CFT_Ycc420plnToY84C44(&src, ybuf, cbuf, stride, height);
}
