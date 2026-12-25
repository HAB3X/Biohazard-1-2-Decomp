// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > files > func_001398F0_f2.c */
/* CRI DVCI disc files: moving the read position.
   From a matched decomp.me scratch (decomp.me/scratch/vlOcl).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define NULL 0
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define CLAMP(val, min, max) (MAX(MIN((val), (max)), (min)))

typedef unsigned char u_char;
typedef unsigned int u_int;
typedef char Sint8;
typedef signed int Sint32;
typedef char Char8;
typedef void *SRD;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef struct {
    /* 0x00 */ Sint8 used;
    /* 0x01 */ Sint8 unk1;
    /* 0x02 */ Sint8 stat;
    /* 0x03 */ Sint8 unk3;
    /* 0x04 */ Sint32 fsize;
    /* 0x08 */ Sint32 nsct;
    /* 0x0C */ Sint32 pos;
    /* 0x10 */ Sint32 reqsct;
    /* 0x14 */ Sint32 rdsct;
    /* 0x18 */ Sint32 buf;
    /* 0x1C */ SRD srd;
    /* 0x20 */ sceCdlFILE file;
    /* 0x44 */ char pad44[4];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

extern char D_0021E868[];

void dvci_call_errfn(void *obj, const Char8 *msg);

/* Moves a disc file's read position, counted in 2,048-byte blocks. In: `handl`, the file; `offset`; `whence`, what the
   offset counts from: 0 the start, 1 the present position, 2 the end. Out: the new position, kept within the file; 0
   without a record (reported). The file layer reaches it through the disc device's table of functions.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME vlOcl.c dvCiSeek
Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence) {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    if (whence == 0) {
        handl->pos = offset;
    } else if (whence == 2) {
        handl->pos = handl->nsct + offset;
    } else if (whence == 1) {
        handl->pos += offset;
    }

    handl->rdsct = 0;
    handl->pos = CLAMP(handl->pos, 0, handl->nsct);
    return handl->pos;
}
