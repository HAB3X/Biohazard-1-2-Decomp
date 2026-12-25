// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8C10_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8C10.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { unsigned char b[8]; } MCDate;
typedef struct { char b[32]; } MCName;
typedef struct {
    unsigned short mode, pad;
    int size;
    MCDate created;
    int cl, index;
    MCDate modified;
    int f20;
    char pad24[0x1c];
    MCName name;
    char rest[0x1a0];
} MCEnt;
extern MCEnt D_00269180[];
extern char D_00223430[];
extern int strcmp(const char*,const char*);
extern int delegate_libmc2_single_cluster_read_through_bulk_cache(int,void*,int,int);
extern int delegate_libmc2_buffered_single_cluster_write(int,void*,int,int);
extern int _sceMcFatGetNextClust(int,int,int*);
extern int _sceMcFatWriteFatData(int,int,int,int*);
extern int _sceMcFatGetFreeClust(int,int*);
extern int _GetEntryByPos(int,MCEnt*,int,int);
extern int _SetEntryByPos(int,MCEnt*,int,int);

/* Puts a new entry into a folder on a memory card. It takes the first unused place; when the folder's blocks are all
   full it adds a block to the folder. When the folder grows, it adds one to the entry count kept in the folder's own
   record. A folder other than the card's top folder holds at most 20 places (its "." and ".." entries included):
   when they are all taken, the new entry is refused with 0x81010017.
   In: `dev`, the card; `entry`, the new entry; `cl`, the folder's first block; `skip`, how many entries the folder
   has; `err`, where to put an error code. Out: the place the entry went to, or -1 with `err` set.
   Called by _sceMcFatCreateFile, when the game saves a new file or folder on a memory card.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B8C10.c _CreateEntry
int _CreateEntry(int dev, MCEnt *entry, int cl, int skip, int *err) {
    MCEnt buf;
    MCEnt parent;
    int root = cl == 0;
    int count = 0;
    int i;
    int old;
    int r;
    int pcl;
    MCEnt *p;
    parent.cl = -1;
    /* Go through the folder block by block; a block holds two entries. The folder's "." entry is remembered as it goes
       past: it says where the folder's own record is. An unused place, or the first place past the last entry, takes
       the new entry. */
    for (;;) {
        if (!delegate_libmc2_single_cluster_read_through_bulk_cache(dev,D_00269180,cl,1)) { *err=0x8101006f; return -1; }
        for (i=0,p=D_00269180;i<2;i++,p++,count++) {
            if (p->mode & 1) {
                if (!strcmp(p->name.b,D_00223430)) parent=*p;
            }
            if (!(p->mode & 0x8000) || skip==0) {
                *p=*entry;
                if (!delegate_libmc2_buffered_single_cluster_write(dev,D_00269180,cl,1)) { *err=0x8101006f; return -1; }
                if (skip) { *err=0; goto success; }
                pcl = parent.cl;
                if (pcl == -1) { *err = 0x81019002; return -1; }
                goto update;
            }
            skip -= skip>0;
        }
        if (!root && count>=20) { *err=0x81010017; return -1; }
        old=cl;
        cl=_sceMcFatGetNextClust(dev,old,err);
        if (*err) return -1;
        if (cl == -1) {
            cl=_sceMcFatGetFreeClust(dev,err);
            if (*err) return -1;
            _sceMcFatWriteFatData(dev,old,cl|0x80000000,err);
            if (*err) return -1;
            _sceMcFatWriteFatData(dev,cl,-1,err);
            if (*err) return -1;
            p=D_00269180;
            *p=*entry;
            p[1].mode=0;
            if (!delegate_libmc2_buffered_single_cluster_write(dev,D_00269180,cl,1)) { *err=0x8101006f; return -1; }
            /* @bug: the error code is returned as a place, and *err stays 0. */
            if (parent.cl == -1) return 0x81019002;
            pcl = parent.cl;
        update:
            r = _GetEntryByPos(dev, &buf, pcl, parent.index);
            if (r) goto fail;
            buf.size++;
            r = _SetEntryByPos(dev, &buf, parent.cl, parent.index);
            if (r == 0) { *err = 0; goto success; }
        fail:
            *err = r;
            return -1;
        success:
            return count;
        }
        cl = cl & 0x7fffffff;
    }
}
