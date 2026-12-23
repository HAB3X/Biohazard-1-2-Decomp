/* FILE 1 ONLY | menus > inventory map and files > item_screen_icons_f1.c */
/* File 1's item screen: the item and file icon buffers, the icons, counts and action buttons, the item combine and
   the page cycle, and draw_inventory_screen, which draws it all. */

#include "common.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "inventory_screens_f2.h"
#include "partner_ai.h"
#include "ui_page_cb.h"
#include "engine_sound_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_decls.h"
#include "shared_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "enemy_ai.h"
#include "game_player_decls.h"
#include "menus_collection_f1_decls.h"
#include "game_items_inventory_decls.h"
#include "enums/character.h"

/* The file icon upload buffer; it sits in the same object, 0xA0 bytes on. */
typedef struct {
    u8 pad0[0xA0];
    u32 clutCount;          /* 0xA0: how many 256-colour tables */
    s32 start;              /* 0xA4: where the buffer begins */
    u8 *clut;               /* 0xA8: the tables, 4 bytes per colour (alpha last) */
    u8 *packets[2];         /* 0xAC: the two upload packet lists */
    u8 *packetEnd[2];       /* 0xB4: where each list ends */
    s32 unkBC;
    s32 unkC0;
    s32 clutBase;           /* 0xC4 */
    s32 unkC8;
    s32 used;               /* 0xCC: bytes of the buffer in use */
    s32 unkD0;
} FileIconBuf;

extern ItemIconBuf gMapScreen;
extern s32 D_00720AA4[];
extern s32 D_00720AAC[];
extern s32 D_00720AB0[];
extern s32 D_00720AB4[];
extern s32 gImagePacketBase[];
extern s32 D_00720ABC[];
extern s32 D_00720AE4[];
extern s32 D_00720B34[];
extern s32 D_00720B38[];
extern s32 D_00720B3C[];
extern s32 D_00720B40[];
extern s32 D_00720B44[];
extern s32 D_00720B48[];

/* match: the callee reads only its first two arguments; passing the packet start as a third one puts it in a2, as the
   original has it, and makes the `addiu a1,a2,0x50` come early. */
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p, u8 *start);
u32 *append_file_clut_upload_reference(u8 *o, u32 *p, u8 *start);


/* A map's entry. Left and top are -1, with unk4C, for a map that is not placed in the world. */
typedef struct {
    u8 pad0[0x48];
    s16 size;               /* 0x48 */
    s16 left;               /* 0x4A */
    s16 unk4C;
    s16 top;                /* 0x4E */
    u8 pad50[0x5C - 0x50];
} MapDef;

typedef struct {
    u8 pad0[0x78];
    MapDef *defs;           /* 0x78 */
} ItemScreenIconsMapData;

/* The map screen's view of one map. */
typedef struct {
    u8 pad0[0x14];
    u8 map;                 /* 0x14 */
    u8 pad15[7];
    f32 size;               /* 0x1C */
    f32 scale;              /* 0x20 */
} ItemScreenIconsMapView;

/* The sub-page numbers of the item screen: current and previous. */


/* One entry of the icon atlas table (8 bytes): the picture's size is at +6 and +7. */
extern SubpageView D_00720BE0;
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
extern volatile u8 D_00389742[];
void mark_own_items_changed(DrawObjFull *o);
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s);
extern u8 gItemSelecting[];
extern u8 D_0070DDC8[];
extern UiSprite D_006FEA80[];
extern UiSprite D_006FE9F0[];
extern UiSprite D_006FEAD0[];
extern UiSprite D_006FEDE0[];
extern AtlasEntry D_006FE570[];
extern u8 D_00720B80[];
extern u8 D_00723F94[];
extern s16 D_0023B208;

