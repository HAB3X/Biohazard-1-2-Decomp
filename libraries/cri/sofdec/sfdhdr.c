// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdhdr.c */
/* CRI Sofdec headers (SFHDS): what the header at the start of a movie says about it.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/sfh.h"

typedef int (*SfhGetFn)(SfhHn *sfh, int *value);

typedef int (*SfhGetStmFn)(SfhHn *sfh, unsigned char id, int *value);

enum {
    MPS_STMID_PRV2 = 0x1BF
};

extern SfhHn sfhdr_sfh_work[SFH_MAX_HN];

int sfhds_IsPrvate2PketStart(unsigned char *p);
int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size);
int sfhds_ReadLong(unsigned char *p);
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

/* Starts the movie-header reader (SFH, the part that reads the labelled block at the start of each movie file), giving
   it its own work memory. sfd_InitModules calls it when the movie library starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c SFHDS_Init
void SFHDS_Init(void) {
    SFH_Init(SFH_MAX_HN, sfhdr_sfh_work);
}

/* Shuts the movie-header reader (the part that reads the labelled block at the start of each movie file) down.
   sfd_FinishModules calls it when the movie library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in sfd_hds_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c SFHDS_Finish
void SFHDS_Finish(void) {
    SFH_Finish();
}

/* Clears a movie-header record: not valid, version 0.0, data rate 0, size 0. sfply_InitHn and sfsee_InitHeadInf call it
   when a movie player is made.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c SFHDS_InitFhd
void SFHDS_InitFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->verMajor = 0;
    hdr->verMinor = 0;
    hdr->muxRate = 0;
    hdr->size = 0;
}

/* Forgets a movie header: not valid, data rate 0, size 0. SFD_Destroy and sfply_ResetHn call it when a movie player is
   freed or reset.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c SFHDS_FinishFhd
void SFHDS_FinishFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->muxRate = 0;
    hdr->size = 0;
}

/* Picks up the movie's own header (Sofdec's labelled block) as the file goes by. The header travels in a packet of kind
   2 ("private stream 2", MPEG's packet kind for a maker's own data). `p` points at that packet's data; this steps back
   over the packet's 6-byte header (its start mark and length) to the packet's start, or 2 bytes further when the packet
   carries 2 extra bytes, and checks a private-stream-2 packet really starts there. Then it steps back over the 12-byte
   pack header in front, to the start of the pack, and checks the whole is a movie header. Out: 1 when a header was
   taken (`set` then says whether it was stored: only the first is); 0 when this was not one. sfmps_CopyPrvate, the
   splitter, calls it for each private-stream-2 packet.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Says whether a "private stream 2" packet (MPEG's packet kind for a maker's own data) starts at this place: its first
   4 bytes are 0, 0, 1, 0xBF. SFHDS_SetHdr asks it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_IsPrvate2PketStart
int sfhds_IsPrvate2PketStart(unsigned char *p) {
    return sfhds_ReadLong(p) == MPS_STMID_PRV2;
}

/* Reads a 4-byte number stored highest byte first. sfhds_IsPrvate2PketStart calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_ReadLong
int sfhds_ReadLong(unsigned char *p) {
    return (((((p[0] << 8) | p[1]) << 8) | p[2]) << 8) | p[3];
}

/* Says whether a stretch of data is a movie header (Sofdec's labelled block), by having the header reader check it.
   Out: 1 when it is. SFHDS_SetHdr and sfcre_AnalySfh ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Copies a decoder's movie header into the record kept for jumping about in the movie, if there is one. sfhdr_SetHdr
   calls it when a header is first stored.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_SetHdrSeek
void sfhds_SetHdrSeek(SfdPly *hn) {
    SfdHdrInf *rec = sfhds_GetHd(hn);

    if (rec != 0) {
        sfhds_CopyFhd(rec, &hn->hdr);
    }
}

/* Copies a movie-header record. SFHDS_ReprocessHdr and sfhds_SetHdrSeek call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_CopyFhd
void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src) {
    *dst = *src;
}

/* Takes the movie's header back from the record kept for jumping, if there is one, reads its values again and copies
   the movie's track counts (sound, picture, other) into what the decoder reports about the movie. SFMPS_Seek calls it
   when the movie jumps to another place.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Reads the values out of a header's bytes into the header record (sfhds_DoProcessHdr), using a header reader made for
   the purpose and freed after. sfcre_ProcessHdr, SFHDS_ReprocessHdr and sfhdr_SetHdr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c SFHDS_ProcessHdr
void SFHDS_ProcessHdr(SfdHdrInf *hdr) {
    SfhHn *sfh;

    sfh = SFH_Create(hdr->data, hdr->size);
    if (sfh != 0) {
        sfhds_DoProcessHdr(sfh, hdr);
        SFH_Destroy(sfh);
    }
}

/* Reads a movie header's values into the record, in five steps: the version of the tool that made the file; the data
   rate in bytes a second (stored as negative for tools before version 1.10); the file's layout and counts; the first
   track of each kind; and that sound track's and picture track's details. A header that fails the check is left unread.
   SFHDS_ProcessHdr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
    /* Step 1. The tool's version. */
    if (SFH_AnlyHdrToolVer(sfh, &major, &minor) == 0) {
        major = 0;
        minor = 0;
    }
    hdr->verMajor = major;
    hdr->verMinor = minor;
    version = major * 100 + minor;
    /* Step 2. The data rate. */
    if (SFH_AnlyByteRate(sfh, &muxRate) == 0) {
        muxRate = 0;
    }
    if (version < 110) {
        muxRate = -muxRate;
    }
    hdr->muxRate = muxRate;
    /* Step 3. The layout and the counts. */
    sfhds_AnlyHead(sfh, hdr);
    sfhds_AnlySys(sfh, &hdr->mux);
    /* Step 4. The first track of each kind: ADX sound, extra data, other sound (numbers 0xC0 to 0xDF) and pictures
       (0xE0 to 0xEF). */
    hdr->adxStm = sfhds_AnlyUsedStmid(sfh, 0xBD, 0xBD);
    hdr->prv2Stm = sfhds_AnlyUsedStmid(sfh, 0xBF, 0xBF);
    hdr->audioStm = sfhds_AnlyUsedStmid(sfh, 0xC0, 0xDF);
    hdr->videoStm = sfhds_AnlyUsedStmid(sfh, 0xE0, 0xEF);
    /* Step 5. That sound track's and picture track's details. */
    sfhds_AnlyAudio(sfh, hdr->audioStm, &hdr->audio);
    sfhds_AnlyVideo(sfh, hdr->videoStm, &hdr->video);
    hdr->valid = 1;
}

