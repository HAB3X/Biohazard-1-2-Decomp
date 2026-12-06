#ifndef GAMEDECL_H
#define GAMEDECL_H

/* Outside data and functions that several of GAME.BIN's files use, declared once. The files that declare one of
   these differently keep their own declaration (the difference is in the bytes they compile to). */

#include "common.h"

/* Data, by address. */
extern f32 D_00239CA8;   /* 0.001 */
extern f32 D_00239CD0;   /* 0.1 */
extern f32 D_00239D30;   /* 2 pi */
extern f32 D_00239E18;   /* 2 pi */
extern f32 D_00239E88;   /* how close to the axis counts as on it */
extern u8 D_0023A8F0[];   /* per door type: its first message */
extern s32 D_0023AE88;
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 D_0023BD78;   /* (pools.c) a queue's read and write positions */
extern s16 D_0023BD7C;
extern s16 D_0023BD88;   /* how many */
extern s16 D_0023BD94;   /* how many */
extern s16 D_0023BDA4;   /* shots free */
extern s16 D_0023BDB0;   /* how many */
extern s16 D_0023BDBC;   /* effect parts free */
extern s16 D_0023BDC0;   /* free */
extern s16 D_0023BDCC[2];   /* objects in each list */
extern s16 D_0023BDEC;   /* free */
extern s16 D_0023BDFC;   /* free */
extern s16 D_0023BE08;
extern s32 D_0023BEC4;   /* the objects' triangles in use */
extern s32 D_0023BED8;   /* nodes */
extern s8 D_0023BF48;   /* (the objects' grid has floors) */
extern s8 D_0023BF4C;   /* objects placed */
extern s8 D_0023BF54;   /* objects placed */
extern s32 D_0023BF5C;
extern u8 *D_0023BFBC;
extern u8 *D_0023BFC4;   /* the room's */
extern u8 D_002F88B0[0x30];   /* how the game was started (title.c) */
extern u8 D_002F88D0[];
extern s8 D_003062BD[];   /* the set in use (-1: none) */
extern f32 D_00306338[3];   /* the camera */
extern u8 D_30659C[];
extern u16 D_003065AA[];   /* the scenario */
extern u8 D_00341EB0[];   /* the things' draw function */
extern u8 D_0036397C[];
extern u8 D_00389740[0x10];
extern s32 D_003AEF6C[];
extern u8 D_00476DC5[];   /* per player */
extern s32 D_0048AE9C[];
extern u8 D_0048AEA0[];
extern u8 D_0048AEA9[];   /* (in D_0048AC10) how many of ids are set */
extern u8 D_0048AEB0[];
extern u16 D_0048AFB0[][6];   /* per room: [0] open, [1] seen, [2] locked, [3] ..., [5] ... */
extern u32 D_0048BBC0[];
extern u8 D_0048BBE0[];   /* per event flag: who set it + 1 */
extern s8 D_0048BF50[];
extern u8 D_0048BF7D[];   /* our player number */
extern u8 D_0048BF7E[];
extern u8 D_0048BF93[];   /* counts frames */
extern u8 D_0048C01A[];   /* the difficulty */
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004BBA40[];
extern u8 D_006DE480[];   /* per effect: its mask */
extern u32 D_006E6C70[];   /* per character: the virus count that is 100% */
extern f32 D_006E6CB0[][3];   /* per character: its size */
extern s32 D_0070E6D0[];   /* the objects' triangles (collgrid.c) */
extern u8 D_0070F8B0[0x848];   /* (the map marks) */
extern s8 D_00716510[600];
extern u32 D_00719628[];   /* the timers running (a bit each) */
extern u8 D_0071A005[];
extern s16 D_0071A006[];
extern u8 D_0071A074[];
extern u8 D_0071A075[];

