// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA220_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA220.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { unsigned char zero, sec, min, hour, day, month; unsigned short year; } MCDate;
typedef struct {
    unsigned short mode, pad; int size; MCDate created; int cl; int index; MCDate modified;
    int f20; char pad24[0x1C]; char name[0x20]; char rest[0x1A0];
} MCEnt;
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { unsigned short mode; unsigned short pad; int f4; int f8; int fC; int f10; char pad2[0x1EC]; } MCDirInfo;
typedef struct { MCDate created; MCDate modified; int size; unsigned short mode; short pad; char name[0x20]; } MCDirOut;
typedef struct { int x; char pad[0x894]; } E2BA220;
extern E2BA220 D_002688D4[];
extern MCEnt D_00269180[];
extern char D_00223430[];
extern char D_00223438[];
extern char D_00223448[];
extern int test_libmc2_dbc_connection_ready(int);
extern int _make_path(int, char *, char *);
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern char *strrchr(const char *, int);
extern int _sceMcFatSearchFile(int, char *, MCDirInfo *, int *, int *);
extern int _GetEntryByPos(int, MCEnt *, int, int);
extern int delegate_libmc2_single_cluster_read_through_bulk_cache(int, void *, int, int);
extern int isWildFit(char *, char *);
extern int _sceMcFatGetNextClust(int, int, int *);

/* Lists the entries of a folder on a memory card whose names fit a pattern. This is the worker behind the save
   screens' list of saves.
   In: `dev`, the card; `path`, the folder and a pattern such as "/BISLPM-65428*"; `start`, how many entries to skip;
   `max`, the most to return (0 to count only); `out`, where the list goes; `count`, where to put how many were found.
   Out: 0 when listed. 0x81010013 nothing plugged in. 0x8101006F card not readable. 0x81010016 bad path. 0x81010014 not
   a folder. 0x81019002 the folder is damaged.
   The card worker (basic_thread) runs it for the "list a folder" job; deleting a folder uses it too.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BA220.c _sceMcFatGetDir
int _sceMcFatGetDir(int dev, char *path, int start, int max, MCDirOut *out, int *count) {
    char buf[0x80];
    char dir[0x80];
    char pat[0x40];
    MCEnt ent;
    MCDirInfo st;
    int err;
    int done = 0;
    int n, i, cl;

    /* Step 1. The card must be plugged in and its header read. */
    if (!test_libmc2_dbc_connection_ready(dev)) return 0x81010013;
    if (D_002688D4[dev].x == 0) return 0x8101006F;
    /* Step 2. Split the path into the folder and the pattern after the last "/". */
    if (!_make_path(dev, path, buf) || !strcmp(buf, D_00223448)) return 0x81010016;
    Libc_Strcpy__as_strcpy(dir, buf);
    *strrchr(dir, '/') = 0;
    Libc_Strcpy__as_strcpy(pat, dir + strlen(dir) + 1);
    /* Step 3. Find the folder (the top folder when the folder part is empty). It must be a folder. */
    if (strlen(dir) == 0) {
        err = _sceMcFatSearchFile(dev, D_00223448, &st, 0, 0);
        if (err != 0x81010011) return err;
    } else {
        err = _sceMcFatSearchFile(dev, dir, &st, 0, 0);
        if (err != 0x81010011) return err;
    }
    if (!(st.mode & 0x20)) return 0x81010014;
    /* Step 4. Its first two entries must be the standard "." and "..". */
    err = _GetEntryByPos(dev, &ent, st.f10, 0);
    if (err) {
        if (err == 0x81010002) err = 0x81019002;
        return err;
    }
    if (!(ent.mode & 0x8000)) return 0x81019002;
    if (strcmp(ent.name, D_00223430)) return 0x81019002;
    err = _GetEntryByPos(dev, &ent, st.f10, 1);
    if (err) {
        if (err == 0x81010002) err = 0x81019002;
        return err;
    }
    if (!(ent.mode & 0x8000)) return 0x81019002;
    if (strcmp(ent.name, D_00223438)) return 0x81019002;
    /* Step 5. Nothing beyond the entries to skip: none found. */
    n = 0;
    if (start + 2 >= st.f4) {
        if (count) *count = 0;
        return 0;
    }
    /* Step 6. Walk the folder's chain of blocks, two entries to a block. Each entry that is in use, not hidden (no
       hidden mark, 0x2000), and
       fits the pattern is copied to the list and counted. Stop at the most asked for or at the chain's end. */
    cl = st.f10;
    start += 2;
    do {
        if (start < 2) {
            if (!delegate_libmc2_single_cluster_read_through_bulk_cache(dev, D_00269180, cl, 1)) return 0x8101006F;
            for (i = start; i < 2; i++) {
                ent = D_00269180[i];
                ent.name[0x1F] = 0;
                if (!(ent.mode & 0x8000)) continue;
                if (ent.mode & 0x2000) continue;
                if (!isWildFit(ent.name, pat)) continue;
                if (out && max > 0) {
                    out->created = ent.created;
                    out->modified = ent.modified;
                    out->size = ent.size;
                    out->mode = ent.mode;
                    Libc_Strcpy__as_strcpy(out->name, ent.name);
                    out++;
                }
                n++;
                if (max > 0 && n >= max) {
                    done = 1;
                    break;
                }
            }
            start = 0;
        }
        if (done == 1) break;
        cl = _sceMcFatGetNextClust(dev, cl, &err);
        if (err) return err;
        if (cl == -1) break;
        if (start) start -= 2;
        cl &= 0x7FFFFFFF;
    } while (!done);
    /* Step 7. Report the count. */
    if (count) *count = n;
    return 0;
}
