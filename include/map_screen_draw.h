/* BOTH GAMES | include > map_screen_draw.h */
#ifndef MAP_SCREEN_DRAW_H
#define MAP_SCREEN_DRAW_H

#include "common.h"
#include "map_view.h"
#include "menus_inventory_map_and_files_types.h"
#include "sprite2d.h"

/* The menu's state, as far as its four textures. */
typedef struct {
    u8 unk0[0x32D4];
    u32 tex[4];         /* 0x32D4 (D_00723EB4) */
} MenuTexView;

extern MenuTexView gMenu;
/* Its textures, by themselves. */
extern u32 D_00723EB4[];
extern AtlasEntry gMenuIcons[];

/* The icon of each kind of position record. */
extern u8 gRecordIcons[8];

/* Our player's arrow: two triangles around the origin. */
extern TexTri2D gMapArrow[2];

/* The map screen's sprites, and those shown when there are several floors; the pictures of a button in them by the
   button setting. */
extern UiSprite gMapSprites[];
extern UiSprite gMapFloorSprites[];
extern s16 gMapButtonIcons[];
extern s16 gMapFloorButtonIcons[];

s32 Map_DrawFloor(s32 floor, s32 x, s32 y, f32 size, f32 scale);
void Map_DrawDoors(s32 floor, s32 x, s32 y, f32 size, f32 scale);
s32 MapView_ProjectPlayer(MapView *view, s32 player, f32 *out);
s32 project_integer_world_xz(MapView *view, s32 x, s32 z, f32 *out);
s32 count_sprites(UiSprite *s);
void draw_ui_sprites(UiSprite *list, s32 count, u32 color);
void set_blend_mode(s32 a, s32 b);
s32 Sprite2D_DrawRectGame(Rect2D *r);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
s32 Sprite2D_DrawTexTriGame(TexTri2D *t);
void send_item_icon_packets(void);
void draw_menu_border(void);
void set_active_font_draw_order(s32 z);
void set_font_square_size(s32 n);
void set_active_font_palette_index(s32 n);
void set_active_font_packed_rgba(u32 rgba);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *text);
#ifdef VERSION_F2
void set_alpha_render_state_two(void);
void Loading_Request(void);
s32 is_jim_in_underbelly_room_4(void);
#endif

#endif
