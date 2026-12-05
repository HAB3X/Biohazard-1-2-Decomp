// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/5BGpS): 5BGpS.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define dvCiTell func_00139988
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

s32 dvCiTell(DVG_CI handl);

extern char D_0021E868[];

// src: DECOMPME 5BGpS.c dvCiTell
Sint32 dvCiTell(DVG_CI handl)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    return handl->unkC;
}
