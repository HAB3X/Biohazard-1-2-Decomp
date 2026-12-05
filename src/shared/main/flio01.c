/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/fl/flio01.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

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
int sceRead();
int sceWrite();
int sceLseek();
int sceClose();
int flFileRead(char *name, void *buf, int size);
int flFileWrite(char *name, void *buf, int size);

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
void func_0018D1E0(char *path) {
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
    func_0018D1E0(path);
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
