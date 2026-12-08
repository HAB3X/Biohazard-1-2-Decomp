/* File system start-up: CRI ADX's file system on the DVD (or the host/HDD), the disc's file
   list, and the AFS partitions. The game's data lives in three big AFS archives on the disc,
   NETBIO00.DAT (rooms), NETBIO01.DAT (sound) and NETBIO02.DAT (movies); each holds smaller
   AFS archives, which become partitions of their own. */
#include "cri.h"
#include "sce.h"
#include "fs.h"

typedef struct {
    const char *name;
    s32 nameLen;
    void *buf;
    s32 bufSize;
} FsListParam;

void ADXPS2_SetupThrd(void *tprm);
void ADXPS2_SetupHstFs(void *prm);
void ADXPS2_SetupDvdFs(void *prm);
void ADXPS2_LoadFileListHst(FsListParam *prm);
s32 ADXPS2_LoadFileListDvd(FsListParam *prm);
void ADXM_SetCbErr(void (*cb)(void), void *obj);   /* ADX user v-sync callback */
void set_both_htci_and_dvci_diagnostic_verbosity_words(s32 mode);
s32 get_file_length(const char *name);
void init_movie_player(void);

extern s32 D_0023BAF4;           /* the file system is up */
extern s32 D_0023BAF8;           /* 0: host file system, 1: DVD */
extern char D_00293200[0x100];   /* root of the game's files */
extern char D_00293300[0x10];    /* device prefix for the sound/movie archives */
extern char D_00293310[0x10];    /* device prefix for the room archive */
extern void *D_00293330[4];      /* host file system parameters */
extern void *D_00293350[5];      /* DVD file system parameters */
extern char D_00293370[2][0x10]; /* file list currently loaded, per file system */
extern FsListParam D_00293320;   /* file list parameters: host */
extern FsListParam D_00293340;   /* file list parameters: DVD */
extern char D_00293390[2][0x100];/* root, per file system */
extern void *D_00239F20[2];      /* file list buffers */
extern s32 D_00239F28[2];        /* file list buffer sizes */

extern char D_002241D0[];   /* "Setup HOST file system.\n" */
extern char D_002241F0[];   /* "HST:" */
extern char D_00224200[];   /* "Setup DVD file system.\n" */
extern char D_00224218[];   /* "" */
extern char D_00224220[];   /* "pfs1:\\0flist.dir" */
extern char D_00224238[];   /* "0flist.dir" */
extern char D_00224248[];   /* "%s\\r%03d.dir" */
extern char D_00224258[];   /* "r%03d.dir" */
#ifdef VERSION_F2   /* File 2's names for the loader's strings and buffers */
#define D_00224520 f2_D_0022A9B0
#define D_00224530 D_0022A9C0
#define D_002958B0 D_002A4F80
#define D_00295760 D_002A4E50
#define D_002955D0 D_002A4E00
#define ADXF_LoadPartitionNw func_001283D0
#endif
extern char D_00224520[];   /* "%snetbio00.dat" */
extern char D_00224530[];   /* "%snetbio01.dat" */
extern char D_00224540[];   /* "%snetbio02.dat" */

extern u8 D_002958B0[];          /* partition 10: NETBIO00.DAT */
extern u8 D_00295760[];          /* partition 13: NETBIO01.DAT */
extern u8 D_00295620[];          /* partition 14: NETBIO02.DAT */
extern RoomPart D_002955D0[2];
void start_default_room_archive(void);
extern const char *D_00214760[];  /* NETBIO00.DAT: ROMDATA_AFS, R001_AFS, R001_H_BIN, ... */
extern const char *D_002147A0[];  /* NETBIO01.DAT: ADXSND_AFS, BGM_AFS, ... */
extern const char *D_002147D0[];  /* NETBIO02.DAT: MOVIE001_AFS, ... */
extern void *D_00306618[];       /* ROMDATA.AFS partition info buffer */
extern const char *D_002147F0[];
extern char D_0022ECD0[];        /* "romdata.afs" */
void init_bgm_and_voice_archives(void);
void initialize_adxsnd_archive_descriptor(void);
extern const char *D_00239F40[2];
extern s32 D_00239F48[2];        /* number of files in each */
extern u8 D_002939D0[];
extern char D_002319C0[];   /* "adxsnd.afs" */
extern u8 D_00294E20[];
extern char D_00231AE0[];   /* "\\" */
extern u8 D_003065A7[];

