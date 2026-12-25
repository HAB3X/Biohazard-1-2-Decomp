// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B7360_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B7360.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
int Libc_Strncmp__as_strncmp(const char *, const char *, int) __asm__("strncmp");
typedef struct { int buf[0x100]; int buf2[0x100]; int f800; int f804; char cwd[0x80]; int f888; int f88C; int f890; int f894; } MC2Cache;
typedef struct { char magic[0x1C]; char ver[0x14]; int f30; int f34; int f38; int f3C; char pad[0x130]; int f170; char pad2[0x10]; } MC2Super;
typedef struct { unsigned short mode; char pad[0x3E]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
typedef struct { int type; int f4; int free; } MC2Info;
extern MC2Cache D_00268048[];
extern MC2Super D_00211F98[];
extern char D_00223430[];
extern char D_00223438[];
extern char D_00223450[];
extern const char D_00223448[];
extern int strcmp(const char *, const char *);
extern int test_libmc2_dbc_connection_ready(int);
extern int delegate_libmc2_card_geometry_probe(int);
extern int func_001865E0(int, int *);
extern int _sceMcpReadSysInfo(int);
extern void _reset_problem_patch(int, MC2Super *);
extern void _sceMcCoreWriteBack(int);
extern int func_00186F18(int, int);
extern int _GetEntryByPos(int, MC2Dirent *, int, int);
extern int _sceMcFatGetFreeClustSize(int, int *);

/* Looks at the memory card in a slot. This is the worker behind "check the card" on the save screens: is a card in, is
   it formatted, how much room is left.
   In: `idx`, the card; `info`, where to put its kind, whether it is formatted and the free room (may be left out).
   Out: 0 when the card is in and formatted. 0x81019003 when a card was put in or changed since last time (the caller
   asks again). 0x8101002F when the card is not formatted. 0x81010013 when nothing answers. 0x8101006F when the card
   cannot be read. 0x81010086 when its format is too old.
   Step map: (1) is something plugged in; (2) has the card changed; (3) if so, read its header (the first page, which
   names the format and says where everything is) and check it; (4)
   report; (5) tell the caller once about a change.
   The card worker (basic_thread) runs it for the "look at the card" job.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B7360.c _sceMcFatGetInfo
int _sceMcFatGetInfo(int idx, MC2Info *info) {
    int tmp[2];
    MC2Dirent ent;
    int err;
    MC2Super *sb = &D_00211F98[idx];
    int t;
    int cl, cnt, i, lim, n;

    /* Step 1. Nothing plugged in. */
    if (!test_libmc2_dbc_connection_ready(idx)) return 0x81010013;
    /* Start the answer as "no card". */
    if (info) {
        info->f4 = 0;
        info->type = 0;
        info->free = 0;
    }
    /* Step 2. Ask the card whether it has been changed since last time. A changed card must be looked at afresh. */
    t = delegate_libmc2_card_geometry_probe(idx);
    if (t == 0) return 0x8101006F;
    if (t == 2) D_00268048[idx].f888 = 1;
    /* Step 3. A fresh look. Read the card's basic numbers, forget everything remembered about the old card, and read
       the card's header. */
    if (D_00268048[idx].f888) {
        if (!func_001865E0(idx, tmp)) return 0x8101006F;
        if (tmp[0] == 0) return 0x8101006F;
        D_00268048[idx].f894 = 0;
        D_00268048[idx].f800 = -1;
        D_00268048[idx].f804 = -1;
        D_00268048[idx].f890 = 0;
        __builtin_memcpy(D_00268048[idx].cwd, D_00223448, 2);
        if (!_sceMcpReadSysInfo(idx)) return 0x8101006F;
        if (info) info->type = 2;
        /* The header must start with Sony's format words; if not, the card is not formatted. */
        if (Libc_Strncmp__as_strncmp(sb->magic, D_00223450, 0x1B)) {
            if (info) info->f4 = 0;
            return 0x8101002F;
        }
        /* The format version must be 1.1 or later. */
        n = (sb->ver[0] - '0') * 10 + (sb->ver[2] - '0');
        if (n < 11) return 0x81010086;
        /* Repair the header if an earlier, interrupted write left it half done, and write that back. */
        _reset_problem_patch(idx, sb);
        _sceMcCoreWriteBack(idx);
        /* Count the usable blocks, and note where the usable area ends. */
        cl = sb->f34;
        lim = sb->f30 / 1000 * 1000 + 1;
        cnt = 0;
        for (i = 0; i < sb->f38; i++) {
            if (cnt == lim) sb->f170 = cl - sb->f34;
            if (func_00186F18(idx, cl++) == 0) cnt++;
        }
        /* The top folder must begin with its two standard entries, "." and "..". If not, treat the card as not
           formatted. */
        err = _GetEntryByPos(idx, &ent, sb->f3C, 0);
        if (err) return err;
        if (!(ent.mode & 0x8000)) return 0x8101002F;
        if (strcmp(ent.name, D_00223430)) return 0x8101002F;
        err = _GetEntryByPos(idx, &ent, sb->f3C, 1);
        if (err) return err;
        if (!(ent.mode & 0x8000)) return 0x8101002F;
        if (strcmp(ent.name, D_00223438)) return 0x8101002F;
        /* The card is formatted. */
        D_00268048[idx].f88C = 1;
    }
    /* Step 4. Not formatted: say so. Otherwise count the free blocks and fill in the answer. */
    if (!D_00268048[idx].f88C) return 0x8101002F;
    if (info) {
        n = _sceMcFatGetFreeClustSize(idx, &err);
        if (err) return err;
        info->f4 = D_00268048[idx].f88C;
        info->free = n;
        info->type = 2;
    }
    /* Step 5. The first answer after a change is "the card was changed"; the next call gives 0. */
    if (D_00268048[idx].f888) {
        D_00268048[idx].f888 = 0;
        return 0x81019003;
    }
    return 0;
}
