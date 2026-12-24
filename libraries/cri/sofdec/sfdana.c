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

/* Clears a description of a movie file, ready to be filled in.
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

/* Describes a movie file that holds pictures and sound mixed together: the size of its packs (the equal pieces it is
   cut into), its data rate, and its sound and picture details. Out: 1; 0 when the data is not such a file.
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

/* Finds the size of a movie file's packs by measuring between the first three pack marks. Out: the size; 0 when
   fewer than three marks are found; -1 when they are not evenly spaced. The file's stated data rate is passed back
   too.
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

/* Looks for the movie's own header in the first four packs and, when it is there and valid, takes the data rate from
   it.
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

/* Copies up to 2,048 bytes into a header record and has the header reader go through them.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdana.c sfcre_ProcessHdr
void sfcre_ProcessHdr(unsigned char *p, int size, SfdHdrInf *hdr) {
    int n = size < 2049 ? size : 2048;

    MEM_Copy(hdr->data, p, n);
    hdr->size = n;
    SFHDS_ProcessHdr(hdr);
}

/* Finds out what kind of sound a movie file carries, by looking inside its sound packets for an ADX header or for
   MPEG sound. The search stops at the first one found.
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

/* Finds the next mark of a given kind in movie data (marks start each pack and packet). Out: where it is, or 0 when
   there is none.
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

/* Says where the data inside a packet begins, after the packet's own header.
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

/* Looks for an ADX sound header in a stretch of data, trying each of the four possible byte positions in turn. Out:
   1 when found.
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

/* Looks for an ADX sound header at every fourth byte of the first 2,048 bytes of data, and takes the number of
   channels and the sampling rate from it. Out: 1 when found.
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

/* Gives the data rate of the first MPEG sound frame in a stretch of data, in bits a second; -1 when there is none.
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

/* Gives the size in bytes of the first MPEG sound frame in a stretch of data; -1 when there is none.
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

/* Looks for an MPEG sound frame in a stretch of data and, for the one kind this check accepts (layer 2 at the first
   sampling rate), takes the number of channels and the rate from it. Out: 1 when a frame was found.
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

/* Finds the next MPEG sound frame whose header holds usable values, and reads that header. Out: where the frame is,
   or 0.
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

/* Splits the 4-byte header of an MPEG sound frame into its separate values: layer, data-rate code, sampling-rate
   code, channel mode and the rest.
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

/* Finds the first picture-track header with a valid picture rate in a stretch of data, and takes from it the picture
   size, the data rate (when not yet known), the pictures a second, and the size of holding area the decoder needs.
   Out: 1; 0 when no header is found.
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
