/* Debug file output and file sizes on the disc (cdrom0:\NAME;1).
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/fl/flio01.c. */
#include "mh1/g_alias.h"
#include "mh1/types.h"

extern char lit_269_0035BE00[];

extern char lit_270_0035BE08[];

char *strcpy(char *, const char *);

char *strcat(char *, const char *);

u32 strlen(const char *);

char *strupr(char *);

void ADXM_Lock(void);

void ADXM_Unlock(void);

int sceOpen();

int sceWrite();

int sceLseek();

int sceClose();

/* Appends a buffer to the end of a named file under the game's folder. */
// src: MH1 0x0016F440
int flFileAppend(char *name, void *buf, int size) {
    char path[0x800];
    char *p;
    int fd;

    strcpy(path, lit_269_0035BE00);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, lit_270_0035BE08);
    ADXM_Lock();
    if ((fd = sceOpen(path, 2)) < 0) {
        ADXM_Unlock();
        return 0;
    }
    sceLseek(fd, 0, 2);
    sceWrite(fd, buf, size);
    sceClose(fd);
    ADXM_Unlock();
    return 1;
}

/* Outbreak's own code from here on (not in Monster Hunter's file). */

/* Does nothing with the path (file_size_query calls it before opening the file) */
void empty_hook_before_module_load(char *path) {
}

/* The size of a disc file (0 when it can't be opened). Monster Hunter's flFileLength, plus the call above. */
int file_size_query(char *name) {
    char path[0x800];
    char *p;
    int fd;
    int size;

    strcpy(path, lit_269_0035BE00);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, lit_270_0035BE08);
    empty_hook_before_module_load(path);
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

/* The disc lock, under the names the symbol lists give its two functions (flFileWrite's too). */
void adxm_lock_counted(void);
void adxm_unlock_counted(void);

/* Reads size bytes of a disc file into buf: 1, or 0 when it can't be opened. flFileWrite's counterpart. */
int read_disc_file_bytes_uppercase_path(char *name, void *buf, int size) {
    char path[0x800];
    char *p;
    int fd;

    strcpy(path, lit_269_0035BE00);
    p = path + strlen(path);
    strcat(path, name);
    strupr(p);
    strcat(path, lit_270_0035BE08);
    empty_hook_before_module_load(path);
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
