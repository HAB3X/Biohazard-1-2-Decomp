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

extern const int tbl_blocks_per_macroblock[4];

extern const unsigned char tbl_field_count[8];

extern const unsigned char m2vhdec_usrdat_2nd_mark[8];
extern const int tbl_dc_dct_pred_reset[4];
extern const int tbl_intra_dc_mult[4];

#define READ_WORD(w) \
    { \
        (w) = *p++; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
        (w) <<= 8; (w) |= *p++ & 255; \
    }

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

void M2VHDEC_Init(void);


/* Clears the header state (1304 bytes at +352) and sets its non-zero defaults. */
// src: DW4 src/cri/m2vhdec.c M2VHDEC_InitHn
void M2VHDEC_InitHn(M2vObj *hn) {
    Mpeg2Ext *h = &hn->ext;

    memset(h, 0, 1376); /* Outbreak's sets no defaults */
    h->rsv0 = 0;
    h->rsv1[0] = 0;
    h->rsv1[1] = 0;
    h->rsv1[2] = 0;
    h->rsv1[3] = 0;
    h->rsv1[4] = 0;
    h->header_level = 0;
    h->field_parity = 0;
}

void M2V_SetUsrSj(M2vObj *hn, int no, SfdSj *sj, M2vUsrDatFn fn, void *obj);

void M2V_SetPicUsrBuf(M2vObj *hn, char *buf, int size);

void M2V_GetPicUsr(M2vObj *hn, char **buf, int *size);

int m2vhdec_ParseSj(M2vObj *hn, SfdSj *sj);
void m2vhdec_SetPicAtr(M2vObj *hn);

int M2V_DecodePicAtr(M2vObj *hn, SfdSj *sj);

void m2vhdec_SetPicAtr(M2vObj *hn);

char *parseShc(M2vObj *ctx, char *buf);
char *parseSec(M2vObj *ctx, char *buf);
char *parseUdsc(M2vObj *ctx, char *buf);
char *parseEsc(M2vObj *ctx, char *buf);
char *parseGsc(M2vObj *ctx, char *buf);
char *parsePsc(M2vObj *ctx, char *buf);

int m2vhdec_ParseSj(M2vObj *ctx, SfdSj *sj);

void resetQuantiserMatrix(Mpeg2Ext *h);

void calcHvSize(Mpeg2Ext *h);

void calcNumberOfFrameCentreOffsets(Mpeg2Ext *h);

void calcPictureCodingExt(Mpeg2Ext *h);

void calcDarSar(Mpeg2Ext *h);

char *parseShc(M2vObj *ctx, char *buf);

char *parseSec(M2vObj *ctx, char *buf);

void m2vhdec_PutUsrDat(M2vObj *ctx, char *src, int n);

char *parseUdsc(M2vObj *ctx, char *buf);

void m2vhdec_AppendPicUsr(M2vObj *ctx, void *src, int len);

void m2vhdec_PutUsrDat(M2vObj *ctx, char *src, int n);

void m2vhdec_AppendPicUsr(M2vObj *ctx, void *src, int len);

char *parseEsc(M2vObj *ctx, char *buf);

char *parseGsc(M2vObj *ctx, char *buf);

char *parsePsc(M2vObj *ctx, char *buf);
