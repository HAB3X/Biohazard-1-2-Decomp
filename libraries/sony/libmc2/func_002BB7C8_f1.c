// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB7C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB7C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int x0, x4, x8, xC, x10; char x14; char pad[0x1B]; } SockP;
typedef struct { int used; int sock; char pad[0x14]; } SBB7C8;
extern SBB7C8 D_0026DDC8[];
extern char D_0026FE80[];
extern int find_free_libmc2_device_record(void);
extern void *memset(void *, int, unsigned int);
extern int sceDbcCreateSocket(SockP *, char *, char *);

/* Opens a connection to a memory card slot through the controller-port layer (cards and controllers share the same
   wiring). In: `in`, the port and slot. Out: which of the library's two connection records was used, or -1 when both
   are taken or the port would not open.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB7C8.c _sceMcCoreCreateSocket
int _sceMcCoreCreateSocket(SockP *in) {
    SockP s;
    int i;
    int r;
    /* Step 1. Find a free connection record. */
    i = find_free_libmc2_device_record();
    if (i < 0) return -1;
    /* Step 2. Describe the connection to the controller-port layer and open it. */
    s.x0 = in->x0;
    s.x8 = in->x8;
    s.xC = in->xC;
    s.x10 = in->x10;
    s.x0 |= 1;
    s.x4 = 2;
    s.x14 = 0;
    memset(D_0026FE80, 0, 0x100);
    r = sceDbcCreateSocket(&s, D_0026FE80, D_0026FE80 + 0x80);
    /* Step 3. Remember the connection and mark the record in use. */
    D_0026DDC8[i].sock = r;
    if (r < 0) return -1;
    D_0026DDC8[i].used = 1;
    return i;
}
