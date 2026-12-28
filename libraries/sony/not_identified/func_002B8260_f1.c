// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8260_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8260.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { unsigned short mode; char pad[0x3E]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
extern char D_00223430[]; /* the text "." */
extern char D_00223438[]; /* the text ".." */
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern int delegate_libmc2_single_cluster_read_through_bulk_cache(int, void *, int, int);
extern int _sceMcFatGetNextClust(int, int, int *);

/* Looks for a name in one folder of a memory card, reading the folder a block (1,024 bytes, two entries) at a time.
   The card library uses it to find a save or folder by name. The folder's first block must start with its "." (this
   folder) and ".." (the folder above) entries; otherwise the folder counts as damaged. An entry counts as in use when
   its mode carries the "in use" mark (the value 0x8000).
   In: `idx`, the card; `out`, where to put the entry found; `pos`, where to put its place in the folder; `name`; `cl`,
   the folder's first block; `n`, how many entries the folder has.
   Out: 0 when found. 0x81010002 when it is not there. 0x81019002 when the folder is damaged. 0x8101006F on a card
   error.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B8260.c _SearchEntry
int _SearchEntry(int idx, MC2Dirent *out, int *pos, char *name, int cl, int n) {
    MC2Dirent buf[2];
    int err = 0;
    int first = 1;
    int k = 0;
    MC2Dirent *e;
    int i;
    /* match: a loop that runs once round the whole search keeps the return blocks where the game has them; without it
       the compiler moves them and 47 words differ. Nothing shows what Sony wrote here (docs/KNOWN_GAPS.md). */
    do {
    /* Read the folder block by block. */
    for (;;) {
        if (!delegate_libmc2_single_cluster_read_through_bulk_cache(idx, buf, cl, 1)) return 0x8101006F;
        e = buf;
        /* The first block: check its "." and ".." entries, then search it from the start. */
        if (first) {
            first = 0;
            if (strlen(e->name) >= 0x20) break;
            if (strcmp(e->name, D_00223430)) return 0x81019002;
            e++;
            if (strlen(e->name) >= 0x20) return 0x81019002;
            if (strcmp(e->name, D_00223438)) return 0x81019002;
            e = buf;
        }
        for (i = 0; i < 2 && n; i++, e++, k++) {
            if (e->mode & 0x8000) {
                e->name[0x1F] = 0;
                if (strcmp(name, e->name) == 0) {
                    if (out) *out = *e;
                    if (pos) *pos = k;
                    return 0;
                }
            }
            if (n > 0) n--;
        }
        /* Follow the chain to the next block: -1 is its end; & 0x7FFFFFFF takes off the "in use" mark. */
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) goto notFound;
        cl &= 0x7FFFFFFF;
    }
    return 0x81019002;
notFound:
    return 0x81010002;
    } while (0);
}
