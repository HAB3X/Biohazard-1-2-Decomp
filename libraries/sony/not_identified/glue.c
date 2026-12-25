// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > glue.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/glue.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int *__errno(void);

extern void *EndOfHeap(void);

/* Grows the pool the game's standard functions (the C library: text, files, memory) hand out memory from, the
   "heap", by a number of bytes. They call it when the pool runs out, for example when the game asks for memory with
   malloc. In: `incr`, how many bytes. Out: where the new part starts, or -1 when it would run past the memory
   set aside for the pool.
   Called by malloc_extend_top (when malloc runs out) and _sbrk_r.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/glue.c sbrk
void *sbrk(int incr)  {
	extern char *heap_ptr __asm__("D_001EC2B4");  /* the pool's current end; it starts at _end, the end of the
	                                                 program's own memory */
	char *prev, *end;
	int eie, sr;

	/* Step 1. Interruptions (hardware signals that break into the program's work) off, if they were on, so two
	   callers cannot move the end of the pool at once. The processor's status word says whether they are allowed;
	   they are switched off, and the word is read again until it really says off. */
	asm volatile ("mfc0 %0, $12" : "=r" (eie));
	eie &= 0x10000;
	if (eie) {
again:
		asm volatile ("di");
		asm volatile ("sync.p");
		asm volatile ("mfc0 %0, $12" : "=r" (sr));
		if (sr & 0x10000)
			goto again;
	}
	/* Step 2. Work out the new end. Past the limit: set the error number to "out of memory", allow interruptions again
	   and refuse. */
	end = heap_ptr + incr;
	if ((char *)EndOfHeap() < end) {
		*__errno() = 12;
		if (eie)
			asm volatile ("ei");
		return (void *)-1;
	}
	/* Step 3. Move the end, allow interruptions again, and give the old end. */
	prev = heap_ptr;
	heap_ptr = end;
	if (eie)
		asm volatile ("ei");
	return prev;
}
