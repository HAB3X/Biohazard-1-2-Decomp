// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_0013B9B0_f2.c */
/* CRI HTCI host files: the extra requests.
   From a matched decomp.me scratch (decomp.me/scratch/W1ey5).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef signed int Sint32;
typedef struct HTS_CI_OBJ *HTS_CI;

Sint32 htci_filesize_lower(HTS_CI handl);
Sint32 htci_filesize_upper(HTS_CI handl);
Sint32 htci_getnumtr_lower(HTS_CI handl);
Sint32 htci_getnumtr_upper(HTS_CI handl);

/* The file system's questions (CvFsOptCode in include/cri/cri_cvfs.h). */
#define CVFS_OPT_NUM_TR64_HIGH 200        /* upper half of the bytes the last read brought */
#define CVFS_OPT_NUM_TR64_LOW 201         /* lower half of the same */
#define CVFS_OPT_FILE_SIZE64_HIGH 202     /* upper half of a file's size */
#define CVFS_OPT_FILE_SIZE64_LOW 203      /* lower half of a file's size */
#define CVFS_OPT_FILE_SIZE_EX64_HIGH 204  /* the same two, asked another way */
#define CVFS_OPT_FILE_SIZE_EX64_LOW 205
#define CVFS_OPT_FSYS64_INFO 299          /* "can you give sizes over 4 GB?" */

/* Answers the file layer's extra questions to the "host" file device (the one that reads from a developer's computer in
   place of the disc). The questions are the CVFS_OPT_ numbers defined just above this function. Sizes over 4 gigabytes
   do not fit in one answer, so the file layer asks for the upper and lower parts in turn. In: `handl`, the file record;
   `code`, the question. Out: the answer, 0 for any other question. File 1's copy is in htci.c. The file layer reaches
   it through the host device's table of functions.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME W1ey5.c dvCiOptFn1 (the same bytes as this function, under the donor's name)
Sint32 htCiOptFn1(HTS_CI handl, Sint32 code) {
    Sint32 result = 0;

    if (!handl) {
        return 0;
    }

    /* Both ways of asking for a size get the same answer. */
    switch (code) {
    case CVFS_OPT_NUM_TR64_HIGH:
        result = htci_getnumtr_upper(handl);
        break;
    case CVFS_OPT_NUM_TR64_LOW:
        result = htci_getnumtr_lower(handl);
        break;
    case CVFS_OPT_FILE_SIZE64_HIGH:
        result = htci_filesize_upper(handl);
        break;
    case CVFS_OPT_FILE_SIZE64_LOW:
        result = htci_filesize_lower(handl);
        break;
    case CVFS_OPT_FILE_SIZE_EX64_HIGH:
        result = htci_filesize_upper(handl);
        break;
    case CVFS_OPT_FILE_SIZE_EX64_LOW:
        result = htci_filesize_lower(handl);
        break;
    case CVFS_OPT_FSYS64_INFO:
        result = 1;
        break;
    }

    return result;
}
