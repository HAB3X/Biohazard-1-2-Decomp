// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libcdvd > func_00192008_f1.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libcdvd/func_00192008.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */


extern int _sceCd_scmdrdata[2];
extern int _sceCd_scmd_semid;
extern char _sceCd_cd_scmd[];
int _sceCd_scmd_prechk(int);
void SignalSema(int);
int sceSifCallRpc(void *,int,int,void *,int,void *,int,void *,void *);

/* Sends the drive its short command number 33 and returns two numbers from the answer. An earlier note here says the
   command switches the console off; the code itself only shows the command's number. In: `a`, where to put the second
   number. Out: the first number, or 0 when the drive was busy or did not answer.
   Name: Sony's library name, from Pro Evolution Soccer 6's decomp. Part of Sony's disc library; called by
   PowerOffThread.
   Games: File 1 only.
   Versions: Japanese. */
// src: PES6 src/overlays/ntgui2eu/sdk/libcdvd/sceCdPowerOff.c sceCdPowerOff
int sceCdPowerOff(int *a) {
 int *buf;
 int r;
 /* Step 1. Take the lock for short commands and make sure the drive is free (_sceCd_scmd_prechk, Sony's check
    before each short command; the donor file called it flvecCalcDistance by mistake). */
 if(!_sceCd_scmd_prechk(33)) return 0;
 /* Step 2. Send command 33 and wait. On failure let go of the lock. */
 buf=_sceCd_scmdrdata;
 if(sceSifCallRpc(_sceCd_cd_scmd,33,0,0,0,buf,8,0,0)<0) {
 SignalSema(_sceCd_scmd_semid); return 0;
 }
 /* Step 3. Copy the two numbers out of the answer and let go of the lock. */
 *a=*(int *)((unsigned int)(buf+1)|0x20000000);
 r=*(int *)((unsigned int)buf|0x20000000);
 SignalSema(_sceCd_scmd_semid);
 return r;
}