/* Sets the file system up: the host file system under the host prefix, the DVD one under the DVD prefix, then the
   audio library's file thread. */
void set_up_file_systems(const char *host, const char *dvd) {
    D_00293310[0] = 0;
    D_0023BAF8 = 0;
    D_00293300[0] = 0;
    D_00293200[0] = 0;
    D_00293390[0][0] = 0;
    D_00293390[1][0] = 0;
    D_00293370[0][0] = 0;
    D_00293370[1][0] = 0;
    if (host != NULL) {
        printf(D_002241D0);
        memset(D_00293330, 0, sizeof(D_00293330));
        D_00293330[0] = (void *)host;
        ADXPS2_SetupHstFs(D_00293330);
        strcpy(D_00293390[0], host);
        D_0023BAF8 = 0;
        strcpy(D_00293310, D_002241F0);
        strcpy(D_00293300, D_002241F0);
        strcpy(D_00293200, host);
    }
    if (dvd != NULL) {
        printf(D_00224200);
        memset(D_00293350, 0, sizeof(D_00293350));
        D_00293350[0] = (void *)dvd;
        ADXPS2_SetupDvdFs(D_00293350);
        strcpy(D_00293390[1], dvd);
        D_0023BAF8 = 1;
        strcpy(D_00293310, D_00224218);
        strcpy(D_00293300, D_00224218);
        strcpy(D_00293200, dvd);
    }
    ADXPS2_SetupThrd(NULL);
    D_0023BAF4 = 1;
    set_both_htci_and_dvci_diagnostic_verbosity_words(2);
}

/* Loads the host file system's file list once and clears its request. */
void load_host_file_list(void) {
    if (D_00293370[0][0] != 0) {
        ADXPS2_LoadFileListHst(NULL);
        D_00293370[0][0] = 0;
    }
}

/* Loads the DVD file system's file list once and clears its request. */
void load_dvd_file_list(void) {
    if (D_00293370[1][0] != 0) {
        ADXPS2_LoadFileListDvd(NULL);
        D_00293370[1][0] = 0;
    }
}

/* Load the file list of scenario `n` (-1: the disc's own list, -2: the HDD install's). Returns 1 if
   a new list was loaded, 0 if it was already the current one. */
s32 load_scenario_file_list(s32 n) {
    char name[0x100];
    FsListParam *prm;

    if (D_0023BAF8 == 0) {
        prm = &D_00293320;
    } else {
        prm = &D_00293340;
    }
again:
    if (n == -2) {
        strcpy(name, D_00224220);
    } else if (n == -1) {
        strcpy(name, D_00224238);
    } else {
        sprintf(name, D_00224248, D_00293390[D_0023BAF8], n);
        if (get_file_length(name) == 0) {
            n = -1;
            goto again;
        }
        sprintf(name, D_00224258, n);
    }
    if (strcmp(D_00293370[D_0023BAF8], name) == 0) {
        return 0;
    }
    if (D_0023BAF8 == 0) {
        load_host_file_list();
    } else {
        load_dvd_file_list();
    }
    memset(prm, 0, sizeof(*prm));
    prm->name = name;
    prm->nameLen = 0x20;
    prm->bufSize = D_00239F28[D_0023BAF8];
    prm->buf = D_00239F20[D_0023BAF8];
    if (D_0023BAF8 == 0) {
        ADXPS2_LoadFileListHst(prm);
    } else {
        ADXPS2_LoadFileListDvd(prm);
    }
    strcpy(D_00293370[D_0023BAF8], name);
    return 1;
}

/* Loads the file partitions 10, 13 and 14 (File 2: 10 and 13) through the audio library, waiting for each, then
   sets up the two partition records (ids 11 and 12). */
