/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/afs_files.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define Stream_Update clr_eft_work

#include "mh2/common.h"
#include "mh2/syssettings.h"
#include "mh2/stream.h"
#include "mh2/ram_areas.h"
#include "mh2/sound.h"
#include "mh2/libc.h"

extern u8 gDmcamGroupAlt[2];
extern u8 gDmcamGroup[2];
extern char gMibPtName[];
extern char gEmcmdPtName[];
extern char gBrdataPtName[];
extern char gDmcamPtName[];
extern u8 gAfsPtInfo4[];

#define DMCAM_CACHE_MAX 16
#define DMCAM_FREE 255                  /* gDmcamId of a free entry */
#define DMCAM_NO_FILE 128               /* gDmcamFileIds from here on: no file */
#define EMCMD_FILE_MAX 65536            /* bytes Emcmd_Read clears */

extern s32 gDmcamCount;
extern u8 gDmcamId[DMCAM_CACHE_MAX];
extern s32 gDmcamSize[DMCAM_CACHE_MAX];
extern u8 *gDmcamAddr[DMCAM_CACHE_MAX];
extern u8 D_5FE840[];
extern u8 D_8B4D00[];
extern u32 *gDmcamFileIds[];

void Afs_LoadPartition(s32 ptid, s32 flid, void *ptinfo, char *name);

s32 Afs_ReadFileIdle(s32 flid, s32 ptid, void *buf);

s32 Afs_ReadFile(s32 flid, s32 ptid, void *buf);

s32 Mib_Read(s32 flid, void *buf);

void Emcmd_LoadPartition(void *ptinfo);

s32 Emcmd_Read(s32 flid, void *buf);

void Brdata_LoadPartition(void *ptinfo);

s32 Brdata_Read(void *buf, s32 flid);

void Dmcam_Init(void *ptinfo, s32 keep);

u8 *Dmcam_Load(s32 idx, s32 alt);

u8 *Dmcam_Find(s32 idx);

void Dmcam_PreloadAlt(void);

void Dmcam_Preload(void);

void Afs_LoadPartition4(void);

s32 Afs_ReadOverlay(s32 flid, void *buf);

void Sound_Boot(void);

/* The stream server's step: Stream_Update. */
// src: MH2 0x00194820
void Stream_Server(void) {
    Stream_Update();
}

#pragma rodata on
extern char gMibPtName[8];
extern char gEmcmdPtName[8];
extern char gBrdataPtName[64];
extern u32 gOverlayWindowBase[32];
#pragma rodata off

char *strcpy(char *, const char *);
extern char D_005F80F0[];
extern u8 *D_003065DC[];
s32 gfx_decode_image_dispatch(char *, u8 *, s32, s32);
s32 rescache_lookup_current(s32);
void rescache_alloc_load_variantA(s32, u8 *);

void load_single_resource(void) {
    char path[0x100];
    u8 *buf;

    strcpy(path, D_005F80F0);
    buf = D_003065DC[0];
    if (gfx_decode_image_dispatch(path, buf, 0x10001, 0) != 0 && rescache_lookup_current(0x4100) == 0) {
        rescache_alloc_load_variantA(0x4100, buf);
    }
}
