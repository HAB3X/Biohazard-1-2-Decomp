// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define data_001D5FA0 my_th_info
#define scmd_sema_keep_cmd D_001EDF18

#include "socom2/lib/sdk/libcdvd.h"

void CB_DelayTh(int id, u_short time, void *arg);

void sceCdDelayThread(u_short usec);

void *sceCdCallback(void (*func)(int));

void _sceCd_cd_callback(int *data);

void _Cdvd_cbLoop(void);

int sceCdInitEeCB(int prio, void *stack, int stacksize);

extern struct cd_read_intr {
	int size1;
	int size2;
	char *dest1;
	char *dest2;
	char buf1[64];
	char buf2[64];
};

void _sceCd_cd_read_intr(void *data);

void cmd_sem_init(void);

void cdvd_exit(void);

int PowerOffCB(void);

void *sceCdPOffCallback(void (*func)(void *), void *addr);

void _sceCd_Poff_Intr(void *data);

int PowerOffCB(void);

typedef struct {
	u_int lsn;
	u_int size;
	char name[16];
	u_char date[8];
	u_int flag;
} sceCdlFILE;

typedef struct {
	sceCdlFILE file;
	char name[256];
	void *dest;
	int layer;
} SearchFilePkt;

extern void *memcpy(void *, const void *, unsigned int);
extern int _sf_bind;
extern SearchFilePkt _sf_data;
extern int sfrdata[];
extern sceSifClientData cdrdsf;

int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);

int sceCdSearchFile(sceCdlFILE *fp, const char *name);

extern char D_0021FDC0[];
extern char D_00219198[];
// src: SOCOM2 src/lib/sdk/libcdvd.c _sceCd_ncmd_prechk
/* _sceCd_ncmd_prechk: built from another file */

int sceCdNcmdDiskReady(void);

int sceCdSync(int mode);

int sceCdSyncS(int mode);

extern char D_0021FE20[];
extern char D_0021FDF8[];
// src: SOCOM2 src/lib/sdk/libcdvd.c _sceCd_scmd_prechk
int _sceCd_scmd_prechk(int cmd) {
	int i;

	cmd_sem_init();
	if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
		if (SCE_CD_debug > 0)
			scePrintf(D_0021FDF8 /* "Scmd fail sema cur_cmd:%d keep_cmd:%d\n" */, cmd, scmd_sema_keep_cmd);
		return 0;
	}
	scmd_sema_keep_cmd = cmd;
	ReferThreadStatus(my_thid, &data_001D5FA0);
	if (sceCdSyncS(1)) {
		SignalSema(_sceCd_scmd_semid);
		return 0;
	}
	sceSifInitRpc(0);
	if (_scmd_bind >= 0)
		return 1;
	while (1) {
		if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
			if (SCE_CD_debug > 0)
				scePrintf(D_0021FE20 /* "Libcdvd bind err S cmd\n" */);
			i = 0x100000;
			while (i--)
				;
			continue;
		}
		if (_sceCd_cd_scmd.serve != 0)
			break;
		i = 0x100000;
		while (i--)
			;
	}
	_scmd_bind = 0;
	return 1;
}

int func_0018E9E8(int id, u_int *out);

extern int _sf_bind;
extern int _it_bind;
extern int _scmd_dr_bind;
extern int _sceCd_ee_read_mode;
extern int c_cnt asm("c_cnt.60");
extern sceSifClientData cdit;
extern sceSifClientData cddr;
extern int _i_mode;
extern int _dr_mode;
extern char data_001CC2C0[];

int sceCdInit(int mode);

int sceCdDiskReady(int mode);

int func_0018EF70(int mode);
