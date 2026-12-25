// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B96D0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B96D0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { unsigned short mode; unsigned short pad; int size; int f8; int fC; int cl; char pad2[0x1EC]; } MC2Dirent;
extern char D_00269180[];
extern void *memcpy(void *, const void *, unsigned int);
extern int func_00183D48(int, char *, char *);
extern int _sceMcFatSearchFile(int, char *, MC2Dirent *, int *, int *);
extern int delegate_libmc2_single_cluster_read_through_bulk_cache(int, void *, int, int);
extern int _sceMcFatGetNextClust(int, int, int *);

/* Reads part of a file from a memory card. This is the worker behind loading a save.
   In: `idx`, the card; `path`, the file; `buf`, where to put the data; `off`, where in the file to start; `len`, how
   many bytes (0 for "to the end"). Out: how many bytes were read, or an error code: 0x8101000D the file may not be
   read, 0x81010002 it is a folder, 0x81010016 the start is past the end, 0x8101006F card error, 0x81019002 the file's
   chain of blocks is broken.
   The card worker (basic_thread) runs it for the "read a file" job.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B96D0.c _sceMcFatReadFile
int _sceMcFatReadFile(int idx, char *path, char *buf, int off, int len) {
    MC2Dirent st;
    char full[0x80];
    int err;
    int r;
    int total;
    int cl;
    int n;
    char *p;

    /* Step 1. Turn the path into a full one and find the file. */
    r = func_00183D48(idx, path, full);
    if (r) return r;
    /* @bug: err has no value yet; the search's own result is lost. */
    if (_sceMcFatSearchFile(idx, full, &st, 0, 0) != 0x81010011) return err;
    /* Step 2. It must be readable, not protected, and not a folder; the start must lie inside it. */
    if (!(st.mode & 1)) return 0x8101000D;
    if (st.mode & 0x2000) return 0x8101000D;
    if (st.mode & 0x20) return 0x81010002;
    if (st.size < off) return 0x81010016;
    /* Step 3. Trim the length to what the file holds from the start point. */
    p = buf;
    if (len == 0) len = st.size - off;
    if (st.size < len + off) len = st.size - off;
    /* Step 4. Walk the file's chain of blocks, 1,024 bytes each. Blocks before the start point are skipped. From the
       block that holds the start point on, read the block and copy the wanted part out, until the length is used up. */
    cl = st.cl;
    total = len;
    while (len) {
        if (off < 0x400) {
            err = delegate_libmc2_single_cluster_read_through_bulk_cache(idx, D_00269180, cl, 1);
            if (!err) return 0x8101006F;
            n = 0x400 - off;
            if (n < len) {
                memcpy(p, D_00269180 + off, n);
                p += n;
                len = len + off - 0x400;
                off = 0;
            } else {
                memcpy(p, D_00269180 + off, len);
                break;
            }
        }
        /* Move to the next block in the chain. A chain that ends too soon is damage. */
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) return 0x81019002;
        if (off) off -= 0x400;
        cl &= 0x7FFFFFFF;
    }
    return total;
}