/* Reads four layout values from a movie header, each in bytes: the header's size, the kind of packs, the size of a
   packet's length field (2 when the header does not say) and the size of a pack. The member names they are stored under
   do not fit: the header's size goes in bitRate, the kind of packs in sysType, the length field's size in numStm, the
   pack size in totalSize. sfhds_DoProcessHdr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Reads seven counts from a movie header: tracks in all, sound tracks, picture tracks, other tracks, the sound's
   longest playing length, the pictures' longest playing length, and the largest number of pictures. The header gives
   the playing lengths in its own time count; this only copies them. The member names the last three are stored under do
   not fit: the sound's length goes in numFrm, the pictures' length in totalTime, the most pictures in timeUnit.
   sfhds_DoProcessHdr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Finds the first track number from `first` to `last` that the movie header lists (track numbers are MPEG's packet
   kinds: 0xBD ADX sound, 0xBF extra data, 0xC0 to 0xDF other sound, 0xE0 to 0xEF pictures). Out: the number, or 0 when
   none. sfhds_DoProcessHdr calls it once for each kind.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Reads a sound track's details from a movie header, if there is such a track (`id` not 0): the kind of packing, the
   layer, the channels and the sampling rate (values a second). The member names the layer and the channels are stored
   under do not fit: the layer goes in nch, the channels in bps. sfhds_DoProcessHdr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_AnlyAudio
void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio) {
    if (id != 0) {
        audio->codec = sfhds_CallS(sfh, id, SFH_AnlyElemCodecAud);
        audio->nch = sfhds_CallS(sfh, id, SFH_AnlyElemLayer);
        audio->bps = sfhds_CallS(sfh, id, SFH_AnlyElemChNum);
        audio->sfreq = sfhds_CallS(sfh, id, SFH_AnlyElemSmpHz);
    }
}

/* Reads a picture track's details from a movie header: the kind of packing, the data rate, the picture size in pixels
   and the pictures-a-second code; and, when the track carries the further details, its colour type, picture type, two
   fixed-setting marks, stretch setting and the two picture-group numbers (MPEG's N, pictures in a group, and M, the gap
   between key pictures). A value the header does not give is stored as -1. Several member names do not fit: the colour
   type goes in picType, the picture type in profile, the stretch setting in chroma, and the group numbers in zFirst and
   zSecond. sfhds_DoProcessHdr calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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

/* Reads one value from a movie header through the reading function given. Out: the value, or -1 when the header does
   not give it. sfhds_AnlyHead and sfhds_AnlySys call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_CallN
int sfhds_CallN(SfhHn *sfh, SfhGetFn get) {
    int value;

    if (get(sfh, &value) != 0) {
        return value;
    }
    return -1;
}

/* Reads one value of one track from a movie header through the reading function given. Out: the value, or -1 when the
   header does not give it. sfhds_AnlyAudio and sfhds_AnlyVideo call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_CallS
int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get) {
    int value;

    if (get(sfh, id, &value) == 0) {
        return -1;
    }
    return value;
}

/* Copies the numbers of sound, picture and other tracks from the movie's header into what the decoder reports about the
   movie (its movie details record, here held in a variable named `video` though it covers the whole movie).
   sfhdr_SetHdr and SFHDS_ReprocessHdr call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c sfhds_SetMvInf
void sfhds_SetMvInf(SfdPly *hn) {
    SfdHdrMux *mux = &hn->hdr.mux;
    SfdMvInf *video = &hn->mvInf;

    video->audioBound = mux->kind[1];
    video->videoBound = mux->kind[2];
    video->privateBound = mux->kind[3];
}

/* Gives the size of the length field in each packet: always 2 bytes. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c SFHDS_GetPketLenField
int SFHDS_GetPketLenField(void) {
    return 2;
}

/* Gives the version of the tool that made the movie as one number (major times 100 plus minor, so 108 for 1.08); 0
   before a header has been read. sfadxt_ExcludeHdr, sfadxt_ExcludeSilence and sfsee_ExecHeadAnaly ask it, since older
   files lay their sound out differently.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdhdr.c SFHDS_GetMuxVerNum
int SFHDS_GetMuxVerNum(void *sfd) {
    SfdPly *hn = sfd;
    SfdHdrInf *hdr = &hn->hdr;

    if (hdr->valid == 0) {
        return 0;
    }
    return hdr->verMajor * 100 + hdr->verMinor;
}

/* Gives the colour type of the movie's picture track from its header (a number the movie maker's tool writes;
   sfmpv_SetCondY16 switches the decoder's brightness adjustment on for type 0 and off for others). It is read from the
   member named picType (see sfhds_AnlyVideo). -1 when there is no header or the track carries no such detail.
   sfmpv_SetCondY16 asks it when a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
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
