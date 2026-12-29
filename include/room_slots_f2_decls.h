/* FILE 2 ONLY | include > room_slots_f2_decls.h */
#ifndef ROOM_SLOTS_F2_DECLS_H
#define ROOM_SLOTS_F2_DECLS_H

#include "common.h"

extern s8 gNetFront[];
extern u16 D_0062E682[];
extern char *D_005DE358[];
u8 *allocate_first_free_overlay_callback(void);
void ui_draw_set_size(s32);
void ui_draw_set_color(s16);
void draw_lobby_text(s32 x, s32 y, s8 layer, void *s);
char *Character_GetCapitalName(s32);
char *get_alternate_character_name(s32);
s32 lookup_id_to_index(s32);
extern u8 D_0062E235[], D_0062EE35[];
extern s16 D_0062E322[], D_0062E234[];
extern s8 D_0062E24A[][4], D_0062E24B[][4];
extern u16 f2_D_005EBF90[][2], D_005EBF92[][2], D_005EBFA0[];
extern char D_005FD340[], D_005FD348[]; /* "%s%s", "№%02d" ("No.%02d") */
/* The slots' three picture numbers, as the data at f2_D_0024AB18 holds them (6 bytes). */
typedef struct {
    u16 unk[3];
} F2SlotPics;

extern F2SlotPics f2_D_0024AB18;

#endif
