// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -DXPT_TGT_EE
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/sfd_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "re4cri/cri_xpt.h"

typedef struct {
	Uint8 pad[0x1F3C];
	void *sfbuf;
} SFD_OBJ;

typedef struct {
	Sint32 (*Init)();
	Sint32 (*Finish)();
	Sint32 (*ExecServer)();
	Sint32 (*Create)();
	Sint32 (*Destroy)();
	Sint32 (*Standby)();
	Sint32 (*Start)();
	Sint32 (*Stop)();
	Sint32 (*Pause)();
	Sint32 (*GetWrite)();
	Sint32 (*AddWrite)();
	Sint32 (*GetRead)();
	Sint32 (*AddRead)();
	Sint32 (*Seek)();
} SFD_TR_IF;

extern void SFLIB_SetErr(void *sfd, Sint32 code);
extern Sint32 SFBUF_RingAddWrite(SFD_OBJ *sfd, void *sfbuf, Sint32 a, Sint32 b);
extern Sint32 SFBUF_RingGetWrite(SFD_OBJ *sfd, void *sfbuf, void *a);
extern void SFBUF_SetPrepFlg(SFD_OBJ *sfd, void *sfbuf, Sint32 flg);

Sint32 SFMEM_Seek(void);

Sint32 SFMEM_AddRead(void *sfd);

Sint32 SFMEM_GetRead(void *sfd);

Sint32 SFMEM_AddWrite(SFD_OBJ *sfd, Sint32 a, Sint32 b);

Sint32 SFMEM_GetWrite(SFD_OBJ *sfd, void *a);


// Nothing to do.
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Pause
Sint32 SFMEM_Pause(void) {
	return 0;
}


// Nothing to do.
// src: RE4CRI src/lib/sfd_mem.c SFMEM_Stop
Sint32 SFMEM_Stop(void) {
	return 0;
}

Sint32 SFMEM_Start(void);

Sint32 SFMEM_Standby(void);

Sint32 SFMEM_Destroy(void);

Sint32 SFMEM_Create(void);

Sint32 SFMEM_ExecServer(SFD_OBJ *sfd);

Sint32 SFMEM_Finish(void);

Sint32 SFMEM_Init(void);

extern const SFD_TR_IF SFD_tr_in_mem;
