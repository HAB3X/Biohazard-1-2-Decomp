// cc: ee-gcc2.96 -O2 -G0 -g3
/* FILE 2 ONLY | libraries > cri > sofdec > func_0015F820_f2.c */
/* CRI Sofdec player: its ADXT sound handle.
   From a matched decomp.me scratch (decomp.me/scratch/QxXsS).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define MWSFD_GetAdxtHn func_0015FCA0
#define NULL ((void *)0)

typedef int Sint32;
typedef Sint32 Bool;
typedef void* ADXT;
typedef struct MW_PLY_OBJ *MWPLY;

extern char D_00227B88[];

Bool MWSFD_IsEnableHndl(MWPLY mwply);
void MWSFSVM_Error(const char *msg);
ADXT MWSFD_GetAdxtHn(MWPLY mwply);

/* Gives the sound player (CRI's ADX player, ADXT) that plays a movie's sound track. 0 with an error report for an
   invalid player. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME QxXsS.c mwPlyGetAdxtHn
ADXT mwPlyGetAdxtHn(MWPLY mwply) {
    if (!MWSFD_IsEnableHndl(mwply)) {
        MWSFSVM_Error(D_00227B88 /* "E1122639: mwPlyGetAdxtHn: handle is invalid." */);
        return NULL;
    }

    return MWSFD_GetAdxtHn(mwply);
}
