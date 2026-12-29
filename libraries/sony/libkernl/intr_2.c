// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/intr.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's.
   Everything else of the file is a declaration here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md. */

/* The console's own form this copy calls (a system call). */

extern int _EnableDmac(int ch);

extern void DIntr(void);

extern void EIntr(void);

/* Switches on the "copy finished" signal of one of the console's fast memory copiers (DMA channels), from ordinary
   code. That signal is an interruption: the hardware stopping the processor's work to run a handler. In: `ch`, the
   channel. Out: the console's answer. sceSifInitCmd (the link to the second processor), the game's copy queue
   (flPS2DmaInitControl) and the movie picture converter (csc.c) call it.
   Name: Sony's EnableDmac, from Monster Hunter's symbol list. */
// src: SOCOM2 src/lib/sdk/intr.c DisableIntc (the donor's function of the same shape)
int EnableDmac(int ch)  {
	int eie, ret;

	/* Hold off all interruptions while the switch is changed, if they were on, and allow them again afterwards.
	   The processor instruction mfc0 reads its status word (register 12); bit 0x10000 (EIE) is on while
	   interruptions are allowed. */
	asm volatile ("mfc0 %0, $12" : "=r" (eie));
	eie &= 0x10000;
	if (eie)
		DIntr();
	ret = _EnableDmac(ch);
	asm volatile ("sync"); /* wait until the change has reached the hardware */
	if (eie)
		EIntr();
	return ret;
}
