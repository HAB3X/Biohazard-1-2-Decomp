/* BOTH GAMES | engine > files and disc > file_systems.c */
/* Where the game's files come from, through CRI's ADX library (the sound and file library the game uses): the "host"
   file system or the DVD, and each one's file list (0flist.dir, and numbered ones, rNNN.dir: the list of files and
   where each starts). The host file system was made for a development PC; the finished game points it at the hard disk
   when the game is installed there (hdd_source.c). Start with set_up_file_systems; set_up_files_and_sound runs it at
   start-up.
   Games: Both games.
   Versions: Japanese. */
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"
#include "engine_files_and_disc_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_files_and_disc_file_types.h"


void ADXPS2_SetupThrd(void *tprm);
void ADXPS2_SetupHstFs(void *prm);
void ADXPS2_SetupDvdFs(void *prm);
void ADXPS2_LoadFileListHst(FsListParam *prm);
s32 ADXPS2_LoadFileListDvd(FsListParam *prm);
void ADXM_SetCbErr(void (*cb)(void), void *obj);   /* ADX user v-sync callback */
void set_htci_and_dvci_debug_level(s32 mode);

extern s32 gFileSystem;           /* 0: host file system, 1: DVD */
extern char gFileRoot[0x100];   /* root of the game's files */
extern char gSoundPrefix[0x10];    /* device prefix for the sound/movie archives */
extern char gRoomPrefix[0x10];    /* device prefix for the room archive */
extern void *gHostFsParams[4];      /* host file system parameters */
extern void *gDiscFsParams[5];      /* DVD file system parameters */
extern char gLoadedFileList[2][0x10]; /* file list currently loaded, per file system */
extern FsListParam gHostListParams;   /* file list parameters: host */
extern FsListParam gDiscListParams;   /* file list parameters: DVD */
extern char gFsRoots[2][0x100];/* root, per file system */
extern void *gFileListBufs[2];      /* file list buffers */
extern s32 gFileListBufSizes[2];        /* file list buffer sizes */

extern char gSetupHostMsg[];   /* "Setup HOST file system.\n" */
extern char gHostPrefix[];   /* "HST:" */
extern char gSetupDvdMsg[];   /* "Setup DVD file system.\n" */
extern char gEmptyText[];   /* "" */
extern char gHddFileListPath[];   /* "pfs1:\\0flist.dir" */
extern char gFileListName[];   /* "0flist.dir" */
extern char gRoomFileListPathFmt[];   /* "%s\\r%03d.dir" */
extern char gRoomFileListNameFmt[];   /* "r%03d.dir" */
extern char gBackslash[];   /* "\\" */

/* Sets up where the game reads its files from. A "file system" here is one place files come from: the host (a
   developer's computer linked to the console) or the DVD. Each has a "root", the folder its files start from: host for
   the host's and dvd for the disc's (either may be missing; the DVD wins when both are given). Then it starts the
   library's file reading thread (a task that runs beside the game). At start-up only the DVD is given.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_up_file_systems(const char *host, const char *dvd) {
    gRoomPrefix[0] = 0;
    gFileSystem = 0;
    gSoundPrefix[0] = 0;
    gFileRoot[0] = 0;
    gFsRoots[0][0] = 0;
    gFsRoots[1][0] = 0;
    gLoadedFileList[0][0] = 0;
    gLoadedFileList[1][0] = 0;
    /* The host file system: its root, and its prefix ("HST:") for the room and sound files. */
    if (host != NULL) {
        printf(gSetupHostMsg);
        memset(gHostFsParams, 0, sizeof(gHostFsParams));
        gHostFsParams[0] = (void *)host;
        ADXPS2_SetupHstFs(gHostFsParams);
        strcpy(gFsRoots[0], host);
        gFileSystem = 0;
        strcpy(gRoomPrefix, gHostPrefix);
        strcpy(gSoundPrefix, gHostPrefix);
        strcpy(gFileRoot, host);
    }
    /* The DVD: its root, with no prefix. */
    if (dvd != NULL) {
        printf(gSetupDvdMsg);
        memset(gDiscFsParams, 0, sizeof(gDiscFsParams));
        gDiscFsParams[0] = (void *)dvd;
        ADXPS2_SetupDvdFs(gDiscFsParams);
        strcpy(gFsRoots[1], dvd);
        gFileSystem = 1;
        strcpy(gRoomPrefix, gEmptyText);
        strcpy(gSoundPrefix, gEmptyText);
        strcpy(gFileRoot, dvd);
    }
    /* Start the file reading thread; the disc is locked in. */
    ADXPS2_SetupThrd(NULL);
    gDiscLockOn = 1;
    /* How much the disc and host file code prints for developers: level 2. Nothing a player sees. */
    set_htci_and_dvci_debug_level(2);
}

