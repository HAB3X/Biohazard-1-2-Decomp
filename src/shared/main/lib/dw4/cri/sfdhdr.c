// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

typedef int (*SfhGetFn)(SfhHn *sfh, int *value);
typedef int (*SfhGetStmFn)(SfhHn *sfh, unsigned char id, int *value);

extern enum {
    MPS_STMID_PRV2 = 0x1BF
};

extern SfhHn sfhdr_sfh_work[SFH_MAX_HN];

int sfhds_IsPrvate2PketStart(unsigned char *p);
int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size);
int sfhds_ReadLong(unsigned char *p);
void sfhds_SetHdrSeek(SfdPly *hn);
void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src);
SfdHdrInf *sfhds_GetHd(SfdPly *hn);
void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux);
int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last);
void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio);
void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video);
int sfhds_CallN(SfhHn *sfh, SfhGetFn get);
int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get);
void sfhds_SetMvInf(SfdPly *hn);


// src: DW4 src/cri/sfdhdr.c SFHDS_Init
void SFHDS_Init(void) {
    SFH_Init(SFH_MAX_HN, sfhdr_sfh_work);
}


// src: DW4 src/cri/sfdhdr.c SFHDS_Finish
void SFHDS_Finish(void) {
    SFH_Finish();
}


/* matching construct: variant search — statement order; the unit compiler (Sony EE GCC 2.96 -O2 -G0) schedules the last independent store of the body into the return delay slot and keeps the rest in source order, so the stores are written in retail's emitted order */
// src: DW4 src/cri/sfdhdr.c SFHDS_InitFhd
void SFHDS_InitFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->verMajor = 0;
    hdr->verMinor = 0;
    hdr->muxRate = 0;
    hdr->size = 0;
}


