// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdana.c */
/* CRI Sofdec: finding out from the start of a stream what it holds.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mps_ob.h" /* Outbreak's layout */
#include "cri/mcp.h"
#include "cri/string_2.h"
#include "cri/mpv_ob.h" /* Outbreak's layout */

typedef struct SfdMpaHdr {
    unsigned char layer;
    unsigned char protection;
    unsigned char bitrate;
    unsigned char sfreq;
    unsigned char padding;
    unsigned char priv;
    unsigned char mode;
    unsigned char modeExt;
    unsigned char copyright;
    unsigned char original;
    unsigned char emphasis;
} SfdMpaHdr;

extern char sfmps_handler[];
extern char sfmpv_handler[];
const int sfana_frame_rates[10] = { 0, 23976, 24000, 25000, 29970, 30000, 50000, 59940, 60000, 0 };
const int sfcre_aau_ch[4] = { 2, 2, 2, 1 };
const int sfana_mpa_sfreqs[4] = { 44100, 48000, 32000, 0 };
const int sfana_mpa_bitrates[4][16] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, -1 },
    { -1, 32, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 384, -1 },
    { -1, 32, 64, 96, 128, 160, 192, 224, 256, 288, 320, 352, 384, 416, 448, -1 },
};
const int sfana_mpa_frame_samples[4] = { -1, 1152, 1152, 384 };
extern unsigned char sfana_adx_buf[2048];
extern SfdHdrInf sfcre_fhd;
extern SfdMpaHdr sfcre_aauhdr; /* the last header found */

int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate);
void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate);
void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf);
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr);
void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind);
unsigned char *sfcre_GetPketData(unsigned char *pes, int size);
int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf);
int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf);
int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf);
unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size);
void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p);
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf);

