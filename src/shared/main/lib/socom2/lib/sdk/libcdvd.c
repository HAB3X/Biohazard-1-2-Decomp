// cc: ee-gcc2.9-991111 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define data_001D5F88 sceCdPoffCbfunc
#define data_001D5F8C sceCdCbPoff_Gp
#define data_001D5F90 sceCdPoffCbdata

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

// src: SOCOM2 src/lib/sdk/libcdvd.c sceCdPOffCallback
void *sceCdPOffCallback(void (*func)(void *), void *addr) {
	void *old;
	int oldi;

	if (_icmd_bind < 0)
		PowerOffCB();
	oldi = DIntr();
	old = data_001D5F88;
	data_001D5F90 = addr;
	data_001D5F88 = func;
	__asm__ volatile ("sw $28, %0" : "=m" (data_001D5F8C));
	if (oldi)
		EIntr();
	return old;
}

// src: SOCOM2 src/lib/sdk/libcdvd.c _sceCd_Poff_Intr
void _sceCd_Poff_Intr(void *data) {
	int old_gp;

	if (data_001D5F88 != 0 && Init_seq == 0) {
		__asm__ volatile ("move %0, $28\n\tlw $28, %1" : "=r" (old_gp) : "m" (data_001D5F8C));
		data_001D5F88(data_001D5F90);
		__asm__ volatile ("move $28, %0" : : "r" (old_gp));
	}
}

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

int _sceCd_ncmd_prechk(int cmd);

int sceCdNcmdDiskReady(void);

int sceCdSync(int mode);

int sceCdSyncS(int mode);

int _sceCd_scmd_prechk(int cmd);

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
