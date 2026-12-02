// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sud.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define __divdi3 func_0010F858
#define utytmr_unit D_00211F00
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

void SUD_Init(void);

char *sud_GetVersionStr(void);

void SUD_Finish(void);

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

void SUD_MakePicUsrDat(char *out, int unused, int *flags);

void SUD_SetFmtTypeToBuf(char *dst, int *flags);

unsigned int SUD_AnalyVersion(char *header, int size);

int SUD_AnalyTypeDivField(char *header, int size);

int SUD_AnalyTypeCcs(char *header, int size);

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

void SUD_SearchSudDat(char *text, int length, char **found, int *value);


// src: DW4 src/cri/sud.c sud_GetSudDatSize
int sud_GetSudDatSize(char *header) {
    return header ? 0x15 : 0; /* Outbreak's SUD data size */
}

extern volatile unsigned int *const utytmr_t_mode[];
extern volatile unsigned int *const utytmr_t_count[];

void UTY_InitTmr(int channel);

void UTY_FinishTmr(void);

long long UTY_GetTmr(void);

int UTY_IsTmrVoid(void);

void UTY_SetTmrUnit(long long rate);

long long UTY_GetTmrUnit(void);

long long UTY_TmrToUsec(long long ticks);

long long UTY_TmrToMsec(long long ticks);


// src: DW4 src/cri/sud.c UTY_TmrToSec
long long UTY_TmrToSec(long long ticks) {
    return ticks / utytmr_unit;
}

float UTY_TmrToUsecF(long long ticks);

float UTY_TmrToMsecF(long long ticks);

float UTY_TmrToSecF(long long ticks);

void utytmr_SetUnit(long long rate);

void UTY_InitTsum(SudStats *stats);

void UTY_AddTsum(SudStats *stats, long long value);