/* Functions, by address. */
s32 func_0018D2A0(const char *name, void *buf, s32 size);
f32 func_00191950(u32 a);
f32 func_00191B50(f32 y, f32 x);
f32 func_00191B70(f32 x);
void func_00192500(void *anim, u16 layer);
void func_0019CD60(s32 n, u32 *tex);
s32 func_001A96E0(const char *name, void *buf);
void func_001AD470(void);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
u16 func_001ADEF0(s32 n);
void func_001AE430(s32 a, s32 b);
void func_001AEE30(void);
s32 func_001AF0A0(void);
void func_001AF1C0(u8 player);
void func_001AF240(u8 player);
s32 func_001AF340(u8 player);
void func_001B1460(void *fn, void *a, void *b);
void func_001B2C90(void);
void func_001B3960(void);
s32 func_001B6980(s32 flag);
void func_001B6FD0(f32 *pos, s32 a);
void func_001B8F00(void);
void func_001B9060(s32 arg);
s32 func_001B9C30(s16 frames, u32 color);
void func_001BA0F0(u32 color);
void func_001BA180(void);
void func_001BA7A0(s32 a);
void func_001D0300(s32 first, s32 n);
void func_001D7090(void);
void func_001D7260(s32 mode);
void func_001D7720(void);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003405D0(f32 *out, const f32 *v, f32 s);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);
f32 func_00341860(f32 x);   /* square root */
void func_00341B20(void);
void func_00341B50(void);
void func_00345480(void);
void func_00345740(void);
void func_00346810(void);
void func_00346900(void);
void func_00346990(void);
void func_003478F0(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void FlagWord_SetTold(s32 row, s32 bit, s32 col);
void FlagWord_ClearTold(s32 row, s32 bit, s32 col);
s32 Map_IsLevelShown(s32 n);
void func_00540A30(u8 room, u8 bit, s32 value);
s32 func_005436F0(void *t);
void func_005437C0(void);
void *func_00543800(void *owner, void *fn);
void func_00543CA0(void);
void func_0054BF70(f32 *to, f32 *from, f32 *out);
void func_00560880(void);
void func_00566D90(void);
void ItemSlot_ClearAllReservations(void);
void ItemSlot_PutAway(u8 slot);
void ItemSlot_UseUp(u8 slot);
s8 func_00584800(u8 item);
void Job_Unhook(s32 i);
void func_0058E420(void);
void RoomCam_Choose(void);
void MsgCam_UpdateKeys(void);
void func_005A78C0(void);
void func_005A9DB0(void);
void func_005AD2D0(f32 *pos, s16 *wait);
void func_005BF480(void);
void func_005C4260(void);
void GameState_Playing(void);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
s32 func_005E63E0(f32 r, f32 *from, f32 *to, f32 *n, f32 *push, f32 *q, u32 mask, u32 mask2, s32 thing);
void func_005E8600(void);
void func_00601F60(void);   /* (pools.c) clears the nodes */
void func_00635780(s32 a);
void Players_Update(void);
void func_00638850(void);
void func_0064F690(u8 type, s16 id);
void func_0064F8C0(void);
void func_0064FAD0(void);
void func_0064FDD0(u8 player);
void func_00651340(void);
void func_00651660(void);
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z);
void Script_SkipFalseIf(void);
void RoomObj_LoadPlacements(void);
void RoomObj_BuildGrid(void);
void RoomObj_BuildBlockedGrid(void);
void RoomObj_MoveChar(s8 now, s8 prev);
s8 RoomObj_AtCell(s8 x, s8 z);
f32 RoomObj_GetLift(u8 area);
void RoomLight_SetCurrent(u8 kind);
void func_00683A80(u8 n);
void Talk_Update(void);
void func_00687E60(s32 n, s32 on);
void func_00687E90(void);
void func_00688640(void);
void func_00688C40(void);
void func_006897A0(void);
void func_006A3B60(void);
void func_006A5A10(s32 a);
void func_006AB120(void);
void func_006AB4E0(s32 a);
s32 func_006AC490(void);
void func_006AC510(void);
void func_006AC7D0(void);
void func_006AE420(s32 mode, u8 player);
void AdxDelete__Fv(void);
void CpSnd_pause_on(void);
void Mtx_Mul(f32 *out, const f32 *a, const f32 *b);
s32 file_size_query(const char *name);
f32 flAbs(f32 x);
void flCompact(void);
s8 flGetMotionSetLoopInfo(s32 motion, f32 *out);
f32 flGetMotionSetTime(s32 motion);
void flSndAllStop(void);
void flmatInvert(f32 *out, const f32 *m);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void flmatSetTrans(f32 x, f32 y, f32 z, f32 *m);
void flvecApplyMat33_2(f32 *v, const f32 *m);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
f32 flvecCalcLength(const f32 *v);
void flvecCopy(f32 *dst, const f32 *src);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
void flvecOuterProduct(f32 *out, const f32 *a, const f32 *b);
void flvecRotY(f32 *v, f32 angle);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 is_idle(void);
void load_asset_with_callback(void);
f32 plFCVFcurveInterpolateHermite(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1);
s32 rescache_lookup_current(s32 id);

#endif
