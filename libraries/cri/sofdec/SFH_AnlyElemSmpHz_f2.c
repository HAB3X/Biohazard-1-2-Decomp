// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyElemSmpHz_f2.c */
/* From a matched decomp.me scratch (decomp.me/scratch/hb4b6): hb4b6.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define FALSE (0)
#define TRUE (1)

typedef unsigned char Uint8;
typedef int Sint32;
typedef struct SfhObj *Sfh; /* a header being read */

/* one stream's entry in the Sofdec header, for an audio stream */
typedef struct {
    /* 0x00 */ char filename[0xC];
    /* 0x0C */ char timestamp[0xC];
    /* 0x18 */ Uint8 stream_id;
    /* 0x19 */ Uint8 codec;
    /* 0x1A */ Uint8 layer;
    /* 0x1B */ Uint8 channel_num;
    /* 0x1C */ Sint32 sample_hz;
    /* 0x20 */ Uint8 is_enable_aud_ftr;
    /* 0x21 */ char reserved[0x1F];
} SFD_AUDIO_STREAM_HEADER; /* 0x40 */

#define SFH_STREAM_AUDIO 0xC0

SFD_AUDIO_STREAM_HEADER *getElemInfPtr(Sfh sfh, Sint32 stream_id);
Sint32 chkStmId(Sint32 stream_id);

/* Reads the sampling rate of one sound track from a movie file's header, in sound values a second (for example 44,100).
   Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header
   reader's record; the track's number; where to put the answer. Out: 1 when read; 0 when the header has no such track
   or it is not a sound track.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME hb4b6.c SFH_AnlyElemSmpHz
Sint32 SFH_AnlyElemSmpHz(Sfh sfh, Uint8 stream_id, Sint32 *elem_sample_hz)  {
    SFD_AUDIO_STREAM_HEADER *stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        if (chkStmId(stream_id) != SFH_STREAM_AUDIO) {
            return FALSE;
        }
        *elem_sample_hz = stream_hdr->sample_hz;
        return TRUE;
    }
    return (Sint32)stream_hdr;
}