void load_audio_partitions(void) {
    char path[0x100];

    sprintf(path, D_00224520, D_00293310);
    ADXF_LoadPartitionNw(10, path, NULL, D_002958B0);
    do {
    } while (ADXF_GetPtStat(10) != 3);
    sprintf(path, D_00224530, D_00293300);
    ADXF_LoadPartitionNw(13, path, NULL, D_00295760);
    do {
    } while (ADXF_GetPtStat(13) != 3);
#ifndef VERSION_F2
    sprintf(path, D_00224540, D_00293300);
    ADXF_LoadPartitionNw(14, path, NULL, D_00295620);
    do {
    } while (ADXF_GetPtStat(14) != 3);
#endif
    memset(D_002955D0, 0, sizeof(D_002955D0));
    D_0023BAFC = &D_002955D0[0];
    D_0023BB00 = &D_002955D0[1];
    D_0023BAFC->kind = 0;
    D_0023BAFC->ptid = 11;
    D_0023BB00->kind = 1;
    D_0023BB00->ptid = 12;
    start_default_room_archive();
}

/* Index of an archive in one of the name tables ("R001.AFS" -> "R001_AFS"), -1 if not there. */
s32 find_data_archive_member(const char *path) {
    char name[0x20];
    char *p;
    s32 i;

    p = strrchr(path, '/');
    if (p == NULL) {
        p = strrchr(path, '\\');
    }
    if (p != NULL) {
        p = p + 1;
    } else {
        p = (char *)path;
    }
    strcpy(name, p);
    if (strlen(name) == 0) {
        return -1;
    }
    strupr(name);
    p = strrchr(name, '.');
    if (p != NULL) {
        *p = '_';
    }
    for (i = 0; D_00214760[i] != NULL; i++) {
        if (strcmp(name, D_00214760[i]) == 0) {
            return i;
        }
    }
    return -1;
}

/* Returns the index of the audio archive member that a path names (its file name in upper case, the dot turned
   into an underscore); -1 when it is not in the table. */
s32 find_audio_archive_member(const char *path) {
    char name[0x20];
    char *p;
    s32 i;

    p = strrchr(path, '/');
    if (p == NULL) {
        p = strrchr(path, '\\');
    }
    if (p != NULL) {
        p = p + 1;
    } else {
        p = (char *)path;
    }
    strcpy(name, p);
    if (strlen(name) == 0) {
        return -1;
    }
    strupr(name);
    p = strrchr(name, '.');
    if (p != NULL) {
        *p = '_';
    }
    for (i = 0; D_002147A0[i] != NULL; i++) {
        if (strcmp(name, D_002147A0[i]) == 0) {
            return i;
        }
    }
    return -1;
}

