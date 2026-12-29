/* BOTH GAMES | include > lbs_match_record_decls.h */
#ifndef LBS_MATCH_RECORD_DECLS_H
#define LBS_MATCH_RECORD_DECLS_H

#include "common.h"

void SetSendData8(void *, s32);
void SetSendData16(void *, s32);
void SetSendData32(void *, u32);
void SetSendStringData2(void *, char *, s32);
extern u8 send_work[];
void SetSendCommandLen(void *);
void Write_Socket(void *);
typedef struct {
u8 unk0, unk1, unk2, unk3;
u32 unk4;
u32 unk8;
u8 unkC, unkD, unkE;
u8 unkF, unk10, unk11;
char id0[8];
char id1[8];
char id2[8];
char name0[0x11];
char name1[0x11];
char name2[0x11];
char unk5D[0x10];
u8 unk6D;
u8 unk6E[2];
u16 unk70[8];
u8 unk80[4];
} NetMatchRecord;
extern NetMatchRecord D_0064CA94[];

#endif