/* matching construct: variant search — stmt order [1, 2, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
// src: DW4 src/cri/sfdhdr.c SFHDS_FinishFhd
void SFHDS_FinishFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->muxRate = 0;
    hdr->size = 0;
}


// src: DW4 src/cri/sfdhdr.c SFHDS_SetHdr
int SFHDS_SetHdr(SfdPly *hn, int type, unsigned char *p, int size, int *set) {
    *set = 0;
    if (type != 2) {
        return 0;
    }
    p -= 6;
    size += 6;
    if (!sfhds_IsPrvate2PketStart(p)) {
        p -= 2;
        size += 2;
        if (!sfhds_IsPrvate2PketStart(p)) {
            return 0;
        }
    }
    p -= 12;
    size += 12;
    if (!SFHDS_IsSfdHeader(p, size)) {
        return 0;
    }
    *set = sfhdr_SetHdr(hn, p, size);
    return 1;
}


// src: DW4 src/cri/sfdhdr.c sfhds_IsPrvate2PketStart
int sfhds_IsPrvate2PketStart(unsigned char *p) {
    return sfhds_ReadLong(p) == MPS_STMID_PRV2;
}


// src: DW4 src/cri/sfdhdr.c sfhds_ReadLong
int sfhds_ReadLong(unsigned char *p) {
    return (((((p[0] << 8) | p[1]) << 8) | p[2]) << 8) | p[3];
}


// src: DW4 src/cri/sfdhdr.c SFHDS_IsSfdHeader
int SFHDS_IsSfdHeader(unsigned char *p, int size) {
    SfhHn *sfh;
    int ok;

    sfh = SFH_Create(p, size);
    if (sfh == 0) {
        return 0;
    }
    if (SFH_IsSfdHeader(sfh, &ok) == 0) {
        ok = 0;
    }
    SFH_Destroy(sfh);
    return ok;
}

int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size);


// src: DW4 src/cri/sfdhdr.c sfhds_SetHdrSeek
void sfhds_SetHdrSeek(SfdPly *hn) {
    SfdHdrInf *rec = sfhds_GetHd(hn);

    if (rec != 0) {
        sfhds_CopyFhd(rec, &hn->hdr);
    }
}


// src: DW4 src/cri/sfdhdr.c sfhds_CopyFhd
void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src) {
    *dst = *src;
}


// src: DW4 src/cri/sfdhdr.c SFHDS_ReprocessHdr
void SFHDS_ReprocessHdr(SfdPly *hn) {
    SfdHdrInf *hdr = &hn->hdr;
    SfdHdrInf *rec = sfhds_GetHd(hn);

    if (rec != 0) {
        sfhds_CopyFhd(hdr, rec);
        SFHDS_ProcessHdr(hdr);
        sfhds_SetMvInf(hn);
    }
}

SfdHdrInf *sfhds_GetHd(SfdPly *hn);


// src: DW4 src/cri/sfdhdr.c SFHDS_ProcessHdr
void SFHDS_ProcessHdr(SfdHdrInf *hdr) {
    SfhHn *sfh;

    sfh = SFH_Create(hdr->data, hdr->size);
    if (sfh != 0) {
        sfhds_DoProcessHdr(sfh, hdr);
        SFH_Destroy(sfh);
    }
}


// src: DW4 src/cri/sfdhdr.c sfhds_DoProcessHdr
void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr) {
    int ok;
    int major;
    int minor;
    int muxRate;
    int version;

    if (SFH_IsSfdHeader(sfh, &ok) == 0) {
        ok = 0;
    }
    if (ok == 0) {
        return;
    }
    if (SFH_AnlyHdrToolVer(sfh, &major, &minor) == 0) {
        major = 0;
        minor = 0;
    }
    hdr->verMajor = major;
    hdr->verMinor = minor;
    version = major * 100 + minor;
    if (SFH_AnlyByteRate(sfh, &muxRate) == 0) {
        muxRate = 0;
    }
    if (version < 110) {
        muxRate = -muxRate;
    }
    hdr->muxRate = muxRate;
    sfhds_AnlyHead(sfh, hdr);
    sfhds_AnlySys(sfh, &hdr->mux);
    hdr->adxStm = sfhds_AnlyUsedStmid(sfh, 0xBD, 0xBD);
    hdr->prv2Stm = sfhds_AnlyUsedStmid(sfh, 0xBF, 0xBF);
    hdr->audioStm = sfhds_AnlyUsedStmid(sfh, 0xC0, 0xDF);
    hdr->videoStm = sfhds_AnlyUsedStmid(sfh, 0xE0, 0xEF);
    sfhds_AnlyAudio(sfh, hdr->audioStm, &hdr->audio);
    sfhds_AnlyVideo(sfh, hdr->videoStm, &hdr->video);
    hdr->valid = 1;
}


// src: DW4 src/cri/sfdhdr.c sfhds_AnlyHead
void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr) {
    hdr->bitRate = sfhds_CallN(sfh, SFH_AnlyHdrSiz);
    hdr->sysType = sfhds_CallN(sfh, SFH_AnlyPackType);
    hdr->numStm = sfhds_CallN(sfh, SFH_AnlyPketSizLen);
    if (hdr->numStm == -1) {
        hdr->numStm = 2;
    }
    hdr->totalSize = sfhds_CallN(sfh, SFH_AnlyPackSiz);
}


// src: DW4 src/cri/sfdhdr.c sfhds_AnlySys
void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux) {
    mux->kind[0] = sfhds_CallN(sfh, SFH_AnlyNumElemTot);
    mux->kind[1] = sfhds_CallN(sfh, SFH_AnlyNumElemAud);
    mux->kind[2] = sfhds_CallN(sfh, SFH_AnlyNumElemVid);
    mux->kind[3] = sfhds_CallN(sfh, SFH_AnlyNumElemPrv);
    mux->numFrm = sfhds_CallN(sfh, SFH_AnlyMaxPlyLenAud);
    mux->totalTime = sfhds_CallN(sfh, SFH_AnlyMaxPlyLenVid);
    mux->timeUnit = sfhds_CallN(sfh, SFH_AnlyMaxFrmNum);
}


/* The first stream id in [first, last] the header lists, or 0. */
// src: DW4 src/cri/sfdhdr.c sfhds_AnlyUsedStmid
int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last) {
    int exist;
    int id;

    for (id = first; id <= last; id++) {
        if (SFH_IsExistStmId(sfh, (unsigned char)id, &exist) != 0 && exist != 0) {
            return id;
        }
    }
    return 0;
}


