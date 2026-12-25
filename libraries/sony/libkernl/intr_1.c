// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_1.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/intr.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int _DisableIntc(int ch);

extern void DIntr(void);

extern void EIntr(void);

/* Switches off one kind of interruption (the hardware stopping the processor's work to run a handler), for example
   the one the TV picture's timing sends. In: `ch`, the kind. Out: the console's answer. sceGsResetGraph, the
   stopwatch service's EndTimer, the USB keyboard's sceUsbKbEnd and the network settings' reboot code call it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/intr.c DisableIntc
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
