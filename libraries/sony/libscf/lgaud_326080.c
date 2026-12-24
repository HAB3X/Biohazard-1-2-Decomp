// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326080.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lgaud/lgaud_326080.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


int sceOpen(int *, int);

int sceClose(int);

int sceRead(int, signed char *, int);

extern signed char gRomName;

extern char D_002323A8[];

/* Gives the console's version text, which says which model and region the console is. It is read from the console's
   built-in memory the first time and kept. Out: the text.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326080.c GetRomName
signed char *GetRomName(void)  {
    int temp_v0;

    if (gRomName == 0) {
        temp_v0 = sceOpen(((int*)D_002323A8 /* "rom0:ROMVER" */), 1);
        if (temp_v0 >= 0) {
            sceRead(temp_v0, &gRomName, 0xE);
            sceClose(temp_v0);
        }
    }
    return &gRomName;
}

#pragma mpwc_relax on
#if 0 /* merge_units */

int GetRomName();

#endif /* merge_units */
#define GetRomName() ((int)GetRomName()) /* merge_units */

int IsT10K(void);

#undef GetRomName /* merge_units */

extern void GetOsdConfigParam(void *);

extern int IsT10K(void);

extern unsigned char D_002176D4;

/* Gives the language chosen in the console's own settings. A game can use it to pick its language. Out: the language's
   number. On a developer's test console a fixed value is given.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326080.c sceScfGetLanguage
int sceScfGetLanguage(void)  {
    unsigned int c;
    int r;
    GetOsdConfigParam(&c);
    if (IsT10K()) {
        r = D_002176D4;
    } else {
        /* Older consoles keep one bit (Japanese or English); newer ones keep a five-bit language number. */
        GetOsdConfigParam(&c);
        if (((c >> 13) & 7) == 0) r = (c >> 4) & 1;
        else r = (c >> 16) & 0x1F;
    }
    return r;
}
