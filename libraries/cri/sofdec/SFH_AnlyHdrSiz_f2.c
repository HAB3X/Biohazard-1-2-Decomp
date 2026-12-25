// cc: ee-gcc2.96 -O2 -g2
/* FILE 2 ONLY | libraries > cri > sofdec > SFH_AnlyHdrSiz_f2.c */
/* CRI Sofdec movies: the header size in a movie header.
   From a matched decomp.me scratch (decomp.me/scratch/krcqq).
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

/* Reads the header's own size from a movie file's header (the number 128 bytes in; most likely in bytes, not proven
   yet). Runs as a movie starts, when the movie decoder reads the movie file's header (SFHDS_ProcessHdr). In: the header
   reader's record; where to put the answer. Out: 1 when read; 0 when the header is not a version this library reads.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME krcqq.c SFH_AnlyHdrSiz
Bool SFH_AnlyHdrSiz(SfhObj* sfh, Sint32* hdr_size) {
    Bool is_ok;
    /* The values this reads start 128 bytes into the movie file's header (0x80). */
    Sint32* data = sfh->header_data + 0x80;
    is_ok = isEffectiveVer(sfh);
    if (is_ok) {
        *hdr_size = *data;
        return TRUE;
    }
    return is_ok;
}