#ifdef VERSION_F2
/* Finds a movie file's index in the archive by its file name (File 2 always returns -1). */
s32 find_movie_archive_member(const char *path) {
    return -1;      /* File 2 never looks the name up */
}
#else
/* Finds a movie file's index in the archive by its file name (File 2 always returns -1). */
s32 find_movie_archive_member(const char *path) {
    char name[0x20];
    char *p;
    s32 i;

    p = strrchr(path, '/');
    if (p == NULL) {
        p = strrchr(path, '\\');
    }
    if (p != NULL) {
        p = p + 1;
    } else {
        p = (char *)path;
    }
    strcpy(name, p);
    if (strlen(name) == 0) {
        return -1;
    }
    strupr(name);
    p = strrchr(name, '.');
    if (p != NULL) {
        *p = '_';
    }
    for (i = 0; D_002147D0[i] != NULL; i++) {
        if (strcmp(name, D_002147D0[i]) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

/* Make partition `ptid` out of the archive `name` inside NETBIO0x.DAT (`afs` 0, 1 or 2) and wait
   for it. */
void load_nested_archive_partition(const char *name, void *ptinfo, s32 ptid, s32 afs) {
    s32 fid;

    switch (afs) {
    case 0:
        fid = find_data_archive_member(name);
        if (fid < 0) {
            return;
        }
        ADXF_LoadPtFromAfsNw(ptid, 10, fid, ptinfo);
        break;
    case 1:
        fid = find_audio_archive_member(name);
        if (fid < 0) {
            return;
        }
        ADXF_LoadPtFromAfsNw(ptid, 13, fid, ptinfo);
        break;
    case 2:
        fid = find_movie_archive_member(name);
        if (fid < 0) {
            return;
        }
        ADXF_LoadPtFromAfsNw(ptid, 14, fid, ptinfo);
        break;
    }
    do {
    } while (ADXF_GetPtStat(ptid) != 3);
}

/* Loads the nested archive partition that holds a room part's data. */
void load_default_data_archive(const char *name, RoomPart *part, s32 unused) {
    load_nested_archive_partition(name, part->ptinfo, part->ptid, 0);
}

/* Starts the default room's archive: sets its partition info and room number (hangs when the tables are missing). */
void start_default_room_archive(void) {
    if (D_0023BAFC == NULL) {
        while (1) {
        }
    }
    if (D_00306618[0] == NULL) {
        while (1) {
        }
    }
    D_0023BAFC->ptinfo = D_00306618[0];
    D_0023BAFC->room = 0;
    D_0023BAFC->names = D_002147F0;
    D_0023BAFC->base = 0;
#ifdef VERSION_F2
    D_0023BAFC->count = 0x575;
#else
    D_0023BAFC->count = 0x540;
#endif
    load_default_data_archive(D_0022ECD0, D_0023BAFC, 0x6000);
    init_bgm_and_voice_archives();
    initialize_adxsnd_archive_descriptor();
}

/* The two sound archives that stay loaded: ADXSND.AFS and BGM.AFS (partitions 0 and 1).
   File 2's addresses of this function and the next are the other way round. */
#ifdef VERSION_F2
void initialize_adxsnd_archive_descriptor(void) {
#else
/* Loads the nested archive partitions of the background music and voice files. */
void init_bgm_and_voice_archives(void) {
#endif
    s32 i = 0;
    u8 *ptinfo = D_002939D0;

    do {
        load_nested_archive_partition(D_00239F40[i], ptinfo, i, 1);
        ptinfo += ((D_00239F48[i] + 1) * 4 + 0x11C) & ~3;
        i++;
    } while (i < 2);
}

#ifdef VERSION_F2
/* Loads the nested archive partitions of the background music and voice files. */
void init_bgm_and_voice_archives(void) {
#else
/* Loads the nested archive partition that holds the sound effect files (.snd). */
void initialize_adxsnd_archive_descriptor(void) {
#endif
    load_nested_archive_partition(D_002319C0, D_00294E20, 3, 1);
}

/* Empty function. */
void empty_adjacent_archive_startup_hook(void) {
}

/* Empty function; the ADX error callback is set to this. */
void adx_error_callback(void) {
}

/* Starts the file systems, the movie player and ADX, and loads the scenario file list. */
void init_dvd_fs_movie_error_callback(void) {
    set_up_file_systems(NULL, D_00231AE0);
    init_movie_player();
    ADXT_Init();
    ADXM_SetCbErr(adx_error_callback, NULL);
    D_003065A7[0] = 1;
    load_scenario_file_list(-1);
    load_audio_partitions();
    empty_adjacent_archive_startup_hook();
}

/* Sets the host file system up again with root host (prefix for the room archive), and the DVD one when it has a
   root; with no host the DVD is the files' source. */
void reset_host_file_system(const char *host, const char *prefix) {
    printf(D_002241D0);
    memset(D_00293330, 0, sizeof(D_00293330));
    D_00293330[0] = (void *)host;
    ADXPS2_SetupHstFs(D_00293330);
    if (host != NULL) {
        D_0023BAF8 = 0;
        strcpy(D_00293390[0], host);
        strcpy(D_00293200, host);
        strcpy(D_00293310, prefix);
    }
    if (D_00293390[1][0] != 0) {
        printf(D_00224200);
        memset(D_00293350, 0, sizeof(D_00293350));
        D_00293350[0] = D_00293390[1];
        ADXPS2_SetupDvdFs(D_00293350);
        if (host == NULL) {
            D_0023BAF8 = 1;
            strcpy(D_00293310, D_00224218);
            strcpy(D_00293300, D_00224218);
            strcpy(D_00293200, D_00293390[1]);
        }
    }
}
