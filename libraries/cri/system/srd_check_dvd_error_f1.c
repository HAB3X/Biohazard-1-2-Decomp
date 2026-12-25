// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 1 ONLY | libraries > cri > system > srd_check_dvd_error_f1.c */
/* CRI SRD sector reads: the drive's error.
   From a matched decomp.me scratch (decomp.me/scratch/y8to5).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef int s32;
typedef char Sint8;
typedef signed int Sint32;

typedef struct {
    Sint8 used;
    Sint8 devtype;
    Sint8 stat;      /* 2: reading (SRD_GetStat) */
    char pad3[0x2D];
    Sint32 fd;
    Sint32 error;    /* the last error number */
} SRD_OBJ;

typedef SRD_OBJ* SRD;

extern s32 volatile srd_debug_geterror;
extern s32 volatile srd_geterror_call;
extern s32 volatile srd_geterror_locked;
extern char D_0021E1A0[];

void scePrintf(const char *fmt, ...);
void SRD_SetHistory(Sint32 arg0);
s32 sceCdGetError();

/* While a disc read is going on, asks the drive whether it has hit an error. A player would see such an error as the
   game stalling on a scratched disc. In: `srd`, the request record. Out: 1 when the drive reports an error (stored in
   the record and printed for developers); 0 when it reports none (0) or -1, when no read is going on, or when the
   check is switched off.
   Name: CRI's, from Monster Hunter's symbol list. The file reader calls it on each round of a disc read (srd_exec_dvd),
   whenever the game loads from the disc.
   Games: File 1 only.
   Versions: Japanese. */
// src: DECOMPME y8to5.c srd_check_dvd_error
s32 srd_check_dvd_error(SRD srd) {
    s32 cd_err;

    if (srd_geterror_call == 0) {
        return 0;
    }
    if (srd->stat != 2) {
        return 0;
    }

    srd_debug_geterror = 1;

    /* Ask the drive for its error, holding the "resource" lock if the game asked for that. The SRD_SetHistory marks
       let developers see where the console was if it hangs in the call. */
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

    if ((cd_err + 1) >= 2U) {           /* neither 0 (no error) nor -1 */
        srd->error = cd_err;
        scePrintf(D_0021E1A0 /* "SRD: Drive Error (sceCdGetError = 0x%x)\r\n" */, cd_err);
        return 1;
    }

    return 0;
}
