/* BOTH GAMES | include > aq_leaf_decls.h */
#ifndef AQ_LEAF_DECLS_H
#define AQ_LEAF_DECLS_H

#include "common.h"
#include "aq_shop.h"
#include "boot_info.h"

extern u8 gSystemSave[];
extern s8 gOptionsSessionReady[];
extern u8 D_0048C029[];
extern u8 gAqState[];
extern AQSHOPSLOT lbShop[];
extern u8 D_008B4C40[];
int CngNetAQConnectIdGet();
extern u8 D_00825410[], D_00825610[];
#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
typedef struct { u8 unk0[0x10]; s8 used; u8 pad[0x27]; } AQSLOT;    /* 0x38 bytes: the ids are longer */
#else
typedef struct { s8 used; u8 pad[0x2F]; } AQSLOT;
#endif
typedef struct { s16 unk0; s16 unk2; u8 *unk4; u8 *unk8; } AQPlTime;
extern AQSLOT CNFile[];
extern AQPlTime D_00825CC0[];

extern char D_00824BE0[];
extern char D_00824BF8[];
extern char D_00824C08[];
extern char D_00824C10[];
extern char D_00824C30[];
extern char D_00824C50[];
extern char D_00824C70[];
extern char D_00824C90[];
extern char D_00824CB0[];
extern char D_00824CD0[];
extern char D_00824D00[];
extern char D_00824D20[];
extern char D_00824D30[];
extern char D_00824D50[];
extern char D_00824D70[];
extern char D_00824D90[];
extern char D_00824DB0[];
extern char D_00824DC8[];
extern char D_00824DE0[];
extern char D_00824E00[];
extern char D_00824E20[];
extern char D_00824E40[];
extern char D_00824E60[];
extern char D_00824E80[];
extern char D_00824EA0[];
extern char D_00824EC0[];
extern char D_00824EF0[];
extern char D_00824F10[];
extern char D_00824F40[];
extern char D_00824F60[];
extern char D_00824F90[];
extern char D_00824FC0[];
extern char D_00824FE0[];
extern char D_00825000[];
extern char D_00825020[];
extern char D_00825050[];
extern char D_00825080[];
extern char D_008250A0[];
extern char D_008250C0[];
extern char D_008250E0[];
extern char D_00825110[];
extern char D_00825130[];
extern char D_00825160[];
extern char D_00825180[];
extern char D_008251A0[];
extern char D_008251C0[];
extern char D_008251E0[];
extern char D_00825210[];
extern char D_00825230[];
extern char D_00825240[];
extern char D_00825260[];
extern char D_00825280[];
extern char D_008252A0[];
extern char D_008252C0[];
extern char D_008252E0[];
extern char D_00825300[];
extern char D_00825320[];
char *func_599D00(s32 id);
void copy_record_label_one_line(char *dst, s32 id);
s32 MatchPlayer_IsCoded(u8 id);

#endif
