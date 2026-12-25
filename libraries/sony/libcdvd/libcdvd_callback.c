// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > libcdvd_callback.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libcdvd.c.
   The functions below compile to the same bytes as Outbreak's, in both games. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define data_001D5F84 D_0023C484
#include "sdk/libcdvd_3.h"

/* Sets the function to run each time a disc command finishes. With it the game learns that a read is done without
   waiting for it. In: `func`, the function. Out: the function that was set before, or 0 when the drive is busy and
   nothing was changed.
   Name: Sony's, from Monster Hunter's symbol list. No code in the game calls it; it comes with the library.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libcdvd.c sceCdCallback
void *sceCdCallback(void (*func)(int))  {
	void *old;
	int oldi;

	/* Step 1. Refuse while a command is running. */
	if (sceCdSync(1) != 0)
		return 0;
	/* Step 2. Hold back hardware signals for a moment (interruptions off), so none breaks in halfway. Swap in the
	   function and save the value the caller's code needs to find its own data ($gp), for the call later. */
	oldi = DIntr();
	old = sceCdCbfunc;
	sceCdCbfunc = func;
	__asm__ volatile ("sw $28, %0" : "=m" (data_001D5F84));
	if (oldi)
		EIntr();
	return old;
}

void *sceCdPOffCallback(void (*func)(void *), void *addr);

int sceCdSync(int mode);

extern int c_cnt asm("c_cnt.60");
