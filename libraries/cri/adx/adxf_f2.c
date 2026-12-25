// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adxf_f2.c */
/* CRI ADXF: loading AFS archive lists and reading files by sector.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define ADXF_LoadPartitionFmgLongNw func_001283D0
#define ADXF_LoadPartitionNw begin_filename_AFS_load_using_shared_aligned_scratch_mode_zero
#define adxf_dcache_sw adxf_ocbi_fg
#define adxf_ldptnw_work D_001F3840
#include "cri/cri_adxf.h"
#include "cri/adxstm.h"
#include "cri/adxerrs.h"
#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~0x3F))

struct AdxfHandle {
    signed char used;
    signed char stat;
    signed char sjflag;
    signed char stopnw;
    AdxStmObj *stm;
    SfdSj *sj;
    int fsize_sct;
    int fsize_byte;
    int ofst;
    int rqsct_ofst;
    int rqsct;
    int rdsct;
    void *buf;
    int bsize;
    int rqrdsct;
    int skpsct;
    void *dir;
    const char *fname;
    int stm_ofst;
    int stm_nsct;
};

struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;

    signed char rev;
    char fname[256];
    void *curdir;
    int base;
    unsigned int top;
};

extern int adxf_dcache_sw;
extern char adxf_ldptnw_work[8528];
extern char D_002229D8[];
extern char D_00222A60[];
extern char D_00222A90[];

/* The line below gives this function the name the game's symbol list has for it (ADXF_LoadPtFromAfsNw): the C keeps
   the donor's longer name, and the program links it under CRI's, so both names are the one function. */
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo)
    __asm__("ADXF_LoadPtFromAfsNw");

/* Loads an AFS archive's table of contents (the list of the small files inside the archive, see archives.c) and waits
   for it. `dir`, the folder the archive is found in, is not given (0). In: `ptid`, the number the opened archive gets
   (a "partition"); `fname`, the archive's file name; `ptinfo`, where the table goes. Out: CRI's answer, 0 when done. No
   code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartition
int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPartitionEx(ptid, fname, 0, ptinfo);
}

/* Starts loading an AFS archive's table of contents and returns at once; ADXF_GetPtStat (the partition's state) says
   when it is in. The pieces of the table arrive in the library's shared work store, 2,048 bytes (0x800, one disc block)
   set aside in adxf_ldptnw_work. In: as ADXF_LoadPartition, with `dir`, the folder or 0. The game calls it when it
   starts, to open the NETBIO files (load_netbio_partitions in archives.c); ADXF_LoadPartitionEx calls it too.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionNw
int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts loading the table of contents of an archive that is itself a file inside another archive, without waiting (the
   game's sound and data archives sit inside the NETBIO files, see archives.c). In: `ptid`, the new partition's number;
   `afsid`, the partition of the outer archive; `flid`, the file's number in it; `ptinfo`, where the table goes. It uses
   the same 2,048-byte work store as ADXF_LoadPartitionNw. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsNw
int ADXF_LoadPartitionFromAfsNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts loading an AFS archive's table of contents in its second layout, where each file's length takes 4 bytes,
   without waiting, using the same 2,048-byte work store. No code in File 2 calls it.
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFmgLongNw
int ADXF_LoadPartitionFmgLongNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFmgLongNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts loading the table of contents of an archive inside another archive, in the layout with 4-byte lengths (see
   ADXF_LoadPartitionFmgLongNw), without waiting. File 2's game code calls it by its symbol-list name from two places
   not yet turned into C (asm, at 0x1A9324 and 0x1A934C).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_LoadPartitionFromAfsFmgLongNw
int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo) {
    return ADXF_LoadPtFromAfsFmgLongNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, 0x800);
}

/* Starts reading `nsct` blocks (2,048 bytes each) of an open file into `sj`, a pipe (CRI's data queue, see the file
   top) that the code asking for the read supplies; ADXF_ReadSj32 does the work. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_ReadSj
int ADXF_ReadSj(AdxfHandle *adxf, int nsct, SfdSj *sj) {
    return ADXF_ReadSj32(adxf, nsct, sj);
}

/* Gives an open file's read position in blocks of 2,048 bytes; -3 (CRI's "bad input" answer) with an error report when
   no file is given. No code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_Tell
int ADXF_Tell(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_002229D8 /* "E9040827:'adxf' is NULL.(ADXF_Tell)" */);
        return -3;
    }
    return adxf->ofst;
}

/* Gives how many blocks (2,048 bytes each) an open file has read so far; -3 (CRI's "bad input" answer) with an error
   report when no file is given. No code in File 2 calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetNumReadSct
int ADXF_GetNumReadSct(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A60 /* "E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)" */);
        return -3;
    }
    return adxf->rdsct;
}

/* Gives an open file's state: 1 stopped, 2 reading, 3 read finished, 4 failed; -3 with an error report (to the game's
   error function) when no file is given. The game asks it while it waits for a file or a room archive to load
   (read_whole_file, read_partition_file, select_room_archive in archive_files.c).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetStat
int ADXF_GetStat(AdxfHandle *adxf) {
    if (adxf == 0) {
        ADXERR_CallErrFunc1(D_00222A90 /* "E9040832:'adxf' is NULL.(ADXF_GetStat)" */);
        return -3;
    }
    return adxf->stat;
}

/* Sets whether the library clears the processor's cache around disc reads (`sw` 1 clears it). The cache is a small fast
   copy of some memory the processor keeps; after the disc writes new data to memory the old copy must be thrown away,
   or the processor would read stale bytes. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_SetOcbiSw
void ADXF_SetOcbiSw(int sw) {
    adxf_dcache_sw = sw;
}

/* Gives a file's size in bytes, as CRI's file system (CVFS, see cvfs_0_cvFsError.c) reports it. No code in File 2 calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/adxf.c ADXF_GetFileSize
int ADXF_GetFileSize(const char *fname) {
    return cvFsGetFileSize(fname);
}
