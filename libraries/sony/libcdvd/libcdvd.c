// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > libcdvd.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define data_001D5F88 sceCdPoffCbfunc
#define data_001D5F8C sceCdCbPoff_Gp
#define data_001D5F90 sceCdPoffCbdata
#include "sdk/libcdvd_3.h"

void *sceCdCallback(void (*func)(int));

int PowerOffCB(void);

/* Sets the function to run when the player presses the console's power button, so the game can save or close files
   first. The game's power-off code (power_off.c) sets it at start-up and clears it when that job ends. In: `func`, the
   function; `addr`, a value handed to it. Out: the function that was set before.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libcdvd.c sceCdPOffCallback
void *sceCdPOffCallback(void (*func)(void *), void *addr)  {
	void *old;
	int oldi;

	/* Step 1. First use: register the library's own power-button function with the link that carries messages from the
	   second processor. */
	if (_icmd_bind < 0)
		PowerOffCB();
	/* Step 2. Hold back hardware signals for a moment (interruptions off), so none breaks in halfway. Swap in the new
	   function and value, and save the value the caller's code needs to find its own data ($gp), for the call later. */
	oldi = DIntr();
	old = data_001D5F88;
	data_001D5F90 = addr;
	data_001D5F88 = func;
	__asm__ volatile ("sw $28, %0" : "=m" (data_001D5F8C));
	if (oldi)
		EIntr();
	return old;
}

/* Runs when the second processor reports that the power button was pressed. Calls the game's power-button function,
   if one is set and the library has finished starting (Init_seq is 0). It first puts back the value that function's
   code needs to find its own data ($gp), saved by sceCdPOffCallback. In: `data`, the message (not used).
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libcdvd.c _sceCd_Poff_Intr
void _sceCd_Poff_Intr(void *data)  {
	int old_gp;

	/* A function is set and the library is not still starting: swap in the saved $gp, call it, swap ours back. */
	if (data_001D5F88 != 0 && Init_seq == 0) {
		__asm__ volatile ("move %0, $28\n\tlw $28, %1" : "=r" (old_gp) : "m" (data_001D5F8C));
		data_001D5F88(data_001D5F90);
		__asm__ volatile ("move $28, %0" : : "r" (old_gp));
	}
}

int PowerOffCB(void);

extern int c_cnt asm("c_cnt.60");
