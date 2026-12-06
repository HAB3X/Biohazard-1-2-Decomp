/* NETWK.BIN: lobby server client: command 0x19, the room rule held at D_0064CA94 (FF when none is set). */
#include "common.h"
#include "netwk_ver.h"

/* the rule block of D_0064CA94; the offsets the command sends */
typedef struct {
    u8 unk0, unk1, unk2, unk3;
    u32 unk4;                       /* 0x4 */
    u32 unk8;                       /* 0x8 */
    u8 unkC, unkD, unkE, unkF, unk10, unk11;
    char unk12[8];                  /* 0x12: three 6-byte strings from here */
    char unk1A[8];                  /* 0x1A */
    char unk22[8];                  /* 0x22 */
    char unk2A[0x11];               /* 0x2A */
    char unk3B[0x11];               /* 0x3B */
    char unk4C[0x11];               /* 0x4C */
    char unk5D[0x10];               /* 0x5D */
    u8 unk6D;                       /* 0x6D: 0 when no rule is set */
    u8 unk6E[2];
    u16 unk70[8];                   /* 0x70 */
    u8 unk80[4];
} NetRoomRule; /* 0x84 */

extern NetRoomRule D_0064CA94[];
extern u8 send_work[];
#ifdef VERSION_F2
extern u8 D_0066A802[], D_0066A803[];
void func_005587F0(void *, s32);
#define SetSendResult(w, r) func_005587F0(w, r)
#else
void SetSendResult(void *, s32);
#endif

void SetSendCommand(void *, s32);
void SetSendData8(void *, s32);
void SetSendData16(void *, s32);
void SetSendData32(void *, u32);
void SetSendStringData2(void *, char *, s32);
void SetSendCommandLen(void *);
void Write_Socket(void *);
u32 strlen(const char *);

/* match: with copy propagation on, mwcc reads the first field by address instead of through r */
#pragma push
#pragma opt_propagation off
void func_00556C90(void) {
    NetRoomRule *r = D_0064CA94;

    SetSendCommand(send_work, 0x19);
    if (r->unk6D != 0) {
#ifdef VERSION_F2
        SetSendData16(send_work, 0x4567);
#else
        SetSendData16(send_work, 0x3456);
#endif
        SetSendStringData2(send_work, r->unk5D, 0xF);
#ifdef VERSION_F2
        SetSendData8(send_work, D_0066A802[0]);
        SetSendData8(send_work, D_0066A803[0]);
#else
        SetSendData8(send_work, 0);
        SetSendData8(send_work, 0);
#endif
        SetSendData8(send_work, r->unk6D);
        SetSendData8(send_work, r->unk0);
        SetSendData8(send_work, r->unk1);
        SetSendData8(send_work, r->unk2);
        SetSendData8(send_work, r->unk3);
        SetSendData32(send_work, r->unk4);
        SetSendData32(send_work, r->unk8);
        SetSendData8(send_work, r->unkC);
        SetSendData8(send_work, r->unkF);
        SetSendStringData2(send_work, r->unk12, 6);
        SetSendStringData2(send_work, r->unk2A, (u16)strlen(r->unk2A));
        SetSendData8(send_work, r->unkD);
        SetSendData8(send_work, r->unk10);
        SetSendStringData2(send_work, r->unk1A, 6);
        SetSendStringData2(send_work, r->unk3B, (u16)strlen(r->unk3B));
        SetSendData8(send_work, r->unkE);
        SetSendData8(send_work, r->unk11);
        SetSendStringData2(send_work, r->unk22, 6);
        SetSendStringData2(send_work, r->unk4C, (u16)strlen(r->unk4C));
        SetSendData16(send_work, r->unk70[0]);
        SetSendData16(send_work, r->unk70[1]);
        SetSendData16(send_work, r->unk70[2]);
        SetSendData16(send_work, r->unk70[3]);
        SetSendData16(send_work, r->unk70[4]);
        SetSendData16(send_work, r->unk70[5]);
        SetSendData16(send_work, r->unk70[6]);
        SetSendData16(send_work, r->unk70[7]);
    } else {
        SetSendResult(send_work, 0xFF);
    }
    SetSendCommandLen(send_work);
    Write_Socket(send_work);
}
#pragma pop
