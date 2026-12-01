// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/sound.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gSndStageCount hdpack
#define Sound_StageBank flSndJointSet

#include "mh2/cse.h"
#include "mh2/syssettings.h"
#include "mh2/bgm.h"
#include "mh2/sound.h"
#include "mh2/display.h"
#include "mh2/engine_math.h"
#include "mh2/rand.h"

typedef struct SndFile {
    u32 unk0[2];
    u32 headOffset;     /* 0x08: bank header (Head/Prog/Smpl/Vagi) */
    u32 headSize;       /* 0x0C */
    u32 bodyOffset;     /* 0x10: sample data */
    u32 bodySize;       /* 0x14 */
    u32 seOffset;       /* 0x18: SE table */
    u32 seSize;         /* 0x1C */
} SndFile;

typedef struct SndRange {
    f32 near;           /* 0x00: full volume up to here */
    f32 step;           /* 0x04: distance per curve entry */
    f32 far;            /* 0x08: silent from here (kind 4: clamped to it) */
    f32 idOffset;       /* 0x0C: added to the SE id */
} SndRange;

typedef struct SndVolCurve {
    s32 vol[17];        /* 0x00 */
    s32 battleVol[17];  /* 0x44 */
} SndVolCurve;

typedef struct SndVec {
    f32 x, y, z;
} SndVec;

extern s32 gFlipCountdown;
extern u8 gSndSpuMapData[];
extern u8 gSndBankData[];
extern u8 gSndSeData[];
extern u8 *gSndSpuMapBuf;
extern u8 *gSndSeBufs[16];
extern u32 gSndSeBufSizes[16];
extern u8 *gSndBankBufs[16];
extern u32 gSndBankBufSizes[16];
extern s32 gSndStageCount;
extern u8 *gSndStageHeads[4];
extern u32 gSndStageHeadUsed;
extern u32 gSndStageBodyUsed;
extern u8 *gSndStageHeadBase;
extern u8 *gSndStageBodyBase;
extern SndRange gSePosRanges[];

void *memcpy(void *dst, void *src, u32 n);
s32 Sound_LoadMergedBanks(SndFile *f, u8 *out, u32 slot);

void Sound_Init(void);

void Sound_InitBuffers(void);

void Sound_LoadSpuMap(void);

s32 Sound_Update(void);

u8 *Sound_GetSeBuf(u32 slot);

u32 Sound_GetSeBufSize(u32 slot);

u8 *Sound_GetBankBuf(u32 slot);

u32 Sound_GetBankBufSize(u32 slot);

static inline void Sound_SetSe(u32 slot, u8 *src, u32 size) {
    u8 *buf = Sound_GetSeBuf(slot);

    Sound_GetSeBufSize(slot);
    memcpy(buf, src, size);
    Snd_SetSeTable(slot, (CseSeTable *)buf);
}

static inline void Sound_SetBank(u32 slot, u8 *src, u32 size) {
    u8 *buf = Sound_GetBankBuf(slot);

    Sound_GetBankBufSize(slot);
    memcpy(buf, src, size);
    Snd_SetBank(slot, buf);
}

s32 Sound_LoadBankFile(s32 data, s32 slot);

s32 Sound_LoadMergedBanks(SndFile *file, u8 *out, u32 slot);

s32 Sound_LoadBank(SndFile *file, u32 slot);

s32 Sound_LoadBankWait(SndFile *file, u32 slot);

s32 Sound_CheckTransfer(void);

s32 Sound_LoadStaged(SndFile *file, u8 *out, u32 slot);

s32 Sound_SetSpuMapPage(u32 page);

s32 Sound_SetEffect(s32 core, s32 mode, s32 depth, s32 delay, s32 feedback);

s32 Sound_StopAll(void);

s32 Sound_StopBank(s32 slot);

void Sound_SetOutputMode(s32 mode);

s32 Sound_GetSeModValue(u32 slot, u32 id, s32 modIndex);

void Sound_SetSeIds(u32 slot, u32 id, u8 ownerType, u8 ownerSlot, s32 table);

s32 Sound_PlaySeVolPan(u32 slot, u32 id, s32 vol, s32 pan, s32 unused, s32 prog);

s32 Sound_PlaySe(u32 slot, u32 id, CseOpt *opt);

extern s32 *gSePosVolCurves[];
extern s32 *gSePosCurves2[];
extern SndVec gSndForwardAxis;
extern u8 gViewMatrix[];
extern SndVec gCamPos;
#define gSndOutputSetting (gSysSettings.soundMode)
#define gSndSeVolSetting (gSysSettings.seVolume)

s32 Sound_PlaySePos(u32 slot, u32 id, s32 prog, void *pos, s32 kind, s32 update);

s32 Sound_PlaySeAtPos(u32 slot, u32 id, s32 prog, void *pos, s32 kind, s32 update);

void Sound_InitStaging(u8 *headBase, u8 *bodyBase);


/* Copies a .snd file's bank header and sample data to the staging areas.
 * The volatile read of headSize reads it through a0, before the parameter
 * is copied to s0, as the game does. */
// src: MH2 0x0018FAC0
// src: MH1 0x002162F0
void Sound_StageBank(SndFile *file) {
    u8 *head = gSndStageHeadBase + gSndStageHeadUsed;

    memcpy(head, (u8 *)file + file->headOffset, ((volatile SndFile *)file)->headSize);
    gSndStageHeads[gSndStageCount] = head;
    memcpy(gSndStageBodyBase + gSndStageBodyUsed, (u8 *)file + file->bodyOffset, file->bodySize);
    gSndStageHeadUsed += file->headSize;
    gSndStageBodyUsed += file->bodySize;
    gSndStageCount++;
}

extern u32 gSndSeBufSizes[16];
extern u32 gSndBankBufSizes[16];
extern SndVolCurve gSePosVolCurves_0;
extern SndVolCurve gSePosVolCurves_1;
extern SndVolCurve gSePosVolCurves_2;
extern SndVolCurve gSePosVolCurves_3;
extern SndVolCurve gSePosVolCurves_4;
extern SndVolCurve gSePosVolCurves_5;
extern SndVolCurve gSePosVolCurves_6;
extern SndVolCurve gSePosVolCurves_7;
extern SndVolCurve gSePosVolCurves_8;
extern SndVolCurve gSePosVolCurves_9;
extern SndVolCurve gSePosVolCurves_10;
extern SndVolCurve gSePosVolCurves_11;
extern SndVolCurve gSePosVolCurves_12;
extern SndVolCurve gSePosVolCurves_13;
extern SndVolCurve gSePosVolCurves_14;
extern SndVolCurve gSePosVolCurves_15;
extern SndVolCurve gSePosVolCurves_16;
extern SndVolCurve gSePosVolCurves_17;
extern SndVolCurve gSePosVolCurves_18;
extern SndVolCurve gSePosVolCurves_19;
extern SndVolCurve gSePosVolCurves_20;
extern SndVolCurve gSePosVolCurves_21;
extern SndVolCurve gSePosVolCurves_22;
extern SndVolCurve gSePosVolCurves_23;
extern SndVolCurve gSePosVolCurves_24;
extern SndVolCurve gSePosVolCurves_25;
extern SndVolCurve gSePosVolCurves_26;
extern s32 *gSePosVolCurves[28];
extern SndRange gSePosRanges[27];
extern s32 gSePosCurves2_24[20];
extern s32 *gSePosCurves2[28];
extern SndVec gSndForwardAxis;
