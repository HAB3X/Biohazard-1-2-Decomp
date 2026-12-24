// cc: ee-gcc2.96 -O2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyMaxPlyLenAud_f2.c */
/* CRI Sofdec movies: the audio length in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/sOUZH).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define TRUE	(1)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Reads the longest playing length of the sound from a movie file's header. In: the header reader's record; where to
   put the answer. Out: 1 when read; 0 when the header is not a version this library reads.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME sOUZH.c SFH_AnlyMaxPlyLenAud
Bool SFH_AnlyMaxPlyLenAud(SfhObj* sfh, Sint32* max_ply_len_aud) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *max_ply_len_aud = *(Sint32*)(data + 0x8);
        return TRUE;
    }
    return is_ok;
}
