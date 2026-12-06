// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/m2v_ob.h" /* Outbreak's layout */
#include "dw4/cri/m2v.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"

// src: DW4 src/cri/m2vhdec.c resetQuantiserMatrix
void resetQuantiserMatrix(Mpeg2Ext *h)  {
}

/* Works out the picture's size in macroblocks, its padded size and the colour planes' size. */
// src: DW4 src/cri/m2vhdec.c calcHvSize
void calcHvSize(Mpeg2Ext *h) {
    int width = (h->horizontal_size_extension << 12) | h->horizontal_size_value;
    int height = (h->vertical_size_extension << 12) | h->vertical_size_value;

    h->mb_width = (unsigned int)(width + 15) >> 4;
    h->horizontal_size = width;
    h->vertical_size = height;
    if (h->progressive_sequence == 1) {
        h->mb_height = (unsigned int)(height + 15) >> 4;
    } else if (h->picture_structure == 3) {
        h->mb_height = ((unsigned int)(height + 31) >> 5) * 2;
    } else {
        h->mb_height = (unsigned int)(height + 31) >> 5;
    }
    h->padded_width = h->mb_width * 16;
    h->padded_height = h->mb_height * 16;
    h->half_width = (h->chroma_format != 3) ? h->padded_width >> 1 : h->padded_width;
    h->half_height = (h->chroma_format == 1) ? h->padded_height >> 1 : h->padded_height;
}

extern int D_002200E0[]; /* the DC predictor's reset value by intra_dc_precision: 0x80 .. 0x400 */
extern int D_002200F0[]; /* the intra DC multiplier by intra_dc_precision: 8 .. 1 */

/* Works out the values that follow from the picture coding extension. */
// src: DW4 src/cri/m2vhdec.c calcPictureCodingExt
void calcPictureCodingExt(Mpeg2Ext *h) {
    if (h->picture_structure == 3) {
        h->field_parity = 0;
        h->second_field = 0;
    } else {
        h->second_field = h->field_parity % 2;
        h->field_parity++;
    }
    h->dc_dct_pred_reset = D_002200E0[h->intra_dc_precision];
    h->intra_dc_mult = D_002200F0[h->intra_dc_precision];
}

/* Copies the decoded picture's header fields into the attributes handed to callers. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_SetPicAtr
void m2vhdec_SetPicAtr(M2vObj *hn) {
    Mpeg2Ext *h = &hn->ext;
    M2vPicAtr *a = &hn->picatr;

    a->horizontal_size = h->horizontal_size;
    a->vertical_size = h->vertical_size;
    a->mb_width = h->mb_width;
    a->mb_height = h->mb_height;
    a->frame_rate_code = h->frame_rate_code;
    a->temporal_reference = h->temporal_reference;
    a->picture_coding_type = h->picture_coding_type;
    a->drop_frame_flag = h->drop_frame_flag;
    a->time_code_hours = h->time_code_hours;
    a->time_code_minutes = h->time_code_minutes;
    a->time_code_seconds = h->time_code_seconds;
    a->time_code_pictures = h->time_code_pictures;
    a->gsc_count = h->gsc_count;
    a->shc_count = h->shc_count;
    a->picture_structure = h->picture_structure;
    a->chroma_format = (M2vChromaFormat)h->chroma_format;
    a->progressive_frame = h->progressive_frame;
    a->top_field_first = h->top_field_first;
    a->repeat_first_field = h->repeat_first_field;
}

char *parseShc(M2vObj *hn, char *p);
char *parseSec(M2vObj *hn, char *p);
char *parseUdsc(M2vObj *hn, char *p);
char *parseEsc(M2vObj *hn, char *p);
char *parseGsc(M2vObj *hn, char *p);
char *parsePsc(M2vObj *hn, char *p);
int MPV_GoNextDelimSj(SfdSj *sj);

/* Parses the headers at the front of the video input, one start code at a time, until the data runs out. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_ParseSj
void m2vhdec_ParseSj(M2vObj *ctx, SfdSj *sj) {
    SfdSjChunk ck;
    SfdSjChunk rest;
    unsigned int code;
    char *end;

    while ((code = MPV_GoNextDelimSj(sj)) != 0) {
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        end = 0;
        switch (code) {
        case 64:
            end = parseShc(ctx, ck.data);
            break;
        case 128:
            end = parseSec(ctx, ck.data);
            break;
        case 32:
            end = parseUdsc(ctx, ck.data);
            break;
        case 16:
            end = parseEsc(ctx, ck.data);
            break;
        case 8:
            end = parseGsc(ctx, ck.data);
            break;
        case 4:
            end = parsePsc(ctx, ck.data);
            break;
        }
        if (end == 0) {
            sj->vtbl->ungetChunk(sj, 1, &ck);
            break;
        }
        SJ_SplitChunk(&ck, end - ck.data, &ck, &rest);
        sj->vtbl->putChunk(sj, 0, &ck);
        sj->vtbl->ungetChunk(sj, 1, &rest);
    }
}

/* The bit reader the header parsers share: p is the next byte to fetch, acc a 32-bit window with the next unread
   bit at bit 31, nxt the next 32 bits already fetched and cnt the bits of the window consumed. Plain brace blocks:
   a do { } while (0) wrapper changes the instruction scheduling. */
