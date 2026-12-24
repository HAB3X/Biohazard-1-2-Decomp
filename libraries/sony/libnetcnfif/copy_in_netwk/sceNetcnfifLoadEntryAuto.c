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


/* Loads the network setting named `name` from path: finds it in the list of the given kind (mode 1 or 2), then loads
   every entry of the kind-0 list and keeps the one whose name matches it; -12 when two match, -8 when none does.
   match: the name test is an if/else on the mode with the match bookkeeping in each arm (as Syphon Filter's PAL build
   of the same library has it), and `cnt` is the size each list is allocated and fetched with; with the mode test
   folded into one strcmp, or with n1 and n2 passed straight, `found` and `match` take each other's places.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
/* Loads the complete connection that uses a named provider or network device. A complete connection ("combination")
   pairs one provider with one device; this finds the pair that contains the named one and loads it. The game uses it
   to go online with the player's saved connection without showing the settings screens.
   In: `path`, the settings file; `flags`, the kind of the name (1 or 2) plus options; `name`, the entry's name; `dst`,
   where the loaded settings go.
   Out: 0 when loaded. -10 bad kind. -1 the driver reported a failure. -2 no memory. -8 not found. -12 more than one
   connection uses it.
   Step map: (1) check the kind; (2) get the list of that kind and find the name; (3) get the list of connections; (4)
   load each and see whether it uses the name; (5) load the one match.
   Games: File 1 JP/US + File 2 only.
   Versions: Japanese. */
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
    int cnt;

    /* Step 1. Split the flags into the kind and the options. Only kinds 1 and 2 are accepted. One option makes the
       waits below check without blocking. */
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
    /* Step 2. Ask how many entries of that kind there are, get memory for the list, fetch the list, and look for the
       name in it. Not there: -8. */
    sceNetcnfifGetCount(path, mode);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    n1 = res.result;
    if (n1 <= 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    cnt = n1;
    list1 = Libc_Memalign(0x40, cnt * sizeof(McEnt));
    if (list1 == 0)
        { Libc_Free(list1); Libc_Free(list2); return -2; }
    FlushCache(0);
    sceNetcnfifGetList(path, mode, list1, cnt);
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
    /* Step 3. The same for the list of connections. */
    sceNetcnfifGetCount(path, 0);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    n2 = res.result;
    if (n2 <= 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    cnt = n2;
    list2 = Libc_Memalign(0x40, cnt * sizeof(McEnt));
    if (list2 == 0)
        { Libc_Free(list1); Libc_Free(list2); return -2; }
    FlushCache(0);
    sceNetcnfifGetList(path, 0, list2, cnt);
    while (sceNetcnfifSync(block))
        ;
    sceNetcnfifGetResult(&res);
    if (res.result < 0)
        { Libc_Free(list1); Libc_Free(list2); return -1; }
    /* Step 4. Load each connection in turn and compare the provider (kind 1) or the device (kind 2) it uses with the
       one found. A second match is an error, since the choice would not be clear. */
    e = list2;
    for (i = 0; i < n2; i++, e++) {
        FlushCache(0);
        sceNetcnfifLoadEntry(path, 0, e->name, dst);
        while (sceNetcnfifSync(block))
            ;
        sceNetcnfifGetResult(&res);
        if (res.result < 0)
            { Libc_Free(list1); Libc_Free(list2); return -1; }
        if (mode == 1) {
            if (strcmp(found + 8, dst) == 0) {
                if (match != 0) {
                    Libc_Free(list1);
                    Libc_Free(list2);
                    return -12;
                }
                match = e;
            }
        } else {
            if (strcmp(found + 8, dst + 0x100) == 0) {
                if (match != 0) {
                    Libc_Free(list1);
                    Libc_Free(list2);
                    return -12;
                }
                match = e;
            }
        }
    }
    /* Step 5. No match: -8. Otherwise load the matching connection once more, so it is the one left in `dst`, and free
       both lists. */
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
