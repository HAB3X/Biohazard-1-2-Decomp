// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/m2vlib.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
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


// src: DW4 src/cri/m2vlib.c m2vlib_InitObjTbl
void m2vlib_InitObjTbl(void) {
    int i;
    int n = m2vlib_libwork.nobj;
    M2vObj *hn = m2vlib_libwork.obj;

    for (i = 0; i < n; i++) {
        hn->stat = 1;
        hn++;
    }
}

void m2vlib_InitWork(int nobj, char *work, unsigned int size);

void m2vlib_InitPicAtr(M2vPicAtr *picatr);

void M2V_Finish(void);

M2vObj *M2V_Create(void);


// src: DW4 src/cri/m2vlib.c m2vlib_SearchFreeHn
M2vObj *m2vlib_SearchFreeHn(void) {
    M2vObj *hn = m2vlib_libwork.obj;
    int i;

    for (i = 0; i < m2vlib_libwork.nobj; i++, hn++) {
        if (hn->stat == 1) {
            return hn;
        }
    }
    return 0;
}

typedef struct M2vCondTbl { M2vCondFn fn[16]; } M2vCondTbl;

M2vObj *m2vlib_InitHn(M2vObj *hn);

void M2V_Destroy(M2vObj *hn);

void M2V_MbCbFn(void);

void M2V_SetCond(M2vObj *hn, int no, M2vCondFn fn);


// src: DW4 src/cri/m2vlib.c m2vlib_SetCondAll
void m2vlib_SetCondAll(int no, M2vCondFn fn) {
    M2vObj *hn;
    int n;

    n = m2vlib_libwork.nobj;
    hn = m2vlib_libwork.obj;
    if (n > 0) {
        do {
            if (hn->stat == 2) {
                hn->cond[no] = fn;
            }
            hn++;
        } while (--n != 0);
    }
}

int M2VLIB_CheckHn(M2vObj *hn);
