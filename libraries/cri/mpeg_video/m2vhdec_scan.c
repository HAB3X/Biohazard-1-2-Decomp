// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > m2vhdec_scan.c */
/* CRI M2V movie decoder: reading the headers of an MPEG-2 video stream.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vhdec.c.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a marker is the 4 bytes that start each header of a movie: 0, 0, 1 and one byte for its kind; a header is the short
   description in front of each part of a movie (the whole movie, a group of pictures, one picture); user data is the
   movie maker's own data, stored between the headers; a macroblock is a square of 16 by 16 dots of a picture; error
   numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"
#include "cri/cri_adxt.h"

/* How a movie is stored. The movies use MPEG-2, the usual video format of the time. A movie is a run of headers and
   pictures. Each header starts with a marker: the bytes 0, 0, 1, then one byte saying which header it is. Headers
   come in three levels: 1 the movie's main header, 2 a group of pictures, 3 one picture. An extension is a header
   that adds MPEG-2's extra details to the one before it; user data is the maker's own data, which the game may ask
   for.
   A picture is cut into blocks of 8 by 8 dots, grouped into macroblocks of 16 by 16. It is stored whole (a frame) or
   as two halves called fields: the odd lines and the even lines, as old televisions draw them. The colour parts are
   usually kept at half the width and half the height (the 4:2:0 layout).
   Movie data comes in through a pipe (CRI's SJ, a queue of data between parts of the library).
   The bit reader: p is the next byte to fetch; acc holds 32 bits with the next unread bit at the top; nxt holds the
   next 32 bits, already fetched; cnt counts the bits of acc used. */

/* Header levels (Mpeg2Ext.header_level). */
#define LEVEL_SEQUENCE 1    /* the movie's main header */
#define LEVEL_GROUP 2       /* a group of pictures */
#define LEVEL_PICTURE 3     /* one picture */

/* The marker kinds MPV_GoNextDelimSj gives (as in include/cri/MpvHandle.h). */
#ifndef MPV_DLM_PSC
#define MPV_DLM_PSC 0x04    /* a picture */
#define MPV_DLM_GSC 0x08    /* a group of pictures */
#define MPV_DLM_ESC 0x10    /* an extension */
#define MPV_DLM_UDSC 0x20   /* user data */
#define MPV_DLM_SHC 0x40    /* the movie's main header */
#define MPV_DLM_SEC 0x80    /* the end of the movie */
#endif

/* Extension kinds (the first four bits of an extension). */
#define EXT_SEQUENCE 1      /* the movie extension */
#define EXT_PICTURE 8       /* the picture extension */
#define EXT_EXPECTED 16     /* Mpeg2Ext.ext_state: an extension is expected next */

/* Would put the detail tables (the quantiser matrices: how finely each part of a block was stored) back to their
   defaults; empty in this build. parseShc calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c resetQuantiserMatrix
void resetQuantiserMatrix(Mpeg2Ext *h) {
}

/* Works out a movie's picture sizes from its header values: the full width and height, the size in macroblocks (16 by
   16 dots), the size rounded up to whole macroblocks, and the size of the colour parts. parseShc and parseEsc call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c calcHvSize
void calcHvSize(Mpeg2Ext *h) {
    /* The main header gives each size up to 4,095 (its lowest 12 binary digits); the movie extension adds the
       part above that (<< 12 multiplies it by 4,096). */
    int width = (h->horizontal_size_extension << 12) | h->horizontal_size_value;
    int height = (h->vertical_size_extension << 12) | h->vertical_size_value;

    /* Macroblocks across, rounded up (>> 4 divides by 16). */
    h->mb_width = (unsigned int)(width + 15) >> 4;
    h->horizontal_size = width;
    h->vertical_size = height;
    /* Macroblocks down. A movie in halves (interlaced) rounds the height up to 32 lines (>> 5 divides by 32), so
       each half holds whole macroblocks; a whole-frame picture of such a movie counts both halves. */
    if (h->progressive_sequence == 1) {
        h->mb_height = (unsigned int)(height + 15) >> 4;
    } else if (h->picture_structure == M2V_PICSTRUCT_FRAME) {
        h->mb_height = ((unsigned int)(height + 31) >> 5) * 2;
    } else {
        h->mb_height = (unsigned int)(height + 31) >> 5;
    }
    /* The size rounded up to whole macroblocks, then the colour parts. A movie stores colour more coarsely than
       brightness: 4:2:0 keeps one colour value for each 2 by 2 square of dots (half width, half height), 4:2:2 one
       for each 2 dots across (half width), 4:4:4 one for every dot. */
    h->padded_width = h->mb_width * 16;
    h->padded_height = h->mb_height * 16;
    h->half_width = (h->chroma_format != M2V_CHROMA_444) ? h->padded_width >> 1 : h->padded_width;
    h->half_height = (h->chroma_format == M2V_CHROMA_420) ? h->padded_height >> 1 : h->padded_height;
}

