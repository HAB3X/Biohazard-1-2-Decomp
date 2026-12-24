// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec_scan.c */
/* CRI M2V movie decoder: reading the headers of an MPEG-2 video stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/cri_adxt.h"

/* Would put the detail tables back to their defaults; empty in this build.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c resetQuantiserMatrix
void resetQuantiserMatrix(Mpeg2Ext *h) {
}

/* Works out a movie's picture sizes from its header values: the full width and height (the extension supplies the high
   bits), the size in 16-by-16 blocks, the size rounded up to whole blocks, and the size of the colour parts, which are
   stored at half size in most movies.
   Games: Both games.
   Versions: Japanese. */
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

extern int D_002200E0[]; /* each block's starting brightness, by the precision (intra_dc_precision): 0x80 to 0x400 */
extern int D_002200F0[]; /* what each block's stored brightness is multiplied by, by the precision: 8 to 1 */

/* Works out the values that follow from a picture's extra header (MPEG-2's "picture coding extension"), when the
   decoder reads a new picture of a movie. A picture can be stored whole or as two halves (fields: the odd lines and
   the even lines, as old televisions draw them); for a half, it notes which half this is. It also takes from two
   tables the starting brightness of each small square of the picture (a block) and the number its stored brightness
   is multiplied by, both chosen by the precision the header gives. In: `h`, the picture's header values.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c calcPictureCodingExt
void calcPictureCodingExt(Mpeg2Ext *h) {
    if (h->picture_structure == 3) {   /* 3: a whole picture, not a half */
        h->field_parity = 0;
        h->second_field = 0;
    } else {
        h->second_field = h->field_parity % 2;
        h->field_parity++;
    }
    h->dc_dct_pred_reset = D_002200E0[h->intra_dc_precision];
    h->intra_dc_mult = D_002200F0[h->intra_dc_precision];
}

/* Copies the details of the picture header just read into the record handed to callers: size, frame rate, the
   picture's number and kind, its time code, and how it is stored and shown.
   Games: Both games.
   Versions: Japanese. */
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