/* Sets the host file system up again with root host (prefix for the room files), and the DVD one again when it has a
   root. With no host, the DVD becomes the files' source again. The switch between the disc and the hard disk
   (switch_file_source_hdd_or_disc) runs it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_host_file_system(const char *host, const char *prefix) {
    printf(gSetupHostMsg);
    memset(gHostFsParams, 0, sizeof(gHostFsParams));
    gHostFsParams[0] = (void *)host;
    ADXPS2_SetupHstFs(gHostFsParams);
    if (host != NULL) {
        gFileSystem = 0;
        strcpy(gFsRoots[0], host);
        strcpy(gFileRoot, host);
        strcpy(gRoomPrefix, prefix);
    }
    if (gFsRoots[1][0] != 0) {
        printf(gSetupDvdMsg);
        memset(gDiscFsParams, 0, sizeof(gDiscFsParams));
        gDiscFsParams[0] = gFsRoots[1];
        ADXPS2_SetupDvdFs(gDiscFsParams);
        if (host == NULL) {
            gFileSystem = 1;
            strcpy(gRoomPrefix, gEmptyText);
            strcpy(gSoundPrefix, gEmptyText);
            strcpy(gFileRoot, gFsRoots[1]);
        }
    }
}

/* Unloads the host file system's file list (the host is a developer's computer linked to the console; the shipped game
   reads from the disc) and forgets its name, so the next request reads it again. Runs before a new file list is loaded
   (load_numbered_file_list).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void unload_host_file_list(void) {
    if (gLoadedFileList[0][0] != 0) {
        ADXPS2_LoadFileListHst(NULL);
        gLoadedFileList[0][0] = 0;
    }
}

/* Unloads the DVD's file list and forgets its name, so the next request reads it again. Runs before a new file list is
   loaded (load_numbered_file_list).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void unload_dvd_file_list(void) {
    if (gLoadedFileList[1][0] != 0) {
        ADXPS2_LoadFileListDvd(NULL);
        gLoadedFileList[1][0] = 0;
    }
}

/* Loads file list rNNN.dir for number n (-1: the main list, 0flist.dir; -2: the one on the hard disk). A numbered list
   that is not there loads the main one instead. Answers 1 when a new list was loaded, 0 when it was already loaded.
   Runs at start-up with -1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 load_numbered_file_list(s32 n) {
    char name[256];
    FsListParam *prm;

    /* The settings of the file system in use. */
    if (gFileSystem == 0) {
        prm = &gHostListParams;
    } else {
        prm = &gDiscListParams;
    }
/* match: the jump back (goto) is needed; written as an else the code grows (tried). */
again:
    /* The list's name; a numbered list that is missing goes round again as the main one. */
    if (n == -2) {
        strcpy(name, gHddFileListPath);
    } else if (n == -1) {
        strcpy(name, gFileListName);
    } else {
        sprintf(name, gRoomFileListPathFmt, gFsRoots[gFileSystem], n);
        if (get_file_length(name) == 0) {
            n = -1;
            goto again;
        }
        sprintf(name, gRoomFileListNameFmt, n);
    }
    /* Already loaded: nothing to do. */
    if (strcmp(gLoadedFileList[gFileSystem], name) == 0) {
        return 0;
    }
    /* Unload the old list, then load the new one into its buffer and keep its name. */
    if (gFileSystem == 0) {
        unload_host_file_list();
    } else {
        unload_dvd_file_list();
    }
    memset(prm, 0, sizeof(*prm));
    prm->name = name;
    prm->nameLen = 0x20; /* room for a name of 32 letters */
    prm->bufSize = gFileListBufSizes[gFileSystem];
    prm->buf = gFileListBufs[gFileSystem];
    if (gFileSystem == 0) {
        ADXPS2_LoadFileListHst(prm);
    } else {
        ADXPS2_LoadFileListDvd(prm);
    }
    strcpy(gLoadedFileList[gFileSystem], name);
    return 1;
}

/* Does nothing: the game gives it to the ADX library as the function to tell about errors, so errors are ignored.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void adx_error_callback(void) {
}

/* At start-up (start_boot_systems): starts the DVD file system, the movie player and ADX sound, then loads the main
   file list and the archive list (the game's big files that hold the rest).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_up_files_and_sound(void) {
    set_up_file_systems(NULL, gBackslash);
    init_movie_player();
    ADXT_Init();
    ADXM_SetCbErr(adx_error_callback, NULL);
    gOptions.useArchives = 1;
    load_numbered_file_list(-1);
    load_netbio_partitions();
    empty_adjacent_archive_startup_hook();
}
