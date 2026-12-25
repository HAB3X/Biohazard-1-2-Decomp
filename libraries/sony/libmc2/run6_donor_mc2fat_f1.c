// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > run6_donor_mc2fat_f1.c */
/* libmc2 (PS2 memory card file system): free cluster search, path building, card format, file create and file write.
   From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/mc2fat/mc2fat.c.
   A #define maps a donor name to the name the symbol lists give its address.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define Libc_Strncmp strncmp
#define _sceMcCoreGetConnection test_libmc2_dbc_connection_ready
#define _sceMcFatCheckPath func_00183D48
#define _sceMcpFlushCache flush_libmc2_cluster_cache
#define _sceMcpIsSpeckOutBlock func_00186EC0
#define _sceMcpIsSpeckOutClust func_00186F18
#define _sceMcpMakeSpecoutBlock func_00186F70
#define _sceMcpReadUserClust delegate_libmc2_single_cluster_read_through_bulk_cache
#define _sceMcpWriteClust scale_libmc2_cluster_write_to_pages
#define _sceMcpWriteUserClust delegate_libmc2_buffered_single_cluster_write
#define _sceMcpReadCardSpec func_001865E0

extern int strlen(const char *s);
extern int strcmp(const char *a, const char *b);
extern int Libc_Strncmp(const char *a, const char *b, int n);
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern char *strrchr(const char *s, int c);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memset(void *dst, int value, unsigned int n);
extern void scePrintf(const char *format, ...);

typedef struct {
    int buf[0x100];
    int buf2[0x100];
    int unk800;
    int unk804;
    char cwd[0x80];
    int unk888;
    int unk88C;
    int unk890;
    int unk894;
} McCache;

/* The working directory of one port, inside its McCache entry. */
typedef struct {
    char cwd[0x898];
} McPortPath;

typedef struct {
    char magic[0x1C];
    char version[0xC];
    unsigned short pagesize;
    unsigned short pages_per_cluster;
    unsigned short pages_per_block;
    unsigned short unk2E;
    int clusters_per_card;
    int alloc_offset;
    int alloc_end;
    int root;
    int backup_block1;
    int backup_block2;
    int unk48;
    int unk4C;
    int ifc[32];
    int bad_blocks[32];
    unsigned char type;
    unsigned char flags;
    unsigned short unk152;
    int cluster_size;
    int fat_entries_per_cluster;
    int clusters_per_block;
    int form;
    int unk164;
    int unk168;
    int unk16C;
    int max_allocatable;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
} McSuperblock;

typedef struct {
    unsigned char zero, sec, min, hour, day, month;
    unsigned short year;
} McDate;

typedef struct {
    char b[0x20];
} McName;

typedef struct {
    unsigned short mode, pad;
    int size;
    McDate created;
    int cluster, index;
    McDate modified;
    int unk20;
    char unk24[0x1C];
    McName name;
    unsigned char unk60;
    char rest[0x19F];
} McEntry;

/* The same directory entry with a UTF-16-aligned name, which format's short copies depend on. */
typedef struct {
    unsigned short mode, pad;
    int size;
    McDate created;
    int cluster, index;
    McDate modified;
    int unk20;
    char unk24[0x1C];
    short name[0x10];
    char rest[0x1A0];
} McRootEntry;

extern McPortPath D_00268850[];
extern McSuperblock D_00211F98[];
extern McCache D_00268048[];
extern char D_00269180[]; /* the directory entry buffer */

/* The library's strings. match: constant and 8-byte aligned, as the literals they were, which gcc's copies depend on. */
#define STRING_ALIGN __attribute__((aligned(8)))
extern const char D_00223430[] STRING_ALIGN; /* "." */
extern const char D_00223438[] STRING_ALIGN; /* ".." */
extern const char D_00223448[] STRING_ALIGN; /* "/" */
extern const char D_00223450[] STRING_ALIGN; /* "Sony PS2 Memory Card Format" */
extern const char D_00223470[] STRING_ALIGN; /* " 1.2.0.0" */
extern const char D_00223480[] STRING_ALIGN; /* "libmc2: Fatal Error [%08x]\n" */