#define READ_WORD(w) \
    { \
        (w) = *p++; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
    }


/* Reads the sequence end code: counts it and clears the extension state. Returns the address after the code. */
// src: DW4 src/cri/m2vhdec.c parseSec
char *parseSec(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = 1;
    h->sec_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->sec_start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->sec_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    h->ext_state = 0;
    h->expected_ext_id = 0;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Hands n bytes of user data to the stream the current header level selects, in up to two chunks, and runs
   its callback; at level 3 they are also copied (as many as fit) into the picture user buffer. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_PutUsrDat
void m2vhdec_AnalyUd(M2vObj *ctx, char *src, int n) {
    int idx = ctx->ext.header_level;
    SfdSj *sj = ctx->usrsj[idx].sj;
    SfdSjChunk ck;
    SfdSjChunk ck2;
    int len;

    if (sj != 0) {
        sj->vtbl->getChunk(sj, 0, n, &ck);
        memcpy(ck.data, src, ck.len);
        sj->vtbl->putChunk(sj, 1, &ck);
        if (ck.len < n) {
            sj->vtbl->getChunk(sj, 0, n - ck.len, &ck2);
            memcpy(ck2.data, src + ck.len, ck2.len);
            sj->vtbl->putChunk(sj, 1, &ck2);
        }
        if (ctx->usrsj[idx].fn != 0) {
            ctx->usrsj[idx].fn(ctx->usrsj[idx].obj, idx);
        }
    }
    if (idx == 3 && ctx->picusr.buf != 0) {
        len = ctx->picusr.size;
        if (n < len) {
            len = n;
        }
        ctx->picusr.len = len;
        memcpy(ctx->picusr.buf, src, len);
    }
}

void m2vhdec_AnalyUd(M2vObj *ctx, char *src, int n);
// src: DW4 src/cri/m2vhdec.c parseUdsc
char *parseUdsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt, v;
    int n;
    int k = 32; /* match: the word width kept in a register */

    h->udsc_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->udsc_start_code = acc | (nxt >> (k - cnt));
        acc = nxt << cnt;
    } else {
        h->udsc_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    for (n = 0; n <= 0xFFFFF; n++) {
        v = acc >> 8;
        acc <<= 8;
        if (cnt > 8) {
            v |= nxt >> (40 - cnt);
        }
        if (v == 1) break;
        cnt += 8;
        if (cnt >= k) {
            cnt -= k;
            acc = nxt << cnt;
            READ_WORD(nxt);
        }
    }
    m2vhdec_AnalyUd(ctx, buf, n + 4);
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

int M2VLIB_CheckHn(M2vObj *hn);

/* Decodes the picture header at the front of the stream joint into the handle's picture attributes. */
// src: DW4 src/cri/m2vlib.c M2V_DecodePicAtr
void m2v_DecodePicAtr(M2vObj *hn, SfdSj *sj) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020C);
        return;
    }
    m2vhdec_ParseSj(hn, sj);
    m2vhdec_SetPicAtr(hn);
}
