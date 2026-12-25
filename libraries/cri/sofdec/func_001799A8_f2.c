// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > func_001799A8_f2.c */
/* CRI Sofdec movies: the time stamp of one stream in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/qDzlI).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define TRUE	(1)

typedef unsigned char Uint8;
typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    char buffer[0xC];
} SfhFname;

typedef struct {
    char buffer[0xC];
} SfhTimestamp;

typedef struct {
    /* 0x0  */ SfhFname filename;
    /* 0xC  */ SfhTimestamp timestamp;
    /* 0x18 */ Uint8 streamId;
    /* 0x19 */ char reserved[0x27]; /* Data here depends on stream ID */
} SFD_STREAM_HEADER;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

typedef SfhObj *Sfh;

/* Copies the date-and-time text of one track out of a movie file's header (the part at the start of the file that
   lists its tracks), with an ending zero byte added. In: `sfh`, the record that holds the header being read; the
   track's number; where to put the text (12 letters at most). Out: 1 when copied; 0 when the header has no such
   track. No code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME qDzlI.c SFH_AnlyElemTimStmp
Bool SFH_AnlyElemTimStmp(Sfh sfh, Uint8 stream_id, SfhTimestamp* timstmp) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        memset(timstmp, 0, sizeof(SfhTimestamp) + 1);
        *timstmp = stream_hdr->timestamp;
        return TRUE;
    }
    return stream_hdr;
}
