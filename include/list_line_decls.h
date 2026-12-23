/* BOTH GAMES | include > list_line_decls.h */
#ifndef LIST_LINE_DECLS_H
#define LIST_LINE_DECLS_H

#include "common.h"
#include "netwk_widget.h"

extern s16 D_005E9C30[]; /* the lines' rows */
extern NetListLine *D_005DDFD4[];
extern char D_005FA830[];
extern s8 D_006A72F0[]; /* per entry: 0 none, else the mark's kind */
extern s8 D_0062EB05[]; /* the list is shown */
extern s8 D_0062EB06[]; /* the line picked */
extern s8 D_0062EB07[]; /* the first entry shown */
s8 read_profile_signed_mode_byte(void);
void ui_draw_set_size(s32 size);
void ui_draw_set_color(s16 i);
typedef struct {
char name[8];
char second[0x10];
s32 state;
u8 unk1C[0x30 - 0x1C];
} NetEntryLine;
extern NetEntryLine D_006A7330[];

#endif
