/* FILE 1 ONLY | menus > inventory map and files > item_screen_icons_f1.c */
/* File 1's item screen (the screen the player opens to see, use and combine their items): the picture buffers of the
   map and file screens, the item icons, the counts beside them and the buttons of what can be done with an item, the
   item combine, the page cycle, and draw_inventory_screen, which draws it all each frame. An icon is a small picture of
   an item; the atlas is the one big picture all icons are cut from.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "menu_ver.h"
#include "capcom/render_state.h"
#include "map_view.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "sprite2d.h"
#ifdef VERSION_F1_PAL
s32 measure_text_width();
#define TEXT_LENGTH(s) measure_text_width(s)      /* its text has accented letters */
#else
#define TEXT_LENGTH(s) strlen(s)
#endif
#include "actor_step.h"
#include "inventory_screens_f2.h"
#include "partner_ai.h"
#include "ui_page_cb.h"
#include "engine_sound_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_decls.h"
#include "shared_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "map_state.h"
#include "enemy_ai.h"
#include "game_player_decls.h"
#include "menus_collection_f1_decls.h"
#include "game_items_inventory_decls.h"
#include "enums/character.h"
#include "item_screen_icons_f1_decls.h"

/* Used by the US and PAL code below only. */
extern s32 D_00720AA4[];
extern s32 D_00720AAC[];
extern s32 D_00720AB0[];
extern s32 D_00720AB4[];
extern s32 D_00720ABC[];
extern s32 D_00720AE4[];
extern s32 D_00720B34[];
extern s32 D_00720B38[];
extern s32 D_00720B3C[];
extern s32 D_00720B40[];
extern s32 D_00720B44[];
extern s32 D_00720B48[];

extern MapState gMapScreen;
extern s32 gImagePacketBase[];

/* match: the function called reads only its first two inputs; passing the list's start as a third one builds the
   original's code. */
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p, u8 *start);
u32 *append_file_clut_upload_reference(u8 *o, u32 *p, u8 *start);




/* The sub-page numbers of the item screen: current and previous. */


/* One entry of the icon atlas table (8 bytes): the picture's size is at +6 and +7. */
extern u8 D_00723FA0[];
extern u8 D_00720BE5[];
extern u8 D_00720790[];
extern u8 D_0070DBF0[];
extern u8 D_0070DC10[];
extern s16 D_006FEDC0[];
extern s16 D_006FEDC2[];
extern u8 *D_0023BFB4;

void decode_message_text_range(void *a, u8 *src, s32 from, s32 to);
s32 disabled_feature_query_zero(s32 slot);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
extern u8 gItemSelecting[];
extern u8 D_0070DDC8[];
extern UiSprite D_006FEA80[];
extern UiSprite D_006FE9F0[];
extern UiSprite D_006FEAD0[];
extern UiSprite D_006FEDE0[];
extern AtlasEntry gMenuIcons[];
extern u8 D_00720B80[];
extern u8 gItemModelShown[];
extern s16 D_0023B208;