/* Reads the headers at the front of a pipe of movie data, one after another, until the data runs out or a header is
   incomplete. In: `ctx`, the reader; `sj`, the pipe.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_ParseSj
void m2vhdec_ParseSj(M2vObj *ctx, SfdSj *sj) {
    SfdSjChunk ck;
    SfdSjChunk rest;
    unsigned int code;
    char *end;

    /* Find the next header's marker and see which kind it is. */
    while ((code = MPV_GoNextDelimSj(sj)) != 0) {
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        end = 0;
        /* Call the reader for that kind: the movie's main header, the end marker, user data, an extension, a group of
           pictures, or a picture. */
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
        /* An incomplete header: put the data back and stop. */
        if (end == 0) {
            sj->vtbl->ungetChunk(sj, 1, &ck);
            break;
        }
        /* Hand the part that was read back to the pipe as used, and keep the rest. */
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

/* Read n (1..31) bits into dst. */
#define GET_BITS(dst, n) \
    { \
        if (cnt >= 32 - (n)) { \
            cnt -= 32 - (n); \
            if (cnt != 0) { \
                acc |= nxt >> ((n) - cnt); \
                (dst) = acc >> (32 - (n)); \
                acc = nxt << cnt; \
            } else { \
                (dst) = acc >> (32 - (n)); \
                acc = nxt; \
            } \
            READ_WORD(nxt); \
        } else { \
            (dst) = acc >> (32 - (n)); \
            acc <<= (n); \
            cnt += (n); \
        } \
    }

/* Skip one 64 x 8 bit quantiser matrix. */
#define SKIP_MATRIX() \
    { \
        int i; \
        for (i = 0; i < 64; i++) { \
            cnt += 8; \
            if (cnt >= 32) { \
                cnt -= 32; \
                acc = nxt << cnt; \
                READ_WORD(nxt); \
            } else { \
                acc <<= 8; \
            } \
        } \
    }

/* The extension parser skips its matrices counting down. */
#define SKIP_MATRIX_DOWN() \
    { \
        int i; \
        for (i = 63; i >= 0; i--) { \
            cnt += 8; \
            if (cnt >= 32) { \
                cnt -= 32; \
                acc = nxt << cnt; \
                READ_WORD(nxt); \
            } else { \
                acc <<= 8; \
            } \
        } \
    }

void derive_M2V_aspect_ratios(Mpeg2Ext *h);
extern const int tbl_block_count[4];
extern const double val_picrate[];
extern const double val_dar[];

/* Reads the marker that ends a movie: counts it and resets what extension is expected next. In: `ctx`, the reader;
   `buf`, the marker. Out: the place after it.
   Games: Both games.
   Versions: Japanese. */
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

/* Hands a stretch of user data found in a movie's headers to whoever asked for it: into the pipe set for the present
   header level (in two pieces when the pipe's free room is split), with the registered function called after; and, for
   a picture's user data, into the picture's own memory. In: `ctx`, the reader; `src`, `n`, the data.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_PutUsrDat (the same bytes as this function, under the donor's name)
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

/* Reads a block of user data from a movie's headers: everything up to the next marker. In: `ctx`, the reader; `buf`,
   the block's marker. Out: the place after the block.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseUdsc
char *parseUdsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt, v;
    int n;
    int k = 32; /* match: the word width kept in a register */

    /* Step 1. Count the block and read its marker. Data is read a 32-bit word at a time, starting from a word
       boundary. */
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
    /* Step 2. Step on a byte at a time until the three bytes 0, 0, 1 of the next marker appear (at most about a
       million bytes). */
    for (n = 0; n <= 0xFFFFF; n++) {
        v = acc >> 8;
        acc <<= 8;
        if (cnt > 8) {
            v |= nxt >> (40 - cnt);
        }
        if (v == 1) {
            break;
        }
        cnt += 8;
        if (cnt >= k) {
            cnt -= k;
            acc = nxt << cnt;
            READ_WORD(nxt);
        }
    }
    /* Step 3. Hand the data on. */
    m2vhdec_AnalyUd(ctx, buf, n + 4);
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Reads a movie's headers up to the next picture from a pipe, and fills in the picture details for callers. A record
   that is not a valid reader is an error (0xFF03020C).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vlib.c M2V_DecodePicAtr (the same bytes as this function, under the donor's name)
void m2v_DecodePicAtr(M2vObj *hn, SfdSj *sj) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF03020C);
        return;
    }
    m2vhdec_ParseSj(hn, sj);
    m2vhdec_SetPicAtr(hn);
}

/* Reads a movie's main header: picture size, shape, frame rate, data rate and waiting-area size. The two detail tables
   it may carry are skipped. In: `ctx`, the reader; `buf`, the header's marker. Out: the place after the header.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseShc
char *parseShc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    /* Step 1. Note the header level and read the marker. */
    h->header_level = 1;
    h->shc_count++;
    resetQuantiserMatrix(h);
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->sequence_header_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->sequence_header_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    /* Step 2. Read the fields, each a fixed number of bits. */
    GET_BITS(h->horizontal_size_value, 12);
    GET_BITS(h->vertical_size_value, 12);
    GET_BITS(h->aspect_ratio_information, 4);
    GET_BITS(h->frame_rate_code, 4);
    GET_BITS(h->bit_rate_value, 18);
    GET_BITS(h->marker_bit, 1);
    GET_BITS(h->vbv_buffer_size_value, 10);
    GET_BITS(h->constrained_parameters_flag, 1);
    GET_BITS(h->load_intra_quantiser_matrix, 1);
    if (h->load_intra_quantiser_matrix) {
        SKIP_MATRIX();
    }
    GET_BITS(h->load_non_intra_quantiser_matrix, 1);
    if (h->load_non_intra_quantiser_matrix) {
        SKIP_MATRIX();
    }
    /* Step 3. Work out the sizes that follow, and expect the MPEG-2 extension next. */
    calcHvSize(h);
    derive_M2V_aspect_ratios(h);
    calcDarSar(h);
    h->ext_state = 16;
    h->expected_ext_id = 1;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Reads the header of a group of pictures: its time code (hours, minutes, seconds, pictures) and the two marks "stands
   alone" and "cut off by an edit". In: `ctx`, the reader; `buf`, the header's marker. Out: the place after the header.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseGsc
