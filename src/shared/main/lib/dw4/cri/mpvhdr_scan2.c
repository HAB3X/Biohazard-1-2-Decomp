// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvhdr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/mpvbits.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sj.h"
#include "dw4/stdlib.h"

extern char mpv_tag_idcprec[];
extern char mpv_tag_stccode[];

void MPV_SetUsrSj(MpvHn *mpv, int index, SfdSj *sj, M2vUsrDatFn fn, void *obj);


// src: DW4 src/cri/mpvhdr.c MPV_SetPicUsrBuf
void MPV_SetPicUsrBuf(MpvHn *mpv, char *buf, int size) {
    M2vPicUsr *usr = &mpv->picusr;

    usr->buf = buf;
    usr->size = size;
    usr->len = 0;
}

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

int mpvhdec_GetCurDelim(SfdSj *sj);

int MPV_DecodePicAtr(MpvHn *mpv, SfdSjChunk *buf, int *used);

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

int MPVHDEC_GoNextDelim(char **data, int *remaining, int *offset);

int MPV_GoNextDelimSj(SfdSj *sj);

int mpvhdec_RecoverSj(MpvHn *mpv, int mask, SfdSj *sj);

int MPV_MoveChunk(SfdSj *sj, int id, int n);

int mpvhdec_ReturnZero1(void);

int mpvhdec_ReturnZero2(void);
