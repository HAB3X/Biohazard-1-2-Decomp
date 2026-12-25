// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmpv.c */
/* CRI Sofdec video (SFMPV): the library's parameters, the start code search and the small parts of the module.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define sfd_Lock SFLIB_LockCs
#define sfd_Unlock SFLIB_UnlockCs
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mpv.h"
#include "cri/string_2.h"

extern char sfmpv_work[];
extern SfdMpvCond sfmpv_para;
extern SfdMpvWorkBufs sfmpv_rfb_adr_tbl;
extern SfdMpvFrameBufs sfmpv_ta_adr_tbl;
extern int sfmpv_picusr_errcnt;
extern int sfmpv_ptype_tbl[];
extern int sfmpv_discard_wsiz;
int sfmpv_ChkFatal(void);
int sfmpv_ExecServerSub(SfdPly *player);
int sfmpv_IsPrepFrmEnough(SfdPly *player);
int sfmpv_IsVbvEnough(SfdPly *player);
int sfmpv_ConcatSub(SfdPly *player);
void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream);
void sfmpv_AddRtotSj(SfdPly *player, int amount);
int sfmpv_GetTermSrc(SfdPly *player);
int sfmpv_AddReadSub(SfdPly *player, char *body);
int SFMPVF_IsTermDec(SfdPly *player);
int SFMPVF_GetNumFrm(SfdPly *player);

/* Sets the sizes and memory for picture decoders made from now on, with one block of memory for the reference pictures
   (the pictures later ones are built from) and one for the waiting pictures, each moved up to a 64-byte boundary (an
   address that divides by 64). It clears the two address lists that SFD_SetMpvParaTbl uses instead: 8 bytes (2
   reference addresses) and 0x40 bytes (16 waiting-picture addresses).
   Nothing in either game calls it; the game uses SFD_SetMpvParaTbl.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_SetMpvPara
void SFD_SetMpvPara(SfdMpvCond *cond) {
    sfmpv_para = *cond;
    sfmpv_para.rfb_adr = (char *)(((unsigned int)sfmpv_para.rfb_adr + 0x3F) & ~0x3F);
    sfmpv_para.ta_adr = (char *)(((unsigned int)sfmpv_para.ta_adr + 0x3F) & ~0x3F);
    memset(&sfmpv_rfb_adr_tbl, 0, 8);
    memset(&sfmpv_ta_adr_tbl, 0, 0x40);
}

/* Sets the sizes and memory for picture decoders made from now on, with a separate address for each of the two
   reference pictures and each waiting picture (up to 16), each moved up to a 64-byte boundary.
   Runs when the game sets up a movie player (mwsfcre_CreateSfd, from create_movie_player).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_SetMpvParaTbl
void SFD_SetMpvParaTbl(SfdMpvCond *cond, int *work, int *bufs) {
    int i;
    int count;
    sfmpv_para = *cond;
    sfmpv_para.rfb_adr = 0;
    sfmpv_para.ta_adr = 0;
    for (i = 0; i < 2; i++) {
        sfmpv_rfb_adr_tbl.w[i] = (work[i] + 63) & ~63;
    }
    count = cond->count;
    for (i = 0; i < 16; i++) {
        if (i < count) {
            sfmpv_ta_adr_tbl.w[i] = (bufs[i] + 63) & ~63;
        } else {
            sfmpv_ta_adr_tbl.w[i] = 0;
        }
    }
}

/* Works out where the brightness part and the colour part of a picture lie in memory, from the reference picture size
   in the settings, counted in whole 16-by-16 blocks. Its start is the memory set for the waiting pictures (ta_adr), not
   the one for the reference pictures (rfb_adr), though CRI's name speaks of the reference picture ("Rfb").
   Each brightness line is the width rounded up to 64 bytes; each colour line is half the width, rounded up to 64. The
   record notes three places: the start; one brightness area later (lines of a block row, 16, times the rows: the shift
   by 10 is times 1,024, 16 lines of 64-byte units); and one colour area after that (8 lines a block row: the shift by 9
   is times 512).
   Nothing in either game calls it; it came with CRI's library.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_MakeRfbInfo
void SFD_MakeRfbInfo(SfdMpvCond *cond, SfdPlanes *planes) {
    int columns = (cond->rfb_width + 15) / 16;
    int rows;
    int lumaBlocks = (columns * 16 + 63) / 64;
    int chromaBlocks;
    char *base;
    rows = (cond->rfb_height + 15) / 16;
    chromaBlocks = (columns * 8 + 63) / 64;
    base = cond->ta_adr;
    planes->lumaStride = lumaBlocks << 6;
    planes->chromaStride = chromaBlocks << 6;
    planes->base = base;
    planes->luma = base + ((lumaBlocks * rows) << 10);
    planes->chroma = planes->luma + ((chromaBlocks * rows) << 9);
}

/* Works out where the brightness part and the colour part of a picture of the given size lie in memory starting at
   `base` ("Ycc": brightness Y and the two colour parts). Each brightness line is the width rounded up to 64 bytes; each
   colour line is half the width, rounded up to 64. The record notes three places: `base`; one brightness area later
   (the shift by 10 is times 1,024: 16 lines of 64-byte units); and one colour area after that (the shift by 9 is times
   512: 8 lines of 64-byte units).
   Called by the movie library's mwPlyCalcYccPlane.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_CalcYccPlane
void SFD_CalcYccPlane(char *base, int width, int height, SfdPlanes *planes) {
    int columns = (width + 15) / 16;
    int rows;
    int lumaBlocks = (columns * 16 + 63) / 64;
    int chromaBlocks;
    rows = (height + 15) / 16;
    chromaBlocks = (columns * 8 + 63) / 64;
    planes->lumaStride = lumaBlocks << 6;
    planes->chromaStride = chromaBlocks << 6;
    planes->base = base;
    planes->luma = base + ((lumaBlocks * rows) << 10);
    planes->chroma = planes->luma + ((chromaBlocks * rows) << 9);
}

/* Gives how many decoded pictures are waiting to be shown (-1 once all have been). Out: 0, or CRI's error 0xFF000182
   for an invalid decoder record.
   Called by the movie library's mwPlyGetNumDecPool.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFD_GetNumFrm
int SFD_GetNumFrm(void *sfd, int *out) {
    SfdPly *player = sfd;
    *out = 0;
    if (SFLIB_CheckHn(player) != 0) {
        return SFLIB_SetErr(0, 0xFF000182);
    }
    *out = SFMPVF_GetNumFrm(player);
    return 0;
}

/* Starts the picture-decoding stage (step 0, "Init", of stage 2's table): Sony's picture decoder set-up, the picture
   decoder library with room for 8 decoders, and cleared settings (36 bytes of sizes, then the address lists: 8 bytes
   for the 2 reference pictures and 64 for the 16 waiting pictures). Out: 0, or an error: CRI's 0xFF000F13 when the
   library reports 0xFF03FF05, else 0xFF000F01.
   If sfmpv_ChkFatal reported a fault, the game would stop here for ever (an endless empty loop); it never does, as
   sfmpv_ChkFatal always answers 0.
   Code note: the compiler fills the empty loop with "do nothing" steps, its fix for a fault of the PS2's main chip with
   very short loops.
   Runs once at start-up, when the game starts the movie library (SFTRN_Init).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_Init
int SFMPV_Init(void) {
    int result;
    SFMPVP_Init();
    if (sfmpv_ChkFatal() != 0) {
        /* Stop here for ever (see the code note above). */
        for (;;) {
        }
    }
    result = MPV_Init(8, sfmpv_work);
    if (result != 0) {
        return SFLIB_SetErr(0, (result == (int)0xFF03FF05) ? 0xFF000F13 : 0xFF000F01);
    }
    memset(&sfmpv_para, 0, 36);
    memset(&sfmpv_rfb_adr_tbl, 0, 8);
    memset(&sfmpv_ta_adr_tbl, 0, 64);
    sfmpv_discard_wsiz = 0;
    return 0;
}