char *_strtok(char *str, const char *delim);
int _get_dir_nest(char *s);
int _fat_chain_trace(int port, int cluster);
int _sceMcCoreGetConnection(int port);
int _sceMcCoreReadClock(int port, void *clock);
int _sceMcpReadCardSpec(int port, int *info);
int _sceMcpReadSysInfo(int port);
int _sceMcpWriteSysInfo(int port);
int _sceMcpMakeSpecoutBlock(int port, int *info, int *bad_blocks);
int _sceMcpIsSpeckOutBlock(int port, int block);
int _sceMcpIsSpeckOutClust(int port, int cluster);
int _sceMcpWriteClust(int port, void *buf, int cluster, int count);
int _sceMcpReadUserClust(int port, void *buf, int cluster, int count);
int _sceMcpWriteUserClust(int port, void *buf, int cluster, int count);
int _sceMcpFlushCache(int port);
int _sceMcFatCheckPath(int port, char *path, char *out);
int _sceMcFatSearchFile(int port, char *path, McEntry *out, int *parent, int *index);
int _sceMcFatGetNextClust(int port, int cluster, int *err);
int _sceMcFatWriteFatData(int port, int cluster, int value, int *err);
int _sceMcFatFlushFatCache(int port);
int _GetFreeEntrySize(int port, unsigned int cluster, int count, int *err);
int _CreateEntry(int port, McEntry *entry, int cluster, int skip, int *err);
int _SetEntryByPos(int port, McEntry *entry, int cluster, int index);

/* Turns a value from the console's clock into an ordinary number. In that form the tens digit and the units digit
   each take one half of a byte, so the byte programmers write 0x59 is 59. The card code calls it when it stamps a
   save with the date (creating, writing and formatting).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static __inline__ int bcd_to_int(unsigned int v) {
    int tens = (v >> 4) * 10;
    return tens + (v & 15);
}

int _sceMcFatReadFatData(int port, int cluster, int *err);

/* Finds a free block on a card, for a file that is growing. In: `port`, the card; `err`, where to put an error code.
   Out: the block's number; error 0x8101001C when the card is full.
   Creating a file, writing a file, adding a folder entry and formatting call it.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatGetFreeClust
int _sceMcFatGetFreeClust(int port, int *err) {
    McSuperblock *sb = &D_00211F98[port];
    int i;

    *err = 0;
    /* Search the "which block follows which" table from where the last search stopped. An entry without the "in use"
       mark (0x80000000 added to it) is free. */
    for (;;) {
        for (i = D_00268048[port].unk890; i < sb->max_allocatable; i++) {
            int entry = _sceMcFatReadFatData(port, i, err);

            if (*err) {
                return 0;
            }
            if (!(entry & 0x80000000)) {
                *err = 0;
                D_00268048[port].unk890 = i;
                return i;
            }
        }
        /* Nothing found from there: go round once more from the start. Nothing again: the card is full. */
        if (D_00268048[port].unk890 == 0) {
            break;
        }
        D_00268048[port].unk890 = 0;
    }
    *err = 0x8101001C;
    return 0;
}

