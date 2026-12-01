// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/cdvd000.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define init_thid my_thid
#define init_thparam my_th_info

#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/libcdvd.h"
#include "dw4/string.h"

typedef struct _CdSearchBuffer {
    sceCdlFILE file;
    char name[256];
    struct _CdSearchBuffer *self;
    int layer;
} CdSearchBuffer;

#define CD_CMD_POWER_OFF 0x80000012

void _sceCd_cbLoop(void *arg);
int PowerOffCB(void);

extern char __ps2_libinfo__[16];
extern int SCE_CD_debug;
extern int cb_thid;
extern int scmd_sema_keep_cmd;
extern int ncmd_sema_keep_cmd;
extern volatile int cb_semid;
extern volatile int Init_seq;
extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern volatile int _sceCd_rcmd_semid;
extern volatile int _sceCd_c_cb_sem;
extern volatile int _sceCd_ee_read_mode;
extern int _ncmd_bind;
extern int _icmd_bind;
extern int _sf_bind;
extern int _scmd_dr_bind;
extern int _scmd_bind;
extern int _it_bind;

extern CdCallback sceCdCbfunc;
extern void *sceCdCb_Gp;
extern CdPowerOffCallback sceCdPoffCbfunc;
extern void *sceCdCbPoff_Gp;
extern void *sceCdPoffCbdata;
extern volatile int sceCdPoffCbfunc_num;
extern int init_thid;
extern struct ThreadParam init_thparam;
extern struct ThreadParam cb_tp;
extern CdSearchBuffer _sf_data;
extern int sfrdata[16];
extern sceSifClientData cdrdsf;
extern sceSifClientData cdit;
extern sceSifClientData cddr;
extern int _i_mode[4];
extern int _dr_mode;

CdCallback sceCdCallback(CdCallback func);

void _sceCd_cd_callback(void *reason);

void _sceCd_cbLoop(void *arg);

int sceCdInitEeCB(int cb_prio, void *stack_addr, int stack_size);

void _sceCd_cd_read_intr(void *param);

void cmd_sem_init(void);

void cdvd_exit(void);

CdPowerOffCallback sceCdPOffCallback(CdPowerOffCallback func, void *data);

void _sceCd_Poff_Intr(void *packet, void *arg);

int PowerOffCB(void);


extern char D_0021FD28[];
extern char D_0021FD48[];
extern char D_0021FD60[];
extern char D_0021FD70[];
extern char D_0021FD80[];
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdLayerSearchFile
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer) {
    int i;
    int spin;
    int ret;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        return 0;
    }
    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(init_thid, &init_thparam);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, CD_SEARCH_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_0021FD28 /* "Libcdvd bind err CdSearchFile\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
    }
    for (i = 0; i < 256 && (_sf_data.name[i] = name[i]) != 0; i++);
    if (i == 256) {
        _sf_data.name[255] = 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD48 /* "ee call cmd search %s\n" */, _sf_data.name);
    }
    _sf_data.layer = layer;
    _sf_data.self = &_sf_data;
    sceSifWriteBackDCache(&_sf_data, sizeof(CdSearchBuffer));
    if (sceSifCallRpc(&cdrdsf, CD_NCMD_SEARCH, 0, &_sf_data, sizeof(CdSearchBuffer), sfrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    memcpy(fp, UNCACHED(&_sf_data), sizeof(sceCdlFILE));
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD60 /* "search name %s\n" */, fp->name);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD70 /* "search size %d\n" */, fp->size);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD80 /* "search loc lbn %d\n" */, fp->lsn);
    }
    ret = UNCACHED_WORD(sfrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

int sceCdSearchFile(sceCdlFILE *fp, const char *name);

int _sceCd_ncmd_prechk(int cmd);

int sceCdNcmdDiskReady(void);

int sceCdSync(int mode);

int sceCdSyncS(int mode);

int _sceCd_scmd_prechk(int cmd);

int _sceCdSC(int cmd, int *result);

int sceCdInit(int init_mode);

int sceCdDiskReady_old(int mode);


/* Tries the newer disk-ready server for 17 binds, then falls back to the old one. */
extern char D_0021FE80[];
extern char D_0021FEA0[];
extern char D_0021FEB8[];
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdDiskReady
int sceCdDiskReady(int mode) {
    int tries;
    int spin;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FEB8 /* "NEW DiskReady Call\n" */);
    }
    cmd_sem_init();
    if (_sceCd_rcmd_semid != PollSema(_sceCd_rcmd_semid)) {
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    tries = 0;
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, CD_DISK_READY_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_0021FE80 /* "Libcdvd bind err CdDiskReady\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            if (tries >= 17) {
                SignalSema(_sceCd_rcmd_semid);
                return sceCdDiskReady_old(mode);
            }
            spin = 0x100000;
            while (spin--);
            tries++;
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_rcmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_rcmd_semid);
        return mode != 8 ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FEA0 /* "DiskReady ended\n" */);
    }
    ret = UNCACHED_WORD(_sceCd_rcmdrdata);
    SignalSema(_sceCd_rcmd_semid);
    return ret;
}

extern volatile int sceCdCbfunc_num;
extern volatile int sceCdCbfunc_number;
extern int _sceCd_ncmdrdata[24];
extern int _sceCd_ncmdsdata[1024];
extern CdReadIntrData _sceCd_rd_intr_data;
extern int _sceCd_Read_cur_pos[4];
extern sceSifClientData _sceCd_cd_ncmd;
extern int _sceCd_scmdrdata[264];
extern int _sceCd_scmdsdata[258];
extern int _sceCd_rcmdrdata[64];
extern sceSifClientData _sceCd_cd_scmd;
