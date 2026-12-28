/* BOTH GAMES | engine > files and disc > archive_files.c */
/* Reading single files out of the AFS archives (an AFS file is one big file on the disc that holds many smaller files,
   each found by its number): a file's number from its name, a whole file or one archive member read into memory, and
   the room files of the scenario being played. The room loading, the model loading and many screens call these.
   Start with read_whole_file. File sizes on the disc count in sectors of 2,048 bytes.
   Games: Both games.
   Versions: Japanese. */
#include "cri.h"
#include "sce.h"
#include "fs.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "game_setup.h"
#include "engine_files_and_disc_decls.h"
#include "engine_sound_decls.h"


void load_room_part_partition(const char *name, RoomPart *part, s32 unused);
void func_822180(void);     /* NETAQ.BIN: keep the connection going while loading */

#ifdef VERSION_F1_US
void update_loading_screen(void);     /* regional/ */
#endif

extern ADXF gReadingFile;     /* file being read */
#ifdef VERSION_F2   /* is_overlay_loaded's number for the online overlay (File 2 numbers them differently) */
#define ONLINE_CHECK 9
#elif defined(VERSION_F1_US)
#define ONLINE_CHECK 8
#else
#define ONLINE_CHECK 7
#endif

char gRfffAfsPath[] = "rfff/rfff.afs";
char gRoomAfsPathFmt[] = "%sr%03d/r%03d.afs";
char gScenarioFolder[] = "scenario/";
char gRfffHeaderName[] = "RFFF_H.BIN";
char gRoomHeaderNameFmt[] = "R%03d_H.BIN";


/* Finds a file's number in an archive from its name. In: pt, the archive (a "partition": its list of names and the
   number of its first file); name, the file's name, with or without folders. Out: the file's number, or -1 when the
   name is not in the list. The list holds names of 16 letters at most. An archive of kind 0 (a plain name table) is
   searched with the name as it is. For the other kinds it first drops the folders, puts the name in capitals and turns
   the backslash, '/', '.' and '-' into '_'. Runs every time the game reads a file by its name (read_whole_file, File
   2's open_archive_member_by_name).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 find_archive_member_index_by_name(RoomPart *pt, const char *name) {
    char up[256];
    s32 i;
    char *names;
    char base[256];
    char *p;
    char tmp[17];
#ifndef VERSION_F2_PAL
    char *e;
#endif

    strcpy(up, name);
    /* An archive of kind 0 keeps its names in a plain table: look the name up there as it is. */
    if (pt->kind == 0) {
        return find_archive_name_in_table(pt->names, pt->count, up);
    }
    /* Put the name in capitals and keep only the part after the last folder mark. */
    strupr(up);
    p = strrchr(up, '/');
    if (p != NULL) {
        strcpy(base, p + 1);
    } else {
        p = strrchr(up, '\\');
        if (p == NULL) {
            strcpy(base, up);
        } else {
            strcpy(base, p + 1);
        }
    }
    if (strlen(base) == 0) {
        return -1;
    }
    /* Change the marks the list does not use into '_'. */
    for (p = base; *p != 0; p++) {
        /* match: plain *p == '\\' leaves out a sign extension the original has (tried) */
        if ((s8)(s32)*p == '\\') {
            *p = '_';
        }
        if (*p == '/') {
            *p = '_';
        }
        if (*p == '.') {
            *p = '_';
        }
        if (*p == '-') {
            *p = '_';
        }
    }
    /* Compare the name with each 16-letter entry of the list; the answer is the entry's place plus the archive's first
       number. */
    names = pt->names;
    i = 0;
#ifndef VERSION_F2_PAL
    e = &tmp[0x10];
#endif
    for (; i < pt->count; names += 0x10, i++) {
        memcpy(tmp, names, 0x10);
#ifdef VERSION_F2_PAL
        tmp[0x10] = 0;
#else
        *e = 0;
#endif
        if (strcmp(base, tmp) == 0) {
            return i + pt->base;
        }
    }
    return -1;
}