s32 item_shows_count(u32 flags, u16 content);
void draw_held_item_marker(s32 n);
s32 count_sprites(UiSprite *s);
void Menu_DrawPlayerItems(s32 player, s32 slot);
void draw_item_action_buttons(void);
void send_item_icon_packets(void);
void Menu_DrawItemPageText(void);
void draw_item_message(void);
void append_consecutive_item_icon_uploads(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void reset_ui_state_for_previous_subpage(void);
s32 get_item_name_text(s32 item);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 strlen(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);

extern u8 *gItemActionLists[];        /* per action menu: its action list, ended by 0xFF */
extern s16 D_006FED50[][2];     /* the position of each action's row (x, y) */
extern UiSprite D_006FED70;     /* the row's background */
extern u8 D_006FED7C[];         /* a UiSprite: the highlight over the chosen row */
extern u8 gItemChoice[];         /* the chosen row */
extern u8 gItemPopupOpen[];         /* the popup is open */
extern u8 gItemPopupKind[];         /* which action menu */
void set_active_font_cursor_xy(s32 x, s32 y);
void set_font_square_size(s32 size);
void set_active_font_packed_rgba(u32 rgba);
u8 *get_inventory_menu_label(s32 n);
void draw_text_at_cursor(u8 *text);
#ifdef VERSION_F1_PAL
extern s32 gScreenDataEntries[];    /* SLES_515.89: the loaded screen data's entries, as in File 2 */
#endif

/* Sets out the memory for the map page's picture from `base` (its notes are gMapScreen): the picture, then its colour
   lists (palettes), then two lists of copy orders that send the colour lists to the graphics chip (one for each of
   the two screen pictures the game draws into in turn). When a menu setting (D_0048C00C, not named yet) is 0 (File
   2's twin tests 2) each colour's see-through amount is halved first, as the chip counts 128 as solid. Returns where
   the free memory starts, on a multiple of 64 bytes. `clutBase` is the place in the chip's memory the colour lists go
   to.
   Name: worked out from what it does.
   Runs when the menu's pictures load (load_menu_icon_images).
   Games: File 1 only.
   Versions: Japanese. */
s32 setup_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    MapState *buf = &gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

#ifdef VERSION_F1_PAL
    /* SLES_515.89 has File 2's form: the picture is already in memory, among the loaded screen data, and only the
       two packet lists go into the buffer. */
    D_00720AA4[0] = 0x30;
    D_00720AAC[0] = 0x75;
    D_00720AB0[0] = 0x900;
    D_00720AB4[0] = 2;
    D_00720AE4[0] = 0x28;
    aligned = gScreenDataEntries[3];
    gImagePacketBase[0] = aligned;
    aligned = (aligned + D_00720AB0[0] * D_00720AAC[0] + 0x3F) & ~0x3F;
    D_00720ABC[0] = aligned;
    if (D_0048C00C[0] == 2) {
#else

    gImagePacketBase[0] = base;
    gMapScreen.width = 0x30;
    gMapScreen.rows = 0x75;
    gMapScreen.stride = 0x900;
    gMapScreen.nclut = 2;
    gMapScreen.unk44 = 0x28;
    aligned = (base + gMapScreen.stride * gMapScreen.rows + 0x3F) & ~0x3F;
    gMapScreen.clut = (u8 *)aligned;
    end = (u8 *)((aligned + (gMapScreen.nclut << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
#endif
        for (alpha = buf->clut, alpha += 3, n = 0; n < (s32)(buf->nclut << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
#ifdef VERSION_F1_PAL
    end = (u8 *)base;
#endif
    listSize = (buf->nclut * 0x90 + 0x9F + buf->unk44 * 0x120) & ~0x3F;
    buf->tbp = clutBase;
    buf->tbp2 = clutBase + 0x20;
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0x20) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0x28) = (s32)append_item_icon_clut_upload_reference((u8 *)buf, (u32 *)(list + 0x50), list);
    }
    buf->side = 0;
    buf->cursor = buf->pktEnd[0];
    buf->used = (s32)end - (s32)buf->pixels;
    buf->spriteW = buf->width;
    buf->spriteX = 0;
    buf->spriteY = 0;
    buf->spriteZ = -2;
    buf->palette = 0;
    buf->rgba = 0x80808080;
#ifdef VERSION_F1_PAL
    return ((u32)end + 0x3F) & ~0x3F;
#else
    return (s32)end;
#endif
}

/* The same for the files page's picture: its sizes, its colour lists' see-through amount halved, and the two lists
   of copy orders; returns where the free memory starts after it, on a multiple of 64 bytes.
   Name: worked out from what it does.
   Runs when the menu's pictures load (load_menu_icon_images).
   Games: File 1 only.
   Versions: Japanese. */
s32 setup_file_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    MapState *buf = &gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

#ifdef VERSION_F1_PAL
    /* SLES_515.89 has File 2's form: the picture is already in memory, among the loaded screen data, and only the
       two packet lists go into the buffer. */
    D_00720B34[0] = 0x80;
    D_00720B38[0] = 7;
    D_00720B3C[0] = 0x4000;
    D_00720B40[0] = 7;
    aligned = gScreenDataEntries[2];
    D_00720B44[0] = aligned;
    aligned = (aligned + D_00720B3C[0] * D_00720B38[0] + 0x3F) & ~0x3F;
    D_00720B48[0] = aligned;
    if (D_0048C00C[0] == 2) {
#else

    gMapScreen.filePixels = (u8 *)base;
    gMapScreen.fileHeight = 0x80;
    gMapScreen.fileRows = 7;
    gMapScreen.fileStride = 0x4000;
    gMapScreen.fileNclut = 7;
    aligned = (base + gMapScreen.fileStride * gMapScreen.fileRows + 0x3F) & ~0x3F;
    gMapScreen.fileClut = (u8 *)aligned;
    end = (u8 *)((aligned + (gMapScreen.fileNclut << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
#endif
        for (alpha = buf->fileClut, alpha += 3, n = 0; n < (s32)(buf->fileNclut << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
#ifdef VERSION_F1_PAL
    end = (u8 *)base;
#endif
    listSize = (buf->fileNclut * 0x90 + 0x1BF) & ~0x3F;
    buf->fileTbp = clutBase;
    buf->fileTbp2 = clutBase + 0x40;
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0xAC) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0xB4) = (s32)append_file_clut_upload_reference((u8 *)buf, (u32 *)(list + 0x50), list);
    }
    buf->fileReady = 0;
    buf->fileSide = 0;
    buf->fileCursor = (u32 *)buf->filePktEnd[0];
    buf->fileUsed = (s32)end - (s32)buf->filePixels;
#ifdef VERSION_F1_PAL
    return ((u32)end + 0x3F) & ~0x3F;
#else
    return (s32)end;
#endif
}

/* Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed.
   Name: worked out from what it does.
   Runs each frame the map draws the players (Map_DrawScreen).
   Games: File 1 only.
   Versions: Japanese. */
s32 MapView_ProjectPlayer(MapView *view, s32 player, f32 *out) {
    MapState *map = &gMapScreen;
    MapFloor *def;
    s16 left;

    /* match: this test reads the map's notes by their global name, the rest through map, as the original. */
    if (gMapScreen.floors == NULL) {
        return 0;
    }
    def = map->floors;
    def += view->floor;
    view->zoom = def->size;
    left = def->left;
    if (left == -1 && def->height == -1 && def->top == -1) {
        return 0;
    }
    out[0] = view->floorScale * (view->zoom * ((gPlayers[player].pos[0] - left) / 100.0f));
    out[1] = view->floorScale * (view->zoom * ((gPlayers[player].pos[2] - def->top) / 100.0f));
    return 1;
}

/* Turns the menu to its next page (when the page buttons asked 1) or the one before (2), round the three pages
   (items, special items, files): remembers the old page, puts the new page back at its start, plays the page sound
   (sound 2 of bank 0) and clears the page buttons' request (gMenu.changePage, read here by its address name). With
   no request (0) it only clears the request.
   Name: worked out from what it does (first given by a fan's label list).
   Runs each frame of play while the item screen is open (gameplay_ui_update_dispatch); the player turns pages with
   the page buttons.
   Games: File 1 only.
   Versions: Japanese. */
void cycle_ui_subpage(void) {
    Menu *v = &gMenu;

    switch (D_00723FA0[0]) {
    case 0:
        break;
    case 1:
        v->lastPage = v->page;
        if (v->page == 2) {
            v->page = 0;
        } else {
            v->page++;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    case 2:
        v->lastPage = v->page;
        if (v->page == 0) {
            v->page = 2;
        } else {
            v->page--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    }
    v->changePage = 0;
}

/* Shows the "obtained <item>" line, centred at 380 dots down in 20-dot letters, for 90 frames (3 seconds), when the
   item went to the local player; not while the item screen is in its mode 16 (as File 2's twin). Its place across
   is worked out from the text's length less 8 (10 dots a letter), centred on the 640-dot screen.
   Name: worked out from what it does (first given by a fan's label list).
   Runs when a player takes or swaps an item from the room (Item_PickUpFromRoom, Item_SwapRoomItemAndLog).
   Games: File 1 only.
   Versions: Japanese. */
void show_local_player_obtained_item_text(s32 item, u8 slot) {
    s32 name;
    s32 x;
    s32 len;

    if (slot == gGamePlayerNo[0] && D_00720BE5[0] != 0x10) {
        D_00720790[0] = 0;
        name = get_item_name_text(item);
        if (gOptions.language == 0) {
            sprintf(D_00720790, D_0070DBF0, name);
        } else {
            sprintf(D_00720790, D_0070DC10, name);
        }
        len = strlen(D_00720790) - 8;
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}

/* Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells
   wide, at (x, y); mode 1 draws it fully opaque white, any other value half-transparent.
   Name: worked out from what it does.
   Runs each frame an item icon is drawn (draw_item_icon_entry, both games).
   Games: File 1 only.
   Versions: Japanese. */
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode) {
    Sprite2D s;
    s32 tex;

    tex = rescache_lookup_current(0x2604);
    if (tex != 0) {
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        if (mode == 1) {
            s.color = -1;
        } else {
            s.color = 0x80FFFFFF;
        }
        s.x = x;
        s.y = y;
        s.w = n * 0x30;
        s.h = 0x30;
        s.u0 = (id % 5) * 0x30;
        s.v0 = (id / 5) * 0x30;
        s.u1 = s.u0 + 0x30;
        s.v1 = s.v0 + 0x30;
        Sprite2D_DrawTexRectScreen(&s);
    }
}

/* Draws an item's icon at x, y (dots) for an item cell in use whose icon record names a picture (an empty record
   holds 255): from the item icon pictures (append_consecutive_item_icon_uploads), or from the second icon sheet
   (draw_item_atlas_icon) when the cell's sheet mark is on. mode is passed on to the drawing.
   Name: worked out from what it does.
   Runs each frame the item screen draws an item's icon, such as the spare storage place's
   (draw_local_extra_storage_icon).
   Games: File 1 only.
   Versions: Japanese. */
void draw_item_icon_entry(s32 unused, s32 x, s32 y, u8 *e, s32 unused2, s32 mode) {
    u8 *d;
    s32 id;
    s32 b;
    s32 n;

    if (e[0] != 0) {
        d = FIELD(e, u8 *, 0x94 + INVCELL_EXTRA);
        if (d != NULL) {
            id = d[1];
            if (id != 0xFF) {
                b = d[0];
                n = d[2];
                if (e[0x4D] == 0) {
                    append_consecutive_item_icon_uploads(id, b, n + 1, x, y, mode);
                } else {
                    draw_item_atlas_icon(id, b, n + 1, x, y, mode);
                }
            }
        }
    }
}

/* Draws an item's count as digit pictures, from a text of digits, leaving out leading zeros; a count of 0 still
   draws one zero. Two tables give each cell's place across and down (by idx).
   Name: worked out from what it does.
   Runs each frame the item counts are drawn (draw_item_counts, both games).
   Games: File 1 only.
   Versions: Japanese. */
void draw_item_count_digits(s32 idx, s8 *digits) {
    UiSprite s;
    s32 started;

    s.id = 0x65;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDC0[idx * 2];
    s.y = D_006FEDC2[idx * 2];
    started = 0;
    s.w = 10;
    s.h = 16;
    while (*digits != 0) {
        if (started != 0 || *digits != 0x30) {
            started = 1;
            s.id = (s8)(s32)*digits + 0x35;
            draw_ui_sprites(&s, 1, -1);
        }
        digits++;
        s.x += 10;
    }
    if (started == 0) {
        s.x -= 10;
        s.id = 0x65;
        draw_ui_sprites(&s, 1, -1);
    }
}

/* Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot),
   marking the slot of the item in hand. With the selection mode on it draws the grouped counts instead (for Cindy, her
   herb case: three groups of nine places, a count for each).
   Name: worked out from what it does.
   Runs each frame the item screen draws (draw_inventory_screen, both games).
   Games: File 1 only.
   Versions: Japanese. */
void draw_item_counts(s32 player) {
    InvCell *c;
    s32 i;
    DrawObjFull *o;
    s32 j;
    s32 n;
    s32 held;
    u8 buf[16];

    if (player == gGamePlayerNo[0]) {
        o = &gPlayers[player];
        if (gItemSelecting[0] == 0) {
            c = gUiScreen->items[player];
            for (i = 0; i < gUiScreen->itemCursor[player]; i++, c++) {
                if (c->present != 0) {
                    if (item_shows_count(c->flags, c->content) == 1) {
                        sprintf(buf, D_0070DDC8, c->count);
                        draw_item_count_digits(i, (s8 *)buf);
                    }
                    held = o->handItem;
                    if (held != 0 && c->id == (u8)held) {
                        draw_held_item_marker(i);
                    }
                }
            }
            c = gUiScreen->storage;
            if (c->present != 0) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_0070DDC8, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                    if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        } else {
            c = gUiScreen->storage;
            c++;
            if (o->character == CHARACTER_CINDY) {
                j = 0;
                n = 0;
                do {
                    for (i = 0; i < 9; i++, c++) {
                        if (c->present != 0) {
                            n++;
                        }
                    }
                    if (n != 0) {
                        sprintf(buf, D_0070DDC8, n);
                        draw_item_count_digits(j, (s8 *)buf);
                    }
                    j++;
                    n = 0;
                } while (j < 3);
                return;
            }
            for (i = 0; i < gUiScreen->itemCursor[player]; i++, c++) {
                if (item_shows_count(c->flags, c->content) == 1) {
                    sprintf(buf, D_0070DDC8, c->count);
                    draw_item_count_digits(i, (s8 *)buf);
                }
                held = o->handItem;
                    if (held != 0 && c->id == (u8)held) {
                    draw_held_item_marker(i);
                }
            }
        }
    }
}

/* Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the
   chosen one.
   Name: worked out from what it does.
   Runs each frame the item screen draws (draw_inventory_screen, both games).
   Games: File 1 only.
   Versions: Japanese. */
void draw_item_action_buttons(void) {
    UiSprite row;
    UiSprite highlight;
    s16 x;
    s16 y;
    s32 i;
    u8 *action;
#ifdef VERSION_F1_PAL
    u8 *label;
    s32 len;
#endif
    /* match: the two pictures' places are reached through pointers set once, as the original. */
    s16 *rowX;
    s16 *rowY;
    s16 *highlightX;
    s16 *highlightY;

    if (gItemPopupOpen[0] == 0) {
        return;
    }
    action = gItemActionLists[gItemPopupKind[0]];
    if (action == NULL) {
        return;
    }
    if (gUiScreen->step < 5) {
        set_font_square_size(0x10);
        set_active_font_packed_rgba(0x80808080);
        row = D_006FED70;
        i = 0;
        /* match: declared as bytes, the highlight is copied 2 bytes at a time, as the original. */
    highlight = *(UiSprite *)D_006FED7C;
        rowX = &row.x;
        rowY = &row.y;
        highlightX = &highlight.x;
        highlightY = &highlight.y;
        for (; *action != 0xFF; action++, i++) {
            x = D_006FED50[i][0];
            y = D_006FED50[i][1];
            *rowX = x;
            *rowY = y;
            draw_ui_sprites(&row, 1, -1);
            if (gItemChoice[0] == i) {
                *highlightX = x;
                *highlightY = y;
                draw_ui_sprites(&highlight, 1, -1);
            }
#ifdef VERSION_F1_PAL
            /* SLES_515.89 centres the label in the button, whatever its length. */
            if (gItemPopupKind[0] == 9 && *action == 4) {
                label = get_inventory_menu_label(0xB);
            } else {
                label = get_inventory_menu_label(*action - 1);
            }
            len = TEXT_LENGTH(label);
            set_active_font_cursor_xy(x + (0x70 - len * 8) / 2, y + 4);
            draw_text_at_cursor(label);
#else
            set_active_font_cursor_xy(x + 0x12, y + 4);
            if (gItemPopupKind[0] == 9 && *action == 4) {
                draw_text_at_cursor(get_inventory_menu_label(0xB));
            } else {
                draw_text_at_cursor(get_inventory_menu_label(*action - 1));
            }
#endif
        }
    }
}

/* Draws the whole item screen when a player is picked: the backdrop pieces, the player tabs, each player's list, the
   action buttons, the icons, the counts, the message line, the virus meter and the turning item model.
   Name: worked out from what it does.
   Runs each frame the menu shows its item page (draw_item_file_pages).
   Games: File 1 only.
   Versions: Japanese. */
void draw_inventory_screen(void) {
    UiSprite s;
    s32 i;
    UiSprite *p;
    s16 *pw;
    s16 *ph;
    AtlasEntry *e;
    s32 n;
    UiSprite *q;

    if (gUiScreen->sel != 0xFF) {
        p = D_006FEA80;
        i = 0;
        pw = &s.w;
        ph = &s.h;
        /* The backdrop: pieces 3 and 4 show the player's own colours. */
        for (; i < 5; i++) {
            s = *p++;
            if (i == 3 || i == 4) {
                s.id += D_00720B80[gGamePlayerNo[0] + 0x49];
                e = &gMenuIcons[s.id];
                *pw = e->w;
                *ph = e->h;
                draw_ui_sprites(&s, 1, 0x80FFFFFF);
            } else {
                draw_ui_sprites(&s, 1, -1);
            }
        }
        draw_ui_sprites(D_006FE9F0, count_sprites(D_006FE9F0), -1);
        q = D_006FEAD0;
        n = count_sprites(q) - 1;
        draw_ui_sprites(q, n, -1);
        q += n;
        s = *q;
        s.x = D_0023B208;
        draw_ui_sprites(&s, 1, -1);
        draw_ui_sprites(D_006FEDE0, 1, -1);
        /* Each player's item list. */
        for (i = 0; i < 4; i++) {
            if (gUiScreen->players[i] != 0xFF) {
                Menu_DrawPlayerItems(gUiScreen->players[i], i);
            }
        }
        /* Then the buttons, icons, counts, message, virus meter and item model. */
        draw_item_action_buttons();
        send_item_icon_packets();
        draw_item_counts(gGamePlayerNo[0]);
        Menu_DrawItemPageText();
        draw_item_message();
        Inventory_DrawVirusPercent();
        if (gItemModelShown[0] != 0) {
            draw_item_screen_item_model();
        }
    }
}

/* Opens the n-th found file for reading: like open_file_by_number, but it counts only the files the player has found
   (each has a found mark). The developer switch 0x5B, which would count every file, always answers 0 here, so the
   found test is the one that runs.
   Name: worked out from what it does.
   Runs when the player confirms a file on the file list (update_file_reader_page); the file opens for reading.
   Games: File 1 only.
   Versions: Japanese. */
void open_found_file(s32 n) {
    s32 i;
    s32 *p;
    s32 k;
    s32 len;
    u8 *base;
    u32 flags;
    s32 from;

    gUiScreen->pageCount = 0;
    gUiScreen->page = 0;
    gUiScreen->pages = NULL;
#ifdef VERSION_F1_PAL
    gUiScreen->unk3077 = 0xFF;    /* SLES_515.89 also keeps the file's number */
#endif
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p != NULL) {
        p++;
        if (disabled_feature_query_zero(0x5B) == 0) {
            k = 0;
            for (i = 0; i < gUiScreen->fileCount; i++) {
                if (FlagBank_Test(i) == 1) {
                    if (k == n) {
#ifdef VERSION_F1_PAL
                        gUiScreen->unk3077 = i;
#endif
                        break;
                    }
                    k++;
                }
                p = (s32 *)(base + *p);
            }
        } else {
            for (i = 0; i < n; i++) {
                p = (s32 *)(base + *p);
            }
#ifdef VERSION_F1_PAL
            gUiScreen->unk3077 = n;
#endif
        }
        len = p[0];
        flags = p[1];
        from = p[2];
        gUiScreen->pages = (s32 *)(p + 3);
        decode_message_text_range(gUiScreen->title, base, from, p[3]);
        gUiScreen->pageCount = flags & 0xFFFF;
        gUiScreen->unk3108 = (flags & 0xFFFF0000) >> 16;
        gUiScreen->bankEnd = base + len;
    }
}

/* Opens file n of the scenario's file texts for reading: walks to its entry (each entry says where the next one
   starts) and hands its text to decode_message_text_range to unscramble; returns 0 when no file texts are loaded.
   Name: worked out from what it does.
   Runs when the menu opens straight on a file (Menu_Open, the menu's opener).
   Games: File 1 only.
   Versions: Japanese. */
s32 open_file_by_number(s32 n) {
    s32 *p;
    s32 i;
    s32 len;
    u8 *base;
    u32 flags;
    s32 from;

    gUiScreen->pageCount = 0;
    gUiScreen->page = 0;
    gUiScreen->pages = NULL;
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p == NULL) {
        return 0;
    }
    p++;
    for (i = 0; i < n; i++) {
        p = (s32 *)(base + *p);
    }
    len = p[0];
    flags = p[1];
    from = p[2];
    gUiScreen->pages = (s32 *)(p + 3);
    decode_message_text_range(gUiScreen->title, base, from, p[3]);
    gUiScreen->pageCount = flags & 0xFFFF;
    gUiScreen->unk3108 = (flags & 0xFFFF0000) >> 16;
    gUiScreen->bankEnd = base + len;
#ifdef VERSION_F1_PAL
    gUiScreen->unk3077 = n;    /* SLES_515.89 also keeps the file's number */
#endif
    return 1;
}
