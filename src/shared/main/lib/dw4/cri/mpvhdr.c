// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvbits.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sj.h"
#include "dw4/stdlib.h"

extern char mpv_tag_idcprec[];
extern char mpv_tag_stccode[];

void MPV_SetUsrSj(MpvHn *mpv, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj);

void MPV_SetPicUsrBuf(MpvHn *mpv, char *buf, int size);

void MPV_GetPicUsr(MpvHn *mpv, char **buf, int *len);

int mpvhdec_GetCodec(MpvHn *mpv, SfdSjChunk *buf);
int mpvhdec_GetCurDelim(SfdSj *sj);
int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SfdSj *sj);
int mpv_DecSeqHdr(MpvHn *mpv, SfdSj *sj);
int mpvhdec_DecGscSj(MpvHn *mpv, SfdSj *sj);
int mpv_DecPicHdr(MpvHn *mpv, SfdSj *sj);
int mpvhdec_DecEscSj(MpvHn *mpv, SfdSj *sj, int type);
int mpvhdec_DecUdscSj(MpvHn *mpv, SfdSj *sj, int type);

int MPV_DecodePicAtrSj(MpvHn *mpv, SfdSj *sj);


/* Classifies the start code at the head of the stream joint without taking any data. */
// src: DW4 src/cri/mpvhdr.c mpvhdec_GetCurDelim
int mpvhdec_GetCurDelim(SfdSj *sj) {
    SfdSjChunk ck;

    sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
    sj->vtbl->ungetChunk(sj, 1, &ck);
    if (ck.len < 4) {
        return 0;
    }
    return MPV_CheckDelim((unsigned char *)ck.data);
}


/* MPV_DecodePicAtrSj on a buffer, through a temporary memory stream joint; *used gets the bytes taken. */
// src: DW4 src/cri/mpvhdr.c MPV_DecodePicAtr
int MPV_DecodePicAtr(MpvHn *mpv, SfdSjChunk *buf, int *used) {
    SfdSj *sj;
    int result;

    sj = SJMEM_Create(buf->data, buf->len);
    if (sj == 0) {
        return -1;
    }
    result = MPV_DecodePicAtrSj(mpv, sj);
    *used = buf->len - sj->vtbl->getNumData(sj, 1);
    sj->vtbl->destroy(sj);
    return result;
}

int mpvhdec_GetCodec(MpvHn *mpv, SfdSjChunk *buf);

int mpv_DecSeqHdr(MpvHn *mpv, SfdSj *sj);

int mpvhdec_DecGscSj(MpvHn *mpv, SfdSj *sj);

int mpv_DecPicHdr(MpvHn *mpv, SfdSj *sj);

int mpvhdec_DecEscSj(MpvHn *mpv, SfdSj *sj, int type);

int mpv_ScanUsrTags(MpvHn *mpv, char *buf, int size);
int mpvhdec_AnalyUd(MpvHn *mpv, char *data, int len);

int mpvhdec_DecUdscSj(MpvHn *mpv, SfdSj *sj, int type);

int mpvhdec_AnalyUd(MpvHn *mpv, char *data, int len);

int mpv_ScanUsrTags(MpvHn *mpv, char *buf, int size);


/* Moves a (data, remaining, offset) cursor to the next start code and returns its class; with none the
 * whole remainder is skipped and 0 returned. */
// src: DW4 src/cri/mpvhdr.c MPVHDEC_GoNextDelim
int MPVHDEC_GoNextDelim(char **data, int *remaining, int *offset) {
    char *found;
    int skip;
    int kind;

    found = MPV_SearchDelim(*data, *remaining, -1);
    kind = 0;
    if (found == 0) {
        skip = *remaining;
    } else {
        kind = MPV_CheckDelim((unsigned char *)found);
        skip = found - *data;
    }
    *remaining -= skip;
    *data += skip;
    *offset += skip;
    return kind;
}


/* Consumes the stream joint up to its next start code and returns that code's class (0 when the data
 * runs out; the last three bytes are kept for a start code split across chunks). */
// src: DW4 src/cri/mpvhdr.c MPV_GoNextDelimSj
int MPV_GoNextDelimSj(SfdSj *sj) {
    SfdSjChunk ck;
    SfdSjChunk rest;
    char *p;
    int kind;

    for (;;) {
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        if (ck.len < 4) {
            sj->vtbl->ungetChunk(sj, 1, &ck);
            kind = 0;
            break;
        }
        p = MPV_SearchDelim(ck.data, ck.len, -1);
        if (p == 0) {
            SJ_SplitChunk(&ck, ck.len - 3, &ck, &rest);
            sj->vtbl->putChunk(sj, 0, &ck);
            sj->vtbl->ungetChunk(sj, 1, &rest);
        } else {
            kind = MPV_CheckDelim((unsigned char *)p);
            SJ_SplitChunk(&ck, p - ck.data, &ck, &rest);
            sj->vtbl->putChunk(sj, 0, &ck);
            sj->vtbl->ungetChunk(sj, 1, &rest);
            break;
        }
    }
    return kind;
}

int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SfdSj *sj);


/* Moves n bytes from one side of the stream joint to the other; returns how many moved. */
// src: DW4 src/cri/mpvhdr.c MPV_MoveChunk
int MPV_MoveChunk(SfdSj *sj, int id, int n) {
    SfdSjChunk ck;
    int other = id == 0;

    sj->vtbl->getChunk(sj, id, n, &ck);
    sj->vtbl->putChunk(sj, other, &ck);
    return ck.len;
}

int mpvhdec_ReturnZero1(void);

int mpvhdec_ReturnZero2(void);