/* Clears a description of a movie file (what it holds: pack size, picture size, data rate, sound channels and so on),
   ready to be filled in. sfcre_AnalyCreInf calls it first, each time the movie player looks at a new file.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_SetDflCreInf
void sfcre_SetDflCreInf(SfdAnaInf *inf) {
    memset(inf, 0, sizeof(SfdAnaInf));
    inf->found = 0;
    inf->isAv = 0;
    inf->system = 0;
    inf->video = 0;
    inf->audio = 0;
    inf->packSize = 0;
    inf->width = 0;
    inf->height = 0;
    inf->bps = 0;
    inf->frameRate = 0;
    inf->vbvSize = 0;
    inf->nch = 0;
    inf->sfreq = 0;
}

/* Describes a movie file that holds pictures and sound mixed together (an MPEG system stream: the data cut into equal
   "packs", each holding packets of picture or sound). It finds the pack size; when the packs are evenly spaced it also
   takes the data rate (the file states it in steps of 50 bytes a second, so it is multiplied by 50 to give bytes a
   second), then the movie's own header, the sound details and the picture details. Out: 1 when the data is such a file
   (also when the packs are uneven: the pack size is then -1 and nothing else is filled in); 0 when it is not.
   sfcre_AnalyCreInf calls it first.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyMps
int sfcre_AnalyMps(unsigned char *buf, int size, SfdAnaInf *inf) {
    int muxRate;
    int packSize;

    packSize = sfcre_AnalyPackSiz(buf, size, &muxRate);
    if (packSize == 0) {
        return 0;
    }
    inf->packSize = packSize;
    if (packSize == -1) {
        return 1;
    }
    if (muxRate > 0) {
        inf->bps = muxRate * 50;
    }
    inf->system = sfmps_handler;
    sfcre_AnalySfh(buf, size, inf);
    sfcre_AnalyAudio(buf, size, inf);
    sfcre_AnalyMpv(buf, size, inf);
    return 1;
}

/* Finds the size of a movie file's packs by measuring between the first three pack marks (each pack starts with a
   4-byte mark). Out: the size in bytes; 0 when fewer than three marks are found; -1 when the two gaps differ, or when
   the first mark is not a whole number of packs from the start. When the size is found, the file's stated data rate (in
   steps of 50 bytes a second) is passed back too. sfcre_AnalyMps calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyPackSiz
int sfcre_AnalyPackSiz(unsigned char *buf, int size, int *muxRate) {
    unsigned char *first;
    unsigned char *second;
    unsigned char *third;
    int offset;
    int rest;
    int gap;

    *muxRate = 0;
    first = sfcre_SearchMpsDelim(buf, size, MPS_SC_PACK);
    offset = first - buf;
    rest = size - offset;
    if (first == 0) {
        return 0;
    }
    second = sfcre_SearchMpsDelim(first + 1, rest - 1, MPS_SC_PACK);
    if (second == 0) {
        return 0;
    }
    third = sfcre_SearchMpsDelim(second + 1, size - (second - buf) - 1, MPS_SC_PACK);
    if (third == 0) {
        return 0;
    }
    gap = second - first;
    if (gap != third - second) {
        return -1;
    }
    if (offset % gap != 0) {
        return -1;
    }
    sfcre_AnalyMuxRate(first, rest, muxRate);
    return gap;
}

/* Looks for the movie's own header (Sofdec's labelled block) at the start of each of the first four packs and, when it
   is there and valid, takes the data rate from it (bytes a second), in place of the one the packs state. sfcre_AnalyMps
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalySfh
void sfcre_AnalySfh(unsigned char *buf, int size, SfdAnaInf *inf) {
    int packSize = inf->packSize;
    int i;
    SfdHdrInf *hdr;

    for (i = 0; ; i++) {
        if (SFHDS_IsSfdHeader(buf, size) != 0) {
            break;
        }
        size -= packSize;
        buf += packSize;
        if (i >= 3 || size <= 0) {
            return;
        }
    }
    hdr = &sfcre_fhd;
    sfcre_ProcessHdr(buf, size, hdr);
    if (hdr->valid == 0) {
        return;
    }
    if (hdr->muxRate > 0) {
        inf->bps = hdr->muxRate;
    }
}

/* Copies up to 2,048 bytes into a header record and has the header reader (SFHDS_ProcessHdr) go through them.
   sfcre_AnalySfh calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_ProcessHdr
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr) {
    int n = size < 2049 ? size : 2048;

    MEM_Copy(hdr->data, p, n);
    hdr->size = n;
    SFHDS_ProcessHdr(hdr);
}

/* Finds out what kind of sound a movie file carries. It goes from packet to packet; a packet whose kind number is 0xC0
   to 0xDF (192 to 223, the numbers MPEG gives sound packets) is looked inside, for an ADX header or for MPEG sound. The
   search stops at the first one found. sfcre_AnalyMps calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyAudio
void sfcre_AnalyAudio(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *end = buf + size;
    int packSize = inf->packSize;
    unsigned char *pes;
    unsigned char *data;
    int n;
    int skip;

    while (size > 0) {
        pes = sfcre_SearchMpsDelim(buf, size, MPS_SC_PES);
        if (pes == 0) {
            break;
        }
        if ((unsigned char)(pes[3] + 64) < 32) {
            data = sfcre_GetPketData(pes, end - pes);
            n = packSize;
            if (end - data < n) {
                n = end - data;
            }
            if (sfcre_AnalyAdx(data, n, inf) != 0) {
                break;
            }
            if (sfana_ChkMpa(data, n, inf) != 0) {
                break;
            }
        }
        skip = pes - buf + 1;
        buf += skip;
        size -= skip;
    }
}

/* Finds the next mark of a given kind in movie data (each pack and each packet starts with a 4-byte mark: 0, 0, 1 and a
   kind number). Out: where it is, or 0 when there is none. sfcre_AnalyPackSiz and sfcre_AnalyAudio call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_SearchMpsDelim
unsigned char *sfcre_SearchMpsDelim(unsigned char *p, int size, int kind) {
    while (size >= 4) {
        if (MPS_GetStartCodeKind(p) == kind) {
            return p;
        }
        size--;
        p++;
    }
    return 0;
}

/* Says where the data inside a packet begins, after the packet's own header, by having a splitter (MPS) read that
   header. When no splitter can be made, it just skips the packet header's fixed first 6 bytes (fewer when the data is
   shorter). sfcre_AnalyAudio calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_GetPketData
unsigned char *sfcre_GetPketData(unsigned char *pes, int size) {
    MpsHn *mps;
    int consumed;
    MpsScKind flags;

    mps = MPS_Create();
    if (mps == 0) {
        return pes + (size < 7 ? size : 6);
    }
    MPS_DecHd(mps, pes, size, &consumed, &flags);
    MPS_Destroy(mps);
    return pes + consumed;
}

/* Looks for an ADX sound header in a stretch of data, trying each of the four possible starting bytes in turn (0, 2, 1,
   3), since ADX headers sit on 4-byte steps. Out: 1 when found, else 0. sfcre_AnalyAudio and sfcre_AnalyCreInf call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyAdx
int sfcre_AnalyAdx(unsigned char *buf, int size, SfdAnaInf *inf) {
    if (sfcre_AnalyAdxAlign4(buf, size, inf) != 0) {
        return 1;
    }
    if (sfcre_AnalyAdxAlign4(buf + 2, size - 2, inf) != 0) {
        return 1;
    }
    if (sfcre_AnalyAdxAlign4(buf + 1, size - 1, inf) != 0) {
        return 1;
    }
    return sfcre_AnalyAdxAlign4(buf + 3, size - 3, inf) != 0;
}

/* Looks for an ADX sound header at every fourth byte of the first 2,048 bytes of data (copied to a store first), and
   takes the number of channels (byte 7) and the sampling rate (bytes 8 to 11, sound values a second) from it. Out: 1
   when found, else 0. sfcre_AnalyAdx calls it four times.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyAdxAlign4
int sfcre_AnalyAdxAlign4(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *p;
    int hdrSize;

    if (size > 2048) {
        size = 2048;
    }
    memcpy(sfana_adx_buf, buf, size);
    p = sfana_adx_buf;
    for (; size > 0; size -= 4, p += 4) {
        if (SFADXT_IsHeader(p, size, &hdrSize) != 0) {
            inf->audio = sfadx_handler;
            inf->nch = p[7];
            inf->sfreq = (p[8] << 24) | (p[9] << 16) | (p[10] << 8) | p[11];
            return 1;
        }
    }
    return 0;
}

/* Gives the data rate of the first MPEG sound frame in a stretch of data, in bits a second (the frame's header gives it
   in thousands of bits a second); -1 when there is no frame or its rate is not allowed. No code in either game calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c SFCRE_AnalyMpaBitrate
int SFCRE_AnalyMpaBitrate(unsigned char *p, int size) {
    SfdMpaHdr hdr;
    int kbps;

    if (sfcre_SerachMpaAau(&hdr, p, size) == 0) {
        return -1;
    }
    kbps = sfana_mpa_bitrates[hdr.layer][hdr.bitrate];
    if (kbps == -1) {
        return -1;
    }
    return kbps * 1000;
}

/* Gives the size in bytes of the first MPEG sound frame in a stretch of data: sound values a frame times the data rate,
   divided by 8 times the sampling rate; -1 when there is no frame or its rate is not allowed. No code in either game
   calls it.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c SFCRE_AnalyAauSiz
int SFCRE_AnalyAauSiz(unsigned char *p, int size) {
    SfdMpaHdr hdr;
    int kbps;

    if (sfcre_SerachMpaAau(&hdr, p, size) == 0) {
        return -1;
    }
    kbps = sfana_mpa_bitrates[hdr.layer][hdr.bitrate];
    if (kbps == -1) {
        return -1;
    }
    return sfana_mpa_frame_samples[hdr.layer] * kbps * 1000 / (sfana_mpa_sfreqs[hdr.sfreq] * 8);
}

/* Looks for an MPEG sound frame in a stretch of data. Only one kind is described: layer 2 (MPEG-1 Audio Layer II, the
   usual MPEG sound in movies; the header's layer code 2) with a data rate given and a sampling rate of 44,100 values a
   second (the header's first rate code); for it, the number of channels and the rate are filled in. The frame's header
   is kept either way. Out: 1 when a frame was found, 0 when none. sfcre_AnalyAudio and sfcre_AnalyCreInf call it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfana_ChkMpa
int sfana_ChkMpa(unsigned char *buf, int size, SfdAnaInf *inf) {
    SfdMpaHdr hdr;

    if (sfcre_SerachMpaAau(&hdr, buf, size) == 0) {
        return 0;
    }
    if (hdr.layer == 2 && hdr.bitrate != 0 && hdr.sfreq == 0) {
        inf->nch = sfcre_aau_ch[hdr.mode];
        inf->sfreq = sfana_mpa_sfreqs[hdr.sfreq];
    }
    sfcre_aauhdr = hdr;
    return 1;
}

/* Finds the next MPEG sound frame whose header holds usable values, and reads that header. A frame starts with the byte
   0xFF followed by a byte whose top 5 bits are all 1 (the frame's start mark); usable is a layer code other than 0, a
   data-rate code other than 15 and a sampling-rate code other than 3 (those three are not allowed). Out: where the
   frame is, or 0. sfana_ChkMpa, SFCRE_AnalyMpaBitrate and SFCRE_AnalyAauSiz call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_SerachMpaAau
unsigned char *sfcre_SerachMpaAau(SfdMpaHdr *hdr, unsigned char *p, int size) {
    for (; size >= 4; size--, p++) {
        if (p[0] == 0xFF && (p[1] & 0xF8) == 0xF8) {
            sfcre_ReadAauHdr(hdr, p);
            if (hdr->layer != 0 && hdr->bitrate != 15 && hdr->sfreq != 3) {
                return p;
            }
        }
    }
    return 0;
}

/* Splits the 4-byte header of an MPEG sound frame into its separate values: layer, data-rate code, sampling-rate code,
   channel mode and the rest. sfcre_SerachMpaAau calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_ReadAauHdr
void sfcre_ReadAauHdr(SfdMpaHdr *hdr, unsigned char *p) {
    unsigned char b1 = p[1];
    unsigned char b2 = p[2];
    unsigned char b3 = p[3];

    hdr->layer = (b1 >> 1) & 3;
    hdr->protection = b1 & 1;
    hdr->bitrate = b2 >> 4;
    hdr->sfreq = (b2 >> 2) & 3;
    hdr->padding = (b2 >> 1) & 1;
    hdr->priv = b2 & 1;
    hdr->mode = b3 >> 6;
    hdr->modeExt = (b3 >> 4) & 3;
    hdr->copyright = (b3 >> 3) & 1;
    hdr->original = (b3 >> 2) & 1;
    hdr->emphasis = b3 & 3;
}

/* Finds the first usable picture-track header (MPEG's sequence header, kind 64) in a stretch of data. A header is
   skipped when its shape code (the top half of byte 7) is 0, when its picture-rate code is not 1 to 8, or when its
   check bit (in byte 10) is not set. From a usable one it takes the picture size in pixels, the data rate when not yet
   known (the header gives it in steps of 400 bits a second; times 50 gives bytes a second), the pictures a second
   (times 1,000: 29,970 for 29.97) and the holding store the decoder needs (in steps of 2,048 bytes). Out: 0 when the
   search runs into the end with no header left to look at; otherwise 1, either after a usable header or when the data
   ran out after unusable ones. sfcre_AnalyMps and sfcre_AnalyCreInf call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_AnalyMpv
int sfcre_AnalyMpv(unsigned char *buf, int size, SfdAnaInf *inf) {
    unsigned char *seq;
    unsigned char b4, b5, b6, b7, b8, b9, b10, b11;
    int used;

    while (size > 0) {
        seq = MPV_SearchDelim(buf, size, 64);
        if (seq == 0) {
            return 0;
        }
        used = seq - buf;
        used++;
        size -= used;
        buf += used;
        b4 = seq[4];
        b5 = seq[5];
        b6 = seq[6];
        b7 = seq[7];
        b8 = seq[8];
        b9 = seq[9];
        b10 = seq[10];
        b11 = seq[11];
        if ((b7 >> 4) == 0) {
            continue;
        }
        b7 &= 0xF;
        if (b7 < 1 || b7 > 8) {
            continue;
        }
        if ((b10 >> 5) & 1) {
            inf->width = (b4 << 4) | (b5 >> 4);
            inf->height = ((b5 & 0xF) << 8) | b6;
            if (inf->bps == 0) {
                inf->bps = ((b8 << 10) | (b9 << 2) | (b10 >> 6)) * 50;
            }
            inf->frameRate = sfana_frame_rates[b7];
            inf->video = sfmpv_handler;
            inf->vbvSize = (((b10 & 0x1F) << 5) | (b11 >> 3)) << 11;
            break;
        }
    }
    return 1;
}
