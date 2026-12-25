// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* The console's own form this copy calls (a system call). */
#define _DisableIntc _DisableDmac

extern int _DisableIntc(int ch);

extern int _DisableDmac(int ch);

extern void DIntr(void);

extern void EIntr(void);

// src: SOCOM2 src/lib/sdk/intr.c DisableIntc (the donor's copy of the same code)
int DisableIntc(int ch) __asm__("DisableDmac");

/* Switches off the "copy finished" signal of one of the console's fast memory copiers (DMA channels), from ordinary
   code. That signal is an interruption: the hardware stopping the processor's work to run a handler. In: `ch`, the
   channel. Out: the console's answer. The movie picture converter (csc.c), sceSifExitCmd and the reboot code of the
   network settings (yn_scecom_reboot) call it.
   Its C name is the donor's DisableIntc; the __asm__ line above links it as Sony's DisableDmac, its real job. The src
   line above it names SOCOM II's DisableIntc, whose code has the same shape.
   Name: Sony's DisableDmac, from Monster Hunter's symbol list.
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

int DisableDmac(int ch);
