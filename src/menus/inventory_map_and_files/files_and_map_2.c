/* BOTH GAMES | menus > inventory map and files > files_and_map_2.c */
/* Small helpers of the in-game menu (the item, special item and file pages, and the map) that both games share: the
   map's floor lookups, the scrolling backdrops and the tint by your virus level, the file icon's drawing packet (a list
   of commands for the graphics chip), the scenario's door file, the inventory page's state resets and message, the
   menu's draw entry points and the map's place records. Several have a File 2 twin in the *_f2.c files of this folder.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "capcom/render_state.h"
#include "map_state.h"
#include "ver.h"
#include "gamedecl.h"
#include "files_background.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "item_msg_bg.h"
#include "actor_step.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "shared_decls.h"
#include "partner_ai_talking.h"
#include "menus_collection_decls.h"

extern MapState gMapScreen;
extern s32 gImagePacketBase[];
extern u8 gItemSelecting[];
s32 find_floor_of_room(u8 room, s32 y);

/* An item icon's texture. */
typedef struct {
    u8 unk0[0x10];
    s32 stride; /* 0x10 */
    u8 unk14[4];
    u8 *pixels; /* 0x18 */
} IconTex;

extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern MapViews *gMapDefinition;

extern s32 D_00281DBC[];    /* screen width */

extern FilesBackground *gFilesBackground;
extern u32 gFilesBackgroundTints[];    /* the tint colour per virus level */


/* The room's doors (door%03d.dat). */
extern DoorData gMapData;
extern char D_0070DA80[];   /* "data\rom\scene\item_msg\door%03d.dat" */
extern char D_0070DAA8[];   /* "door%03d.dat" */

/* The item page's state bytes, each under its own name. */

extern u8 gItemRequestRow[];
extern u8 gBoxTargetRow[];
extern u8 gItemPopupOpen[];
extern u8 gBoxPickEnded[];
extern u8 gItemMessageShown[];
extern u8 D_00720BE2[];
extern u8 D_00723F9A[];
extern s32 D_00723EE0[];
extern s16 D_0023B218;
extern s16 D_0023B21A;

void draw_item_icon_entry(s32 a, s32 x, s32 y, u8 *cell, s32 e, s32 mode);
extern u8 D_00720BE1[];
extern u8 D_00720BE5[];
extern u8 D_00389744[];

extern u8 gMenuDrawRegistered[];
extern u8 D_00723F9E[];
extern u8 D_006FF560[];
extern PositionRecord gPositionRecords[];

void draw_menu_page(void);
s32 count_sprites();
void draw_ui_sprites(u8 *d, s32 n, s32 x);
void draw_inventory_screen(void);
void draw_special_item_list_page(void);
void draw_file_reader_page(void);
void draw_menu_border(void);

/* Marks the menu page as shown (v 1, when its draw hook is set up) or gone (0, when the menu closes) in
   gMapScreen.shown; it stays 0 when the item icon area (gImagePacketBase) was never set up. While it is 1,
   queue_menu_background skips its sparks-only pass. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void MenuPage_SetShown(s32 v) {
    if (gImagePacketBase[0] == 0) {
        v = 0;
    }
    gMapScreen.shown = v;
}

/* Answers the map floor that holds the character's room at its height (n->pos[1], game units); the map screen calls it,
   with your character, to show your floor. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 find_npc_floor(Npc *n) {
    return find_floor_of_room(*(u8 *)&n->room, (s32)n->pos[1]);
}

/* Answers the map's next floor after the one shown (of its 16 slots, going round past the last) that exists (not 0xFF)
   and is not the one shown, or -1 when there is none. The map screen calls it when you change floors. Name: worked out
   from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 find_next_map_view(void) {
    s32 idx;
    s32 i;
    u8 *curId;
    MapViews *m;

    m = gMapDefinition;
    idx = m->cur;
    curId = &m->curId;
    for (i = 0; i < 16; i++) {
        idx++;
        if (idx >= 0x10) {
            idx -= 0x10;
        }
        if (m->ids[idx] != *curId && m->ids[idx] != 0xFF) {
            return idx;
        }
    }
    return -1;
}

#ifdef VERSION_F1
/* Writes the picture places (texture coordinates, in the picture's dots) of the item message window's scrolling
   backdrop: across from scrollU to 512 dots further, down 0 to 512 (halved when the screen draws half its lines). The
   item pages call it each frame they draw the backdrop. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void write_background_scroll_uv(FilesBackground *t, s64 *out) {
    s32 u;
    s32 u2;
    s32 a;
    s32 b;

    u = t->scrollU;
    a = 0;
    b = 0x200;
    u2 = u + 0x200;
    if (D_00281DB4[0] == 0) {
        a >>= 1;
        b >>= 1;
    }
    out[0] = (s64)u | ((s64)a << 16);
    out[2] = (s64)u2 | ((s64)b << 16);
}
#endif

/* Moves the item message window's backdrop on by 16 dots, going back round once past 512 (its width). The window's
   background step calls it once a frame. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void advance_background_scroll(ItemMsgBg *o) {
    o->scroll += 0x10;
    if (o->scroll > 0x200) {
        o->scroll -= 0x200;
    }
}

/* Builds the drawing packet for a file's icon on the files page: it copies the 128 by 128 dot picture at src into the
   graphics chip's memory (at icon->fileTbp), then draws it 256 dots in from the left (scaled to the screen's width over
   640) and 184 dots down (152 in File 2; halved when the screen draws half its lines). clutIndex picks the icon's
   palette (its colour list). Answers the packet's end. Name: worked out from what it does.

   How the games differ: the icon sits 184 dots down in File 1 and 152 in File 2.

   Games: Both games.
   Versions: Japanese. */
