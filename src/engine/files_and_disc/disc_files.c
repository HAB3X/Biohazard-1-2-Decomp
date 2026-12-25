/* BOTH GAMES | engine > files and disc > disc_files.c */
/* The Capcom library's plain disc file functions: read a whole file, add to the end of one, and find a file's size. A
   file's disc path is "cdrom0:\NAME;1" with the name in capitals. While one of them uses the disc they lock out the
   streamed sound and movie code (ADXM_Lock), which also reads the disc. Start with flFileRead.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#include "kernel.h"
#include "netwk_lobby_screens.h"
#include "cri/adx_ps2.h"
#include "src/engine/memory_cards/card_jobs.h"
#include "engine_starting_up_decls.h"

extern char gFlDiscDevice[];

extern char gFlDiscFileVersion[];


char *strcat(char *, const char *);


char *strupr(char *);



int sceOpen();

int sceWrite();

int sceLseek();

int sceClose();




extern char gDiscPrefix[];   /* "cdrom0:\\" */
extern char gDiscFileVersion[];   /* ";1" */
/* The file functions of the Capcom library (the same order and sizes as in Monster Hunter's symbol list). */

/* Does nothing. Each function below that opens a file on the disc first hands it the file's path. Nothing shows what it
   did before the game was finished.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void empty_hook_before_file_open(char *path) {
}

/* flFileRead: fl stands for Capcom's low-level library.
   Reads size bytes of disc file name into buf. Answers 1, or 0 when the file cannot be opened. The game runs it when it
   loads a room's placement and item lists.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
int flFileRead(char *name, void *buf, int size) {
    char path[2048];
    char *p;
    int fd;

    /* Build the path: the disc's prefix, the name in capitals, then ";1". */
    strcpy(path, gFlDiscDevice);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gFlDiscFileVersion);
    empty_hook_before_file_open(path);
    /* Lock out the streamed sound while the file is read. */
    adxm_lock_counted();
    fd = sceOpen(path, 1);
    if (fd < 0) {
        adxm_unlock_counted();
        return 0;
    }
    sceRead(fd, buf, size);
    sceClose(fd);
    adxm_unlock_counted();
    return 1;
}

/* flFileAppend: fl stands for Capcom's low-level library.
   Adds size bytes from buf to the end of file name. Answers 1, or 0 when the file cannot be opened. The log code uses
   it (flLogOut).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0016F440
int flFileAppend(char *name, void *buf, int size) {
    char path[2048];
    char *p;
    int fd;

    strcpy(path, gFlDiscDevice);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gFlDiscFileVersion);
    ADXM_Lock();
    if ((fd = sceOpen(path, 2)) < 0) { /* 2: open the file to write */
        ADXM_Unlock();
        return 0;
    }
    /* Go to the end of the file, then write. */
    sceLseek(fd, 0, 2);
    sceWrite(fd, buf, size);
    sceClose(fd);
    ADXM_Unlock();
    return 1;
}

/* flFileLength: fl stands for Capcom's low-level library.
   Answers the size in bytes of disc file name, or 0 when it cannot be opened. The game runs it before flFileRead, to
   know how much room the file needs.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
int flFileLength(char *name) {
    char path[2048];
    char *p;
    int fd;
    int size;

    strcpy(path, gFlDiscDevice);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gFlDiscFileVersion);
    empty_hook_before_file_open(path);
    ADXM_Lock();
    if ((fd = sceOpen(path, 1)) < 0) {
        ADXM_Unlock();
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    ADXM_Unlock();
    return size;
}

/* Answers the size in bytes of a file on the disc, or 0 when there is none. While CRI's disc-reading threads (the small
   programs that stream sound and files from the disc) are running, it pauses them for the moment it uses the disc
   (ADXM_Lock), so the two do not read at once. gDiscLockOn says whether those threads run: set_up_file_systems sets it
   to 1 when it starts them, and end_movie_playback sets it to 0 when it shuts them down. Runs when a numbered list of
   files is read at start-up (load_numbered_file_list).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 get_file_length(const char *name) {
    char path[2048];
    char *p;
    s32 fd, size;

    strcpy(path, gDiscPrefix);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, gDiscFileVersion);
    if (gDiscLockOn != 0) {
        ADXM_Lock();
    }
    if ((fd = sceOpen(path, 1)) < 0) {
        if (gDiscLockOn != 0) {
            ADXM_Unlock();
        }
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    if (gDiscLockOn != 0) {
        ADXM_Unlock();
    }
    return size;
}

