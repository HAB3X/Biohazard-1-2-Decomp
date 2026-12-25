// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libscf > lgaud_326230.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lgaud/lgaud_326230.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern void GetOsdConfigParam(void *);
extern int IsT10K(void);
extern short gConfig; /* the test console's settings (lgaud_326190.c); its first two bytes are the time zone */

/* Gives the time zone chosen in the console's settings, in minutes ahead of Greenwich. Out: the minutes; 540 (Japan,
   nine hours) on an older console with no zone setting. A test console gives the value sceScfSetT10kConfig set.
   Called by sceScfGetLocalTimefromRTC.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetTimeZone
int sceScfGetTimeZone(void) {
    int c;
    int r;
    if (IsT10K()) {
        r = gConfig;
    } else {
        /* The zone is the settings word's top 11 bits (>> 21). A settings version (bits 13-15) of 0 has no zone:
           give 540 (0x21C). */
        GetOsdConfigParam(&c);
        r = c >> 21;
        if (!(((unsigned int)c >> 13) & 7)) r = 0x21C;
    }
    return r;
}

extern int GetOsdConfigParam2(void *, int, int);
/* The byte the newer consoles keep for the clock settings (GetOsdConfigParam2, one byte from place 1). */
typedef struct { unsigned char lo:4; unsigned char b4:1; unsigned char b5:1; unsigned char top:2; } Cfg6280;
extern unsigned char gConfigDateNotation;

/* Gives the date order chosen in the console's settings: year-month-day (0), month-day-year (1) or day-month-year (2).
   Out: the choice's number; 0 on older consoles without the setting.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetDateNotation
int sceScfGetDateNotation(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = gConfigDateNotation;
    } else {
        /* Settings version 0 (bits 13-15 of the settings word) has no date order. Newer consoles keep it in the top
           two bits of the clock byte. */
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->top;
        }
    }
    return r;
}

extern unsigned char gConfigSummerTime;

/* Says whether summer time (daylight saving) is switched on in the console's settings. Out: 1 when on; 0 when off or
   on older consoles without the setting.
   Called by sceScfGetLocalTimefromRTC.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetSummerTime
int sceScfGetSummerTime(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = gConfigSummerTime;
    } else {
        /* Version 0 has no summer time switch; newer consoles keep it in bit 4 of the clock byte. */
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->b4;
        }
    }
    return r;
}

extern unsigned char gConfigTimeNotation;

/* Gives the choice of 24-hour (0) or 12-hour (1) clock from the console's settings. Out: the choice's number; 0 on
   older consoles without the setting.
   No C file in the tree calls it.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/lgaud/lgaud_326230.c sceScfGetTimeNotation
int sceScfGetTimeNotation(void) {
    struct { unsigned int c; unsigned char b[4]; } s;
    int r;
    if (IsT10K()) {
        r = gConfigTimeNotation;
    } else {
        /* Version 0 has no clock choice; newer consoles keep it in bit 5 of the clock byte. */
        GetOsdConfigParam(&s.c);
        if (((s.c >> 13) & 7) == 0) r = 0;
        else {
            GetOsdConfigParam2(s.b, 1, 1);
            r = ((Cfg6280 *)s.b)->b5;
        }
    }
    return r;
}

