// cc: ee-gcc2.96 -O2 -G0
/* The conversion entries of SFX (Sofdec's frame effects): each picks the conversion for the stream's component mode
   or frame format and calls it. Written from Outbreak's code, with the structure names of the Digimon World 4 SFX
   files. In its own object so File 2 can use these while it holds back sfxcnv_MakeTable (its code differs there). */

#ifdef VERSION_F2   /* File 2 has no names for these messages */
#define D_00222BD0 f2_D_002297D0
#define D_00222C08 D_00229808
#define D_00222FA8 D_00229BA8
#define D_00222B88 D_00229788
#endif
#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"

void sfxcnv_MakeTable(SfxHn *hn, SfxFrame *frm, unsigned int compo);

extern char D_00222AF0[];
extern char D_00222BD0[];

void cft_MergeArgb8888mbAlpha(CftArgb8888mb *src, CftArgb8888mb *dst);

void sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst);

/* The component modes SFX knows (17, 33, 49, 65, 241, 257, 4097) and what each conversion does with them. */
/* Converts an ARGB8888 macroblock frame to linear ARGB8888: no change for mode 17, the alpha merge for 33. */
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
        SFXLIB_Error(hn, frm, D_00222AF0);
        break;
    }
}

/* match: statement order (found by search); merges the alpha into the frame's ARGB8888 macroblocks. */
void sfxcnv_CnvAlphFulArgb8888mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    CftArgb8888mb src;
    CftArgb8888mb out;

    src.pitch = frm->width;
    out.pitch = frm->width;
    out.addr = (int)dst;
    src.addr = frm->plane[0].addr;
    src.height = frm->height;
    out.height = frm->height;
    cft_MergeArgb8888mbAlpha(&src, &out);
}

/* The same dispatch for the macroblock output. */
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
        SFXLIB_Error(hn, frm, D_00222BD0);
        break;
    }
}

extern char D_00222AB0[];
extern char D_00222AB8[];
extern char D_00222C08[];
extern char D_00222FA8[];

/* The same for YUV422. */
void sfxcnv_CnvFrmYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst);
/* Converts planar YCC to RGB888 by the component mode, building the colour table first where the mode asks for one. */
void sfxcnv_CnvFrmYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst);
/* The same for ARGB8888, with the alpha variants (modes 33 and 241). */
void sfxcnv_CnvFrmYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
/* The same for macroblock YCC to ARGB8888. */
void sfxcnv_CnvFrmYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);

/* Converts a frame to ARGB8888 by its format: macroblock ARGB, planar YCC or macroblock YCC. */
void sfxcnv_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0);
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
        SFXLIB_Error(hn, frm, D_00222AB8);
        return;
    }
}

/* Converts a frame to YUV422: only the planar YCC format has a conversion. */
void sfxcnv_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToYuv422(hn, frm, dst);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222C08);
        return;
    }
}

/* Converts a frame to RGB888: only the planar YCC format has a conversion. */
void sfxcnv_CnvFrmRGB888(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToRgb888(hn, frm, dst);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222FA8);
        return;
    }
}

extern char D_00222CA8[];

void sfxcnv_CnvOpeqYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf);

/* Converts planar YCC to Y84C44: only mode 17 has a conversion. */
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
        SFXLIB_Error(hn, frm, D_00222CA8);
        break;
    }
}

extern char D_00222FE0[];

int SFX_GetColAdj(SfxHn *hn);
void sfxcnv_CnvYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);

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
        SFXLIB_Error(hn, frm, D_00222FE0);
        break;
    }
}

extern char D_00222C40[];

void sfxcnv_CnvYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);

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
        SFXLIB_Error(hn, frm, D_00222C40);
        break;
    }
}

void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvAlpFul2Ycc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);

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
        SFXLIB_Error(hn, frm, D_00222AF0);
        break;
    }
}

extern char D_00222B88[];
void sfxcnv_CnvYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst);
void sfxcnv_CnvYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst, int tbl);
void sfxcnv_CnvAlphFulYcc420mbToArgb8888mb(SfxHn *hn, SfxFrame *frm, void *dst);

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
        SFXLIB_Error(hn, frm, D_00222AF0);
        break;
    }
}

/* The same for macroblock YCC to ARGB8888 macroblocks. */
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
        SFXLIB_Error(hn, frm, D_00222B88);
        break;
    }
}

void SFX_SetMaxRowToYccPln(SfxFrame *frm, int height);
void SFX_ShiftYccPtrByLine(SfxFrame *frm, int lines);

/* Converts a frame whose two fields are stored apart: each field is converted on its own into every second line. */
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

/* The same for RGB888. */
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

extern char D_00222B50[];

/* Converts a frame to ARGB8888 macroblocks by its format. */
void SFX_CnvFrmARGB8888Mb(SfxHn *hn, SfxFrame *frm, void *dst) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0);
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
        SFXLIB_Error(hn, frm, D_00222B50);
        return;
    }
}

extern char D_00222C70[];

/* Converts a frame to Y84C44: only the planar YCC format has a conversion. */
void SFX_CnvFrmY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    unsigned int fmt = frm->frmfmt;

    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0);
    }
    switch (fmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToY84C44(hn, frm, ybuf, cbuf);
        return;
    case 1:
    case 2:
    default:
        SFXLIB_Error(hn, frm, D_00222C70);
        return;
    }
}
