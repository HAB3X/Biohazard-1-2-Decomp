// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/cri_srd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/svm.h"

#include "sf3/cri_xpt.h"
#include "sf3/eekernel.h"
#include "sf3/libcdvd.h"
#include "sf3/sifdev.h"

#include "sf3/string.h"

typedef struct {
    /* 0x00 */ Sint8 unk0;
    /* 0x01 */ Sint8 unk1;
    /* 0x02 */ Sint8 stat;
    /* 0x03 */ Sint8 unk3;
    /* 0x04 */ Sint32 unk4;
    /* 0x08 */ Sint32 unk8;
    /* 0x0C */ Sint32 unkC;
    /* 0x10 */ void* unk10;
    /* 0x14 */ sceCdRMode unk14;
    /* 0x18 */ void* unk18;
    /* 0x1C */ Sint32 unk1C;
    /* 0x20 */ Sint32 unk20;
    /* 0x24 */ Sint32 unk24;
    /* 0x28 */ Sint64 unk28;
    /* 0x30 */ Sint32 fd;
    /* 0x34 */ Sint32 unk34;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

extern SRD_OBJ srd_obj;
extern Char8* volatile srd_build;
extern Sint32 srd_enter_fg;
extern Sint32 srd_dvd_exec_locked;
extern Sint32 srd_hst_exec_locked;
extern Sint32 volatile srd_geterror_locked;
extern Sint32 volatile srd_geterror_call;
extern Sint32 srd_wait_svr_cnt;
extern Sint32 volatile srd_debug_geterror;
extern Sint32 volatile srd_debug_rdbg_cnt;
extern Sint32 volatile srd_debug_rded_cnt;
extern Sint32 volatile srd_create_cnt;
extern Sint32 srd_destroy_cnt;
extern Sint32 volatile srd_history_pre;
extern Sint32 volatile srd_history;
extern Sint32 srd_filesystem64;
extern Sint32 srd_host_lock;

void SRD_SetHistory(Sint32 arg0);
Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void* arg2);
Sint64 SRD_SceLseek(Sint32 fd, Sint64 offset, Sint32 whence);
Sint32 SRD_SceRead(Sint32 fd, void* buf, Sint32 nbyte);

void srd_reset_obj();

SRD SRD_Create();

void SRD_Destroy(SRD srd);

s32 SRD_ReqRdDvd(SRD srd, s32 arg1, s32 arg2, void* arg3, sceCdRMode* arg4);


Sint32 SRD_GetStat(SRD srd);

void srd_wait();



extern char D_00224D48[];
// src: SF3 src/anniversary/cri/libadxe/cri_srd.c srd_wait_hst
void srd_wait_hst(SRD srd) {
    Sint32 sp = 1;
    Sint32 stat;
    Sint32 i;

    i = 0;

    while (1) {
        if (sp != 1) {
            break;
        }

        SRD_SetHistory(0x1100);
        stat = SRD_SceIoctl(srd->fd, 1, &sp);
        SRD_SetHistory(0x1101);

        if (stat < 0) {
            srd->stat = 9;
            srd->unk34 = stat;
            return;
        }

        srd_wait();
        i++;

        if (i > 0x9000) {
            scePrintf(D_00224D48 /* "SRD: srd_wait_hst timeout.\r\n" */);
            break;
        }
    }
}

#if defined(TARGET_PS2)
#else
void SRD_WaitComplete(SRD srd);
#endif


#if defined(TARGET_PS2)
#else
void SRD_Break(SRD srd);
#endif

Sint32 srd_check_dvd_error(SRD srd);

void srd_exec_dvd(SRD srd);

void srd_exec_hst(SRD srd);


void SRD_ExecServer();



#if defined(TARGET_PS2)
#else
void SRD_WaitForExecServer();
#endif












void SRD_SetHistory(Sint32 arg0);






void srd_sw_lock();

void srd_sw_unlock();


Sint64 SRD_SceLseek(Sint32 fd, Sint64 offset, Sint32 whence);

Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void* arg2);

Sint32 SRD_SceOpen(const Char8* filename, Sint32 flag);

Sint32 SRD_SceClose(Sint32 fd);

Sint32 SRD_SceRead(Sint32 fd, void* buf, Sint32 nbyte);
