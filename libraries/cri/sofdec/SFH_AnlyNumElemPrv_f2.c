// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyNumElemPrv_f2.c */
/* CRI Sofdec movies: the private stream count in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/TUmVg).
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

/* Reads how many tracks of private data the movie has from a movie file's header (private data is extra data a movie
   can carry besides its pictures and sound). Runs as a movie starts, when the movie decoder reads the movie file's
   header (SFHDS_ProcessHdr). In: the header reader's record; where to put the answer. Out: 1 when read; 0 when the
   header is not a version this library reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME TUmVg.c SFH_AnlyNumElemPrv
Bool SFH_AnlyNumElemPrv(SfhObj* sfh, Sint32* num_elem_prv) {
    Bool is_ok;
    /* The values this reads start 176 bytes into the movie file's header (0xB0); this value is 3 bytes further on. */
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_prv = *(Uint8*)(data + 0x3);
        return TRUE;
    }
    return is_ok;
}
