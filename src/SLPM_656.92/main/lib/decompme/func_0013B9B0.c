// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/W1ey5): W1ey5.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define dvCiOptFn1 func_0013B9B0
#define dvci_filesize_lower htci_filesize_lower
#define dvci_filesize_upper htci_filesize_upper
#define dvci_getnumtr_lower htci_getnumtr_lower
#define dvci_getnumtr_upper htci_getnumtr_upper

typedef unsigned char u_char;

typedef unsigned int u_int;

typedef int s32;

typedef char Sint8;

typedef signed int Sint32;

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

s32 dvCiOptFn1(DVG_CI handl, s32 arg1);

s32 dvci_filesize_lower(DVG_CI handl);

s32 dvci_filesize_upper(DVG_CI handl);

s32 dvci_getnumtr_lower(DVG_CI handl);

s32 dvci_getnumtr_upper(DVG_CI handl);

// src: DECOMPME W1ey5.c dvCiOptFn1
Sint32 dvCiOptFn1(DVG_CI handl, Sint32 arg1)  {
    Sint32 result = 0;
    if (!handl) {
        return 0;
    }

    switch (arg1) {
        case 0xC8:
            result = dvci_getnumtr_upper(handl);
            break;
        case 0xC9:
            result = dvci_getnumtr_lower(handl);
            break;
        case 0xCA:
            result = dvci_filesize_upper(handl);
            break;
        case 0xCB:
            result = dvci_filesize_lower(handl);
            break;
        case 0xCC:
            result = dvci_filesize_upper(handl);
            break;
        case 0xCD:
            result = dvci_filesize_lower(handl);
            break;
        case 0x12B:
            result = 1;
            break;
    }

  return result;
}
