// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B8260_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8260.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   Games: File 2 only. Versions: Japanese. */
#define D_00513DC0 D_00278400
#define D_004AC1B0 D_00229F60
#define D_004AC1B8 D_00229F68
#define _SearchEntry func_001840A8
#define _sceMcFatGetNextClust func_00182B88
#define func_002BB2D0 func_00187390
typedef struct { unsigned short mode; char pad[0x3E]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
extern char D_004AC1B0[];
extern char D_004AC1B8[];
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern int func_002BB2D0(int, void *, int, int);
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

#ifdef NON_MATCHING /* 30 differ (7 aligned, same length), no trick: the original places the 0x81010002 block last,
   after the shared 0x81019002 block. Draft note (nm-1, 2026-12-24): perm-check's File 1 lead (the chain's end returns
   at once, no nf label) and no do/while(0): every register is the original's (the s5/s6 swap below came from the
   nf label). The donor's form, a do/while(0) round the body (5 differ), keeps a barrier after the loop away from
   loop.c, which otherwise moves the loop's return blocks out (the nf form: 33 differ). Earlier note: the original
   keeps the entry count in s5 and the position pointer in s6; one more loop level round the entry loop gives that
   order with the do/while(0).
   Draft note (nm-1b, 2026-12-24): 26 more forms at this compiler (g_se.py: for(;;) or while (read), the first-name
   failure as break / return / goto, the chain end as return / goto nf / break, both label orders): this draft stays
   best. With `goto nf` after the loop's `return 0x81019002` (12 aligned) every word is the game's but two blocks:
   loop.c moves `return err` and `return 0x8101006F` out of the loop after that return's barrier. The game shows
   `return err` moved too (its branch goes straight to the epilogue with the value in the delay slot: reorg took it
   from the moved block) but the read failure left in place; what keeps that one block from moving is not found.
   gap-check (2026-12-24), KNOWN GAP, the same as File 1's _SearchEntry: this compiler gives the game's words
   exactly when the 0x81019002 return after the cluster loop stands inside a loop statement (alone, or with the
   cluster loop when the entry loop has a loop round it too), with `goto nf` at the chain's end. Nothing shows what
   loop the original had; ten plain forms, levels and pass switches leave 11 words or more. docs/KNOWN_GAPS.md. */
/* Looks for a name in one folder of the memory card, reading the folder a cluster at a time and following its chain
   of clusters. In: `idx`, the card; `name`; `cl`, the folder's first cluster; `n`, how many entries it has. Out: 0
   with the entry in `out` and its place in `pos`, or an error code when it is not there or the card could not be
   read.
   Games: File 2 only.
   Versions: Japanese. */
/* Looks for a name in one folder of a memory card, reading the folder a block at a time.
   In: `idx`, the card; `out`, where to put the entry found; `pos`, where to put its place in the folder; `name`; `cl`,
   the folder's first block; `n`, how many entries the folder has.
   Out: 0 when found. 0x81010002 when it is not there. 0x81019002 when the folder is damaged. 0x8101006F on a card
   error.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B8260.c _SearchEntry
int _SearchEntry(int idx, MC2Dirent *out, int *pos, char *name, unsigned int cl, int n) {
    MC2Dirent buf[2];
    int err = 0;
    int first = 1;
    int k = 0;
    MC2Dirent *e;
    int i;
    /* Read the folder block by block. */
    for (;;) {
        if (!func_002BB2D0(idx, buf, cl, 1)) {
            return 0x8101006F;
        }
        e = buf;
        if (first) {
            first = 0;
            if (strlen(e->name) >= 0x20) {
                break;
            }
            if (strcmp(e->name, D_004AC1B0)) {
                return 0x81019002;
            }
            e++;
            if (strlen(e->name) >= 0x20) {
                return 0x81019002;
            }
            if (strcmp(e->name, D_004AC1B8)) {
                return 0x81019002;
            }
            e = buf;
        }
        for (i = 0; i < 2 && n; i++, e++, k++) {
            if (e->mode & 0x8000) {
                e->name[0x1F] = 0;
                if (strcmp(name, e->name) == 0) {
                    if (out) {
                        *out = *e;
                    }
                    if (pos) {
                        *pos = k;
                    }
                    return 0;
                }
            }
            if (n > 0) {
                n--;
            }
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFF) {
            return 0x81010002;
        }
        cl &= 0x7FFFFFFF;
    }
    return 0x81019002;
}
#endif
