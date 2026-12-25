// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyByteRate_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/EPPaC): EPPaC.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define FALSE (0)
#define TRUE (1)

typedef unsigned char Uint8;
typedef int Sint32;

typedef struct {
    /* 0x00 */ Uint8 num_elem_total;
    /* 0x01 */ Uint8 num_elem_audio;
    /* 0x02 */ Uint8 num_elem_video;
    /* 0x03 */ Uint8 num_elem_prv;
    /* 0x04 */ Sint32 byte_rate;
} SFD_ELEM_HEADER;

/* the Sofdec header, up to the byte rate */
typedef struct {
    /* 0x00 */ char pad0[0xB0];
    /* 0xB0 */ SFD_ELEM_HEADER hdr_elem;
} SFD_HEADER;

typedef struct {
    Sint32 status;
    SFD_HEADER *header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

Sint32 isEffectiveVer(SfhObj *sfh);

/* Reads the movie's data rate, in bytes a second, from a movie file's header. Runs as a movie starts, when the movie
   decoder reads the movie file's header (sfhds_DoProcessHdr). In: the header reader's record; where to put the answer.
   Out: 1 when read; 0 when the header is not a version this library reads, or the file was made by a tool older than
   version 1.10 (stored as 110).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME EPPaC.c SFH_AnlyByteRate
Sint32 SFH_AnlyByteRate(SfhObj *sfh, Sint32 *byte_rate)  {
    Sint32 is_ok;
    SFD_ELEM_HEADER *data = &sfh->header_data->hdr_elem;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        /* 0x6E is 110: files made by tools older than version 1.10 do not hold this value. */
        if (sfh->sfm_version < 0x6E) {
            return FALSE;
        }
        *byte_rate = data->byte_rate;
        return TRUE;
    }
    return is_ok;
}
