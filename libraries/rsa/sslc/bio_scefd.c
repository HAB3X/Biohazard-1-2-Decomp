// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > bio_scefd.c */
/* NETHTTP.BIN: Sony's file-descriptor BIO for SSL-C: its control call and reading a line. The control call is
   SSL-C's file_ctrl (bss_file.c) moved onto sceOpen and sceLseek; it keeps the open mode as text next to the
   sceOpen flags, as file_ctrl keeps the fopen mode.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include <string.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/err/err_2.h"
#include "cri/sifdev_2.h"

/* The part of a BIO this uses. */
struct ScefdBio {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ int num; /* the file descriptor */
};

/* The file name, the open mode as text and the sceOpen flags (BIO_C_RCOM_SET_FILENAME_MODE passes the first two). */
struct scefd_open {
    char *name;
    char *mode;
    int flags;
};

int sceOpen(const char *name, int flags, ...);

int sceLseek(int fd, int offset, int whence);

int sceRead(int fd, void *buf, int n);

int scefd_free(BIO *b);

/* The text "\n" (a line end); the address name is all the tree has. */
extern char D_0071BA30[];

/* The control routine of the library's file channel on this console: move in the file, say where it is, set or get the
   file number, open a file by name and mode, and set whether closing the channel closes the file. Out: the command's
   answer; 0 for an unknown command.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c file_ctrl, moved onto sceOpen (the game's strings name the flags)
long scefd_ctrl(BIO *b, int cmd, long num, char *ptr) {
    long ret = 1;
    int *ip;
    char p[64];
    int flags;
    int fd;
    struct scefd_open *fop;
    struct scefd_open fo;

    switch (cmd) {
    case BIO_CTRL_RESET:
        num = 0;
    case BIO_C_FILE_SEEK:
        if (sceLseek(b->num, num, 0) != num) {
            ret = -1;
        }
        break;
    case BIO_CTRL_EOF:
        break;
    case BIO_C_FILE_TELL:
    case BIO_CTRL_INFO:
        ret = sceLseek(b->num, 0, 1);
        break;
    case BIO_C_SET_FILENAME:
        if (num & BIO_FP_APPEND) {
            if (num & BIO_FP_READ) {
                strcpy(p, "SCE_CREAT | SCE_RDWR");
                flags = SCE_CREAT | SCE_RDWR;
            } else {
                strcpy(p, "SCE_CREAT | SCE_WRONLY");
                flags = SCE_CREAT | SCE_WRONLY;
            }
        } else if ((num & BIO_FP_READ) && (num & BIO_FP_WRITE)) {
            strcpy(p, "SCE_RDWR");
            flags = SCE_RDWR;
        } else if (num & BIO_FP_WRITE) {
            strcpy(p, "SCE_WRONLY"); /* Code note: the original copies both texts; the second replaces the first. */
            strcpy(p, "SCE_CREAT | SCE_TRUNC | SCE_WRONLY");
            flags = SCE_CREAT | SCE_TRUNC | SCE_WRONLY;
        } else if (num & BIO_FP_READ) {
            strcpy(p, "SCE_RDONLY");
            flags = SCE_RDONLY;
        } else {
            BIOerr(BIO_F_FILE_CTRL, BIO_R_BAD_FOPEN_MODE);
            ret = 0;
            break;
        }
        fo.name = ptr;
        fo.mode = p;
        fo.flags = flags;
        goto do_open;
    case BIO_C_SET_FD:
        scefd_free(b);
        b->num = *((int *)ptr);
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        b->init = 1;
        break;
    case BIO_C_GET_FD:
        if (b->init) {
            ip = (int *)ptr;
            if (ip != NULL) {
                *ip = b->num;
            }
            ret = b->num;
        } else {
            ret = -1;
        }
        break;
    case BIO_C_SET_FILE_PTR:
        break;
    case BIO_C_RCOM_SET_FILENAME_MODE:
        fop = (struct scefd_open *)ptr;
        fo.name = fop->name;
        fo.mode = fop->mode;
        //! @bug the open flags are never set on this path, so the file opens with whatever was left in that memory
    do_open:
        scefd_free(b);
        b->num = *((int *)ptr); //! @bug stores the name's first 4 bytes as the file number; a failed open keeps them
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        fd = sceOpen(fo.name, fo.flags);
        if (fd < 0) {
            ret = 0;
            break;
        }
        b->num = fd;
        b->init = 1;
        break;
    case BIO_CTRL_GET_CLOSE:
        ret = b->shutdown;
        break;
    case BIO_CTRL_SET_CLOSE:
        b->shutdown = (num & BIO_CLOSE) ? 1 : 0;
        break;
    case BIO_CTRL_FLUSH:
    case BIO_CTRL_DUP:
        ret = 1;
        break;
    default:
        ret = 0;
        break;
    }
    return (ret);
}

/* Reads the next line of a file, line end included, and leaves the file position just after it. Out: the line's length,
   or 0 on failure.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int scefd_gets(struct ScefdBio *bio, char *buf, int size) {
    int ret = 0;
    int pos;

    buf[0] = 0;
    if (size <= 0 || (pos = sceLseek(bio->num, 0, 1)) == -1 || sceRead(bio->num, buf, size - 1) <= 0) {
        return 0;
    }
    size = strcspn(buf, D_0071BA30);
    if (buf[size] == '\n') {
        size++;
    }
    buf[size] = 0;
    if (buf[0] != 0) {
        ret = strlen(buf);
    }
    if (sceLseek(bio->num, pos + size, 0) == -1) {
        ret = 0;
    }
    return ret;
}