extern int D_002200E0[]; /* each block's starting brightness, by the precision (intra_dc_precision): 0x80 to 0x400 */
extern int D_002200F0[]; /* what each block's stored brightness is multiplied by, by the precision: 8 to 1 */

/* Works out the values that follow from a picture's extension, when the decoder reads a new picture. For a picture
   stored in halves (fields), it notes which half this is. It also takes from two tables the starting value of each
   block's average brightness and the number its stored average is multiplied by. Both depend on the precision the
   header gives: 0 to 3 for 8 to 11 bits (the starting value is 128, 256, 512 or 1,024; the multiplier 8, 4, 2 or 1).
   In: `h`, the picture's header values. parseEsc calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c calcPictureCodingExt
void calcPictureCodingExt(Mpeg2Ext *h) {
    if (h->picture_structure == M2V_PICSTRUCT_FRAME) {   /* a whole picture, not a half */
        h->field_parity = 0;
        h->second_field = 0;
    } else {
        h->second_field = h->field_parity % 2;
        h->field_parity++;
    }
    /* The two tables above: D_002200E0 the starting brightness, D_002200F0 the multiplier. */
    h->dc_dct_pred_reset = D_002200E0[h->intra_dc_precision];
    h->intra_dc_mult = D_002200F0[h->intra_dc_precision];
}

/* Copies the details of the headers just read into the picture details record (M2vPicAtr), which the movie player asks
   for: size, frame rate, the picture's number and kind (whole, or built from other pictures), its time code (hours,
   minutes, seconds and pictures into the movie), and how it is stored and shown. m2v_DecodePicAtr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Reads the headers at the front of the movie data, one after another, until the data runs out or a header is
   incomplete. In: `ctx`, the decoder's record; `sj`, the pipe the data comes through. m2v_DecodePicAtr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
        /* Take all the data the pipe has ready: side 1 is its waiting data (side 0 its free room); 0x7FFFFFFF
           asks for as much as there is. */
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &ck);
        end = 0;
        /* Call the reader for that kind. */
        switch (code) {
        case MPV_DLM_SHC:
            end = parseShc(ctx, ck.data);
            break;
        case MPV_DLM_SEC:
            end = parseSec(ctx, ck.data);
            break;
        case MPV_DLM_UDSC:
            end = parseUdsc(ctx, ck.data);
            break;
        case MPV_DLM_ESC:
            end = parseEsc(ctx, ck.data);
            break;
        case MPV_DLM_GSC:
            end = parseGsc(ctx, ck.data);
            break;
        case MPV_DLM_PSC:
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

/* The bit reader the header readers share (see the top of the file).
   READ_WORD fetches the next 4 bytes into w, first byte on top.
   match: plain brace blocks, as a do { } while (0) wrapper changes the game's code. */
#define READ_WORD(w) \
    { \
        (w) = *p++; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
    }

/* Reads the next n bits (1 to 31) into dst, fetching 4 more bytes when acc runs out. */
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

/* Skips one detail table (quantiser matrix): 64 values of 8 bits. */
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

/* The same, counting down, as the extension reader does. */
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

/* Starts the bit reader at the 4-byte boundary at or before buf (p), with cnt the bits before buf, and reads the
   header's 4-byte marker into code. */
#define START_AT_MARKER(code) \
    p = (char *)((unsigned int)buf & ~3); \
    cnt = (buf - p) << 3; \
    READ_MARKER(code)

/* Fills acc and nxt and reads the marker: the 32 bits from buf on. */
#define READ_MARKER(code) \
    READ_WORD(acc); \
    READ_WORD(nxt); \
    acc <<= cnt; \
    if (cnt != 0) { \
        (code) = acc | (nxt >> (32 - cnt)); \
        acc = nxt << cnt; \
    } else { \
        (code) = acc; \
        acc = nxt; \
    } \
    READ_WORD(nxt);

/* The place just after the header: the bits read from buf on, rounded up to whole bytes. (p is 64 bits ahead of the
   bits used, as acc and nxt hold them; - 64 + 7 is - 57, and the + 7 rounds up.) */
#define PLACE_AFTER() (buf + ((cnt + (p - buf) * 8 - 57) / 8))

void calcDarSar(Mpeg2Ext *h);
extern const int tbl_block_count[4];
extern const double val_picrate[];
extern const double val_dar[];

/* Reads the marker that ends a movie: counts it, and notes that no extension is expected next. In: `ctx`, the decoder's
   record; `buf`, the marker in the movie data. Out: the place after it. START_AT_MARKER and PLACE_AFTER, the shorthands
   above, start the reading at the marker and give the byte after what was read. m2vhdec_ParseSj and m2vhdec_SetPicAtr
   call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseSec
char *parseSec(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = LEVEL_SEQUENCE;
    h->sec_count++;
    START_AT_MARKER(h->sec_start_code)
    h->ext_state = 0;
    h->expected_ext_id = 0;
    return PLACE_AFTER();
}

/* Hands user data found in a movie's headers (the maker's own data) to the parts of the game that asked for it with
   M2V_SetUsrSj: it goes into the pipe set for the present header level, and the function given with it is called after.
   The pipe's free room can wrap round from its end to its start, so the data may go in two pieces. A picture's user
   data also goes into the picture's own memory (M2V_SetPicUsrBuf). In: `ctx`, the decoder's record; `src`, the data;
   `n`, its length in bytes. parseUdsc calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c m2vhdec_PutUsrDat (DW4's name; Outbreak's symbol list names this function m2vhdec_AnalyUd)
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
    /* A picture's user data, cut to the memory's size. */
    if (idx == LEVEL_PICTURE && ctx->picusr.buf != 0) {
        len = ctx->picusr.size;
        if (n < len) {
            len = n;
        }
        ctx->picusr.len = len;
        memcpy(ctx->picusr.buf, src, len);
    }
}