/* Keeps an online game's connection alive while the game waits for a file: during an online game (session mode 1) it
   lets the network code run once (func_822180, a function of the online program not named yet). Nothing happens before
   an online session is set up (gOptions.sessionReady 0), and other modes do nothing. Runs over and over while
   read_whole_file and read_partition_file wait for the disc, when the online program is loaded; the other players keep
   hearing from you while your room loads.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void service_online_file_load(void) {
    s32 m;

#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    update_loading_screen();
#endif

    if (gOptions.sessionReady == 0) {
        return;
    }
    m = get_session_mode_byte();
    switch (m) {
    case 1:
#ifndef VERSION_F1_PAL
        func_822180();
#endif
        break;
    case 0:
    case 2:
    case 3:
        break;
    }
}

/* Reads a whole file of an archive into memory. In: pt, the archive; name, the file's name, or its number when byNumber
   is 1; buf, where to put it. Out: its size in bytes (sectors times 2,048), or 0 when the name is not in the archive.
   Runs each time a room, model or picture file is read (read_room_file, read_default_archive_member). The game waits
   here until the file is in; online, it keeps the connection alive while it waits.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 read_whole_file(RoomPart *pt, const char *name, void *buf, s32 byNumber) {
    s32 fid;
    s32 n;
    s32 online = is_overlay_loaded(ONLINE_CHECK, 1);

    /* Find the file's number, from its name unless the caller gave the number. */
    if (byNumber == 0) {
        fid = find_archive_member_index_by_name(pt, name);
    } else {
        fid = (s32)name;
    }
    if (fid == -1) {
        return 0;
    }
    /* Open it (trying until the disc code has room for one more open file), start reading it all, and wait until the
       read has finished (state 3). */
    while ((gReadingFile = ADXF_OpenAfs(pt->ptid, fid)) == NULL) {
    }
    n = ADXF_GetFsizeSct(gReadingFile);
    ADXF_ReadNw(gReadingFile, n, buf);
    while (ADXF_GetStat(gReadingFile) != 3) {
        if (online == 1) {
            service_online_file_load();
        }
    }
    ADXF_Close(gReadingFile);
    gReadingFile = NULL;
    return n << 11;
}

