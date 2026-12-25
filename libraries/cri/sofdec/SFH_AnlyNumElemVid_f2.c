// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyNumElemVid_f2.c */
/* CRI Sofdec movies: the video stream count in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/k2Nus).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define TRUE	(1)

typedef unsigned char Uint8;
typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Reads how many picture tracks the movie has from a movie file's header. Runs as a movie starts, when the movie
   decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header reader's record; where to put the answer.
   Out: 1 when read; 0 when the header is not a version this library reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME k2Nus.c SFH_AnlyNumElemVid
Bool SFH_AnlyNumElemVid(SfhObj* sfh, Sint32* num_elem_vid) {
    Bool is_ok;
    /* The values this reads start 176 bytes into the movie file's header (0xB0); this value is 2 bytes further on. */
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_vid = *(Uint8*)(data + 0x2);
        return TRUE;
    }
    return is_ok;
}
