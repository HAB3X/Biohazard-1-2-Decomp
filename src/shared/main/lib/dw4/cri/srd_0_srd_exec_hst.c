// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/srd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define SVM_LockDev SVM_LockRsc
#define SVM_UnlockDev SVM_UnlockRsc
#include "dw4/string.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/libcdvd.h"
#include "dw4/sony/sifdev.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/cri_srd.h"

extern struct SrdObj {
    signed char used;         
    signed char devtype;      
    signed char stat;         
    signed char mode;         
    int abort_request;        
    int lsn;                  
    int sectors;              
    void *buf;                
    sceCdRMode rmode;         
    void *host_buf;           
    int pad1c;
    long long host_size;      
    long long host_sector;    
    int fd;                   
    int error;                
};

extern volatile int srd_debug_rdbg_cnt;

extern volatile int srd_debug_rded_cnt;

void srd_wait_hst(SrdObj *srd);

/* The same step for a read from the host. */
// src: DW4 src/cri/srd.c srd_exec_hst
void srd_exec_hst(SrdObj *srd)
{
    long ret;
    int busy;

    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case 2:
            srd_wait_hst(srd);
            srd->stat = 0;
            srd_debug_rded_cnt++;
            /* fall through */
        case 1:
        case 3:
        case 9:
            srd->stat = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        srd->abort_request = 0;
    }
    if (srd->stat == 1) {
        SRD_SetHistory(0x2000);
        ret = SRD_SceLseek(srd->fd, srd->host_sector << 11, 0);
        SRD_SetHistory(0x2001);
        if (ret < 0) {
            srd->stat = 9;
            srd->error = (int) ret;
        }
        SRD_SetHistory(0x2100);
        ret = SRD_SceRead(srd->fd, srd->host_buf, srd->host_size);
        SRD_SetHistory(0x2101);
        if (ret >= 0) {
            srd->stat = 2;
            srd_debug_rdbg_cnt++;
        } else {
            srd->stat = 9;
            srd->error = (int) ret;
        }
    }
    if (srd->stat == 2) {
        SRD_SetHistory(0x2200);
        if (SRD_SceIoctl(srd->fd, 1, &busy) < 0) {
            SRD_SetHistory(0x2201);
            srd->stat = 9;
            srd->error = -1;
        } else {
            SRD_SetHistory(0x2202);
            if (busy == 0) {
                srd->stat = 3;
                srd_debug_rded_cnt++;
            }
        }
    }
}