/* Would report a fault that stops the picture stage from starting; in this version it never does. Out: 0.
   Runs once at start-up (SFMPV_Init).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_ChkFatal
int sfmpv_ChkFatal(void) {
    return 0;
}

/* Shuts the picture decoder library down (step 1, "Finish", of stage 2's table). Out: 0.
   Runs when the game shuts the movie library down (SFTRN_Finish).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfd_mps_2_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_Finish
int SFMPV_Finish(void) {
    MPV_Finish();
    return 0;
}

/* Gives the picture-decoding stage (stage 2) its turn of work; step 2 of its table.
   Runs over and over while a movie plays, through stage 2's table of steps.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games; File 2 also has its own copy in sfd_mps_1_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_ExecServer
void SFMPV_ExecServer(SfdPly *player) {
    sfmpv_ExecServerSub(player);
}

/* Sets the picture decoder's brightness adjustment (picture setting 5, "Y16": whether brightness counts from 16, as TV
   pictures do) from the movie's colour type, when setting 28 asks for that: on for type 0, off for any other known type
   (above 0, or below -1), and left alone when the type is -1, not known.
   Runs over and over while a movie plays (sfmpv_ExecServerSub).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetCondY16
void sfmpv_SetCondY16(SfdPly *player) {
    int value;
    int mode;
    if (SFSET_GetCond(player, 28) == 0) {
        return;
    }
    value = SFHDS_GetColType(player);
    if (value == 0) {
        mode = 1;
    } else if (value > 0) {
        mode = 0;
    } else if (value == -1) {
        return;
    } else {
        mode = 0;
    }
    SFD_SetMpvCond(player, 5, mode);
}

/* Says whether the pictures are ready for the movie to start: decoding has reached the end already, or enough pictures
   are decoded and enough data is waiting. Out: 1 or 0.
   Runs while a movie gets ready (sfmpv_ChkPrepFlg).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsPrepEnd
int sfmpv_IsPrepEnd(SfdPly *player) {
    if ((SFMPVF_IsTermDec(player) != 0) || ((sfmpv_IsPrepFrmEnough(player) != 0) && (sfmpv_IsVbvEnough(player) != 0))) {
        return 1;
    }
    return 0;
}

/* Says how many bytes a place lies from the reading point of a ring area's waiting data (which may be in two pieces); 0
   when the place is not in that data.
   No C code calls it; one function still in assembly in the game calls it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_CalcDistance
int sfmpv_CalcDistance(SfdBufStat *ring, char *addr) {
    int offset;
    if (addr >= ring->ck0.data && addr < ring->ck0.data + ring->ck0.len) {
        offset = addr - ring->ck0.data;
    } else if (addr >= ring->ck1.data && addr < ring->ck1.data + ring->ck1.len) {
        offset = addr - ring->ck1.data + ring->ck0.len;
    } else {
        offset = 0;
    }
    return offset;
}

/* Searches a ring area's waiting data forwards for the next mark of the wanted kinds (marks start each picture, group
   and sequence). The data may be in two pieces, and a mark may lie across the join: that case is checked in a small
   copy of up to 3 bytes from each side. In: `ring`, the data; `mask`, the kinds wanted; `code`, set to the kind found.
   Out: where it is, or 0.
   Runs while a movie plays (sfmpv_GetActiveSize, sfmpv_NeedSafeDlmRefresh).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SearchDelim
char *sfmpv_SearchDelim(SfdBufStat *ring, int mask, SfdDelim *code) {
    char tmp[8];
    char *p;
    int n1;
    int n2;
    int i;
    int c;

    *code = 0;
    p = MPV_SearchDelim(ring->ck0.data, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    if (ring->ck1.len == 0) {
        return 0;
    }
    n1 = (ring->ck0.len < 3) ? ring->ck0.len : 3;
    n2 = (ring->ck1.len < 3) ? ring->ck1.len : 3;
    memcpy(tmp, ring->ck0.data + ring->ck0.len - n1, n1);
    memcpy(tmp + n1, ring->ck1.data, n2);
    for (i = 0; i < n1 + n2 - 3; i++) {
        c = MPV_CheckDelim(&tmp[i]);
        if (c & mask) {
            *code = c;
            return ring->ck0.data + ring->ck0.len - n1 + i;
        }
    }
    p = MPV_SearchDelim(ring->ck1.data, ring->ck1.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}

/* Searches a ring area's waiting data backwards from its end for the last mark of the wanted kinds, including one that
   lies across the join of its two pieces (checked in a copy of up to 3 bytes from each side). Out: where it is, or 0.
   Runs while a movie plays (sfmpv_GetActiveSize).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_BsearchDelim
char *sfmpv_BsearchDelim(SfdBufStat *ring, int mask, SfdDelim *code) {
    char tmp[8];
    char *p;
    int n1;
    int n2;
    int i;
    int c;

    *code = 0;
    if (ring->ck1.len != 0) {
        p = MPV_BsearchDelim(ring->ck1.data + ring->ck1.len, ring->ck1.len, mask);
        if (p != 0) {
            *code = MPV_CheckDelim(p);
            return p;
        }
        n1 = (ring->ck0.len < 3) ? ring->ck0.len : 3;
        n2 = (ring->ck1.len < 3) ? ring->ck1.len : 3;
        memcpy(tmp, ring->ck0.data + ring->ck0.len - n1, n1);
        memcpy(tmp + n1, ring->ck1.data, n2);
        for (i = 0; i < n1 + n2 - 3; i++) {
            c = MPV_CheckDelim(&tmp[i]);
            if (c & mask) {
                *code = c;
                return ring->ck0.data + ring->ck0.len - n1 + i;
            }
        }
    }
    p = MPV_BsearchDelim(ring->ck0.data + ring->ck0.len, ring->ck0.len, mask);
    if (p != 0) {
        *code = MPV_CheckDelim(p);
        return p;
    }
    return 0;
}

/* Joins the next file's pictures on in end-to-end play: adds the finished file's length to the clock, then throws away
   the end marks in front of the new data. Out: 0, or -1 when the finished file's length is not known yet.
   Runs while a movie plays, at the join between two files played end to end (sfmpv_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_Concat
int sfmpv_Concat(SfdPly *player, SfdSj *stream) {
    if (sfmpv_ConcatSub(player) == -1) {
        return -1;
    }
    sfmpv_DiscardSec(player, stream);
    return 0;
}

/* Throws away any "end of sequence" marks (mark kind 128, 4 bytes each) at the front of the picture data, counting each
   as read.
   Runs while a movie plays, at the join between two files and at a sequence's end (sfmpv_Concat, sfmpv_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_DiscardSec
void sfmpv_DiscardSec(SfdPly *player, SfdSj *stream) {
    SfdSjChunk ck;
    for (;;) {
        stream->vtbl->getChunk(stream, 1, 4, &ck);
        if (ck.len != 4 || MPV_CheckDelim((const unsigned char *)ck.data) != 128) {
            break;
        }
        stream->vtbl->putChunk(stream, 0, &ck);
        sfmpv_AddRtotSj(player, 4);
    }
    stream->vtbl->ungetChunk(stream, 1, &ck);
}

/* Says whether the pictures end here: at an "end of sequence" mark (kind 128), or when the input has had its last data
   and fewer than 5 bytes are left. Out: 1 or 0.
   Runs while a movie plays (sfmpv_DecodeOneUnit).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_IsTerm
int sfmpv_IsTerm(SfdPly *player, int level, int kind) {
    if (kind == 128) {
        return 1;
    }
    if (level < 5 && sfmpv_GetTermSrc(player) == 1) {
        return 1;
    }
    return 0;
}

/* Copies a movie's picture size (in pixels and in 16-by-16 blocks), pictures-a-second code, data rate and holding-area
   size (the bytes the format says the decoder must be able to hold) into what the decoder reports about the movie.
   Runs once, as the first picture's details are read (sfmpv_FirstPicAtr).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_SetMvInf
void sfmpv_SetMvInf(SfdMvInf *geom, int bitRate, M2vPicAtr *pic, int vbvSize) {
    geom->width = pic->horizontal_size;
    geom->height = pic->vertical_size;
    geom->mbWidth = pic->mb_width;
    geom->mbHeight = pic->mb_height;
    geom->frameRate = pic->frame_rate_code;
    geom->bitRate = bitRate;
    geom->vbvSize = vbvSize;
}

/* Looks at the next picture waiting in the input, without taking it: gives its type and, for an in-between picture,
   where the extra data stored with it lies and how long it is. Data too short to tell is counted as a miss.
   Step 1: find the next mark of kind 204 (picture, group of pictures, sequence start or sequence end). Step 2: if it is
   a picture mark, read the picture's type from byte 5 (bits 3 to 5) through sfmpv_ptype_tbl. Step 3: for type 3, an
   in-between picture (one built from the pictures on both sides of it), find the next mark of kind 34 (extra data or
   picture data); when it is extra data (0x20), its length runs to the next picture-data mark (kind 2).
   Runs as each picture is decoded while a movie plays (sfmpv_SetFrmPicUsr).
   Name: worked out from what it does, by Digimon World 4's decomp (Monster Hunter's symbol list, from another build of
   the library, has sfmpv_PeekNextPicUd at the same place).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_PeekPicUsr
void sfmpv_PeekPicUsr(SfdSj *source, int *kind, char **data, int *size) {
    SfdSjChunk chunk;
    char *seq;
    char *pic;
    char *ext;
    int rest;

    *kind = 0;
    *data = 0;
    *size = 0;
    source->vtbl->getChunk(source, 1, 0x7FFFFFFF, &chunk);
    /* Step 1. The next picture, group or sequence mark. */
    seq = MPV_SearchDelim(chunk.data, chunk.len, 204);
    if (seq == 0) {
        sfmpv_picusr_errcnt++;
    } else {
        if ((MPV_CheckDelim(seq) & 4) != 0) {
            if (chunk.len < seq - chunk.data + 6) {
                sfmpv_picusr_errcnt++;
            } else {
                /* Step 2. The picture's type, from bits 3 to 5 of byte 5. */
                *kind = sfmpv_ptype_tbl[(seq[5] >> 3) & 7];
                if (*kind == 3) {
                    /* Step 3. An in-between picture: where its extra data lies and how long it is. */
                    rest = chunk.data - seq + chunk.len;
                    pic = MPV_SearchDelim(seq, rest, 34);
                    if (pic != 0 && (MPV_CheckDelim(pic) & 0x20) != 0) {
                        ext = MPV_SearchDelim(seq, rest, 2);
                        if (ext == 0) {
                            sfmpv_picusr_errcnt++;
                        } else {
                            *data = pic;
                            *size = ext - pic;
                        }
                    }
                }
            }
        }
    }
    source->vtbl->ungetChunk(source, 1, &chunk);
}

