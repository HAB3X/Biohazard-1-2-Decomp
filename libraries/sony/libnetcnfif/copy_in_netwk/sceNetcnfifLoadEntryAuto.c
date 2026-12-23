// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > sceNetcnfifLoadEntryAuto.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_0027C7B8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define Libc_Free free
#define Libc_Memalign memalign
typedef struct { int result; char pad[0x30C]; } McRes;
typedef struct { char pad[0x108]; char name[0x138]; } McEnt;
extern int sceNetcnfifSync(int);
extern int sceNetcnfifGetResult(McRes *);
extern int sceNetcnfifGetCount(const char *, int);
extern int sceNetcnfifGetList(const char *, int, McEnt *, int);
extern int sceNetcnfifLoadEntry(const char *, int, const char *, const char *);
extern void *Libc_Memalign(int, int);
extern void Libc_Free(void *);
extern void FlushCache(int);
extern int strcmp(const char *, const char *);


#ifdef NON_MATCHING /* sceNetcnfifLoadEntryAuto: 42 words off (same length), registers: the game spills found where this
   spills match. Two nested do while (0) round the load call give the game's code by raising match's use count, but
   nothing shows the original had them (the trick came with the Syphon Filter donor).
   ng-C (23 Dec): the dead `cnt = 0;` store and its `cnt` copy of n1 are gone (no proof the original had them): 28
   aligned differences, 21 with them. The original keeps `found` on the stack and `match` in fp (here the other way).
   Tried: the mode compare as if/else (32) or inside strcmp's argument (98), one count variable for both lists (174),
   n2's value in n1 (71). The exit structure is right: 18 free calls in both. */
// src: SYPHON src/lib/func_0027C7B8.c sceNetcnfifLoadEntryAuto
int sceNetcnfifLoadEntryAuto(const char *path, unsigned int flags, const char *name, const char *dst) {
    McRes res;
    McEnt *match;
    char *found;
    int mode;
    int block;
    unsigned int opts;
    McEnt *list1;
    McEnt *list2;
    McEnt *e;
    int n1;
    int n2;
    int i;
    int r;

    mode = flags & 0xFFFF;
    opts = flags & 0xFFFF0000;
    found = 0;
    match = 0;
    block = 1;
    list1 = 0;
    list2 = 0;
    if (mode != 1 && mode != 2) {
        Libc_Free(list1);
        Libc_Free(list2);
        return -10;
    }
    if (opts & 0x10000)
        block = 0;
    sceNetcnfifGetCount(path, mode);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    n1 = res.result;
    if (n1 <= 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    list1 = Libc_Memalign(0x40, n1 * sizeof(McEnt));
    if (list1 == 0)
        { Libc_Free(list1); Libc_Free(list2); return -2; }
    FlushCache(0);
    sceNetcnfifGetList(path, mode, list1, n1);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    if (res.result < 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    e = list1;
    for (i = 0; i < n1; e++, i++) {
        if (strcmp(name, e->name) == 0) {
            found = (char *)e;
            break;
        }
    }
    if (found == 0)
        { Libc_Free(list1); Libc_Free(list2); return -8; }
    sceNetcnfifGetCount(path, 0);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    n2 = res.result;
    if (n2 <= 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    list2 = Libc_Memalign(0x40, n2 * sizeof(McEnt));
    if (list2 == 0)
        { Libc_Free(list1); Libc_Free(list2); return -2; }
    FlushCache(0);
    sceNetcnfifGetList(path, 0, list2, n2);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    if (res.result < 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    e = list2;
    for (i = 0; i < n2; i++, e++) {
        FlushCache(0);
        sceNetcnfifLoadEntry(path, 0, e->name, dst);
        while (sceNetcnfifSync(block))
            ;
        sceNetcnfifGetResult(&res);
        if (res.result < 0)
            { Libc_Free(list1); Libc_Free(list2); return -1; }
        if ((mode == 1 ? strcmp(found + 8, dst) : strcmp(found + 8, dst + 0x100)) == 0) {
            if (match != 0) {
                Libc_Free(list1);
                Libc_Free(list2);
                return -12;
            }
            match = e;
        }
    }
    if (match == 0)
        { Libc_Free(list1); Libc_Free(list2); return -8; }
    FlushCache(0);
    sceNetcnfifLoadEntry(path, 0, match->name, dst);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    if (res.result < 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    Libc_Free(list1);
    Libc_Free(list2);
    return 0;
}
#endif