/* Counts how many blocks (clusters, 1,024 bytes each) are free on a memory card. The save screens show this as the
   room left. In: `port`, the card; `err`, where to put an error code. Out: the count.
   Looking at a card, creating a file and writing a file call it.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatGetFreeClustSize
int _sceMcFatGetFreeClustSize(int port, int *err) {
    McSuperblock *sb = &D_00211F98[port];
    int i;
    int count = 0;

    *err = 0;
    for (i = D_00268048[port].unk890; i < sb->max_allocatable; i++) {
        int entry = _sceMcFatReadFatData(port, i, err);

        if (*err) {
            return 0;
        }
        if (!(entry & 0x80000000)) {
            count++;
        }
    }
    return count;
}

/* Turns a file name into a full path on the card, starting from the current folder and working out "." (here) and ".."
   (up one). In: `port`, the card; `path`, the name as given; `out`, where the full path goes. Out: 1, or 0 when the
   name is 128 characters or more or climbs above the top folder.
   Most file jobs call it first (listing, renaming, and the others).
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _make_path
int _make_path(int port, char *path, char *out) {
    char *token;

    if (strlen(path) >= 0x80u) {
        return 0;
    }
    /* Step 1. Start from the current folder, or from the top when the name begins with "/". */
    strcpy(out, D_00268850[port].cwd);
    if (*path == '/') {
        __builtin_memcpy(out, D_00223448, 2);
        token = _strtok(path + 1, D_00223448);
    } else {
        token = _strtok(path, D_00223448);
    }
    /* Step 2. Take the name one piece at a time. "." changes nothing; ".." removes the last folder; anything else is
       added with a "/" after it. */
    while (token) {
        if (strcmp(token, D_00223430) == 0) {
            token = _strtok(0, D_00223448);
        } else if (strcmp(token, D_00223438) == 0) {
            char *slash;

            out[strlen(out) - 1] = 0;
            slash = strrchr(out, '/');
            if (!slash) {
                return 0;
            }
            slash[1] = 0;
            token = _strtok(0, D_00223448);
        } else {
            strcat(out, token);
            strcat(out, D_00223448);
            token = _strtok(0, D_00223448);
        }
    }
    /* Step 3. Take off the last "/", unless the path is just "/". */
    if (strcmp(out, D_00223448) != 0) {
        *strrchr(out, '/') = 0;
    }
    return 1;
}

