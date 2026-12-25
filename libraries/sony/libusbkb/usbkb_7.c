// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > usbkb_7.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/usbkb/usbkb_7.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. The keyboard record is in include/sdk/libusbkb.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

/* Takes the oldest key out of a keyboard's queue of keys waiting to be reported again (key repeat). The key reading
   (SetResult_Read) calls it when the driver has nothing new. In: `i`, which keyboard; `out`, where to put the key.
   Out: 0 when a key was taken, -1 when the queue is empty. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_7.c pop_repbuf
int pop_repbuf(int i, unsigned short* out)  {
    UsbKbRepeat* q = &USBKB_dev[i].repeat;
    if (q->queued <= 0) return -1;
    /* The queue holds four keys: after the last place, the next comes from the first again. */
    *out = q->queue[q->queueOut++];
    if (q->queueOut >= 4) q->queueOut = 0;
    q->queued--;
    return 0;
}

extern unsigned short sceUsbKbCnvRawCode(int,unsigned char,unsigned char,unsigned short);

/* Copies a list of keys, turning each raw key number into its character when the keyboard is set to give characters
   (its code type, sceUsbKbSetCodeType). The key reading (SetResult_Read) calls it for each report. In: `kb`, which
   keyboard; `mods`, the held modifier keys; `locks`, the lock lights; `count`, the most keys; `src`, the keys; `dst`,
   where to put them. Out: how many were copied (the copy stops at the first 0). Name: from Monster Hunter's symbol
   list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/usbkb/usbkb_7.c cnv_keycode
int cnv_keycode(int kb,unsigned char mods,unsigned char locks,int count,unsigned short *src,unsigned short *dst)
{
 UsbKbDev *p=&USBKB_dev[kb];
 int n=0,i;
 switch(p->codetype){
 /* Code type 0: copy the raw key numbers as they are. */
 case 0:
  for(i=0;i<count && src[i];i++)dst[i]=src[i];
  n=i;break;
 /* Code type 1: turn each into its character, with the keyboard's layout table. */
 case 1:
  for(i=0;i<count && src[i];i++)dst[i]=sceUsbKbCnvRawCode(p->arrange,mods,locks,src[i]);
  n=i;break;
 }
 return n;
}