u32 *build_file_icon_packet(MapState *icon, u32 *p, u32 src, s32 clutIndex) {
    s32 i;
    s32 offsetY;
    s32 x;
    s32 y;
    s32 offsetX;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 cbp;
    s32 screenWidth;
    u32 height;
    u32 width;
    f32 scale;
    f32 sprX;
    f32 sprW;

    /* Send the picture to the chip. */
    p = append_gs_image_upload_dma_packet(p, src, icon->fileTbp, 2, 0x13, 0, 0, 0x80, 0x80);
    /* Work out the icon's corners. The chip counts in sixteenths of a dot, with the screen in the middle of its
       4096-dot area. */
    screenWidth = D_00281DBC[0];
    offsetY = VER(0xB80, 0x980);
    x = ((0x1000 - screenWidth) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = 0x800;
    scale = (f32)screenWidth / 640.0f;
    sprX = 256.0f * scale;
    sprW = 128.0f * scale;
    offsetX = (s32)(16.0f * sprX);
    width = (u32)(16.0f * sprW);
    if (D_00281DB4[0] == 0) {
        offsetY >>= 1;
        height >>= 1;
    }
    cbp = icon->fileTbp2;
    x0 = x + offsetX;
    y0 = y + offsetY;
    x1 = x0 + width;
    y1 = y0 + height;
    /* Step to palette number clutIndex (each takes 4 blocks of the chip's memory). */
    for (i = 0; i < clutIndex; i++, cbp += 4) {
    }
    /* DMA tag and VIF DIRECT code */
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    /* GIF tag: three A+D writes (TEXFLUSH, TEX0_1, TEX1_1) */
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((icon->fileTbp | ((((u64)0xDD30 << 16) | 0x8000) | ((u64)5 << 32))) | ((u64)(u32)cbp << 37)) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    /* GIF tag: one sprite given as PRIM, RGBAQ, UV, XYZ2, UV, XYZ2 */
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = ((u64)0x8040 << 16) | 0x4040;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)-16 << 32);
    ((u64 *)p)[16] = 0x07F807F8;
    ((u64 *)p)[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)-16 << 32);
    return p + 36;
}

#ifdef VERSION_F1
/* Writes the 4-word header of a block of n quadwords (16-byte pieces) for the graphics chip: a "copy n" tag for the DMA
   (the chip's copier) and a "pass straight to the chip" (DIRECT) command. The menu's sprite packets start with it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void write_dma_tag(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}
#endif

/* Keeps the menu's backdrop tinted for your virus level (0 to 3): it sets the tint's steps (4, 16, 24 or 32) and
   recolours the backdrop only when the steps changed. Runs each frame while the virus meter is up. Name: worked out
   from what it does.
   Games: Both games.
   Versions: Japanese. */
void update_files_background_tint(void) {
    FilesBackground *bg;
    s32 before;
    s32 level;
    u32 *clut;
    u32 *tint;
    s32 i;

    bg = gFilesBackground;
    before = bg->tintSteps;
    level = Player_GetVirusLevel(gGamePlayerNo[0]);
    /* The higher the virus level, the more tint steps. */
    switch (level) {
    case 3:
        bg->tintSteps = 0x20;
        break;
    case 2:
        bg->tintSteps = 0x18;
        break;
    case 1:
        bg->tintSteps = 0x10;
        break;
    case 0:
        bg->tintSteps = 4;
        break;
    }
    bg->virusLevel = level;
    tint = &gFilesBackgroundTints[level];
    /* Changed: give colours 1 to 15 of the backdrop's palette (from word 0x21) the level's tint, keeping each colour's
       see-through part. */
    if (bg->tintSteps != before) {
        clut = bg->clut;
        clut += 0x21;
        for (i = 1; i < 16; i++) {
            *clut = (*clut & 0xFF000000) | (*tint & 0xFFFFFF);
            clut++;
        }
    }
}

