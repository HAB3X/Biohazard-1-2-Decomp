// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > thread_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/thread.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define iRotateThreadReadyQueue enqueue_deferred_ready_queue_rotation_for_priority_below_128 /* File 2's list name */

typedef unsigned int u_int;

typedef unsigned char u_char;

extern struct topArg {
	int requestOut;
	int requestIn;
	struct {
		u_char mode;		 
		u_char data;
	} request[512];
};

extern int iSignalSema(int);

extern int topId;

extern int topSema;

extern struct topArg topArg;

/* Gives the next waiting job of one priority its turn (a "priority" is a job's rank: which jobs run first). It is for
   use inside an interruption (a short job the hardware starts in the middle of the program), which may not do this
   itself: it leaves a note for a helper job that does it at once afterwards (the helper is set up by InitThread,
   libraries/sony/libkernl). The player notices nothing; jobs of equal rank simply take turns. In: `prio`, 0 to 127.
   Out: `prio`, or -1 for a bad priority or when there is no helper job. No C or asm code in the game calls it.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/thread.c iRotateThreadReadyQueue
int iRotateThreadReadyQueue(int prio)  {
	int i;

	/* Step 1. Check the priority and that the helper job exists. */
	if ((u_int)prio >= 128 || topId == 0)
		return -1;
	/* Step 2. Write the note in the next place in the list of 512; & 0x1FF wraps the place round from 511 to 0. */
	i = topArg.requestIn & 0x1FF;
	topArg.requestIn = i + 1;
	topArg.request[i].mode = 1;
	topArg.request[i].data = prio;
	/* Step 3. Wake the helper job. */
	iSignalSema(topSema);
	return prio;
}
