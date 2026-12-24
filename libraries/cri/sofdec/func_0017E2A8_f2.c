// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_0017E2A8_f2.c */
/* CRI SUD, the user data of a movie: the CCS mark.
   From a matched decomp.me scratch (decomp.me/scratch/YjAyx).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define FALSE	(0)

typedef int Sint32;
typedef Sint32 Bool;

extern char D_00229DC8[];

int strncmp(const char *a, const char *b, unsigned int n);

/* Says whether a picture's extra data carries the letter "C" at byte 19. Out: 1 when it does; 0 when not, or with no
   data.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME YjAyx.c SUD_AnalyTypeCcs
Bool SUD_AnalyTypeCcs(void* usr_data, Sint32 usr_data_size) {
    if (!usr_data || (usr_data_size < 0)) {
        return FALSE;
    }
    return strncmp(usr_data + 0x13, D_00229DC8 /* "C" */, 1) == 0;
}
