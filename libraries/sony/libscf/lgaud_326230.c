// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326230.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lgaud/lgaud_326230.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_004914A0 gConfig

extern void GetOsdConfigParam(void *);
extern int IsT10K(void);
extern short D_004914A0;

/* Gives the time zone chosen in the console's settings, in minutes ahead of Greenwich. Out: the minutes; 540 (Japan,
   nine hours) on an older console with no zone setting.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetTimeZone
int sceScfGetTimeZone(void) {
    int c;
    int r;
    if (IsT10K()) {
        r = D_004914A0;
    } else {
        GetOsdConfigParam(&c);
        r = c >> 21; if (!(((unsigned int)c >> 13) & 7)) r = 0x21C;
    }
    return r;
}

extern int GetOsdConfigParam2(void *, int, int);
typedef struct { unsigned char lo:4; unsigned char b4:1; unsigned char b5:1; unsigned char top:2; } Cfg6280;
extern unsigned char D_002176D3;

/* Gives the date order chosen in the console's settings: year-month-day, month-day-year or day-month-year. Out: the
   choice's number; 0 on older consoles without the setting.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetDateNotation
int sceScfGetDateNotation(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = D_002176D3;
    } else {
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->top;
        }
    }
    return r;
}

extern unsigned char D_002176D6;

/* Says whether summer time (daylight saving) is switched on in the console's settings. Out: 1 when on; 0 when off or
   on older consoles without the setting.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetSummerTime
int sceScfGetSummerTime(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = D_002176D6;
    } else {
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->b4;
        }
    }
    return r;
}

extern unsigned char D_002176D7;

/* Gives the choice of 24-hour or 12-hour clock from the console's settings. Out: the choice's number; 0 on older
   consoles without the setting.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetTimeNotation
int sceScfGetTimeNotation(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = D_002176D7;
    } else {
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->b5;
        }
    }
    return r;
}

