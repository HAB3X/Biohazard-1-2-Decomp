// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_0017E268_f2.c */
/* CRI SUD, the user data of a movie: the divided fields mark.
   From a matched decomp.me scratch (decomp.me/scratch/NR0ku).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef int Sint32;
typedef Sint32 Bool;

extern char f2_D_00229DB0[];

int strncmp(const char *a, const char *b, unsigned int n);

/* Says whether a picture's extra data carries the letter "D" at byte 18, the mark for a picture split into two
   fields. (A field is half a picture: every other line. A TV shows the two halves one after the other.) Out: 1 when it
   does; 0 when not, or with no data. SFX_GetTypeDivField calls it when the movie player decides how to convert a
   picture.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME NR0ku.c SUD_AnalyTypeDivField
Bool SUD_AnalyTypeDivField(void* usr_data, Sint32 usr_data_size) {
    if (!usr_data || (usr_data_size < 0)) {
        return 0;
    }
    return strncmp(usr_data + 0x12, f2_D_00229DB0 /* "D" */, 1) == 0;
}
