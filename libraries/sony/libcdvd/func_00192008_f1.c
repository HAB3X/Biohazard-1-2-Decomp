// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libcdvd > func_00192008_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libcdvd/func_00192008.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define D_005C8DEC _sceCd_scmd_semid
#define D_005C9FC0 _sceCd_scmdrdata
#define D_005CA940 _sceCd_cd_scmd
#define flvecCalcDistance _sceCd_scmd_prechk
#define func_00192008 sceCdPowerOff
#define func_0019B140 SignalSema
#define func_0019EE30 sceSifCallRpc

extern int D_005C9FC0[2];
extern int D_005C8DEC;
extern char D_005CA940[];
int flvecCalcDistance(int);
void func_0019B140(int);
int func_0019EE30(void *,int,int,void *,int,void *,int,void *,void *);

/* Sends the drive its short command number 33 and returns two numbers from the answer. An earlier note here says the
   command switches the console off; the code itself only shows the command's number. In: `a`, where to put the second
   number. Out: the first number, or 0 when the drive was busy or did not answer.
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libcdvd/func_00192008.c func_00192008
int func_00192008(int *a) {
 int *buf;
 int r;
 /* Step 1. Take the lock for short commands and make sure the drive is free. */
 if(!flvecCalcDistance(33)) return 0;
 /* Step 2. Send command 33 and wait. On failure let go of the lock. */
 buf=D_005C9FC0;
 if(func_0019EE30(D_005CA940,33,0,0,0,buf,8,0,0)<0) {
 func_0019B140(D_005C8DEC); return 0;
 }
 /* Step 3. Copy the two numbers out of the answer and let go of the lock. */
 *a=*(int *)((unsigned int)(buf+1)|0x20000000);
 r=*(int *)((unsigned int)buf|0x20000000);
 func_0019B140(D_005C8DEC);
 return r;
}
