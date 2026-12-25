// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > cri > not identified > func_0016BF90.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/cri_cvfs/func_0016BF90.c.
   The functions below compile to the same bytes as Outbreak's. The code uses Outbreak's names for them.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern enum CvFsOptCode {
    CVFS_OPT_SET_CUR_VOLUME = 1,
    CVFS_OPT_ADD_VOLUME = 2,
    CVFS_OPT_DEL_VOLUME = 3,
    CVFS_OPT_GET_NUM_FILES = 4,
    CVFS_OPT_GET_VOLUME_INFO = 5,
    CVFS_OPT_SET_DEF_VOL = 6,
    CVFS_OPT_IS_FULL_PATH = 100,
    CVFS_OPT_NUM_TR64_HIGH = 200,
    CVFS_OPT_NUM_TR64_LOW = 201,
    CVFS_OPT_FILE_SIZE64_HIGH = 202,
    CVFS_OPT_FILE_SIZE64_LOW = 203,
    CVFS_OPT_FILE_SIZE_EX64_HIGH = 204,
    CVFS_OPT_FILE_SIZE_EX64_LOW = 205,
    CVFS_OPT_FSYS64_INFO = 299,
    CVFS_OPT_FILE_SIZE_BY_HNDL = 300
};
typedef void (*CvFsErrFn)(void *obj, const char *msg, int code);
typedef void (*CvFsEntryErrFuncFn)(CvFsErrFn func, void *obj);
typedef int (*CvFsPathFn)(const char *path);
typedef int (*CvFsGetFreeSizeFn)(void);
typedef int (*CvFsOpenFn)(const char *fname, void *atr, int rw);
typedef void (*CvFsFdFn)(int fd);
typedef int (*CvFsFdIntFn)(int fd);
typedef int (*CvFsSeekFn)(int fd, int offset, int origin);
typedef int (*CvFsXferFn)(int fd, int nsct, void *buf);
typedef void (*CvFsSetSctLenFn)(int fd, int len);
typedef int (*CvFsGetNumFilesFn)(void);
typedef int (*CvFsLoadDirInfoFn)(const char *path, void *work, int nfile);
typedef int (*CvFsGetFileSizeExFn)(const char *path, int arg);
typedef int (*CvFsOptFn2)(int fd, int code, int arg);
typedef struct CvFsVtbl {
    void (*exec_server)(void);
    CvFsEntryErrFuncFn entry_err_func;
    CvFsPathFn get_file_size;
    CvFsGetFreeSizeFn get_free_size;
    CvFsOpenFn open;
    CvFsFdFn close;
    CvFsSeekFn seek;
    CvFsFdIntFn tell;
    CvFsXferFn req_rd;
    CvFsXferFn req_wr;
    CvFsFdFn stop_tr;
    CvFsFdIntFn get_stat;
    CvFsFdIntFn get_sct_len;
    CvFsSetSctLenFn set_sct_len;
    CvFsFdIntFn get_num_tr;
    CvFsPathFn change_dir;
    CvFsPathFn is_exist_file;
    CvFsGetNumFilesFn get_num_files;
    CvFsLoadDirInfoFn load_dir_info;
    CvFsFdIntFn get_max_byte_rate;
    CvFsPathFn make_dir;
    CvFsPathFn remove_dir;
    CvFsPathFn delete_file;
    CvFsGetFileSizeExFn get_file_size_ex;
    int (*opt_fn1)();
    CvFsOptFn2 opt_fn2;
} CvFsVtbl;
typedef struct CvFsOptPrm {
    void *prm[5];
} CvFsOptPrm;
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
const char D_0021DE40[] = "cvFsAddVolumeEx #1:illegal device name";
const char D_0021DE68[] = "cvFsAddVolumeEx #2:illegal volume name";
const char D_0021DE90[] = "cvFsAddVolumeEx #3:illegal image handle";
const char D_0021DEB8[] = "cvFsAddVolumeEx #3:device not found";
extern void cvFsError(const char *msg);
extern CvFsVtbl *getDevice(const char *devname);

/* Adds a volume to a device. (A device is a place files come from, such as the disc; a volume is a named file archive
   or disc image the device reads files from, and CRI's file layer can hold several.) It sends the device request 2
   (CVFS_OPT_ADD_VOLUME) with the three values below. Nothing in the game calls it. In: `devname`, the device's name;
   `volume`, the volume's name; `image`, the volume itself (the archive in memory); `option`, a value passed on to the
   device as it is. Out: the device's answer; -1 on an error (reported on the debug console, with the texts D_0021DE40
   to D_0021DEB8 above) or when the device has no function for requests.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: PES6 src/middleware/cri/cri_cvfs/func_0016BF90.c func_0016BF90 (the same bytes as this function, under the donor's name)
int cvFsAddVolumeEx(const char *devname, const char *volume, void *image, int option) {
    CvFsOptPrm arg;
    CvFsVtbl *vtbl;
    if (devname == 0) {
        cvFsError(D_0021DE40); /* "cvFsAddVolumeEx #1:illegal device name" */
        return -1;
    }
    if (volume == 0) {
        cvFsError(D_0021DE68); /* "cvFsAddVolumeEx #2:illegal volume name" */
        return -1;
    }
    if (image == 0) {
        cvFsError(D_0021DE90); /* "cvFsAddVolumeEx #3:illegal image handle" */
        return -1;
    }
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        cvFsError(D_0021DEB8); /* "cvFsAddVolumeEx #3:device not found" */
        return -1;
    }
    memset(&arg, 0, sizeof(arg));
    arg.prm[0] = image;
    arg.prm[1] = (void *)volume;
    arg.prm[2] = (void *)option;
    if (vtbl->opt_fn1 != 0) {
        return vtbl->opt_fn1(&arg, CVFS_OPT_ADD_VOLUME, 0, 0);
    }
    return -1;
}