/* Sets the menu's backdrop tint for your virus level (as update_files_background_tint does, but always recolours) and
   starts the sparks' frame count again. The virus meter calls it when it comes up. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_files_background_tint(void) {
    FilesBackground *bg;
    s32 level;
    s32 i;
    u32 *clut;
    u32 *tint;

    bg = gFilesBackground;
    bg->spriteCount = 0;
    level = Player_GetVirusLevel(gGamePlayerNo[0]);
    switch (level) {
    case 3:
        bg->tintSteps = 0x20;
        break;
    case 2:
        bg->tintSteps = 0x18;
        break;
    case 1:
        bg->tintSteps = 0x10;
        break;
    case 0:
        bg->tintSteps = 4;
        break;
    }
    bg->virusLevel = level;
    tint = &gFilesBackgroundTints[level];
    clut = bg->clut;
    clut += 0x21;
    for (i = 1; i < 16; i++) {
        *clut = (*clut & 0xFF000000) | (*tint & 0xFFFFFF);
        clut++;
    }
}

/* Loads the scenario's door file (door%03d.dat, numbered by gOptions.scenario) into gOptions.door when a scenario
   starts, and turns the file's offsets (places counted from its start) into addresses. Nothing happens when no door
   area was set up. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_door_records(void) {
    char name[256];
    DoorData *d;
    u8 *buf;
    s32 size;

    if (gOptions.door == NULL) {
        return;
    }
    memset(gOptions.door, 0, 0x4000);
    memset(&gMapData, 0, sizeof(gMapData));
    gMapData.buf = gOptions.door;
    d = &gMapData;
    /* Read it as a loose file from the disc's folders, or out of the room archive. */
    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070DA80, gOptions.scenario);
        size = gfx_decode_image_dispatch(name, gMapData.buf, 1, 0);
    } else {
        sprintf(name, D_0070DAA8, gOptions.scenario);
        size = read_room_file(name, gMapData.buf);
    }
    /* The file starts with two words (the first an offset from byte 0x10, where the records start). The 128 bytes
       after the file's end are cleared. */
    d->size = size;
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->body = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->body);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}

/* Clears three bytes of the menu's state (gMenu.ui.step and the two after it) and three halfwords (from unk3044). When
   reset is 0 it first sets gUiScreen's byte 0x303B to 2 if it was 3, else to 0. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_item_screen_marks(s32 reset) {
    s32 i;
    u8 *p;

    if (reset == 0) {
        p = &gUiScreen->unk303B;
        if (*p == 3) {
            *p = 2;
        } else {
            *p = 0;
        }
    }
    for (i = 2; i >= 0; i--) {
        (&gMenu.ui.step)[i] = 0;
        (&gMenu.ui.unk3044)[i] = 0;
    }
}

/* Opens the menu through its opener (func_006AE420) in mode 3 for your player, with a in the upper half. It runs when
   you take the first choice of a pick-up question (item_use_prompt.c), just before a is marked done. Name: worked out
   from what it does (a guess: a is the file's number).
   Games: Both games.
   Versions: Japanese. */
void show_obtained_file(s32 a) {
    func_006AE420((a << 16) | 3, gGamePlayerNo[0]);
}

