// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sud.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#ifdef VERSION_F2   /* File 2's names for these */
#define D_002231B0 f2_D_00229DB0
#endif
#include "cri/stdio_2.h"
#include "cri/stdlib_2.h"
#include "cri/string_2.h"
#include "cri/uty.h"
#include "cri/sud.h"
#include "cri/cricfg.h"

typedef struct SudStats {
    long long sum;
    long long min;
    long long max;
    int count;
} SudStats;

extern int sud_init_cnt;

extern long long utytmr_unit;

extern char *volatile sud_version_ptr;

char *sud_GetVersionStr(void);

void utytmr_SetUnit(long long rate);

/* Starts the movie library's user-data part: notes its version text. Only the first call does anything.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the picture converter starts (SFXSUD_Init).
   Games: Both games; File 2 also has its own copy in SUD_Init_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_Init
void SUD_Init(void)  {
    if (sud_init_cnt <= 0) {
        sud_version_ptr = sud_GetVersionStr();
        sud_init_cnt++;
    }
}

extern char sud_ver_str[];

/* Gives the version text of the part that reads pictures' extra data.
   Name: CRI's, from Monster Hunter's symbol list. SUD_Init calls it once, when the picture converter starts.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c sud_GetVersionStr
char *sud_GetVersionStr(void)  {
    return sud_ver_str /* "\nCRI SUD/PS2EE Ver.0.05 Build:Oct  6 2004 11:36:33\n" */;
}

/* Counts one user of the extra-data part out.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the picture converter shuts down (SFXSUD_Finish).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_Finish
void SUD_Finish(void)  {
    if (sud_init_cnt > 0) {
        sud_init_cnt--;
    }
}

extern char D_002231B0[];

/* Says whether a picture's extra data carries the letter "D" at byte 18, the mark for a picture split into two fields
   (half-images: one of the odd lines, one of the even lines). Out: 1 when it does; 0 when not, or with no data.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. The picture converter asks it for each picture while a
   movie plays (SFX_GetTypeDivField).
   Games: Both games; File 2 also has a second copy of it at another place in its program.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_AnalyTypeDivField
int SUD_AnalyTypeDivField(char *header, int size)  {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + 18, D_002231B0 /* "D" */, 1) == 0;
}

extern char D_002231C8[];

/* Says whether a picture's extra data carries the letter "C" at byte 19, the mark that asks for colour correction (CRI
   calls it CCS; what the correction changes is not known yet). Out: 1 when it does; 0 when not, or with no
   data.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. The picture converter asks it for each picture while a
   movie plays (SFX_GetTypeCcs).
   Games: Both games; File 2 also has a second copy of it at another place in its program.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_AnalyTypeCcs
int SUD_AnalyTypeCcs(char *header, int size)  {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + 19, D_002231C8 /* "C" */, 1) == 0;
}

extern char D_002231E0[];
extern char D_002231F0[];

/* The two version bytes at offset 16 of a SUD header. */
typedef struct SudVersion {
    char c[2];
} SudVersion;

/* Says whether a picture's extra data marks it as two woven half-images (a letter at byte 20). Extra data of one
   particular older version never counts as marked. Out: 1 when marked; 0 when not, or with no data.
   Name: CRI's, from Monster Hunter's symbol list. The picture converter asks it for each picture while a movie plays
   (SFX_GetTypeInterlace).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_AnalyTypeInterlace
int SUD_AnalyTypeInterlace(char *header, int size) {
    SudVersion ver;

    if (header == 0 || size < 0) {
        return 0;
    }
    ver = *(SudVersion *)(header + 16);
    if (strncmp(ver.c, D_002231F0, 2) == 0) {
        return 0;
    }
    return strncmp(header + 20, D_002231E0, 1) == 0;
}

int sud_GetSudDatSize(char *header);

extern char D_00223180[];

extern char D_002231F8[];

/* Finds this library's block inside a picture's extra data, by its opening tag "<SUDPS_>". Out, through `found` and
   `value`: where the block is and its size; nothing and 0 when it is not there. When the tag appears more than once,
   the last one counts.
   Name: CRI's, from Monster Hunter's symbol list. The movie player calls it for each picture it hands to the game
   (mwPlyGetCurFrm, mwsffrm_SavePicUsrDat).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_SearchSudDat
void SUD_SearchSudDat(char *text, int length, char **found, int *value)  {
    int i;
    *value = 0;
    *found = 0;
    if (text == 0 || length <= 0) {
        return;
    }
    for (i = 0; i < length; i++, text++) {
        if (memcmp(text, D_002231F8 /* "<" */, 1) == 0 && memcmp(text, D_00223180 /* "<SUDPS_>" */, 8) == 0) {
            *found = text;
            *value = sud_GetSudDatSize(text);
        }
    }
}

int sud_GetSudDatSize(char *header);

/* Gives how many ticks of the library's timer make one second.
   Name: CRI's, from Monster Hunter's symbol list. The movie's sound timing test asks it (sfadxt_GetTimeTst).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c UTY_GetTmrUnit
long long UTY_GetTmrUnit(void)  {
    return utytmr_unit;
}

/* Sets how many ticks of the library's timer make one second.
   Name: from Digimon World 4's decomp. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c utytmr_SetUnit
void utytmr_SetUnit(long long rate)  {
    utytmr_unit = rate;
}

/* Clears one timing statistic.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c UTY_InitTsum
void UTY_InitTsum(SudStats *stats)  {
    stats->sum = 0;
    stats->min = 0x7FFFFFFFFFFFFFFFLL;
    stats->max = 0;
    stats->count = 0;
}

/* Adds one measured time to a statistic: the sum, the shortest, the longest and the count.
   Name: CRI's, from Monster Hunter's symbol list. Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c UTY_AddTsum
void UTY_AddTsum(SudStats *stats, long long value)  {
    stats->sum += value;
    stats->min = value < stats->min ? value : stats->min;
    stats->max = stats->max < value ? value : stats->max;
    stats->count++;
}

typedef struct SudFlagChars {
    char *s[2];
} SudFlagChars;

extern SudFlagChars D_002231B8;     /* {"A", "D"} */
extern SudFlagChars D_002231D0;     /* {"N", "C"} */
extern SudFlagChars D_002231E8;     /* {"P", "I"} */

/* Writes three one-letter marks into a picture's extra-data block, chosen by three flags (for example "P" or "I" for
   whole images or woven halves).
   Name: CRI's, from Monster Hunter's symbol list. SUD_MakePicUsrDat calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sud.c SUD_SetFmtTypeToBuf
void SUD_SetFmtTypeToBuf(char *dst, int *flags) {
    SudFlagChars a = D_002231B8;
    SudFlagChars b = D_002231D0;
    SudFlagChars c = D_002231E8;

    strncpy(dst + 2, a.s[flags[0]], 1);
    strncpy(dst + 3, b.s[flags[1]], 1);
    strncpy(dst + 4, c.s[flags[2]], 1);
}