/* Reads a block of user data (the maker's own data) from a movie's headers: everything up to the next marker. In:
   `ctx`, the decoder's record; `buf`, the block's marker. Out: the place after the block. m2vhdec_ParseSj and
   m2vhdec_SetPicAtr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseUdsc
char *parseUdsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt, v;
    int n;
    int k = 32; /* the number 32, kept in a name of its own as the game's code keeps it */

    /* Step 1. Count the block and read its 4-byte marker. The data is read 4 bytes at a time from an address that
       divides by 4, so the marker may start part way into the first 4 bytes: `cnt` is how many bits (8 to a byte)
       to skip, and the shifts below join the two reads into the marker's 4 bytes. */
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
    return PLACE_AFTER();
}

/* Reads a movie's headers up to the next picture, and fills in the picture details record the movie player asks for.
   In: `hn`, the decoder's record; `sj`, the pipe the movie data comes through. A record that is not a working decoder's
   is reported as CRI's error 0xFF03020C (the movie error numbers are in libraries/README.md). The picture decoder
   reaches it through its hook table (filled by mpv_InstallHooks).
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Reads a movie's main header: picture size, shape code (such as 4:3 or 16:9), frame rate, data rate (bits a second)
   and the size of the decoder's waiting area (the VBV buffer: how much data must arrive before a picture can be shown).
   The two detail tables it may carry are skipped. In: `ctx`, the decoder's record; `buf`, the header's marker. Out: the
   place after the header. m2vhdec_ParseSj and m2vhdec_SetPicAtr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseShc
char *parseShc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    /* Step 1. Note the header level and read the marker. */
    h->header_level = LEVEL_SEQUENCE;
    h->shc_count++;
    resetQuantiserMatrix(h);
    START_AT_MARKER(h->sequence_header_code)
    /* Step 2. Read the values; the second number is how many bits, binary digits, each takes. */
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
    /* Step 3. Work out the sizes that follow, and expect the movie extension next. */
    calcHvSize(h);
    calcDarSar(h);
    calcQuantMatrix(h);
    h->ext_state = EXT_EXPECTED;
    h->expected_ext_id = EXT_SEQUENCE;
    return PLACE_AFTER();
}

/* Reads the header of a group of pictures (a run of pictures that starts with a whole one): its time code (hours,
   minutes, seconds and pictures into the movie) and two marks: "closed" (its pictures need no picture from the group
   before) and "broken link" (an edit cut off the pictures they were built from). In: `ctx`, the decoder's record;
   `buf`, the header's marker. Out: the place after the header. m2vhdec_ParseSj and m2vhdec_SetPicAtr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parseGsc
char *parseGsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    /* Note the level and read the marker, then the values (the second number is how many bits, binary digits,
       each takes). */
    h->header_level = LEVEL_GROUP;
    h->gsc_count++;
    START_AT_MARKER(h->group_start_code)
    GET_BITS(h->drop_frame_flag, 1);
    GET_BITS(h->time_code_hours, 5);
    GET_BITS(h->time_code_minutes, 6);
    GET_BITS(h->marker_bit, 1);
    GET_BITS(h->time_code_seconds, 6);
    GET_BITS(h->time_code_pictures, 6);
    GET_BITS(h->closed_gop, 1);
    GET_BITS(h->broken_link, 1);
    return PLACE_AFTER();
}

