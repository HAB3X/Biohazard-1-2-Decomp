// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BB7C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB7C8.c.
   The function below compiles to the same bytes as Outbreak's, under the game's names. Everything else of
   the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "sdk/libdbc/libdbc_rpc.h"
typedef struct { int used; int sock; char pad[0x14]; } SBB7C8;
extern SBB7C8 D_0026DDC8[];
extern char D_0026FE80[];
extern int find_free_libmc2_device_record(void);
extern void *memset(void *, int, unsigned int);

/* Opens a connection to a memory card slot through the controller-port layer (cards and controllers share the same
   wiring). In: `in`, the port and slot, and the caller's options. Out: which of the library's two connection records was used, or -1 when both
   are taken or the port would not open.
   Name: Sony's, from Viewtiful Joe's symbol list. sceMc2CreateSocket calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BB7C8.c _sceMcCoreCreateSocket
int _sceMcCoreCreateSocket(DbcSocketParam *in) {
    DbcSocketParam s;
    int i;
    int r;
    /* Step 1. Find a free connection record. */
    i = find_free_libmc2_device_record();
    if (i < 0) return -1;
    /* Step 2. Describe the connection to the controller-port layer and open it. */
    s.flag = in->flag;
    s.port = in->port;
    s.slot = in->slot;
    s.number = in->number;
    s.flag |= 1;
    s.type = DBC_TYPE_MEMCARD;
    s.name.c[0] = 0;
    memset(D_0026FE80, 0, 0x100);
    r = sceDbcCreateSocket(&s, D_0026FE80, D_0026FE80 + 0x80);
    /* Step 3. Remember the connection and mark the record in use. */
    D_0026DDC8[i].sock = r;
    if (r < 0) return -1;
    D_0026DDC8[i].used = 1;
    return i;
}