/* Formats a memory card: wipes its contents and lays down an empty file system. This is the worker behind "format" on
   the save screens.
   In: `port`, the card. Out: 0 when formatted. 0x81010013 nothing plugged in. 0x8101006F card error. 0x81019001 the
   card cannot be laid out.
   Step map: (1) forget the old card and read its measurements; (2) find its bad blocks; (3) write a new header; (4)
   lay out the "which block follows which" table; (5) mark every usable block free; (6) make the top folder; (7) write
   everything out.
   The card worker (basic_thread) runs it for the "format" job, when the player formats a card from the save screens.
   Name: Sony's, from Viewtiful Joe's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatFormat
int _sceMcFatFormat(int port) {
    int info[3];
    unsigned char rtc[8];
    int err;
    McSuperblock *sb = &D_00211F98[port];
    McRootEntry *ent;
    int i, j, k, r, cl, fat_clusters, ifc_clusters, limit, block_clusters, n;

    /* Step 1. Something must be plugged in. Forget everything remembered about the card, read its measurements and its
       old header. */
    if (!_sceMcCoreGetConnection(port)) {
        return 0x81010013;
    }
    D_00268048[port].unk894 = 0;
    D_00268048[port].unk800 = -1;
    D_00268048[port].unk804 = -1;
    D_00268048[port].unk890 = 0;
    __builtin_memcpy(D_00268048[port].cwd, D_00223448, 2);
    if (!_sceMcpReadCardSpec(port, info)) {
        goto fail;
    }
    if (!_sceMcpReadSysInfo(port)) {
        goto fail;
    }
    /* Step 2. A card that was never formatted has no list of bad blocks: scan it and make one. */
    if (Libc_Strncmp(sb->magic, D_00223450, 0x1B)) {
        for (i = 0; i < 32; i++) {
            sb->bad_blocks[i] = -1;
        }
        if (!_sceMcpMakeSpecoutBlock(port, info, sb->bad_blocks)) {
            goto fail;
        }
    }
    /* Step 3. Start a new header: the format's name and version, the page and block sizes, and empty settings. */
    memset(sb, 0, 0x28);
    __builtin_memcpy(sb->magic, D_00223450, 28);
    strcat(sb->magic, D_00223470);
    sb->pagesize = info[0];
    sb->pages_per_cluster = 0x400 / info[0];
    sb->pages_per_block = info[1];
    sb->unk2E = 0xFF00;
    sb->clusters_per_card = info[2] / sb->pages_per_cluster;
    sb->type = 2;
    sb->flags = 0x2B;
    sb->cluster_size = 0x400;
    sb->fat_entries_per_cluster = 0x100;
    sb->root = 0;
    sb->unk48 = 0;
    sb->unk4C = 0;
    sb->max_allocatable = 0;
    sb->clusters_per_block = sb->pages_per_block / sb->pages_per_cluster;
    sb->unk164 = 0;
    sb->unk168 = 0;
    sb->unk16C = 0;
    sb->unk174 = -1;
    sb->unk178 = -1;
    sb->unk17C = -1;
    sb->unk180 = -1;
    /* The last two good erase-blocks are kept back as spares for safe writing. */
    sb->backup_block1 = info[2] / info[1] - 1;
    while (_sceMcpIsSpeckOutBlock(port, sb->backup_block1)) {
        sb->backup_block1--;
    }
    sb->backup_block2 = sb->backup_block1 - 1;
    while ((r = _sceMcpIsSpeckOutBlock(port, sb->backup_block2))) {
        sb->backup_block2--;
    }
    /* Step 4. Work out how many blocks the table needs, and how many blocks are needed to list where the table's
       blocks are. Give each a good block, skipping bad ones, and write empty table blocks. */
    fat_clusters = (sb->clusters_per_card * 4 - 1) / 1024 + 1;
    ifc_clusters = (fat_clusters * 4 - 1) / 1024 + 1;
    block_clusters = info[1] * info[0] / 1024;
    if (ifc_clusters > 32) {
        ifc_clusters = 32;
        fat_clusters = 0x2000;
    }
    cl = block_clusters;
    memset(sb->ifc, 0, 0x80);
    for (i = 0; i < ifc_clusters; i++) {
        do {
            r = _sceMcpIsSpeckOutClust(port, cl);
            if (r == 1) {
                cl++;
            }
        } while (r);
        sb->ifc[i] = cl++;
    }
    j = 0;
    k = 0;
    for (i = 0; i < 256; i++) {
        D_00268048[port].buf[i] = -1;
    }
    for (i = 0; i < 256; i++) {
        D_00268048[port].buf2[i] = -1;
    }
    for (i = fat_clusters - 1; i >= 0; i--, cl++) {
        while (_sceMcpIsSpeckOutClust(port, cl)) {
            cl++;
        }
        if (!_sceMcpWriteClust(port, D_00268048[port].buf2, cl, 1)) {
            goto fail;
        }
        D_00268048[port].buf[j++] = cl;
        if (j >= 0x100 || i == 0) {
            if (!_sceMcpWriteClust(port, D_00268048[port].buf, sb->ifc[k++], 1)) {
                goto fail;
            }
            for (j = 0; j < 256; j++) {
                D_00268048[port].buf[j] = -1;
            }
            j = 0;
        }
    }
    /* Step 5. Everything after the table is the area for files. Mark each good block there "free" and each bad one
       "bad". */
    sb->alloc_offset = cl;
    n = 0;
    sb->alloc_end = sb->backup_block2 * sb->pages_per_block / sb->pages_per_cluster - cl;
    limit = sb->clusters_per_card / 1000 * 1000 + 1;
    for (i = 0; i < sb->alloc_end; i++, cl++) {
        if (n == limit) {
            sb->max_allocatable = cl - sb->alloc_offset;
        }
        if (_sceMcpIsSpeckOutClust(port, cl) == 1) {
            _sceMcFatWriteFatData(port, i, -3, &err);
            if (err) {
                return err;
            }
        } else {
            if (n == 0) {
                sb->alloc_offset = cl;
            }
            _sceMcFatWriteFatData(port, i, 0x7FFFFFFF, &err);
            if (err) {
                return err;
            }
            n++;
        }
    }
    sb->alloc_end = sb->backup_block2 * sb->pages_per_block / sb->pages_per_cluster - sb->alloc_offset;
    /* The first free block must be block 0; it becomes the top folder. */
    cl = _sceMcFatGetFreeClust(port, &err);
    if (err) {
        return err;
    }
    if (cl) {
        scePrintf(D_00223480, cl);
        return 0x81019001;
    }
    /* Step 6. Read the clock and build the top folder's two entries, "." and "..", with today's date. Write them to
       block 0 and mark block 0 as the end of its chain. */
    _sceMcCoreReadClock(port, rtc);
    ent = (McRootEntry *)D_00269180;
    memset(ent, 0, 0x200);
    ent->mode = 0x8427;
    ent->created.year = bcd_to_int(rtc[7]) + 2000;
    ent->created.month = bcd_to_int(rtc[6]);
    ent->created.day = bcd_to_int(rtc[5]);
    ent->created.hour = bcd_to_int(rtc[3]);
    ent->created.min = bcd_to_int(rtc[2]);
    ent->created.sec = bcd_to_int(rtc[1]);
    ent->pad = 0;
    ent->created.zero = 0;
    ent->size = 2;
    ent->modified = ent->created;
    __builtin_memcpy(ent->name, D_00223430, 2);
    ent->cluster = 0;
    ent->index = 0;
    ent->unk20 = 0;
    ent++;
    memset(ent, 0, 0x200);
    ent->mode = 0xA426;
    ent->created.year = bcd_to_int(rtc[7]) + 2000;
    ent->created.month = bcd_to_int(rtc[6]);
    ent->created.day = bcd_to_int(rtc[5]);
    ent->created.hour = bcd_to_int(rtc[3]);
    ent->created.min = bcd_to_int(rtc[2]);
    ent->created.sec = bcd_to_int(rtc[1]);
    ent->pad = 0;
    ent->created.zero = 0;
    ent->size = 0;
    ent->modified = ent->created;
    ent->cluster = 0;
    ent->index = 0;
    ent->unk20 = 0;
    __builtin_memcpy(ent->name, D_00223438, 3);
    r = _sceMcpWriteUserClust(port, D_00269180, 0, 1);
    if (!r) {
        goto fail;
    }
    _sceMcFatWriteFatData(port, 0, -1, &err);
    if (err) {
        return err;
    }
    /* Step 7. Write the data, the table and the header to the card, and note the card as formatted. */
    if (!_sceMcpFlushCache(port)) {
        goto fail;
    }
    if (!_sceMcFatFlushFatCache(port)) {
        goto fail;
    }
    if (!_sceMcpWriteSysInfo(port)) {
    fail: /* every failed check above ends here (code note: placed as in the original) */
        return 0x8101006F;
    }
    D_00268048[port].unk88C = 1;
    D_00268048[port].unk888 = 0;
    return 0;
}