/* Reads file number fid of an archive into memory at buf, waiting until it is in (online, keeping the connection
   alive). The same as read_whole_file with a number, without the size.
   Runs when a room's parts are loaded (load_room_nbd_bundle).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void read_partition_file(RoomPart *pt, s32 fid, void *buf) {
    s32 online = is_overlay_loaded(ONLINE_CHECK, 1);

    while ((gReadingFile = ADXF_OpenAfs(pt->ptid, fid)) == NULL) {
    }
    ADXF_ReadNw(gReadingFile, ADXF_GetFsizeSct(gReadingFile), buf);
    while (ADXF_GetStat(gReadingFile) != 3) {
        if (online == 1) {
            service_online_file_load();
        }
    }
    ADXF_Close(gReadingFile);
    gReadingFile = NULL;
}

#pragma push
#pragma optimization_level 4 /* match: only level 4 gives this function's code */
/* Makes the scenario's archive the one the room files are read from (gRoomArchive). The archive is the file
   rNNN/rNNN.afs, with its list of names in RNNN_H.BIN, where NNN is the scenario's number in three digits
   (r001/r001.afs). Scenario 0xFFFF is the common archive. Nothing happens when that scenario's archive is already in.
   The callers pass gOptions.scenario. With no buffer for it the game stops here for good (an endless loop). Runs before
   each room file is read (read_room_file), so a new scenario's archive is opened the first time one of its rooms loads,
   and when the shop plays a movie (Shop_PlayMovie).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void select_room_archive(u32 scenario) {
    char path[256];
    s32 fid;
    s32 *h;

    /* Only when no archive is in yet, or another scenario's is. */
    if (gRoomArchive != NULL && (gRoomArchive->ptinfo == NULL || gRoomArchive->scenario != scenario)) {
        /* No memory set aside for the archive's list: stop for good. */
        if (gOptions.roomBuf == NULL) {
            while (1) {
            }
        }
        /* Open the archive: its details in the first 0x6000 bytes (24 KB) of that memory, its names after them. */
        gRoomArchive->ptinfo = gOptions.roomBuf;
        gRoomArchive->names = gOptions.roomBuf + 0x6000;
        if (scenario == 0xFFFF) {
            strcpy(path, gRfffAfsPath);
        } else {
            sprintf(path, gRoomAfsPathFmt, gScenarioFolder, scenario, scenario);
        }
        load_room_part_partition(path, gRoomArchive, 0x6000);
        gRoomArchive->scenario = scenario;
        if (scenario == 0xFFFF) {
            sprintf(path, gRfffHeaderName, scenario);
        } else {
            sprintf(path, gRoomHeaderNameFmt, scenario);
        }
        /* Read the archive's list of names from the data archive (number 10): its first two words are the number of the
           archive's first file and how many names follow. */
        fid = find_data_archive_member(path);
        if (fid >= 0) {
            while ((gReadingFile = ADXF_OpenAfs(10, fid)) == NULL) {
            }
            ADXF_ReadNw(gReadingFile, ADXF_GetFsizeSct(gReadingFile), gRoomArchive->names);
            while (ADXF_GetStat(gReadingFile) != 3) {
            }
            ADXF_Close(gReadingFile);
            gReadingFile = NULL;
            h = gRoomArchive->names;
            gRoomArchive->base = h[0];
            gRoomArchive->count = h[1];
            gRoomArchive->names = (u8 *)gRoomArchive->names + 8;
        }
    }
}

/* Does nothing in the release.
   Runs when the player goes back to the title screens from a game (return_to_front_end).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void empty_room_archive_hook(void) {
}

/* Reads file number n of the current scenario's archive (the room files) into buf and returns its length in bytes.
   Called by a test of the web code (http_test_18).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 read_room_file_by_number(s32 n, void *buf) {
    select_room_archive(gOptions.scenario);
    return read_whole_file(gRoomArchive, (const char *)n, buf, 1);   /* with flag 1 the "name" is the number */
}
#pragma pop

/* Reads the named file of the current scenario's archive (the room files) into buf and returns its length in bytes.
   Runs while a room loads: its item places, its floor grid and its object kinds (Item_LoadPlacesOffline,
   Grid_LoadPlacements, Grid_LoadTypes).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 read_room_file(const char *name, void *buf) {
    select_room_archive(gOptions.scenario);
    return read_whole_file(gRoomArchive, name, buf, 0);
}

/* Reads the named file of ROMDATA.AFS (the default archive) into buf and returns its length in bytes.
   Runs when a character's or a lobby figure's model and textures load (load_actor_nbd_textures_and_model,
   Avatar_LoadModelFile).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 read_default_archive_member(const char *name, void *buf) {
    return read_whole_file(gRoomPartition, name, buf, 0);
}

/* Reads a file into buf: with the setting 0x10000 in flags from the room archive, else from ROMDATA.AFS. With none of
   the settings 0x1 to 0x8000 in flags it reads nothing and answers 0. Out: the length in bytes, or 0. It reads; it
   decodes no picture, whatever its name says. The last value, byNumber, is not used. Called when the lobby's fog and
   lights, the web browser, a face's motions and characters load.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001CB360 GUESS (confidence: medium)
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 byNumber) {
    if (flags & 0x10000) {
        return read_room_file(name, buf);
    }
    if ((flags & 0xFFFF) == 0) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
        return read_default_archive_member_by_number(name, buf);
#else
        return 0;
#endif
    }
    return read_default_archive_member(name, buf);
}
