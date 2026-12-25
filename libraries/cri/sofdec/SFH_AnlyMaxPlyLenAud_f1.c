// cc: ee-gcc2.96 -O2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyMaxPlyLenAud_f1.c */
/* CRI Sofdec movies: the audio length in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/sOUZH).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define TRUE	(1)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Reads the longest playing length of the movie's sound from a movie file's header, as the header states it (its unit
   is not known yet). Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr).
   In: the header reader's record; where to put the answer. Out: 1 when read; 0 when the header is not a version this
   library reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME sOUZH.c SFH_AnlyMaxPlyLenAud
Bool SFH_AnlyMaxPlyLenAud(SfhObj* sfh, Sint32* max_ply_len_aud) {
    Bool is_ok;
    /* The values this reads start 176 bytes into the movie file's header (0xB0); this value is 8 bytes further on. */
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *max_ply_len_aud = *(Sint32*)(data + 0x8);
        return TRUE;
    }
    return is_ok;
}