/* Creates a file or a folder on a memory card. This is the worker behind making a new save.
   In: `port`, the card; `path`; `mode`, the entry's mode, its on-off settings (0 for an ordinary file).
   Out: 0 when created. 0x81019004 when a folder is asked for inside another folder (the card allows one level).
   0x81010017 when the folder already holds 20 entries. 0x8101001C when the card is full. 0x8101006F on a card error.
   0x81010011 when the name already exists.
   Step map: (1) checks; (2) is there room; (3) for a folder, take a block; (4) build the entry with today's date and
   put it in its folder; (5) for a folder, write its "." and ".." entries; (6) write everything out.
   The card worker (basic_thread) runs it for the "create a file" and "make a folder" jobs.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatCreateFile
int _sceMcFatCreateFile(int port, char *path, int mode) {
    McEntry parent;
    McEntry ent;
    char full[0x80];
    unsigned char rtc[8];
    int err;
    int root;
    int count;
    int free;
    int cl;
    int dir;
    int index;
    McEntry *p;

    /* Step 1. The card must be usable and the name good. */
    err = _sceMcFatCheckPath(port, path, full);
    if (err) {
        return err;
    }
    mode = mode ? mode : 0x8417;
    dir = mode & 0x20;
    /* A folder may only be made in the top folder. */
    if (dir && _get_dir_nest(full) >= 2) {
        return 0x81019004;
    }
    root = _get_dir_nest(full) == 1;
    /* The name must not exist yet; the search then reports the folder it would go in. */
    err = _sceMcFatSearchFile(port, full, &parent, 0, 0);
    if (err != 0x81010002) {
        return err;
    }
    //! @bug `count` is read here before it is assigned
    if (!root && parent.size - count >= 20) {
        return 0x81010017;
    }
    /* Step 2. Count the free blocks, and whether the parent folder still has an unused place. A folder needs two
       blocks' worth, a file one. */
    free = _sceMcFatGetFreeClustSize(port, &err);
    if (err) {
        return err;
    }
    count = _GetFreeEntrySize(port, parent.cluster, parent.size, &err);
    if (err) {
        return err;
    }
    {
        int required = dir ? 2 : 1;

        free += (err < count);
        if (free < required) {
            return 0x8101001C;
        }
    }
    /* Step 3. For a folder, take a free block and mark it as the end of its own chain. */
    if (dir) {
        cl = _sceMcFatGetFreeClust(port, &err);
        if (err) {
            return err;
        }
        _sceMcFatWriteFatData(port, cl, -1, &err);
        if (err) {
            return err;
        }
    }
    /* Step 4. Read the clock and build the entry: mode, dates, first block, size and name. Put it in the parent
       folder. */
    _sceMcCoreReadClock(port, rtc);
    memset(&ent, 0, 0x200);
    ent.mode = mode;
    ent.created.month = bcd_to_int(rtc[6]);
    ent.created.year = bcd_to_int(rtc[7]) + 2000;
    ent.created.day = bcd_to_int(rtc[5]);
    ent.created.hour = bcd_to_int(rtc[3]);
    ent.created.min = bcd_to_int(rtc[2]);
    ent.created.sec = bcd_to_int(rtc[1]);
    ent.pad = 0;
    ent.created.zero = 0;
    ent.cluster = dir ? cl : -1;
    ent.modified = ent.created;
    ent.size = dir ? 2 : 0;
    ent.index = 0;
    ent.unk20 = 0;
    __builtin_memcpy(ent.name.b, strrchr(full, '/') + 1, 32);
    index = _CreateEntry(port, &ent, parent.cluster, parent.size, &err);
    if (index < 0) {
        return err;
    }
    /* Step 5. For a folder, build its first two entries, "." and "..", and write them to its block. */
    if (dir) {
        p = (McEntry *)D_00269180;
        memset(p, 0, 0x200);
        p->mode = 0x8427;
        p->created.month = bcd_to_int(rtc[6]);
        p->created.year = bcd_to_int(rtc[7]) + 2000;
        p->created.day = bcd_to_int(rtc[5]);
        p->created.hour = bcd_to_int(rtc[3]);
        p->created.min = bcd_to_int(rtc[2]);
        p->created.sec = bcd_to_int(rtc[1]);
        p->pad = 0;
        p->modified = p->created;
        p->index = index;
        __builtin_memcpy(p->name.b, D_00223430, 2);
        p->size = 0;
        p->cluster = 0;
        p++;
        memset(p, 0, 0x200);
        p->mode = 0x8427;
        p->created.year = bcd_to_int(rtc[7]) + 2000;
        p->created.month = bcd_to_int(rtc[6]);
        p->created.day = bcd_to_int(rtc[5]);
        p->created.hour = bcd_to_int(rtc[3]);
        p->created.min = bcd_to_int(rtc[2]);
        p->created.sec = bcd_to_int(rtc[1]);
        p->created.zero = 0;
        p->pad = 0;
        p->modified = p->created;
        p->size = 0;
        p->cluster = 0;
        p->index = 0;
        p->unk20 = 0;
        __builtin_memcpy(p->name.b, D_00223438, 3);
        if (!_sceMcpWriteUserClust(port, D_00269180, ent.cluster, 1)) {
            return 0x8101006F;
        }
    }
    /* Step 6. Write the table and the data held in memory to the card. */
    if (!_sceMcFatFlushFatCache(port)) {
        return 0x8101006F;
    }
    if (_sceMcpFlushCache(port) == 0) {
        return 0x8101006F;
    }
    return err;
}

