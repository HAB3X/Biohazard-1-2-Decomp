// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/stdio.h"
#include "dw4/stdlib.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sud.h"
#include "dw4/cri/cricfg.h"

typedef struct SudChars2 {
    char c[2];
} SudChars2;

typedef struct SudChars3 {
    char c[3];
} SudChars3;

typedef struct SudFlagChars {
    char *s[2];
} SudFlagChars;

typedef struct SudClock {
    long long base;
    unsigned short last;
} SudClock;

typedef struct SudStats {
    long long sum;
    long long min;
    long long max;
    int count;
} SudStats;

extern int sud_init_cnt;
extern long long utytmr_unit;
extern volatile int utytmr_init_cnt;
extern int utytmr_ch;
extern int utytmr_save_mode;

extern char *volatile sud_version_ptr;
extern volatile SudClock utytmr_main;
extern volatile SudClock utytmr_sub;
extern volatile SudClock *volatile utytmr_ptr;
extern volatile int utytmr_lock;

char *sud_GetVersionStr(void);
void utytmr_SetUnit(long long rate);


// src: DW4 src/cri/sud.c SUD_Init
void SUD_Init(void) {
    if (sud_init_cnt <= 0) {
        sud_version_ptr = sud_GetVersionStr();
        sud_init_cnt++;
    }
}


extern char sud_ver_str[];
// src: DW4 src/cri/sud.c sud_GetVersionStr
char *sud_GetVersionStr(void) {
    return sud_ver_str /* "\nCRI SUD/PS2EE Ver.0.05 Build:Oct  6 2004 11:36:33\n" */;
}


// src: DW4 src/cri/sud.c SUD_Finish
void SUD_Finish(void) {
    if (sud_init_cnt > 0) {
        sud_init_cnt--;
    }
}

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

void SUD_MakePicUsrDat(char *out, int unused, int *flags);

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

unsigned int SUD_AnalyVersion(char *header, int size);


extern char D_002231B0[];
// src: DW4 src/cri/sud.c SUD_AnalyTypeDivField
int SUD_AnalyTypeDivField(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + 18, D_002231B0 /* "D" */, 1) == 0;
}


extern char D_002231C8[];
// src: DW4 src/cri/sud.c SUD_AnalyTypeCcs
int SUD_AnalyTypeCcs(char *header, int size) {
    if (header == 0 || size < 0) {
        return 0;
    }
    return strncmp(header + 19, D_002231C8 /* "C" */, 1) == 0;
}

int SUD_AnalyTypeIntl(char *header, int size);

int SUD_AnalyExtScan(char *header, int size);

int SUD_AnalyExtFlag(char *header, int size);

int sud_AnalyHex3(char *header, int size, int offset);

int SUD_AnalyExtVal0(char *header, int size);

int SUD_AnalyExtVal1(char *header, int size);

int SUD_AnalyExtVal2(char *header, int size);

int SUD_AnalyExtVal3(char *header, int size);

unsigned long sud_StrToUl(char *text, char **end, int radix);

int sud_AnalyHex3(char *header, int size, int offset);

unsigned long sud_StrToUl(char *text, char **end, int radix);

int sud_GetSudDatSize(char *header);


extern char D_00223180[];
extern char D_002231F8[];
// src: DW4 src/cri/sud.c SUD_SearchSudDat
void SUD_SearchSudDat(char *text, int length, char **found, int *value) {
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

extern volatile unsigned int *const utytmr_t_mode[];
extern volatile unsigned int *const utytmr_t_count[];

void UTY_InitTmr(int channel);

void UTY_FinishTmr(void);

long long UTY_GetTmr(void);

int UTY_IsTmrVoid(void);

void UTY_SetTmrUnit(long long rate);


// src: DW4 src/cri/sud.c UTY_GetTmrUnit
long long UTY_GetTmrUnit(void) {
    return utytmr_unit;
}

long long UTY_TmrToUsec(long long ticks);

long long UTY_TmrToMsec(long long ticks);

long long UTY_TmrToSec(long long ticks);

float UTY_TmrToUsecF(long long ticks);

float UTY_TmrToMsecF(long long ticks);

float UTY_TmrToSecF(long long ticks);


// src: DW4 src/cri/sud.c utytmr_SetUnit
void utytmr_SetUnit(long long rate) {
    utytmr_unit = rate;
}


// src: DW4 src/cri/sud.c UTY_InitTsum
void UTY_InitTsum(SudStats *stats) {
    stats->sum = 0;
    stats->min = 0x7FFFFFFFFFFFFFFFLL;
    stats->max = 0;
    stats->count = 0;
}


// src: DW4 src/cri/sud.c UTY_AddTsum
void UTY_AddTsum(SudStats *stats, long long value) {
    stats->sum += value;
    stats->min = value < stats->min ? value : stats->min;
    stats->max = stats->max < value ? value : stats->max;
    stats->count++;
}
