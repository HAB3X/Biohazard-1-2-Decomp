// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define mpvhook_MbCbFn func_00150058
#include "dw4/cri/m2v_ob.h" /* Outbreak's layout */
#include "dw4/cri/m2v.h"
#include "dw4/string.h"
#include "dw4/cri/mpv.h"

extern char M2VLIB_version_str[];
extern char *volatile m2vlib_version_ptr;
extern unsigned char m2vlib_endian_mark[4];
extern M2vLibWork m2vlib_libwork;
extern M2vObj *m2vlib_m2vobj;

#define M2V_CHK_ENDIAN()                      \
    do {                                      \
        if (m2vlib_endian_mark[0] != 4) {     \
            for (;;) {                        \
                ((void (*)(void))-1)();       \
            }                                 \
        }                                     \
    } while (0)

void m2vlib_SetCondAll(int no, M2vCondFn fn);
M2vObj *m2vlib_SearchFreeHn(void);
M2vObj *m2vlib_InitHn(M2vObj *hn);
void m2vlib_InitPicAtr(M2vPicAtr *picatr);
void m2vlib_InitObjTbl(void);
void m2vlib_InitWork(int nobj, char *work, unsigned int size);

char *M2V_GetVersionStr(void);

int M2V_IsDecodable(char *buf, int size);

void M2V_Init(int nobj, char *work, unsigned int size);

void m2vlib_InitObjTbl(void);

void m2vlib_InitWork(int nobj, char *work, unsigned int size);

void m2vlib_InitPicAtr(M2vPicAtr *picatr);

void M2V_Finish(void);

M2vObj *M2V_Create(void);

M2vObj *m2vlib_SearchFreeHn(void);

typedef struct M2vCondTbl { M2vCondFn fn[16]; } M2vCondTbl;

M2vObj *m2vlib_InitHn(M2vObj *hn);


// src: DW4 src/cri/m2vlib.c M2V_Destroy
void M2V_Destroy(M2vObj *hn) {
    if (M2VLIB_CheckHn(hn) != 0) {
        M2VERR_SetCode(0, 0xFF030201);
        return;
    }
    hn->stat = 1;
}

void M2V_MbCbFn(void);


// src: DW4 src/cri/m2vlib.c M2V_SetCond
void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn) {
    M2vCondFn *cond;

    if (no == 8 && fn == 0) {
        fn = mpvhook_MbCbFn;
    }
    if (hn == 0) {
        m2vlib_SetCondAll(no, fn);
        cond = m2vlib_libwork.cond;
    } else {
        if (M2VLIB_CheckHn(hn) != 0) {
            M2VERR_SetCode(0, 0xFF030202);
            return;
        }
        cond = hn->cond;
    }
    cond[no] = fn;
}

void m2vlib_SetCondAll(int no, M2vCondFn fn);

int M2VLIB_CheckHn(M2vObj *hn);