char *parseGsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = 2;
    h->gsc_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->group_start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->group_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    GET_BITS(h->drop_frame_flag, 1);
    GET_BITS(h->time_code_hours, 5);
    GET_BITS(h->time_code_minutes, 6);
    GET_BITS(h->marker_bit, 1);
    GET_BITS(h->time_code_seconds, 6);
    GET_BITS(h->time_code_pictures, 6);
    GET_BITS(h->closed_gop, 1);
    GET_BITS(h->broken_link, 1);
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Reads a picture's header: its number in display order, its kind (stored whole, changed from before, or changed from
   before and after), and for the kinds that have them the ranges of movement. In: `ctx`, the reader; `buf`, the
   header's marker. Out: the place after the header.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parsePsc
char *parsePsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = 3;
    h->psc_count++;
    p = (char *)((unsigned int)buf & ~3);
    cnt = (buf - p) << 3;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->picture_start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->picture_start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    /* Step 1. The picture's number, kind and delay. */
    GET_BITS(h->temporal_reference, 10);
    GET_BITS(h->picture_coding_type, 3);
    GET_BITS(h->vbv_delay, 16);
    /* Step 2. Movement ranges, for pictures built from others. */
    if (h->picture_coding_type == 2 || h->picture_coding_type == 3) {
        GET_BITS(h->full_pel_forward_vector, 1);
        GET_BITS(h->forward_f_code, 3);
    }
    if (h->picture_coding_type == 3) {
        GET_BITS(h->full_pel_backward_vector, 1);
        GET_BITS(h->backward_f_code, 3);
    }
    /* Step 3. Skip optional extra bytes, count the picture by kind, and expect the picture's extension next. */
    for (;;) {
        GET_BITS(h->extra_bit_picture, 1);
        if (h->extra_bit_picture == 0) {
            break;
        }
        GET_BITS(h->extra_information_picture, 8);
    }
    h->picture_count[h->picture_coding_type]++;
    h->ext_state = 16;
    h->expected_ext_id = 8;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Reads one MPEG-2 header extension. The first four bits say which kind; each kind has its own fields. In: `ctx`, the
   reader; `buf`, the extension's marker. Out: the place after the extension.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseEsc
