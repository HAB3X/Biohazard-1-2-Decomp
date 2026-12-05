// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxf_log adxf_cmd_hstry
#define adxf_log_cnt adxf_cmd_ncall
#define adxf_log_pos adxf_hstry_no
#include "dw4/string.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/sj.h"

typedef struct AdxfLogEntry {
    signed char id;
    signed char kind;
    unsigned short count;
    int prm0;
    int prm1;
    int prm2;
} AdxfLogEntry;

extern AdxfLogEntry adxf_log[16];

extern unsigned short adxf_log_cnt[16];

extern int adxf_log_pos;

/* matching construct: sweep of all 120 orders of the entry stores */
// src: DW4 src/cri/adxf.c adxf_SetCmdHstry
void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2)  {
    AdxfLogEntry *e;
    adxf_log_pos = adxf_log_pos % 16;
    e = &adxf_log[adxf_log_pos];
    if (kind == 0) {
        adxf_log_cnt[id]++;
    }
    e->prm2 = prm2;
    e->prm0 = prm0;
    e->prm1 = prm1;
    e->id = id;
    e->kind = kind;
    adxf_log_pos++;
    e->count = adxf_log_cnt[id];
}
