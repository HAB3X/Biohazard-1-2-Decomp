// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/vlOcl): vlOcl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define dvCiSeek func_001398F0
#define NULL 0

typedef unsigned char u_char;

typedef unsigned int u_int;

typedef int s32;

typedef char Sint8;

typedef signed int Sint32;

typedef char Char8;

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef void *SRD;

typedef struct {
               Sint8 used;
               Sint8 unk1;
               Sint8 stat;
               Sint8 unk3;
               Sint32 unk4;
               Sint32 unk8;
               Sint32 unkC;
               Sint32 unk10;
               Sint32 unk14;
               Sint32 unk18;
               SRD srd;
               sceCdlFILE unk20;
               char pad44[4];
} DVG_CI_OBJ;

typedef DVG_CI_OBJ *DVG_CI;

extern ;

void dvci_call_errfn(void *obj, const Char8 *msg);

s32 dvCiSeek(DVG_CI handl, s32 offset, s32 whence);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define CLAMP(val, min, max) (MAX(MIN((val), (max)), (min)))

extern char D_0021E868[];

// src: DECOMPME vlOcl.c dvCiSeek
Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    if (whence == 0) {
        handl->unkC = offset;
    } else if (whence == 2) {
        handl->unkC = handl->unk8 + offset;
    } else if (whence == 1) {
        handl->unkC += offset;
    }

    handl->unk14 = 0;
    handl->unkC = CLAMP(handl->unkC, 0, handl->unk8);
    return handl->unkC;
}
