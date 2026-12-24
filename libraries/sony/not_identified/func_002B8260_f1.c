// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8260_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8260.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BB2D0 delegate_libmc2_single_cluster_read_through_bulk_cache
typedef struct { unsigned short mode; char pad[0x3E]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
extern char D_00223430[];
extern char D_00223438[];
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern int func_002BB2D0(int, void *, int, int);
extern int _sceMcFatGetNextClust(int, int, int *);

#ifdef NON_MATCHING /* _SearchEntry: 47 words off (159 of 160): without the do while (0) round the whole body the
   compiler moves the return blocks out of the loop; nothing shows the original had one (the trick came with the Syphon
   Filter donor). Draft note (perm-check, 2026-12-24, from a permuter farm lead): the end of the chain returned at once
   (`if (cl == -1) return 0x81010002;`, no nf label) 119 -> 47; the original still keeps that return last, after
   0x81019002's. Worse: the name-too-long break as a return (161), a break with 0x81010002 after the loop (161), a
   goto to a bad label (144); while (1) for for (;;) the same 47.
   gap-check (2026-12-24), KNOWN GAP: the game's layout needs the first return after the cluster loop (0x81019002)
   to stand inside a loop statement, with the 0x81010002 return after it: then the compiler leaves the return
   blocks in the loop, as the game has them. Any loop does it (do while (0), for (;;), while (1)); nothing shows
   what Sony wrote there, and a loop that only wraps a return is a trick unless a real macro is shown. Ten more
   plain forms tried here (a result variable, the chain's end as a break / a do-while test / the loop's own test,
   both returns inside the loop after a continue, one tail on a condition): 14 to 58 words by aligned count; levels
   and pass switches: no gain. docs/KNOWN_GAPS.md. */
/* Looks for a name among the n entries of a directory that starts at cluster cl; *out gets the entry, *pos its
   place.
   Games: File 1 only.
   Versions: Japanese. */
/* Looks for a name in one folder of a memory card, reading the folder a block at a time.
   In: `idx`, the card; `out`, where to put the entry found; `pos`, where to put its place in the folder; `name`; `cl`,
   the folder's first block; `n`, how many entries the folder has.
   Out: 0 when found. 0x81010002 when it is not there. 0x81019002 when the folder is damaged. 0x8101006F on a card
   error.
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
    /* Read the folder block by block. */
    for (;;) {
        if (!func_002BB2D0(idx, buf, cl, 1)) return 0x8101006F;
        e = buf;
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
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) return 0x81010002;
        cl &= 0x7FFFFFFF;
    }
    return 0x81019002;
}
#endif
