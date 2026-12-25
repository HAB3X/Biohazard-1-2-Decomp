// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8188_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00183D48.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int x; char pad[0x894]; } E2B8188;
extern E2B8188 D_002688D4[];
extern int test_libmc2_dbc_connection_ready(int);
extern int _make_path(int, char *, char *);
extern int isCorrFname(char *);
extern int isCorrNameSize(char *);
extern int delegate_libmc2_card_device_status_query(int);

/* Checks a file name before a card job (open, delete, list and the like) uses it, and turns it into a full path. Its
   own name is still its place in memory: Sony's name is not known. In: `idx`, the card; `path`, the name;
   `out`, where the full path goes. Out: 0 when fine. 0x81010013 nothing plugged in. 0x8101006F card not readable.
   0x81010016 bad name. 0x8101005B name too long.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00183D48.c func_00183D48
int func_00183D48(int idx, char *path, char *out) {
    /* The card must be plugged in and its header read; the name must turn into a full path, use allowed characters and
       be short enough; and the card must still answer. */
    if (!test_libmc2_dbc_connection_ready(idx)) return 0x81010013;
    if (D_002688D4[idx].x == 0) return 0x8101006F; /* x: 1 once the card's header has been read */
    if (!_make_path(idx, path, out)) return 0x81010016;
    if (!isCorrFname(out)) return 0x81010016;
    if (!isCorrNameSize(out)) return 0x8101005B;
    return delegate_libmc2_card_device_status_query(idx) ? 0 : 0x8101006F;
}
