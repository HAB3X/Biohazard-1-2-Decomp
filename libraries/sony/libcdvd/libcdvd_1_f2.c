// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libcdvd > libcdvd_1_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define data_001D5FA0 my_th_info
#include "sdk/libcdvd_3.h"

void cmd_sem_init(void);

extern char D_0021FE20[];

extern char D_0021FDF8[];

/* The check every short command (clock, tray, error number) makes before it is sent to the drive. The disc library's
   own short commands call it (sceCdMmode, sceCdGetError, sceCdBreak, sceCdPowerOff); the game reaches it through them.
   A lock is a marker only one job can hold at a time, so two commands never go to the drive at once. In: `cmd`, the
   command's number (kept for debug messages). Out: 1 when the command may go ahead, holding the lock; 0 when another
   job holds the lock or the last command has not finished.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libcdvd.c _sceCd_scmd_prechk
int _sceCd_scmd_prechk(int cmd)  {
	int i;

	/* Step 1. Take the lock for short commands, without waiting. Someone else has it: the drive is busy. */
	cmd_sem_init();
	if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
		if (SCE_CD_debug > 0)
			scePrintf(D_0021FDF8 /* "Scmd fail sema cur_cmd:%d keep_cmd:%d\n" */, cmd, scmd_sema_keep_cmd);
		return 0;
	}
	/* Step 2. Note which command holds the lock, and make sure the last one has really finished. */
	scmd_sema_keep_cmd = cmd;
	ReferThreadStatus(my_thid, &data_001D5FA0);
	if (sceCdSyncS(1)) {
		SignalSema(_sceCd_scmd_semid);
		return 0;
	}
	/* Step 3. First use: connect to the drive's service for short commands, asking again after a short pause until it is
	   up. */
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
