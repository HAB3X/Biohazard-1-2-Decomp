// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > func_00179938_f2.c */
/* CRI Sofdec movies: the file name of one stream in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/69UDq).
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

/* Copies the name of the file one track was made from out of a movie file's header (the part at the start of the file
   that lists its tracks), with an ending zero byte added. In: `sfh`, the record that holds the header being read;
   the track's number; where to put the name (12 letters at most). Out: 1 when copied; 0 when the header has no such
   track. No code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME 69UDq.c SFH_AnlyElemFname
Bool SFH_AnlyElemFname(Sfh sfh, Uint8 stream_id, SfhFname* fname) {
    SFD_STREAM_HEADER* stream_hdr = getElemInfPtr(sfh, stream_id);
    if (stream_hdr) {
        memset(fname, 0, sizeof(SfhFname) + 1);
        *fname = stream_hdr->filename;
        return TRUE;
    }
    return stream_hdr;
}
