// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > fileio_1.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/fileio.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/stdarg_4.h"

typedef unsigned int u_int;

extern int SignalSema(int);

extern int WaitSema(int);

extern int DIntr(void);

extern int EIntr(void);

typedef struct _sif_rpc_data {
	void *paddr;
	u_int pid;
	int tid;
	u_int mode;
} sceSifRpcData;

typedef void (*sceSifEndFunc)(void *);

typedef struct _sif_client_data {
	struct _sif_rpc_data rpcd;
	u_int command;
	void *buff;
	void *cbuff;
	sceSifEndFunc func;
	void *para;
	struct _sif_serve_data *serve;
} sceSifClientData;

extern int sceSifCallRpc(sceSifClientData *, u_int, u_int, void *, int, void *, int,
			 sceSifEndFunc, void *);

#define	UNCACHED(p)	((u_int)(p) | 0x20000000)

extern struct _sceFsIob {
	int i_fd;		 
	int i_flag;		 
	int pad[2];
};

extern void *memcpy(void *, const void *, unsigned int);

extern int _fs_init;

extern int _fs_iob_semid;

extern int _rcv_data_rpc[];

extern struct _sceFsIob _iob[32];

extern sceSifClientData _cd;

extern char _fsversion[4];

extern struct _sceFsPoff {
	void (*func)(void *);
	void *addr;
};

extern struct _sceFsPoff _sif_FsPoff_Data;

extern int _sif_FsRcv_Data[16];

extern char _rcv_data_cmd[];

extern int _fs_rcv_bufdbl;

extern void _sceFs_Rcv_Intr(void *, void *);

extern int sceSifAddCmdHandler(u_int, void (*)(void *, void *), void *);

extern int sceSifInitRpc(u_int);

extern int sceSifBindRpc(sceSifClientData *, u_int, u_int);

int sceFsInit(void);

void _sceFsIobSemaMK(void);

void _sceFs_Rcv_Intr(void *pkt, void *arg);

void *scePowerOffHandler(void (*func)(void *), void *addr);

void _sceFs_Poff_Intr(void *pkt, void *arg);

/* Starts the file library, which lets the game open, read and write files through the second processor. Runs once, the
   first time any file function is used.
   Out: 0 when ready. -1 when the file service could not be reached. -65,537 (-0x10001) when its first request
   failed.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/fileio.c sceFsInit
int sceFsInit(void)  {
	extern void *rcv_adr[2] __asm__("D_0023EF00");  /* the game's static */
	struct _sceFsPoff *p = &_sif_FsPoff_Data;
	struct _sceFsIob *io;
	int oldei, i, mode;

	/* Step 1. Start the request link, and clear the power-button function. */
	sceSifInitRpc(0);
	p->func = 0;
	p->addr = 0;
	/* Step 2. Register the two message functions: a file answer arrived, and the power button was pressed. */
	oldei = DIntr();
	sceSifAddCmdHandler(0x80000011, _sceFs_Rcv_Intr, _sif_FsRcv_Data);
	sceSifAddCmdHandler(0x80000013, _sceFs_Poff_Intr, p);
	if (oldei)
		EIntr();
	/* Step 3. Connect to the file service. If it is not up yet, wait a moment and ask again. */
	while (1) {
		if (sceSifBindRpc(&_cd, 0x80000001, 0) < 0)
			return -1;
		if (_cd.serve != 0)
			break;
		i = 0x100000;
		while (i--)
			;
	}
	/* Step 4. Mark all 32 open-file records as free. */
	_sceFsIobSemaMK();
	WaitSema(_fs_iob_semid);
	for (io = _iob; io < &_iob[32]; io++)
		io->i_flag = 0;
	SignalSema(_fs_iob_semid);
	/* Step 5. Tell the service where its answers should arrive, and read back its version and kind. */
	rcv_adr[0] = _rcv_data_cmd;
	rcv_adr[1] = _rcv_data_cmd + 1088;
	if (sceSifCallRpc(&_cd, 255, 0, rcv_adr, 8, _rcv_data_rpc, 8, 0, 0) < 0)
		return -0x10001;
	memcpy(_fsversion, (void *)UNCACHED(_rcv_data_rpc), 4);
	memcpy(&mode, (void *)UNCACHED(&_rcv_data_rpc[1]), 4);
	/* Step 6. Kind 2 is the newer driver, which uses two answer areas. The library is now started. */
	_fs_rcv_bufdbl = mode == 2;
	_fs_init = 1;
	return 0;
}
