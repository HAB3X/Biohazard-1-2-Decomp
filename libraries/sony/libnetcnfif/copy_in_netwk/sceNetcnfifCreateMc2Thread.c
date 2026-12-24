// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifCreateMc2Thread.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BCA88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
extern void my_open(void);
extern void my_read(void);
extern void my_close(void);
extern void initialize_mc2_socket(void);
extern int sceNetcnfifCreateCallbackThread(void*,void*,int,int);
extern char D_006B8640[];

/* Starts the job that lets the network settings driver read memory cards through the main processor, giving it the
   open, read and close steps above. In: `arg`, the job's priority. Out: the job's number, or a negative number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_002BCA88.c sceNetcnfifCreateMc2Thread
int sceNetcnfifCreateMc2Thread(int arg) {
 struct {int v; void (*a)(void),(*b)(void),(*c)(void);} callbacks;
 callbacks.v=1;
 callbacks.a=my_open;
 callbacks.b=my_read;
 callbacks.c=my_close;
 initialize_mc2_socket();
 return sceNetcnfifCreateCallbackThread(&callbacks,D_006B8640,0x1000,arg);
}

