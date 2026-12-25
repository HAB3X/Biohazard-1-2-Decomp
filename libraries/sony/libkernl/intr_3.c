// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_3.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* The console's own form this copy calls (a system call). */
#define _DisableIntc _EnableIntc

extern int _DisableIntc(int ch);

extern int _EnableIntc(int ch);

extern void DIntr(void);

extern void EIntr(void);

// src: SOCOM2 src/lib/sdk/intr.c DisableIntc (the donor's copy of the same code)
int DisableIntc(int ch) __asm__("EnableIntc");

/* Switches on one kind of interruption (the hardware stopping the processor's work to run a handler), from ordinary
   code. In: `ch`, the kind. Out: the console's answer. The stopwatch service's InitTimer, sceGsSyncVCallback (the
   TV picture's timing), the USB keyboard's sceUsbKbInit and the game's copy queue (send_entry) call it.
   Its C name is the donor's DisableIntc; the __asm__ line above links it as Sony's EnableIntc, its real job.
   Name: Sony's EnableIntc, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
int DisableIntc(int ch)  {
	int eie, ret;

	/* Hold off all interruptions while the switch is changed, if they were on, and allow them again afterwards.
	   The processor instruction mfc0 reads its status word (register 12); bit 0x10000 (EIE) is on while
	   interruptions are allowed. */
	asm volatile ("mfc0 %0, $12" : "=r" (eie));
	eie &= 0x10000;
	if (eie)
		DIntr();
	ret = _DisableIntc(ch);
	asm volatile ("sync"); /* wait until the change has reached the hardware */
	if (eie)
		EIntr();
	return ret;
}

int EnableIntc(int ch);