// src: DW4 src/cri/sfdhdr.c sfhds_AnlyAudio
void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio) {
    if (id != 0) {
        audio->codec = sfhds_CallS(sfh, id, SFH_AnlyElemCodecAud);
        audio->nch = sfhds_CallS(sfh, id, SFH_AnlyElemLayer);
        audio->bps = sfhds_CallS(sfh, id, SFH_AnlyElemChNum);
        audio->sfreq = sfhds_CallS(sfh, id, SFH_AnlyElemSmpHz);
    }
}


// src: DW4 src/cri/sfdhdr.c sfhds_AnlyVideo
void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video) {
    int avail;

    video->codec = sfhds_CallS(sfh, id, SFH_AnlyElemCodecVid);
    video->bitRate = sfhds_CallS(sfh, id, SFH_AnlyElemBitRate);
    if (SFH_AnlyElemPicSz(sfh, id, &video->width, &video->height) == 0) {
        video->width = -1;
        video->height = -1;
    }
    video->frameRate = sfhds_CallS(sfh, id, SFH_AnlyElemPicRate);
    if (SFH_IsEffFtrInf(sfh, id, &avail) == 0) {
        avail = 0;
    }
    video->avail = avail != 0;
    if (avail == 0) {
        return;
    }
    video->picType = sfhds_CallS(sfh, id, SFH_AnlyFtrColType);
    video->profile = sfhds_CallS(sfh, id, SFH_AnlyFtrPicType);
    video->flag0 = sfhds_CallS(sfh, id, SFH_AnlyFtrFixFlg);
    video->flag4 = sfhds_CallS(sfh, id, SFH_AnlyFtrShcFixFlg);
    video->chroma = sfhds_CallS(sfh, id, SFH_AnlyFtrExpand);
    video->zFirst = sfhds_CallS(sfh, id, SFH_AnlyFtrGopN);
    video->zSecond = sfhds_CallS(sfh, id, SFH_AnlyFtrGopM);
}


/* A header value, or -1 when the header does not give it. */
// src: DW4 src/cri/sfdhdr.c sfhds_CallN
int sfhds_CallN(SfhHn *sfh, SfhGetFn get) {
    int value;

    if (get(sfh, &value) != 0) {
        return value;
    }
    return -1;
}


// src: DW4 src/cri/sfdhdr.c sfhds_CallS
int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get) {
    int value;

    if (get(sfh, id, &value) == 0) {
        return -1;
    }
    return value;
}


// src: DW4 src/cri/sfdhdr.c sfhds_SetMvInf
void sfhds_SetMvInf(SfdPly *hn) {
    SfdHdrMux *mux = &hn->hdr.mux;
    SfdMvInf *video = &hn->mvInf;

    video->audioBound = mux->kind[1];
    video->videoBound = mux->kind[2];
    video->privateBound = mux->kind[3];
}


// src: DW4 src/cri/sfdhdr.c SFHDS_GetPketLenField
int SFHDS_GetPketLenField(void) {
    return 2;
}


/* The header's version times 100, or 0 before a header has been read. */
// src: DW4 src/cri/sfdhdr.c SFHDS_GetMuxVerNum
int SFHDS_GetMuxVerNum(void *sfd) {
    SfdPly *hn = sfd;
    SfdHdrInf *hdr = &hn->hdr;

    if (hdr->valid == 0) {
        return 0;
    }
    return hdr->verMajor * 100 + hdr->verMinor;
}


// src: DW4 src/cri/sfdhdr.c SFHDS_GetColType
int SFHDS_GetColType(void *sfd) {
    SfdPly *hn = sfd;
    SfdHdrVideo *video = &hn->hdr.video;

    if (hn->hdr.valid == 0) {
        return -1;
    }
    if (video->avail == 0) {
        return -1;
    }
    return video->picType;
}