char *parseEsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p = (char *)((unsigned int)buf & ~3);
    int cnt = (buf - p) << 3;
    unsigned int acc, nxt;
    int i;

    /* Step 1. Read the marker and the extension's kind. */
    h->call_count++;
    READ_WORD(acc);
    READ_WORD(nxt);
    acc <<= cnt;
    if (cnt != 0) {
        h->start_code = acc | (nxt >> (32 - cnt));
        acc = nxt << cnt;
    } else {
        h->start_code = acc;
        acc = nxt;
    }
    READ_WORD(nxt);
    GET_BITS(h->extension_id, 4);

    /* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's
       exact machine code. the retail code keeps these tests with their error counts removed; the empty branches
       still compile to the same compares. */
    if (h->header_level != 1 && (h->extension_id == 1 || h->extension_id == 2 || h->extension_id == 5)) {
        ;
    } else if (h->header_level != 3 && (h->extension_id == 3 || h->extension_id == 4 || h->extension_id == 7 ||
                                        h->extension_id == 8 || h->extension_id == 9 || h->extension_id == 10)) {
        ;
    }

    switch (h->extension_id) {
    /* Kind 1, the movie extension: profile, whether interlaced, colour layout, the high bits of the sizes and rates.
       The full sizes and rates are then worked out. */
    case 1:
        GET_BITS(h->profile_and_level_indication, 8);
        GET_BITS(h->progressive_sequence, 1);
        GET_BITS(h->chroma_format, 2);
        GET_BITS(h->horizontal_size_extension, 2);
        GET_BITS(h->vertical_size_extension, 2);
        GET_BITS(h->bit_rate_extension, 12);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->vbv_buffer_size_extension, 8);
        GET_BITS(h->low_delay, 1);
        GET_BITS(h->frame_rate_extension_n, 2);
        GET_BITS(h->frame_rate_extension_d, 5);
        h->blocks_per_macroblock = tbl_block_count[h->chroma_format];
        calcHvSize(h);
        derive_M2V_aspect_ratios(h);
        h->bit_rate = (h->bit_rate_extension << 18) | h->bit_rate_value;
        h->vbv_buffer_size = (h->vbv_buffer_size_extension << 10) | h->vbv_buffer_size_value;
        h->unk744 = val_picrate[h->frame_rate_code];
        h->unk752 = h->unk744 * (double)(unsigned int)(h->frame_rate_extension_n + 1) /
                    (double)(unsigned int)(h->frame_rate_extension_d + 1);
        break;
    /* Kind 2, display: the colour system and the size of the display area. */
    case 2:
        GET_BITS(h->video_format, 3);
        GET_BITS(h->colour_description, 1);
        if (h->colour_description) {
            GET_BITS(h->colour_primaries, 8);
            GET_BITS(h->transfer_characteristics, 8);
            GET_BITS(h->matrix_coefficients, 8);
        }
        GET_BITS(h->display_horizontal_size, 14);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->display_vertical_size, 14);
        derive_M2V_aspect_ratios(h);
        break;
    /* Kind 3: new detail tables, skipped. */
    case 3:
        GET_BITS(h->load_intra_quantiser_matrix, 1);
        if (h->load_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        GET_BITS(h->load_non_intra_quantiser_matrix, 1);
        if (h->load_non_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        GET_BITS(h->load_chroma_intra_quantiser_matrix, 1);
        if (h->load_chroma_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        GET_BITS(h->load_chroma_non_intra_quantiser_matrix, 1);
        if (h->load_chroma_non_intra_quantiser_matrix) {
            SKIP_MATRIX_DOWN();
        }
        calcDarSar(h);
        break;
    /* Kind 4: copyright details. */
    case 4:
        GET_BITS(h->copyright_flag, 1);
        GET_BITS(h->copyright_identifier, 8);
        GET_BITS(h->original_or_copy, 1);
        GET_BITS(h->copyright_reserved, 7);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_1, 20);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_2, 22);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->copyright_number_3, 22);
        break;
    /* Kind 5: layered coding. */
    case 5:
        h->scalable_seen = 1;
        GET_BITS(h->scalable_mode, 2);
        GET_BITS(h->layer_id, 4);
        if (h->scalable_mode == 1) {
            GET_BITS(h->lower_layer_prediction_horizontal_size, 14);
            GET_BITS(h->marker_bit, 1);
            GET_BITS(h->lower_layer_prediction_vertical_size, 14);
            GET_BITS(h->horizontal_subsampling_factor_m, 5);
            GET_BITS(h->horizontal_subsampling_factor_n, 5);
            GET_BITS(h->vertical_subsampling_factor_m, 5);
            GET_BITS(h->vertical_subsampling_factor_n, 5);
        } else if (h->scalable_mode == 3) {
            GET_BITS(h->picture_mux_enable, 1);
            if (h->picture_mux_enable) {
                GET_BITS(h->mux_to_progressive_sequence, 1);
            }
            GET_BITS(h->picture_mux_order, 3);
            GET_BITS(h->picture_mux_factor, 3);
        }
        break;
    /* Kind 7: screen shifts for this picture. */
    case 7:
        calcNumberOfFrameCentreOffsets(h);
        for (i = 0; i < h->number_of_frame_centre_offsets; i++) {
            GET_BITS(h->frame_centre_horizontal_offset[i], 16);
            GET_BITS(h->marker_bit, 1);
            GET_BITS(h->frame_centre_vertical_offset[i], 16);
            GET_BITS(h->marker_bit, 1);
        }
        break;
    /* Kind 8, the picture extension: movement ranges, precision, whether a whole frame or one interlaced half, field
       order, and several switches for the decoder. */
    case 8:
        GET_BITS(h->f_code00, 4);
        GET_BITS(h->f_code01, 4);
        GET_BITS(h->f_code10, 4);
        GET_BITS(h->f_code11, 4);
        GET_BITS(h->intra_dc_precision, 2);
        GET_BITS(h->picture_structure, 2);
        GET_BITS(h->top_field_first, 1);
        GET_BITS(h->frame_pred_frame_dct, 1);
        GET_BITS(h->concealment_motion_vectors, 1);
        GET_BITS(h->q_scale_type, 1);
        GET_BITS(h->intra_vlc_format, 1);
        GET_BITS(h->alternate_scan, 1);
        GET_BITS(h->repeat_first_field, 1);
        GET_BITS(h->chroma_420_type, 1);
        GET_BITS(h->progressive_frame, 1);
        GET_BITS(h->composite_display_flag, 1);
        if (h->composite_display_flag) {
            GET_BITS(h->v_axis, 1);
            GET_BITS(h->field_sequence, 3);
            GET_BITS(h->sub_carrier, 1);
            GET_BITS(h->burst_amplitude, 7);
            GET_BITS(h->sub_carrier_phase, 8);
        }
        calcHvSize(h);
        calcPictureCodingExt(h);
        break;
    /* Kinds 9 and 10: layered coding for one picture. */
    case 9:
        h->spatial_scalable_seen = 1;
        GET_BITS(h->lower_layer_temporal_reference, 10);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->lower_layer_horizontal_offset, 15);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->lower_layer_vertical_offset, 15);
        GET_BITS(h->spatial_temporal_weight_code_table_index, 2);
        GET_BITS(h->lower_layer_progressive_frame, 1);
        GET_BITS(h->lower_layer_deinterlaced_field_select, 1);
        break;
    case 10:
        GET_BITS(h->reference_select_code, 2);
        GET_BITS(h->forward_temporal_reference, 10);
        GET_BITS(h->marker_bit, 1);
        GET_BITS(h->backward_temporal_reference, 10);
        break;
    default:
        break;
    }
    /* Step 2. No extension is expected next. */
    h->ext_state = 0;
    h->expected_ext_id = 0;
    return buf + ((cnt + (p - buf) * 8 - 57) / 8);
}

/* Works out a movie picture's shape on screen and the shape of one of its dots, from the header's shape code. Code 1
   is "square dots": the picture's shape is its width over its height. Other codes name a screen shape (4:3, 16:9 and
   so on) from a table; the dot's shape then follows from the display size, or the picture size when no display size is
   given.
   Games: Both games.
   Versions: Japanese. */
void derive_M2V_aspect_ratios(Mpeg2Ext *h) {
    double dar;

    if (h->aspect_ratio_information == 1) {
        h->dar = (double)(unsigned int)h->horizontal_size / (double)(unsigned int)h->vertical_size;
        h->sar = 1.0;
    } else {
        dar = val_dar[h->aspect_ratio_information];
        h->dar = dar;
        if (h->display_horizontal_size != 0 && h->display_vertical_size != 0) {
            h->sar = dar * (double)(unsigned int)h->display_horizontal_size /
                     (double)(unsigned int)h->display_vertical_size;
        } else {
            h->sar = h->dar * (double)(unsigned int)h->horizontal_size / (double)(unsigned int)h->vertical_size;
        }
    }
}
