// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > not identified > kputs.c */
/* From Sly 2's decomp (sly2-decomp, used with the author's permission): src/lib/kputs.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

int Deci2Call(int, void *);

/* Prints a line of text down the developer's debugging cable. A player never sees it. In: `s`, the text.
   Called by deci2Putchar.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SLY2 src/lib/kputs.c kputs
void kputs(char *s) {
    char *a[1];
    a[0] = s;
    /* Ask the debugging link (Deci2Call, the developer kit's system service) to print: request 0x10 with the text. */
    Deci2Call(0x10, a);
}
