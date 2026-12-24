// cc: ee-gcc2.96 -O2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyNumElemPrv_f1.c */
/* CRI Sofdec movies: the private stream count in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/TUmVg).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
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

/* Reads how many tracks of other data the movie has from a movie file's header. In: the header reader's record;
   where to put the answer. Out: 1 when read; 0 when the header is not a version this library reads.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME TUmVg.c SFH_AnlyNumElemPrv
Bool SFH_AnlyNumElemPrv(SfhObj* sfh, Sint32* num_elem_prv) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *num_elem_prv = *(Uint8*)(data + 0x3);
        return TRUE;
    }
    return is_ok;
}
