/* BOTH GAMES | include > engine_files_and_disc_file_types.h */
#ifndef ENGINE_FILES_AND_DISC_FILE_TYPES_H
#define ENGINE_FILES_AND_DISC_FILE_TYPES_H

#include "common.h"

typedef struct {
    const char *name;
    s32 nameLen;
    void *buf;
    s32 bufSize;
} FsListParam;

typedef struct HddFile {
    char *name;         /* 0x0 */
    s32 discSize;       /* 0x4 */
    s32 hddSize;        /* 0x8 */
} HddFile;

/* The install job: one step of gHddInstallSteps a frame, by step. */
typedef struct {
    s32 step;           /* 0x00 */
    s32 copyStep;       /* 0x04: step within the copy of one file: open, copy a block, close */
    s32 result;         /* 0x08: 1 busy, 0 done, else an error */
    u8 *buffer;         /* 0x0C: work buffer, right after the job */
    s32 clusterSize;    /* 0x10: the partition's cluster size in bytes */
    s32 blockSize;      /* 0x14: bytes copied a call */
    HddFile *files;     /* 0x18 */
    s32 count;          /* 0x1C: files */
    s32 sectors;        /* 0x20: sectors the files need */
    s32 file;           /* 0x24: the file being copied */
    s32 srcFd;          /* 0x28: the file read from, on the disc */
    s32 dstFd;          /* 0x2C: the file written to, on the HDD */
    s32 bytesDone;      /* 0x30: bytes done of this file; before the copy, hddrc.bin's size */
    s32 clusterBytes;   /* 0x34: bytes done in all, counted in whole clusters */
    f32 percent;        /* 0x38: percentage done */
    u8 *resData;        /* 0x3C: gcres.bin, loaded after hddrc.bin */
    s32 resSize;        /* 0x40: its size */
} HddJob;

/* One partition size the HDD can hold. */
typedef struct {
    s32 have;           /* 0x00: partitions of this size on the HDD */
    s32 canAdd;         /* 0x04: one more fits in the free space */
    u32 total;          /* 0x08: both */
    u32 sectors;        /* 0x0C */
    char name[0x10];    /* 0x10: the size as hdd0: takes it, "128M" or "2G" */
} HddPartSize;

#endif
