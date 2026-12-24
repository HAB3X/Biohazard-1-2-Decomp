// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B9F10_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B9F10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "sdk/libmc2.h"
#define D_004AC220 f2_D_00229FD0
#define _SetEntryByPos func_00184770
#define _sceMcFatFlushFatCache func_001829E0
#define _sceMcFatGetDir func_00186208
#define _sceMcFatGetNextClust func_00182B88
#define _sceMcFatSearchFile func_00184320
#define _sceMcFatWriteFatData func_00182C38
#define func_002B8188 func_00184048
#define func_002B9F10 func_00185EB0
#define func_002BAD48 func_00186E48
typedef struct { unsigned char zero,sec,min,hour,day,month; unsigned short year; } MCDate;
typedef struct { unsigned short mode,pad; int size; MCDate created; unsigned int cl; int index; MCDate modified; int f20; char pad24[0x3c]; unsigned char extra; char rest[0x1af]; } MCEnt;
extern const char D_004AC220[];
extern void Libc_Strcpy(char *, char *) __asm__("strcpy");
extern char *Libc_Strcat(char *, const char *) __asm__("strcat");
extern int func_002B8188(int,char*,char*);
extern int _sceMcFatSearchFile(int,char*,MCEnt*,int*,int*);
extern int _sceMcFatGetDir(int,char*,int,int,int,int*);
extern int _SetEntryByPos(int,MCEnt*,int,int);
extern int _sceMcFatWriteFatData(int,unsigned int,unsigned int,int*);
extern unsigned int _sceMcFatGetNextClust(int,unsigned int,int*);
extern int _sceMcFatFlushFatCache(int);
extern int func_002BAD48(int);
extern int func_00183FA0(int);

/* Deletes a file, or an empty folder, from a memory card. This is the worker behind "delete save".
   In: `dev`, the card; `path`. Out: 0 when deleted. 0x8101000D when the entry may not be written. 0x8101005A when a
   folder is not empty. 0x8101006F on a card error. Other codes from the search.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B9F10.c func_002B9F10
int func_002B9F10(int dev, char *path) {
    MCEnt st;
    char full[0x80];
    char tmp[0x80];
    int parent, index;
    int cnt;
    int err;
    unsigned int cur, cl;
    /* Step 1. The card must be usable. */
    err = func_00183FA0(dev);
    if (err) {
        return err;
    }
    /* Step 2. Turn the path into a full one and find the entry. */
    err = func_002B8188(dev, path, full);
    if (err) {
        return err;
    }
    err = _sceMcFatSearchFile(dev, full, &st, &parent, &index);
    if (err != 0x81010011) {
        return err;
    }
    /* Step 3. An entry that may not be written cannot be deleted. */
    if (!(st.mode & 2)) {
        return 0x8101000D;
    }
    /* Step 4. A folder must be empty: listing it must show only "." and "..". */
    if (st.mode & 0x20) {
        Libc_Strcpy(tmp, full);
        Libc_Strcat(tmp, D_004AC220);
        err = _sceMcFatGetDir(dev, tmp, 0, -1, 0, &cnt);
        if (err) {
            return err;
        }
        if (cnt > 2) {
            return 0x8101005A;
        }
    }
    /* Step 5. Mark the entry as unused in its folder and write that out. */
    st.mode ^= 0x8000;
    err = _SetEntryByPos(dev, &st, parent, index);
    if (err) {
        return err;
    }
    if (!func_002BAD48(dev)) {
        return 0x8101006F;
    }
    /* Step 6. Free the file's blocks: walk its chain, clearing the "in use" bit of each block, until the chain's end. */
    if (st.cl == 0xFFFFFFFF) {
        return 0;
    }
    cl = st.cl;
    while (1) {
        cur = cl;
        cl = _sceMcFatGetNextClust(dev, cur, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFD) {
            break;
        }
        if (!(cl & 0x80000000)) {
            break;
        }
        _sceMcFatWriteFatData(dev, cur, cl ^ 0x80000000, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFF) {
            break;
        }
        cl &= 0x7FFFFFFF;
    }
    /* Step 7. Write the table and the data held in memory back to the card, and note that free blocks may now start
       lower. */
    if (!_sceMcFatFlushFatCache(dev)) {
        return 0x8101006F;
    }
    if (!func_002BAD48(dev)) {
        return 0x8101006F;
    }
    D_002772C8[dev].unk890 = 0;
    return 0;
}