/* Copies a picture's extra data and its length.
   Runs as each picture is decoded while a movie plays (sfmpv_SetFrmPicUsr, sfmpv_DecodeFrm).
   Name: CRI's, from Monster Hunter's symbol list and Capcom Fighting Evolution's.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_CopyPicUsrInf
void sfmpv_CopyPicUsrInf(SfdSjChunk *dst, SfdSjChunk *src) {
    memcpy(dst->data, src->data, src->len);
    dst->len = src->len;
}

/* Checks the picture decoder's settings: between 1 and 16 waiting pictures, and memory given for them. When either
   single block (reference pictures or waiting pictures) is missing, each of the 2 reference addresses and each waiting
   picture's address in the lists must be given instead. Out: 0 when usable, -1 when not.
   Runs when the game sets up a movie player (sfmpv_InitInf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_CheckMpvPara
int sfmpv_CheckMpvPara(void) {
    int i;
    if ((unsigned int)(sfmpv_para.count - 1) >= 16) {
        return -1;
    }
    if (sfmpv_para.rfb_adr == 0 || sfmpv_para.ta_adr == 0) {
        for (i = 0; i < 2; i++) {
            if (sfmpv_rfb_adr_tbl.w[i] == 0) {
                return -1;
            }
        }
        for (i = 0; i < sfmpv_para.count; i++) {
            if (sfmpv_ta_adr_tbl.w[i] == 0) {
                return -1;
            }
        }
    }
    return 0;
}

/* Clears the records of where pictures' extra data is kept: 2 places kept aside for the decoder's own use, then one for
   each of up to 16 waiting pictures.
   Runs when the game sets up a movie player (sfmpv_InitInf), and when the game gives memory for extra data
   (SFD_SetPicUsrBuf).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_InitPicUsr
void sfmpv_InitPicUsr(SfdBufPool *pool) {
    int i;
    pool->base = 0;
    pool->count = 0;
    pool->size = 0;
    pool->slot[0].data = 0;
    pool->slot[0].len = 0;
    pool->slot[1].data = 0;
    pool->slot[1].len = 0;
    for (i = 0; i < 16; i++) {
        pool->slot[i + 2].data = 0;
        pool->slot[i + 2].len = 0;
    }
}

/* Frees a picture decoder.
   Runs when a movie player is freed (SFMPV_Destroy), and when making one fails (SFMPV_Create).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c sfmpv_DestroySub
int sfmpv_DestroySub(void *handle) {
    return MPV_Destroy(handle);
}

/* The picture stage's "standby" (step 5 of its table): nothing to do. Out: 0.
   Nothing calls this step of the picture stage: the library sends Standby, Start, Stop and Pause only to stage 7, the
   sound output.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_Standby
int SFMPV_Standby(void) {
    return 0;
}

/* The picture stage cannot be written to through this call (step 9); it reports CRI's error 0xFF000F0D.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_GetWrite
void SFMPV_GetWrite(SfdPly *player) {
    SFLIB_SetErr(player, 0xFF000F0D);
}

/* The picture stage cannot be written to through this call (step 10); it reports CRI's error 0xFF000F0D.
   Nothing calls it in either game.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_AddWrite
void SFMPV_AddWrite(SfdPly *player) {
    SFLIB_SetErr(player, 0xFF000F0D);
}

/* Takes back a picture the game has finished showing (step 12, "AddRead"). It holds the library's lock (see
   libraries/README.md) so the decoding job cannot change the pictures meanwhile.
   Runs every frame (30 a second) while a movie shows, as the game lets go of the picture it showed (SFD_RelFrm).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPV_AddRead
int SFMPV_AddRead(SfdPly *player, char *body) {
    char guard[16];
    int result;
    sfd_Lock(guard);
    result = sfmpv_AddReadSub(player, body);
    sfd_Unlock(guard);
    return result;
}

/* Marks a picture memory as free (state 0). The states of a picture memory, here and in the files around it: 0 free, 1
   being decoded, 2 waiting to be shown, 3 shown but still needed as a reference (a picture later ones are built from),
   4 waiting to be shown and needed as a reference.
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeFrm).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_FreeFrm
void SFMPVF_FreeFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 0;
    }
}

/* Marks a picture as waiting to be shown (state 2).
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeFrm).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_StbyFrm
void SFMPVF_StbyFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 2;
    }
}

/* Marks a picture as waiting to be shown and also needed as a reference for later pictures (state 4).
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeFrm).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_RefStbyFrm
void SFMPVF_RefStbyFrm(SfdSlot *slot) {
    if (slot != 0) {
        slot->state = 4;
    }
}

/* Notes that a picture has been shown: one still needed as a reference (state 4) is kept (state 3); otherwise its
   memory is free (state 0).
   Runs every frame while a movie shows, as the game lets go of the picture it showed (sfmpv_AddReadSub).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_EndDrawFrm
void SFMPVF_EndDrawFrm(SfdSlot *slot) {
    if (slot != 0) {
        if (slot->state == 4) {
            slot->state = 3;
        } else {
            slot->state = 0;
        }
    }
}

/* Notes that a picture is no longer needed as a reference: one still waiting to be shown and needed (state 4) is kept
   as waiting (state 2); any other picture, including one in state 2 or 3, is freed (state 0).
   Runs as each picture is decoded while a movie plays (sfmpv_SetFrmPara).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmpv.c SFMPVF_EndRefFrm
void SFMPVF_EndRefFrm(SfdSlot *slot) {
    if (slot != 0) {
        if (slot->state == 4) {
            slot->state = 2;
        } else {
            slot->state = 0;
        }
    }
}

/* Adds to the count of bytes read from the picture input (the area that feeds stage 2, the picture decoder).
   Runs as each picture is decoded while a movie plays (sfmpv_DecodeFrm and others).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
void sfmpv_AddRtotSj(SfdPly *player, int amount) {
    SFBUF_AddRtotSj(player, player->trn[2].bufIn, amount);
}

/* Receives the picture decoder's errors and reports them on the movie decoder, except three codes that are not real
   faults (0, -2 and -3; -2 and -3 are "needs more data").
   Runs when the picture decoder meets a fault while a movie plays; a function still in assembly hands it to the decoder
   as its error function.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
void sfmpv_ErrFn(void *hn, unsigned int code) {
    switch (code) {
    case 0:
    case 0xFFFFFFFE:
    case 0xFFFFFFFD:
        return;
    }
    SFLIB_SetErr(hn, code);
}