/* Resets the item page's cursor, choices and pop-ups to their start, and plays a menu sound. The item menu calls it
   when the player it shows changes. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void reset_item_screen_state(void) {
    gItemCursor[0] = 0;
    D_00723F9A[0] = 0;
    gBoxPickEnded[0] = 1;
    gItemMessageShown[0] = 0;
    gItemRequestRow[0] = 0;
    gBoxTargetRow[0] = 0;
    gItemPopupOpen[0] = 0;
    D_00720BE2[0] = 0;
    request_bank_zero_sound_event_two();
}

/* Draws the icon of the first extra storage cell (at D_0023B218, D_0023B21A) when o is your character and no choice is
   being made. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_local_extra_storage_icon(DrawObjFull *o) {
    if (gItemSelecting[0] == 0 && o->kind == gGamePlayerNo[0]) {
        draw_item_icon_entry(0, D_0023B218, D_0023B21A, (u8 *)gUiScreen->storage, 0, 1);
    }
}

/* Answers 1 when four of the item page's state bytes hold 1, 1, 1 and 0x10 (D_00720BE1, D_00720BE2, D_00389744 and
   D_00720BE5; what each is not known yet), else 0. File 2's "Obtained" line is not shown then. Name: worked out from
   what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_item_page_ready(void) {
    if (D_00720BE1[0] != 1) {
        return 0;
    }
    if (D_00720BE2[0] != 1) {
        return 0;
    }
    if (D_00389744[0] != 1) {
        return 0;
    }
    return D_00720BE5[0] == 0x10;
}

/* Answers 1 for these items: pesticide spray, flame spray, firebomb, the coloured bottles (File 2 also the empty
   bottle), recovery medicine, hemostat, antidote, large recovery medicine, antivirus, large antivirus, wrench, vinyl
   tape and junk parts; else 0. Name: worked out from what it does (a guess: these are items with a count).

   How the games differ: File 2 also answers 1 for the empty bottle (0x9B).

   Games: Both games.
   Versions: Japanese. */
s32 is_countable_item(s32 id) {
    if (id >= 0x198 && id < 0x19B) {
        return 1;
    }
    if (id - 0x136 <= 1U || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    if (id >= VER(0x9C, 0x9B) && id < 0xA0) {
        return 1;
    }
    if (id == 0x72) {
        return 1;
    }
    if (id == 0x1D) {
        return 1;
    }
    return id == 0x1C;
}

/* Draws the item page's short message (20-dot letters, at 154, 370) while its time lasts, and takes one frame off the
   time; when it runs out the message is cleared. Runs each frame the item page draws. Name: worked out from what it
   does.
   Games: Both games.
   Versions: Japanese. */
void draw_item_message(void) {
    Menu *m = &gMenu;

    if (D_00723EE0[0] != 0) {
        set_active_font_draw_order(-2);
        set_font_square_size(0x14);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_cursor_xy(0x9A, 0x172);
        draw_text_at_cursor(m->message);
        m->messageTimer--;
        if (m->messageTimer == 0) {
            m->message[0] = 0;
        }
    }
}

/* Draws the menu's sprite table (D_006FF560: pictures and plain boxes) for page 5, then turns depth writing (the record
   of what is in front) back on and sets the usual see-through blend. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_menu_page_five(void) {
    s32 n = count_sprites(D_006FF560);

    draw_ui_sprites(D_006FF560, n, -1);
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
}

/* draw_item_file_pages: draws whichever page of the in-game menu is showing.

   What the player sees: the menu opened during play has three pages, turned with the shoulder buttons: the items
   carried, the special items found, and the files (documents) found. This draws the one showing, then the frame
   around it.
   When the game runs it: once a frame while the menu is open on these pages.
   In: nothing. D_00723F9E is gMenu.page under its older name: 0, 1 or 2. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void draw_item_file_pages(void) {
    switch (D_00723F9E[0]) {
    case 0:     /* the items carried */
        draw_inventory_screen();
        break;
    case 1:     /* the special items found */
        draw_special_item_list_page();
        break;
    case 2:     /* the files found */
        draw_file_reader_page();
        break;
    }
    draw_menu_border();
    /* Leave the drawing settings as the rest of the frame expects: writing to the depth buffer (the memory that
       says what is in front of what) back on, and the usual see-through blend. */
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
}

/* Takes the menu page's draw hook (draw_menu_page) off the frame's draw list when it is on, so the page stops being
   drawn; the menu calls it when it closes. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void unregister_menu_draw(void) {
    if (gMenuDrawRegistered[0] == 1) {
        gMenuDrawRegistered[0] = 0;
        unregister_render_callback(draw_menu_page);
    }
}

/* Takes an item's mark off the map: finds the first in-use place record (of 64) with this id (the item's slot), marks
   it free and moves every record after it up one. The game calls it when the item is picked up.
   Name: worked out from what it does.
   @bug: the last record (63) is not cleared after the move, so it is then in the list twice.
   Games: Both games.
   Versions: Japanese. */
void remove_first_position_record_id(s32 id) {
    PositionRecord *dst;
    PositionRecord *src;
    s32 i;

    for (i = 0, dst = gPositionRecords; i < 64; i++, dst++) {
        if ((dst->flags & 0x80) && dst->id == id) {
            dst->flags &= 0x7F;
            break;
        }
    }
    for (src = dst + 1; i < 63; i++, src++, dst++) {
        *dst = *src;
    }
}
