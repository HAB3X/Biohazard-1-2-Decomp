// cc: ee-gcc2.96 -O2 -g2
/* FILE 1 ONLY | libraries > cri > sofdec > SFH_AnlyByteRate_f1.c */
/* CRI Sofdec movies: the byte rate in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/EPPaC).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define FALSE	(0)
#define TRUE	(1)

typedef int Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 status;
    void* header_data;
    Sint32 data_size;
    Sint32 sfm_version;
} SfhObj;

/* Reads the movie's data rate in bytes a second from a movie file's header. In: the header reader's record; where to
   put the answer. Out: 1 when read; 0 when the header is not a version this library reads, or the file was made by a
   tool older than version 110.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME EPPaC.c SFH_AnlyByteRate
Bool SFH_AnlyByteRate(SfhObj* sfh, Sint32* byte_rate) {
    Bool is_ok;
    void* data = sfh->header_data + 0xB0;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        if (sfh->sfm_version < 0x6E) {
            return FALSE;
        }
        *byte_rate = *(Sint32*)(data + 0x4);
        return TRUE;
    }
    return is_ok;
}
