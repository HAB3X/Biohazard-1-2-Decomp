// cc: ee-gcc2.96 -O2 -G0 -fno-schedule-insns
/* BOTH GAMES | libraries > cri > sofdec > sfxcnv_convert.c */
/* The SFX converters that turn one decoded frame into pixels: each describes the source planes and the output
   picture in two small structures on the stack and hands them to a CFT colour converter. Written from
   Outbreak's code, with the structure names of the Digimon World 4 SFX files.
   Several drafts come closest with sfxcnv_scan3.c's flags (-O2 -G0, written as if/else) or with -fno-strict-aliasing;
   sfxcnv_CnvAlphFulYcc420plnToArgb8888 matched that way and moved there. */

#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sfx_ob.h" /* Outbreak's layout */

int sfxcnv_IsCnvUpHalf();
void sfxcnv_CallYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, int table);
void sfxcnv_CallYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, int table);
void sfxcnv_CallYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, CftYccPln *src, CftOutPic *out, int table);
void sfxcnv_CnvYcc420plnToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable);
void empty_original_split_plane_auxiliary_output_hook_candidate(CftYccPln *src, void *dst, void *cbuf, int stride,
                                                              int height);
void CFT_Ycc420mbToArgb8888(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888UserTable(SfxPlane *src, CftOutPic *out, int table);
void CFT_Ycc420mbToArgb8888mb(SfxPlane *src, CftOutPic *out);
void CFT_Ycc420mbToArgb8888mbUserTable(SfxPlane *src, CftOutPic *out, int table);
void CFT_Ycc420mbToA256UserTable(SfxPlane *src, CftOutPic *out, int table);
void CFT_Ycc420mbToA256mbUserTable(SfxPlane *src, CftOutPic *out, int table);

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420plnToArgb8888: 2 words with -O2 -G0 (not this file's flags): the store of dst sits one instruction late, after the address of the third plane */
/* Converts a planar YCC frame to ARGB8888. */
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
        int table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToArgb8888(hn, frm, &src, &out, table);
    }
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvAlphFulYcc420mbToArgb8888: 17 words with -O2 -G0 (not this file's flags): the loads and stack stores of the two blocks are scheduled in another order */
/* The macroblock frame with alpha in its lower half, to linear ARGB8888. */
void sfxcnv_CnvAlphFulYcc420mbToArgb8888(SfxHn *hn, SfxFrame *frm, void *dst) {
    SfxPlane src;
    CftOutPic out;
    SfxPlane *luma = &frm->plane[0];

    out.width = frm->width;
    src.addr = luma->addr;
    out.height = frm->height / 2;
    src.pitch = frm->width;
    src.height = frm->height;
    out.addr = dst;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    CFT_Ycc420mbToArgb8888(&src, &out);
    out.width = frm->width;
    src.addr = luma->addr;
    out.addr = dst;
    out.height = frm->height;
    src.pitch = frm->width;
    src.height = frm->height;
    if (hn->width == 0) {
        out.stride = luma->pitch << 2;
    } else {
        out.stride = hn->width;
    }
    CFT_Ycc420mbToA256UserTable(&src, &out, hn->tbl[0]);
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvAlphFulYcc420mbToArgb8888mb: 15 words with -O2 -G0 (not this file's flags): the loads and stack stores of the two blocks are scheduled in another order */
/* The macroblock frame with alpha in its lower half, to macroblock ARGB8888. */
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
#endif

/* Converts a field-divided frame to YUV422: half the output rows, then the YCC pointers move on by that many. */
void SFX_CnvFrmYUV420FromDivField(SfxHn *hn, SfxFrame *frm, void *dst) {
    int width;
    int rows;
    int fieldRows;
    int height = frm->height;

    SFX_GetOutBufSize(hn, &width, &rows);
    fieldRows = height / 2;
    frm->height = frm->height / 2;
    SFX_SetMaxRowToYccPln(frm, fieldRows);
    sfxcnv_CnvFrmYUV422(hn, frm, dst);
    SFX_SetMaxRowToYccPln(frm, height);
    SFX_ShiftYccPtrByLine(frm, fieldRows);
}

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420plnToYuv422: 2 words with -O2 -G0 (not this file's flags): as sfxcnv_CnvYcc420plnToArgb8888 */
/* Converts a planar YCC frame to YUV422. */
void sfxcnv_CnvYcc420plnToYuv422(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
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
    out.addr = dst;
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
        int table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToYuv422(hn, frm, &src, &out, table);
    }
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvOpeqYcc420plnToY84C44: 2 short with -O2 -G0 (not this file's flags): the game keeps the luma
                       pitch and the handle's height in registers of their own and copies them to the stride and
                       the height before the two choices; here they load straight into the saved registers */
/* Converts planar YCC to Y84C44: a luma buffer and a chroma buffer. */
void sfxcnv_CnvOpeqYcc420plnToY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf) {
    CftYccPln src;
    SfxPlane *luma = &frm->plane[0];
    SfxPlane *cb = &frm->plane[1];
    SfxPlane *cr = &frm->plane[2];
    int stride;
    int height;

    stride = luma->pitch;
    height = hn->height;
    src.y = luma->addr;
    src.u = cb->addr;
    src.v = cr->addr;
    src.ypitch = luma->pitch;
    src.upitch = cb->pitch;
    src.vpitch = cr->pitch;
    if (hn->width != 0) {
        stride = hn->width;
    }
    if (height == 0) {
        height = luma->height;
    }
    if (sfxcnv_IsCnvUpHalf(hn) == 1) {
        height /= 2;
    }
    empty_original_split_plane_auxiliary_output_hook_candidate(&src, ybuf, cbuf, stride, height);
}
#endif

#ifdef NON_MATCHING /* sfxcnv_CnvYcc420plnToRgb888: 2 words with -O2 -G0 (not this file's flags): as sfxcnv_CnvYcc420plnToArgb8888 */
/* Converts a planar YCC frame to RGB888. */
void sfxcnv_CnvYcc420plnToRgb888(SfxHn *hn, SfxFrame *frm, void *dst, int useTable) {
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
    out.addr = dst;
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
        int table = 0;
        if (useTable == 1) {
            table = hn->tbl[0];
        }
        sfxcnv_CallYcc420plnToRgb888(hn, frm, &src, &out, table);
    }
}
#endif