/* Writes data into a file on a memory card. This is the worker behind saving the game.
   In: `port`, the card; `path`, the file; `data`, the bytes; `off`, where in the file to start; `len`, how many bytes.
   Out: `len` when written. 0x8101000D when the file may not be written. 0x81010002 when the path is a folder.
   0x81010016 when the start is past the file's end. 0x8101001C when the card is full. 0x81019002 when the entry is
   damaged. 0x8101006F on a card error.
   Step map: (1) checks; (2) is there room for the new blocks; (3) an empty file gets its first block; (4) write block
   by block, adding blocks at the chain's end; (5) write everything out, then set the size and date.
   The card worker (basic_thread) runs it for the "write a file" job.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/mc2fat/mc2fat.c _sceMcFatWriteFile
int _sceMcFatWriteFile(int port, char *path, char *data, int off, int len) {
    McEntry st;
    char full[0x80];
    unsigned char rtc[8];
    int parent, index;
    int err;
    int io;
    int total;
    int position;
    int n;
    int cl;
    int old;
    int need;
    int have;
    int sum;
    char *p;
    char *cache;

    /* Step 1. The card must be usable and the name good; find the file. */
    err = _sceMcFatCheckPath(port, path, full);
    if (err) {
        return err;
    }
    err = _sceMcFatSearchFile(port, full, &st, &parent, &index);
    if (err != 0x81010011) {
        return err;
    }
    /* The entry must be a plain, writable file, and the start must lie inside it. */
    if (st.unk60) {
        return 0x81019002;
    }
    {
        int type = st.mode & 0xF000;

        if (type != 0x8000 && type != 0xA000) {
            return 0x81019002;
        }
    }
    {
        int kind = st.mode & 0xF00;

        if (kind != 0x400 && kind != 0) {
            return 0x81019002;
        }
    }
    if (!(st.mode & 2)) {
        return 0x8101000D;
    }
    if (st.mode & 0x20) {
        return 0x81010002;
    }
    if (st.size < off) {
        return 0x81010016;
    }
    /* Step 2. How many blocks the file needs after the write, and how many it has. If more are needed, there must be
       that many free. */
    need = (off + len + 0x3FF) / 0x400;
    have = _fat_chain_trace(port, st.cluster);
    if (have < 0) {
        return have;
    }
    if (have < need) {
        int space = _sceMcFatGetFreeClustSize(port, &err);

        if (err) {
            return err;
        }
        if (space < need - have) {
            return 0x8101001C;
        }
    }
    /* Step 3. A file with no block yet: take a free one, set the date, write the entry back and write everything out. */
    if (st.cluster == -1) {
        cl = _sceMcFatGetFreeClust(port, &err);
        if (err) {
            return err;
        }
        _sceMcFatWriteFatData(port, cl, -1, &err);
        if (err) {
            return err;
        }
        st.cluster = cl;
        _sceMcCoreReadClock(port, rtc);
        //! @bug `position` is read here before it is first assigned
        st.size = st.size < position ? position : st.size;
        st.modified.month = bcd_to_int(rtc[6]);
        st.modified.year = bcd_to_int(rtc[7]) + 2000;
        st.modified.day = bcd_to_int(rtc[5]);
        st.modified.hour = bcd_to_int(rtc[3]);
        st.modified.min = bcd_to_int(rtc[2]);
        st.modified.sec = bcd_to_int(rtc[1]);
        err = _SetEntryByPos(port, &st, parent, index);
        if (err) {
            return err;
        }
        io = _sceMcFatFlushFatCache(port);
        if (!io) {
            goto fail;
        }
        io = _sceMcpFlushCache(port);
        if (!io) {
            goto fail;
        }
    }
    /* Step 4. Walk the file's chain. Blocks before the start point are skipped. A last block that is only partly
       overwritten is read first, so the rest of it is kept. Copy the data in and write the block. */
    p = data;
    cache = D_00269180;
    total = len;
    cl = st.cluster;
    position = off;
    for (;;) {
        if (off < 0x400) {
            sum = off + len;
            if (sum < 0x400) {
                if (position < st.size) {
                    io = _sceMcpReadUserClust(port, D_00269180, cl, 1);
                    if (!io) {
                        goto fail;
                    }
                }
            }
            n = 0x400 - off;
            if (n < len) {
                {
                    char *dst = (char *)off; /* code note: written in the original's order of adding */

                    dst += (unsigned int)cache;
                    memcpy(dst, p, n);
                }
                io = _sceMcpWriteUserClust(port, cache, cl, 1);
                if (!io) {
                    goto fail;
                }
                p += n;
                len = sum - 0x400;
                position = position - off + 0x400;
                off = 0;
            } else {
                {
                    char *dst = (char *)off; /* match: as above */

                    dst += (unsigned int)cache;
                    memcpy(dst, p, len);
                }
                io = _sceMcpWriteUserClust(port, cache, cl, 1);
                if (!io) {
                    goto fail;
                }
                position += len;
                goto finished;
            }
        }
        /* Move to the next block. At the end of the chain, take a free block and link it on. */
        old = cl;
        cl = _sceMcFatGetNextClust(port, old, &io);
        if (io) {
            return io;
        }
        if (cl == -1) {
            cl = _sceMcFatGetFreeClust(port, &err);
            if (err) {
                return err;
            }
            _sceMcFatWriteFatData(port, cl, -1, &err);
            if (err) {
                return err;
            }
            _sceMcFatWriteFatData(port, old, cl | 0x80000000, &err);
            if (err) {
                return err;
            }
        }
        off = off ? off - 0x400 : off;
        cl &= 0x7FFFFFFF;
        continue;
    }