s32 item_shows_count(s32 flags, u16 content);
void draw_held_item_marker(s32 n);
s32 count_sprites(UiSprite *s);
void func_006B5B60(s32 player, s32 slot);
void draw_item_action_buttons(void);
void send_item_icon_packets(void);
void func_006B4C70(void);
void draw_item_message(void);
void append_consecutive_item_icon_uploads(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void reset_ui_state_for_previous_subpage(void);
s32 get_item_name_text(s32 item);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 strlen(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);
void draw_ui_sprites(UiSprite *s, s32 n, u32 color);

extern u8 *D_006FE520[];        /* per action menu: its action list, ended by 0xFF */
extern s16 D_006FED50[][2];     /* the position of each action's row (x, y) */
extern UiSprite D_006FED70;     /* the row's background */
extern u8 D_006FED7C[];         /* a UiSprite: the highlight over the chosen row */
extern u8 D_00720B82[];         /* the chosen row */
extern u8 D_00720BA0[];         /* the popup is open */
extern u8 D_00720BA1[];         /* which action menu */
void set_active_font_cursor_xy(s32 x, s32 y);
void set_font_square_size(s32 size);
void set_active_font_packed_rgba(u32 rgba);
u8 *get_inventory_menu_label(s32 n);
void draw_text_at_cursor(u8 *text);

/* Lays out the map screen's picture upload buffer from `base`: two GS packet lists (one per display buffer) that upload
   the picture's colour tables, whose alpha is halved first in video mode 2; returns the first free address, aligned to
   64 bytes. `clutBase` is the GS address the colour tables go to.
   File 1 only. */
s32 setup_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    ItemIconBuf *buf = &gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

    gImagePacketBase[0] = base;
    D_00720AA4[0] = 0x30;
    D_00720AAC[0] = 0x75;
    D_00720AB0[0] = 0x900;
    D_00720AB4[0] = 2;
    D_00720AE4[0] = 0x28;
    aligned = (base + D_00720AB0[0] * D_00720AAC[0] + 0x3F) & ~0x3F;
    D_00720ABC[0] = aligned;
    end = (u8 *)((aligned + (D_00720AB4[0] << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
        for (alpha = buf->clut, alpha += 3, n = 0; n < (s32)(buf->clutCount << 8); n++, alpha += 4) {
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
    listSize = (buf->clutCount * 0x90 + 0x9F + buf->unk44 * 0x120) & ~0x3F;
    buf->clutBase = clutBase;
    buf->unk3C = clutBase + 0x20;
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
    buf->unk30 = 0;
    buf->unk34 = (s32)buf->packetEnd[0];
    buf->used = (s32)end - buf->start;
    buf->unk50 = buf->unk4;
    buf->unk58 = 0;
    buf->unk5C = 0;
    buf->unk60 = -2;
    buf->unk64 = 0;
    buf->unk68 = 0x80808080;
    return (s32)end;
}

/* The same for the file screen's picture: its sizes, the halved palette alpha and the two packet lists; returns the
   first free address after the buffer, aligned to 64 bytes.
   File 1 only. */
s32 setup_file_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    FileIconBuf *buf = (FileIconBuf *)&gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

    D_00720B44[0] = base;
    D_00720B34[0] = 0x80;
    D_00720B38[0] = 7;
    D_00720B3C[0] = 0x4000;
    D_00720B40[0] = 7;
    aligned = (base + D_00720B3C[0] * D_00720B38[0] + 0x3F) & ~0x3F;
    D_00720B48[0] = aligned;
    end = (u8 *)((aligned + (D_00720B40[0] << 10) + 0x3F) & ~0x3F);
    if (D_0048C00C[0] == 0) {
        for (alpha = buf->clut, alpha += 3, n = 0; n < (s32)(buf->clutCount << 8); n++, alpha += 4) {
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
    listSize = (buf->clutCount * 0x90 + 0x1BF) & ~0x3F;
    buf->clutBase = clutBase;
    buf->unkC8 = clutBase + 0x40;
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
    buf->unkD0 = 0;
    buf->unkBC = 0;
    buf->unkC0 = (s32)buf->packetEnd[0];
    buf->used = (s32)end - buf->start;
    return (s32)end;
}

/* Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed.
   File 1 only. */
s32 project_player_to_map_view(ItemScreenIconsMapView *view, s32 player, f32 *out) {
    ItemScreenIconsMapData *map = (ItemScreenIconsMapData *)&gMapScreen;
    MapDef *def;
    s16 left;

    /* match: this test reads through the global, the rest through map */
    if (((ItemScreenIconsMapData *)&gMapScreen)->defs == NULL) {
        return 0;
    }
    def = map->defs;
    def += view->map;
    view->size = def->size;
    left = def->left;
    if (left == -1 && def->unk4C == -1 && def->top == -1) {
        return 0;
    }
    out[0] = view->scale * (view->size * ((gPlayers[player].pos[0] - left) / 100.0f));
    out[1] = view->scale * (view->size * ((gPlayers[player].pos[2] - def->top) / 100.0f));
    return 1;
}

/* Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2: remembers the old page,
   resets the state of the page it leaves, plays sound 2 of bank 0 and clears the view's unk33C0. Input 0 only clears
   unk33C0.
   File 1 only. */
void cycle_ui_subpage(void) {
    SubpageView *v = &D_00720BE0;

    switch (D_00723FA0[0]) {
    case 0:
        break;
    case 1:
        v->prev = v->cur;
        if (v->cur == 2) {
            v->cur = 0;
        } else {
            v->cur++;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    case 2:
        v->prev = v->cur;
        if (v->cur == 0) {
            v->cur = 2;
        } else {
            v->cur--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    }
    v->unk33C0 = 0;
}

/* Shows the "obtained <item>" line, centred, when the item went to the local player.
   File 1 only. */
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

/* Combines the item in hand (slot) with the selected inventory item and applies the result: refusal
   sound, the two items merged into one, or one of them consumed.
   File 1 only. */
/* match: D_00389742 (the selected slot) is volatile: the original reads it again for each use instead of
   keeping the first read. */
void combine_selected_items(DrawObjFull *o, u8 *slot) {
    o->itemA = *slot;
    o->itemB = o->extraItems[D_00389742[0]];
    switch (Item_Combine(*slot, o->extraItems[D_00389742[0]])) {
    case 0:
        request_bank_zero_sound_event_three();
        break;
    case 1:
        play_bank_sound_default(5, 0);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 2:
        play_bank_sound_default(5, 0);
        if (*slot == o->handItem) {
            ItemSlot_PutAway(*slot);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        *slot = 0;
        o->extraItems[0x1C] = o->extraItems[D_00389742[0]];
        o->extraItems[D_00389742[0]] = 0;
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 3:
        play_bank_sound_default(5, 0);
        if (o->extraItems[D_00389742[0]] == o->handItem) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        o->extraItems[D_00389742[0]] = 0;
        if (slot != &o->extraItems[0x1C]) {
            o->extraItems[0x1C] = *slot;
            *slot = 0;
        }
        Char_TidyItems(o);
        mark_own_items_changed(o);
        if (o->itemEvents != 0) {
            Char_SendUpdate(o, 7);
            o->itemEvents = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    }
}

/* Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells
   wide, at (x, y); mode 1 draws it fully opaque white, any other value half-transparent.
   File 1 only. */
void draw_item_atlas_icon(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode) {
    Sprite2D s;
    s32 tex;

    tex = rescache_lookup_current(0x2604);
    if (tex != 0) {
        flReloadTexture(1, &tex);
        flSetRenderState(4, tex);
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

/* For an entry in use whose record (the pointer at 0x94) names an icon (its byte 1 is not 0xFF): draws that icon with
   append_consecutive_item_icon_uploads, or with draw_item_atlas_icon when the entry's byte 0x4D is
   set. The sixth parameter is passed on unchanged.
   File 1 only. */
void draw_item_icon_entry(s32 unused, s32 x, s32 y, u8 *e, s32 unused2, s32 mode) {
    u8 *d;
    s32 id;
    s32 b;
    s32 n;

    if (e[0] != 0) {
        d = FIELD(e, u8 *, 0x94);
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

/* Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading
   zeros; an all-zero string still draws one zero. D_006FEDC0 and D_006FEDC2 hold the row's x and y
   per index.
   File 1 only. */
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
   marking the slot of the item in hand. With the selection mode on it draws the grouped counts instead.
   File 1 only. */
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
   File 1 only. */
void draw_item_action_buttons(void) {
    UiSprite row;
    UiSprite highlight;
    s16 x;
    s16 y;
    s32 i;
    u8 *action;
    /* match: the original keeps the addresses of the two sprites' x and y in saved registers. */
    s16 *rowX;
    s16 *rowY;
    s16 *highlightX;
    s16 *highlightY;

    if (D_00720BA0[0] == 0) {
        return;
    }
    action = D_006FE520[D_00720BA1[0]];
    if (action == NULL) {
        return;
    }
    if (gUiScreen->step < 5) {
        set_font_square_size(0x10);
        set_active_font_packed_rgba(0x80808080);
        row = D_006FED70;
        i = 0;
        /* match: declared as bytes, the highlight is copied by halfwords as in the original. */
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
            if (D_00720B82[0] == i) {
                *highlightX = x;
                *highlightY = y;
                draw_ui_sprites(&highlight, 1, -1);
            }
            set_active_font_cursor_xy(x + 0x12, y + 4);
            if (D_00720BA1[0] == 9 && *action == 4) {
                draw_text_at_cursor(get_inventory_menu_label(0xB));
            } else {
                draw_text_at_cursor(get_inventory_menu_label(*action - 1));
            }
        }
    }
}

/* Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected.
   File 1 only. */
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
        for (; i < 5; i++) {
            s = *p++;
            if (i == 3 || i == 4) {
                s.id += D_00720B80[gGamePlayerNo[0] + 0x49];
                e = &D_006FE570[s.id];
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
        for (i = 0; i < 4; i++) {
            if (gUiScreen->players[i] != 0xFF) {
                func_006B5B60(gUiScreen->players[i], i);
            }
        }
        draw_item_action_buttons();
        send_item_icon_packets();
        draw_item_counts(gGamePlayerNo[0]);
        func_006B4C70();
        draw_item_message();
        Inventory_DrawVirusPercent();
        if (D_00723F94[0] != 0) {
            draw_item_screen_item_model();
        }
    }
}

/* Like open_file_by_number, but it counts only the entries whose byte-bank flag is set (the feature 0x5B query always
   returns 0 here, so that branch is the one that runs): selects the n-th such entry.
   File 1 only. */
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
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p != NULL) {
        p++;
        if (disabled_feature_query_zero(0x5B) == 0) {
            k = 0;
            for (i = 0; i < gUiScreen->fileCount; i++) {
                if (FlagBank_Test(i) == 1) {
                    if (k == n) {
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

/* Selects entry n of the bank at D_0023BFB4 (each entry holds the offset of the next) and hands its
   text range to decode_message_text_range; returns 0 when no bank is loaded.
   File 1 only. */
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
    return 1;
}
