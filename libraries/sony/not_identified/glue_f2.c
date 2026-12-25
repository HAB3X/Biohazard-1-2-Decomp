// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > glue_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/glue.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define open report_libc_io_error_five_and_return_minus_one_candidate /* the name File 2's lists give this copy */

extern int *__errno(void);

/* The standard "open a file" function (the C library's open). On the console it is a stand-in that always fails:
   it gives -1 and sets the error number to 5, "input/output error". The game opens files with Sony's own function
   (sceOpen) instead. File 2 has two copies of it, each under its own name.
   Called by cvFsOpen.
   Name: from Monster Hunter's symbol table.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/glue.c open
int open(const char *name, int flags, int mode)  {
	*__errno() = 5;
	return -1;
}