/* Step 5. Write the table and the data held in memory to the card. */
finished:
    io = _sceMcFatFlushFatCache(port);
    if (!io) {
        return 0x8101006F;
    }
    io = _sceMcpFlushCache(port);
    if (!io) {
        return 0x8101006F;
    }
    /* Read the clock; raise the file's size if it grew; mark it as changed; set its date; write the entry back. */
    _sceMcCoreReadClock(port, rtc);
    st.size = st.size < position ? position : st.size;
    st.mode |= 0x80;
    st.modified.year = bcd_to_int(rtc[7]) + 2000;
    st.modified.month = bcd_to_int(rtc[6]);
    st.modified.day = bcd_to_int(rtc[5]);
    st.modified.hour = bcd_to_int(rtc[3]);
    st.modified.min = bcd_to_int(rtc[2]);
    st.modified.sec = bcd_to_int(rtc[1]);
    err = _SetEntryByPos(port, &st, parent, index);
    if (!err) {
        goto last;
    }
    return err;
/* Any card error on the way ends here. */
fail:
    return 0x8101006F;
/* The entry is written: write it out to the card and report the bytes written. */
last: /* success ends here (code note: placed after the error return, as in the original) */
    io = _sceMcpFlushCache(port);
    return io ? total : 0x8101006F;
}
