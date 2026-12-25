// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > cache.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/cache.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef unsigned int u_int;

/* Writes out to real memory, and then empties, every line of the processor's fast copy of memory (its "data cache")
   that holds part of a given range. The cache keeps 64-byte pieces ("lines") of memory close at hand; before other
   hardware reads that memory, what the processor wrote must reach real memory. SyncDCache uses it, for example
   before a movie picture or controller data is copied by the hardware. In: `start`, `end`, the range's first and
   last places in memory, already rounded to 64-byte lines.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/cache.c _sceSDC
void _sceSDC(u_int start, u_int end)  {
	int i;
	u_int tag;

	/* The cache has 64 rows of two lines each (4,096 bytes in steps of 64). For each row and each of its two lines:
	   "cache 0x10" reads which memory the line holds into the processor's TagLo word ($28, read with mfc0); its top
	   20 bits (& 0xfffff000) plus the row give the memory's place. When that place is in the range, "cache 0x14"
	   writes the line out and empties it. "sync" makes each step finish before the next. The C language has no words
	   for these processor instructions, so they are written out as they are. */
	for (i = 0; i < 4096; i += 64) {
		asm volatile ("sync\n\tcache 0x10, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x14, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync\n\tcache 0x10, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x14, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync");
	}
}

/* Throws away every line of the processor's fast copy of memory (its "data cache", 64-byte "lines") that holds part
   of a given range, without writing it out. After other hardware has written new data into memory (a file read, a
   movie picture), the processor must not go on reading its old copy. InvalidDCache uses it. In: `start`, `end`, the
   range's first and last places in memory, already rounded to 64-byte lines.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/cache.c _sceIDC
void _sceIDC(u_int start, u_int end)  {
	int i;
	u_int tag;

	/* As _sceSDC: read which memory each line holds ("cache 0x10", then $28, its top 20 bits plus the row); when
	   it is in the range, "cache 0x16" marks the line empty without writing it out. */
	for (i = 0; i < 4096; i += 64) {
		asm volatile ("sync\n\tcache 0x10, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x16, 0(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync\n\tcache 0x10, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("mfc0 %0, $28" : "=r" (tag));
		tag = (tag & 0xfffff000) + i;
		if (!(tag < start) && !(end < tag))
			asm volatile ("sync\n\tcache 0x16, 1(%0)\n\tsync" : : "r" (i));
		asm volatile ("sync");
	}
}
