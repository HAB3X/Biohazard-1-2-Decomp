// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002B96D0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B96D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define D_00513DC0 D_00278400
#define _sceMcFatGetNextClust func_00182B88
#define _sceMcFatReadFile func_001856C8
#define _sceMcFatSearchFile func_00184320
#define func_002B8188 func_00183FA0
#define func_002B8188b func_00184048
#define func_002BB2D0 func_00187390
/* _sceMcFatReadFile: libmc2 file read (read len bytes at off from path into buf). */
typedef struct { unsigned short mode; unsigned short pad; int size; int f8; int fC; int cl; char pad2[0x1EC]; } MC2Dirent;
extern char D_00513DC0[];
extern void *memcpy(void *, const void *, unsigned int);
extern int func_002B8188(int);
extern int func_002B8188b(int, char *, char *);
extern int _sceMcFatSearchFile(int, char *, MC2Dirent *, int *, int *);
extern int func_002BB2D0(int, void *, unsigned int, int);
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

/* Reads part of a file from a memory card. This is the worker behind loading a save.
   In: `idx`, the card; `path`, the file; `buf`, where to put the data; `off`, where in the file to start; `len`, how
   many bytes (0 for "to the end"). Out: how many bytes were read, or an error code: 0x8101000D the file may not be
   read, 0x81010002 it is a folder, 0x81010016 the start is past the end, 0x8101006F card error, 0x81019002 the file's
   chain of blocks is broken.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B96D0.c _sceMcFatReadFile
int _sceMcFatReadFile(int idx, char *path, char *buf, int off, int len) {
    MC2Dirent st;
    char full[0x80];
    int err;
    int r;
    int total;
    unsigned int cl;

    /* Step 1. The card must be usable. Turn the path into a full one and find the file. */
    r = func_002B8188(idx);
    if (r) {
        return r;
    }
    r = func_002B8188b(idx, path, full);
    if (r) {
        return r;
    }
    r = _sceMcFatSearchFile(idx, full, &st, 0, 0);
    if (r != 0x81010011) {
        return r;
    }
    /* Step 2. It must be readable, not protected, and not a folder; the start must lie inside it. */
    if (!(st.mode & 1)) {
        return 0x8101000D;
    }
    if (st.mode & 0x2000) {
        return 0x8101000D;
    }
    if (st.mode & 0x20) {
        return 0x81010002;
    }
    if (st.size < off) {
        return 0x81010016;
    }
    /* Step 3. Trim the length to what the file holds from the start point. */
    if (len == 0) {
        len = st.size - off;
    }
    if (st.size < len + off) {
        len = st.size - off;
    }
    /* Step 4. Walk the file's chain of blocks, 1,024 bytes each. Blocks before the start point are skipped. From the
       block that holds the start point on, read the block and copy the wanted part out, until the length is used up. */
    cl = st.cl;
    total = len;
    while (len) {
        if (off < 0x400) {
            err = func_002BB2D0(idx, D_00513DC0, cl, 1);
            if (!err) {
                return 0x8101006F;
            }
            if (0x400 - off < len) {
                memcpy(buf, D_00513DC0 + off, 0x400 - off);
                buf += 0x400 - off;
                len += off - 0x400;
                off = 0;
            } else {
                memcpy(buf, D_00513DC0 + off, len);
                break;
            }
        }
        /* Move to the next block in the chain. A chain that ends too soon is damage. */
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) {
            return err;
        }
        if (cl == 0xFFFFFFFF) {
            return 0x81019002;
        }
        cl &= 0x7FFFFFFF;
        if (off) {
            off -= 0x400;
        }
    }
    return total;
}