/* Reads a picture's header: its number in display order; its kind: I (stored whole), P (built from an earlier picture)
   or B (built from an earlier and a later one); how long the picture waits in the decoder before it is shown; and, for
   P and B pictures, how far the parts taken from other pictures may move. In: `ctx`, the decoder's record; `buf`, the
   header's marker. Out: the place after the header. m2vhdec_ParseSj and m2vhdec_SetPicAtr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/m2vhdec.c parsePsc
char *parsePsc(M2vObj *ctx, char *buf) {
    Mpeg2Ext *h = &ctx->ext;
    char *p;
    int cnt;
    unsigned int acc, nxt;

    h->header_level = LEVEL_PICTURE;
    h->psc_count++;
    START_AT_MARKER(h->picture_start_code)
    /* Step 1. The picture's number, kind and wait (the second number is how many bits, binary digits, each takes).
       The wait is in ticks of a 90,000-a-second clock. */
    GET_BITS(h->temporal_reference, 10);
    GET_BITS(h->picture_coding_type, 3);
    GET_BITS(h->vbv_delay, 16);
    /* Step 2. Movement ranges: from an earlier picture for P and B, from a later one for B. */
    if (h->picture_coding_type == M2V_PICTYPE_P || h->picture_coding_type == M2V_PICTYPE_B) {
        GET_BITS(h->full_pel_forward_vector, 1);
        GET_BITS(h->forward_f_code, 3);
    }
    if (h->picture_coding_type == M2V_PICTYPE_B) {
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
    h->ext_state = EXT_EXPECTED;
    h->expected_ext_id = EXT_PICTURE;
    return PLACE_AFTER();
}

/* Reads one extension (a header that adds MPEG-2's extra details to the one before it). Its first four bits say which
   kind it is; each kind has its own values. In: `ctx`, the decoder's record; `buf`, the extension's marker. Out: the
   place after the extension. Step map: 1 read the marker and the kind; then one case per kind (1, 2, 3, 4, 5, 7, 8, 9,
   10); 2 expect no extension next. m2vhdec_ParseSj and m2vhdec_SetPicAtr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

    /* Tests whether this kind of extension belongs at this header level (level 1 the movie's main header, 3 a
       picture's; kinds 1, 2 and 5 belong to the movie, 3, 4 and 7 to 10 to a picture). CRI's own copy counted the
       mistakes; the game's copy has the tests with nothing done, so they change nothing.
       match: the empty tests are kept because the game's code still makes them. */
    if (h->header_level != 1 && (h->extension_id == 1 || h->extension_id == 2 || h->extension_id == 5)) {
        ;
    } else if (h->header_level != 3 && (h->extension_id == 3 || h->extension_id == 4 || h->extension_id == 7 ||
                                        h->extension_id == 8 || h->extension_id == 9 || h->extension_id == 10)) {
        ;
    }

    switch (h->extension_id) {
    /* Kind 1, the movie extension: the MPEG-2 profile and level (which features and sizes the movie uses), whether
       the movie is stored in halves (interlaced), the colour layout, and the high bits of the sizes and rates. The
       full sizes and rates are then worked out. */
    case EXT_SEQUENCE:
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
        calcDarSar(h);
        h->bit_rate = (h->bit_rate_extension << 18) | h->bit_rate_value;
        h->vbv_buffer_size = (h->vbv_buffer_size_extension << 10) | h->vbv_buffer_size_value;
        h->frame_rate_base = val_picrate[h->frame_rate_code];
        h->frame_rate = h->frame_rate_base * (double)(unsigned int)(h->frame_rate_extension_n + 1) /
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
        calcDarSar(h);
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
        calcQuantMatrix(h);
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
    /* Kind 5: layered coding (a movie stored as a base layer plus extra layers that add detail); only read here. */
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
    /* Kind 8, the picture extension: movement ranges, the brightness precision, whether the picture is whole or one
       half, which half is shown first, and switches that tell the decoder how the picture's data is laid out. */
    case EXT_PICTURE:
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
    return PLACE_AFTER();
}

/* Works out a movie's two shapes from the header's shape code. dar, the display aspect ratio, is the picture's width
   over its height on screen. sar, here, is dar times the display width over the display height. Code 1 is "square
   dots": dar is the picture's width over its height and sar is 1. Other codes take dar from a table (4:3, 16:9 and so
   on); sar uses the display size, or the picture size when no display size is given. parseShc and parseEsc call it, and
   m2vhdec_ParseSj.
   Name: from Monster Hunter's symbol table (CRI's own name), at the same place after calcHvSize; another Capcom game's
   table agrees.
   Games: Both games.
   Versions: Japanese. */
void calcDarSar(Mpeg2Ext *h) {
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
