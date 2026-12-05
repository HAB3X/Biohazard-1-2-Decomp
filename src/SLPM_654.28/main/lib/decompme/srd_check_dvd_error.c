// cc: ee-gcc2.96 -O2 -G0 -g2
/* From a matched decomp.me scratch (decomp.me/scratch/y8to5): y8to5.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

typedef int s32;

typedef char Sint8;

typedef signed int Sint32;

void scePrintf(const char *fmt, ...);

extern ;

extern ;

extern ;

extern ;

void SRD_SetHistory(Sint32 arg0);

typedef struct {
    Sint8 unk0;
    Sint8 unk1;
    Sint8 unk2;
    char pad3[0x2D];
    Sint32 fd;
    Sint32 unk34;
} SRD_OBJ;

typedef SRD_OBJ* SRD;

s32 sceCdGetError();

extern s32 volatile srd_debug_geterror;

extern s32 volatile srd_geterror_call;

extern s32 volatile srd_geterror_locked;

extern char D_0021E1A0[];

// src: DECOMPME y8to5.c srd_check_dvd_error
s32 srd_check_dvd_error(SRD srd)  {
    s32 cd_err;

    if (srd_geterror_call == 0) {
        return 0;
    }
    if (srd->unk2 != 2) {
        return 0;
    }
    
    srd_debug_geterror = 1;

    if (srd_geterror_locked == 1) {
        SVM_LockRsc();
        SRD_SetHistory(0x1400);
        cd_err = sceCdGetError();
        SRD_SetHistory(0x1401);
        SVM_UnlockRsc();
    } else {
        SRD_SetHistory(0x1500);
        cd_err = sceCdGetError();
        SRD_SetHistory(0x1501);
    }
    
    srd_debug_geterror = 0;

    if ((cd_err + 1) >= 2U) {
        srd->unk34 = cd_err;
        scePrintf(D_0021E1A0 /* "SRD: Drive Error (sceCdGetError = 0x%x)\r\n" */, cd_err);
        return 1;
    }

    return 0;
}
