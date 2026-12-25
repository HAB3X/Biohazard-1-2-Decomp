// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > cd_clock.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/cd_clock.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libcdvd_3.h"

extern char D_00219318[];
extern char D_002192F8[];

/* Reads the date and time from the console's built-in clock, which the disc drive's chip looks after. The game uses it
   to date its saves.
   In: `rtc`, where to put the date and time. Out: 1 when read, 0 when the drive was busy or did not answer.
   Name: Sony's library name, from SOCOM II's decomp. Part of Sony's disc library; called by MemcardInit,
   pack_card_timestamp, poll_cd_clock and others.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/cd_clock.c sceCdReadClock
int sceCdReadClock(sceCdCLOCK *rtc) {
	int ret;

	/* Step 1. Take the lock for the drive's short commands and make sure the drive is free. */
	if (_sceCd_scmd_prechk(15) == 0)
		return 0;
	/* Step 2. Ask the drive's driver for the clock and wait. On failure let go of the lock. */
	if (SCE_CD_debug > 0)
		scePrintf(D_002192F8 /* "Libcdvd call Clock read 1\n" */);
	if (sceSifCallRpc(&_sceCd_cd_scmd, 1, 0, 0, 0, _sceCd_scmdrdata, 16, 0, 0) < 0) {
		SignalSema(_sceCd_scmd_semid);
		return 0;
	}
	/* Step 3. Copy the date and time out of the answer. */
	*rtc = *(sceCdCLOCK *)((u_int)(_sceCd_scmdrdata + 4) | 0x20000000);
	if (SCE_CD_debug > 0)
		scePrintf(D_00219318 /* "Libcdvd call Clock read 2\n" */);
	/* Step 4. Read the driver's success mark, let go of the lock, and return the mark. */
	ret = *(int *)((u_int)_sceCd_scmdrdata | 0x20000000);
	SignalSema(_sceCd_scmd_semid);
	return ret;
}
