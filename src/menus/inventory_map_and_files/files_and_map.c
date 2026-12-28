/* BOTH GAMES | menus > inventory map and files > files_and_map.c */
/* The in-game menu the player opens during play: the item and file pages, the map, the options page and the virus
   meter, and how their pictures and texts load.

   gameplay_ui_update_dispatch runs once a frame and acts on which page is open (gMenu.open):
     0  closed: waits for the menu buttons and opens the item or file page (or, online, the options page)
     1  the item and file pages: the page D_00723F9E names (0 items, 1 special items, 2 the file reader); any other
        page waits for cancel (closes it) or the two page buttons
     2  the map (Map_RunScreen)
     3  nothing
     4  the options page (update_options_screen)
     5  the suspend question (SuspendScreen_Run)
   close_status_menu closes whichever page is open. draw_menu_page (item_window_page_f1.c, item_window_page_f2.c) draws
   the open page every frame. update_virus_meter shows the virus percent at 95 and at the marks of D_006FFCB0. Loading:
   open_map_view reads the room's map file, load_files_screen_data the files page's background, load_loading_message the
   room's loading text. File 2's own versions of several of these are in the *_f2.c files of this folder.

   Words: VRAM is the graphics chip's own memory, where pictures must be before they can be drawn; a palette is the list
   of colours a picture's pixels pick from; an upload packet is a list of commands that copies a picture or palette into
   VRAM.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "menu_ver.h"
#include "ctrl_bits.h"
#include "capcom/render_state.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"
#include "map_view.h"
#include "files_background.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "item_msg_bg.h"
#include "prompt_wait_step.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "engine_text_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_types.h"
#include "capcom/draw_helpers.h"
#include "menus_collection_decls.h"
#include "cri/string_2.h"
#include "enums/scenario.h"
#include "files_and_map_decls.h"
#ifdef VERSION_F2
#include "files_and_map_f2_names.h"
#endif


extern char D_0070D9B0[];   /* "data\\rom\\scene\\item_msg\\" */
extern MapView *gMapDefinition;
extern s32 D_0023BFB4;
extern DrawObjFull gPlayers[8];
extern MapState gMapScreen;
extern FilesBackground *gFilesBackground;      /* the files screen's background */
extern u8 D_00723F9E[];
#ifdef VERSION_F2
extern DrawObjFull gPlayers[8];
#endif
extern u8 D_007209B0[0xE8]; /* the text window's state (LoadingText_Show shows a text) */
extern Entry358F00 gNpcIdRecords[]; /* ends with id 999 */

void reload_map_if_loaded(void);
void list_room_map_parts(s32 room, s32 *parts);
u8 *append_palette_uploads();   /* match: one caller hands it a third value, which it does not use */
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
void initialize_map_texture_three_palettes(s32 a, u8 *p, s32 tbp, MapView *m);

void clear_answer_and_send_item_message(void *p, s32 a, u8 b);

void update_virus_meter(u8 mode);
void Char_TidyItems(DrawObjFull *p);
void fill_item_cell_text(s32 a, u8 *out);

s32 Player_CanOpenMap(DrawObjFull *p);


/* A 2D sprite (12 bytes): its picture, or (kind not 0) a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

void draw_ui_sprites(Sprite2 *s, s32 n, u32 color);
void set_files_background_draw_list(void);
void copy_up_to_sixteen_map_view_identifier(u8 *out);
f32 read_selected_map_view_float_scale(s32 n);
u8 *append_map_psm4_texture_upload_reference(MapState *st, u8 *p);
void close_status_menu(void);

/* An empty function the original calls when a text window ends (clear_text_window and the subtitle code call it).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void on_text_window_ended(void) {
}

/* Loads the files page's background picture (the first time only) and the scenario's file texts after it, past the map
   in the map's memory. The file texts' name is built from the scenario number, in the player's language. Runs when
   the map opens (open_map_view) and when the menu's pictures load (load_menu_icon_images). Out: where the file texts
   are, or 0 when they did not load.

   Not matching yet: the original reads the background's place again from memory for the clearing; the C keeps it.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */

#ifdef VERSION_F1
#pragma push
/* match: only level 4 gives the original's order in the two loops at its end */
#pragma optimization_level 4
/* Sets the files page's background up from its picture: 16 colour tables (palettes: the lists of colours a picture's
   dots pick from) after the picture, two lists of copy orders after them that send those to the graphics chip, and
   32 sparks placed at random. Runs when the files page's background loads (load_files_screen_data, File 2's
   start_files_background).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size) {
#ifdef VERSION_F1_US
    /* match: the disc's code needs this order of the locals */
    FilesBackground *bg = gFilesBackground;
    s32 vtbp;
    u8 *b;
    u8 *q;
    FileBgPart *e;
    s32 w;
    s32 ofs;
    s32 h;
    s32 etbp;
    u32 *c;
    u8 *p;
    s32 i;
    s32 j;
    s32 bw;
    s32 x;
    u32 *src;
    u8 *vsrc;
    FilesBackground *b8;
    FilesBackground *bo;
    s32 i2;
#else
    FilesBackground *bg = gFilesBackground;
    u32 *src;
    u8 *b;
    u8 *q;
    FileBgPart *e;
    s32 w;
    s32 ofs;
    s32 h;
    s32 etbp;
    u32 *c;
    u8 *p;
    s32 i;
    s32 j;
    s32 bw;
    s32 x;
    s32 vtbp;
    u8 *vsrc;
    FilesBackground *b8;
    FilesBackground *bo;
    s32 i2;
#endif

    if (bg == NULL) {
        return;
    }
    p = (u8 *)bg;
    ((FilesBackground *)p)->nclut = 16;
    ((FilesBackground *)p)->unk44 = count;
    ((FilesBackground *)p)->src = img;
    img = (u8 *)(((u32)img + size + 0x3F) & ~0x3F);
    bg->clut = (u32 *)img;
    c = bg->clut;
    p = (u8 *)(((u32)img + bg->nclut * 64 + 0x3F) & ~0x3F);
    memset(c, 0, 4);
    src = D_006FF680;
    for (i = 0; i <= 2; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *src++;
        }
    }
    for (; i <= 12; i++) {
        *c++ = src[0];
        for (j = 1; j < 16; j++) {
            *c++ = src[1];
        }
        src += 2;
    }
    b = D_006FF790;
    for (; i <= 13; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = (*b++ << 24) | 0xFFFFFF;
        }
    }
    for (; i <= 15; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *b++ << 24;
        }
    }
    bg->tbp = tbp;
    bg->tbp2 = tbp + 0x140;
    for (i = 0; i < 2; i++) {
        bg->pkt[i] = p;
        c = (u32 *)p;
        p += 0x8000;
        q = append_palette_uploads((MapState *)bg, (u8 *)c);
        for (e = D_006FF7C0, vtbp = bg->tbp, vsrc = bg->src; *(u32 *)&e->w != 0;) {
            w = e->w;
            ofs = e->ofs;
            h = e->h;
            etbp = e->tbp;
            e++;
            bw = w / 64;
            if (bw == 0) {
                bw = 1;
            }
            q = (u8 *)append_gs_image_upload_dma_packet((u32 *)q, (u32)(vsrc + ofs), vtbp + etbp, bw, 0x14, 0, 0, w, h);
        }
        bg->pktEnd[i] = q;
    }
    set_files_background_draw_list();
    bg->uvSlot = 0;
    bg->unk34 = bg->pktEnd[0];
    bg->used = (p - bg->src + 0x612) & ~0x3F;
    bg->unk68[0] = 0x7F0;
    bg->unk68[1] = 0x3F0;
    bg->unk68[2] = 0x9D0;
    bg->unk68[3] = 0x5A0;
    bg->scrollU = 0x1F0;
    bg->unk7C = -0x40;
    for (i = 0; i < 32; i++) {
        bg->ang[i] = (u16)((random_number(1) & 0xFFFF) % 16 << 12);
        bg->unk42C[i] = 0;
        bg->unk4AC[i] = 0;
        b8 = (FilesBackground *)((u8 *)bg + i * 8);
        b8->step[0].x = 0;
        b8->step[0].y = 0;
        bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
        b8->vel[0].x = 0.5f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        b8->vel[0].y = 0.5f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        x = (s32)(16.0f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) + 4;
        i2 = i << 1;
        bo = (FilesBackground *)((u8 *)bg + i2);
        ((FilesBackground *)((u8 *)bg + i2))->ofs[0][0] = x;
        bo->ofs[0][1] = (s32)(16.0f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) - 8;
        x = 0x21E;
        b8->pos[0].x = (f32)x + ((FilesBackground *)((u8 *)bg + i2))->ofs[0][0];
        b8->pos[0].y = 368.0f + bo->ofs[0][1];
    }
}
#pragma pop
#endif

/* Reads the scenario's map file (its name built from the scenario number) into buf, from the disc folder or the
   scenario archive. Out: its size, or 0 when it is missing or bigger than 0x78000 bytes (480 KB). Runs the first time
   the map opens (open_map_view), when a room is marked seen (reload_map_if_loaded), when a scenario's item messages
   and map load (Game_LoadItemMessagesAndMap) and from load_loading_message.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Map_LoadFile(void *buf) {
    char name[256];
    s32 size;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_0070DA38, D_0070D9B0, gOptions.scenario);
        size = flFileLength(name);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
        gfx_decode_image_dispatch(name, buf, 1, size);
    } else {
        sprintf(name, D_0070DA48, gOptions.scenario);
        size = read_room_file(name, buf);
        if (size <= 0 || size > 0x78000) {
            return 0;
        }
    }
    return size;
}

#ifdef VERSION_F1_PAL
extern s32 gScreenDataEntries[];   /* SLES_515.89: what the screen data loader read */
extern s32 gMapPictureMemory[];    /* where the map's palettes and lists go */
#endif

/* Opens the map when the player looks at it: loads the map file (once per room), reads its header, notes which floors
   the player may see, and starts on the floor the player is on. Out: where the file texts are (load_files_screen_data),
   or 0 when the map is not ready or did not load.
   Name: worked out from what it does.
   Runs when the map is loaded again or the item message files load with the map (reload_map_if_loaded,
   load_item_message_files).
   Games: Both games.
   Versions: Japanese. */
s32 open_map_view(MapView *m) {
    u8 cnt[16];
    u8 *buf;
#ifndef VERSION_F2
#ifndef VERSION_F1_PAL
    MapFloor *r;
#endif
#endif
    s32 *hdr;
    u8 *q;
    s32 i;
#ifdef VERSION_F2
    MapFloor *r;
    s32 r2;
#endif
#ifdef VERSION_F1_PAL
    MapFloor *r;    /* match: declared after i here, as in File 2 */
#endif
    s32 j;
    s32 f;

#ifdef VERSION_F2
    s32 old = D_0076A714[0];

    if (D_0076A6C0[0] == 0) {
        return old;
    }
    if (gOptions.unk45 != 1) {
        return old;
    }
    memset(&gMapScreen, 0, 0xD4);
    hdr = gMapFile[0];
    m->file = (u8 *)hdr;
#else
#ifdef VERSION_F1_PAL
    /* SLES_515.89 takes the map from the screen data its loader read (entry 8), as File 2 does, and returns where
       the free memory starts. */
    s32 r2;
    s32 old = gMapPictureMemory[0];

    if (gScreenDataEntries[8] == 0) {
        return old;
    }
    Movie_SetFullScreenVram();
    if (gOptions.unk45 != 1) {
        return old;
    }
    memset(&gMapScreen, 0, 0xD4);
    hdr = (s32 *)gScreenDataEntries[8];
    m->file = (u8 *)hdr;
#else
    Movie_SetFullScreenVram();
    /* The map is not ready: the options' screen-effects switch (gOptions.unk45, 1 while the game draws its screen
       effects) is not 1. */
    if (gOptions.unk45 != 1) {
        return 0;
    }
    buf = gOptions.mapBuf;
    memset(&gMapScreen, 0, 0xD4);
    if (gGame.mapLoaded == 0) {
        if (VER(Map_LoadFile, Map_InitTexture)(buf) == 0) {
            return 0;
        }
        gGame.mapLoaded = 1;
    }
    /* Read the header: where the picture, rooms and floors are in the file. */
    m->file = buf;
    hdr = (s32 *)buf;
#endif
#endif
    q = m->file + hdr[0];
    m->unk34 = hdr[1];
    m->unk38 = m->file + hdr[2];
    m->nfloors = hdr[3];
    m->unk3C = m->file + hdr[4];
    m->unk40 = hdr[5];
    m->unk42 = hdr[6];
    m->unk44 = m->file + hdr[7];
#ifdef VERSION_F2
    r2 = Map_InitTexture(0, q, gOptions.unk_56, m);
    r = gMapScreen.floors;
#else
#ifdef VERSION_F1_PAL
    r2 = Map_InitTexture(0, q, gOptions.unk_56, m);
#else
    initialize_map_texture_three_palettes(0, q, gOptions.unk_56, m);
#endif
    r = gMapScreen.floors;
#endif
    m->nused = 0;
    /* Floors the player has not seen are hidden (255, none). */
    for (i = 0; i < m->nfloors; r++, i++) {
        if (Map_IsLevelShown(r->level) == 1) {
            m->level[i] = r->level;
        } else {
            m->level[i] = 0xFF;
        }
    }
    for (; i < 16; i++) {
        m->level[i] = 0xFF;
    }
    /* Count the levels shown. */
    for (i = 0; i < 16; i++) {
        cnt[i] = 0xFF;
        for (j = 0; j < 16; j++) {
            if (m->level[j] == i) {
                cnt[i]++;
            }
        }
    }
    m->nused = 0;
    for (i = 0; i < 16; i++) {
        if (cnt[i] != 0xFF) {
            m->nused++;
        }
    }
    /* Start on the player's floor, unzoomed, unscrolled. */
    f = find_floor_of_room(gPlayers[gGame.playerNo].room,
            gPlayers[gGame.playerNo].pos[1]);
    if (f < 0) {
        f = 0;
    }
    m->here = f;
    m->floor = m->here;
    m->nrooms = m->nfloors;
    m->zoom = 1.0f;
    m->scroll[0] = 0;
    m->scroll[1] = 0;
    m->scroll[2] = 0;
    m->scroll[3] = 0;
    copy_up_to_sixteen_map_view_identifier(m->group);
    m->floorScale = read_selected_map_view_float_scale(m->floor);
    r = VER(gMapScreen.floors, gMapScreen.floors);
    r += m->floor;
    m->shownLevel = r->level;
#ifdef VERSION_F1_PAL
    return r2;
#else
    return VER(load_files_screen_data(), r2);
#endif
}

#ifdef VERSION_F1
/* Sets the map screen (gMapScreen) up from the opened map: its tables, its picture size, three palettes (the second
   colour is dark green in the second and dark red in the third) and two lists of copy orders after them in p, which
   send them to the graphics chip. Runs when the map opens (open_map_view).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void initialize_map_texture_three_palettes(s32 a, u8 *p, s32 tbp, MapView *m) {
    u32 i;
    s32 size;
    MapState *st = &gMapScreen;
    u8 *c;
    s32 j;
    u32 *src;
    s32 *slot;
    s32 k;

    gMapScreen.nfloors = m->nfloors;
    gMapScreen.unk70 = m->unk34;
    gMapScreen.rooms = (MapRoom *)m->unk38;
    gMapScreen.floors = (MapFloor *)m->unk3C;
    gMapScreen.width = (u16)m->unk40 << 8;
    gMapScreen.height = (u16)m->unk42 << 8;
    switch (gMapScreen.width) {
    case 0x100:
        st->tw = 8;
        break;
    case 0x200:
        st->tw = 9;
        break;
    case 0x300:
        st->tw = 10;
        break;
    case 0x400:
        st->tw = 10;
        break;
    default:
        st->tw = 8;
        break;
    }
    switch (st->height) {
    case 0x100:
        st->th = 8;
        break;
    case 0x200:
        st->th = 9;
        break;
    case 0x300:
        st->th = 10;
        break;
    case 0x400:
        st->th = 10;
        break;
    default:
        st->th = 8;
        break;
    }
    st->pixels = m->unk44;
    st->nclut = 3;
    st->unk44 = 0x80;
    st->clut = p;
    c = st->clut;
    for (i = 0; i < st->nclut; i++) {
        for (j = 0, src = D_006FF640; j < 16; j++, src++, c += 4) {
            if (j == 1 && i != 0) {
                if (i == 1) {
                    c[3] = 7;
                    c[0] = 0;
                    c[1] = 0x15;
                    c[2] = 0;
                } else {
                    c[3] = 7;
                    c[0] = 0x15;
                    c[1] = 0;
                    c[2] = 0;
                }
            } else {
                c[3] = (*src & 0xFF000000) >> 24;
                c[2] = (*src & 0xFF0000) >> 16;
                c[1] = (*src & 0xFF00) >> 8;
                c[0] = *src;
            }
        }
    }
    p += st->nclut * 64;
    size = (st->nclut * 0x90 + 0x11F + st->unk44 * 0x90) & ~0x3F;
    st->tbp = tbp;
    st->tbp2 = tbp + 0x600;
    for (k = 0; k < 2; k++) {
        u8 *q = p;

        slot = (s32 *)st + k;
        slot[8] = (s32)p;
        p += size;
        ((u32 *)q)[0] = 0x10000003;
        ((u32 *)q)[1] = 0;
        ((u32 *)q)[2] = 0;
        ((u32 *)q)[3] = 0x51000003;
        ((u64 *)q)[2] = 0x1000000000000002;
        ((u64 *)q)[3] = 0xE;
        ((u64 *)q)[4] = 0x0000008000000068;
        ((u64 *)q)[5] = 0x42;
        ((u64 *)q)[6] = 5;
        ((u64 *)q)[7] = 8;
        slot[10] = (s32)append_map_psm4_texture_upload_reference(st, append_palette_uploads(st, q + 0x40, q));
    }
    st->side = 0;
    st->cursor = st->pktEnd[0];
    st->used = p - m->file;
    st->spriteX = 0;
    st->spriteY = 0;
    st->spriteZ = -2;
    st->palette = 0;
    st->rgba = 0x80808080;
}
#endif

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/cell_kind_and_room_parts_f2.c. */
/* Lists the map parts (the shapes the map draws) on the room's floor that belong to the room the player is in. Only
   scenario 0 and five more scenarios (the ones the test names) have such parts. Runs when a room is marked seen on
   the map (mark_room_seen).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void list_room_map_parts(s32 room, s32 *parts) {
    MapState *st = &gMapScreen;
    MapFloor *f;
    DrawObjFull *p;
    u8 *q;
    s32 n;
    s32 k;
    s32 cnt;
    u8 id;

    if (gMapScreen.pixels == NULL) {
        return;
    }
    /* Only these scenarios: use the local player's position online. */
    if (gOptions.scenario == SCENARIO_OUTBREAK || gOptions.scenario == SCENARIO_THE_HIVE ||
        gOptions.scenario == SCENARIO_HELLFIRE || gOptions.scenario == SCENARIO_DECISIONS_DECISIONS ||
        gOptions.scenario == 0 || gOptions.scenario == SCENARIO_BELOW_FREEZING_POINT) {
        if (get_session_mode_byte() == 1) {
            p = &gPlayers[gGame.playerNo];
        } else {
            p = &gPlayers[0];
        }
        f = st->floors;
        n = find_floor_of_room(room, p->pos[1]);
        if (n == -1) {
            return;
        }
        f += n;
        q = (u8 *)(f->parts + (s32)gOptions.mapBuf);
        cnt = f->nparts;
        /* Each part (6 bytes): keep it when its room is the current room. */
        for (k = 0; k < cnt; k++, q += 6) {
            id = st->rooms[q[0]].id;
            if (id != 0 && gOptions.room == id) {
                *parts++ = q[1];
            }
        }
    }
}

/* Copies each floor's level number into out (at most 16). Runs when the map opens (open_map_view), which uses the
   level numbers to know which floors share a level.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void copy_up_to_sixteen_map_view_identifier(u8 *out) {
    u32 i;
    MapFloor *f = gMapScreen.floors;
    MapState *st = &gMapScreen;

    for (i = 0; i < st->nfloors; i++, f++) {
        *out++ = f->level;
        if (i == 15) {
            break;
        }
    }
}

/* Gives floor n's map scale: how far the map is zoomed for that floor. Runs when the map opens and when it centres on
   the player (open_map_view, center_map_view_on_player).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
f32 read_selected_map_view_float_scale(s32 n) {
    s32 i;
    MapFloor *f = gMapScreen.floors;

    for (i = 0; i < n; i++, f++) {
    }
    return f->scale;
}

/* Adds one copy order (an upload packet: a list of commands that sends data to the graphics chip) for each colour
   table of the map or of the files background. Out: where the next order goes. Runs when the map or the files
   background is set up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *append_palette_uploads(MapState *st, u8 *p) {
    u32 i;

    for (i = 0; i < st->nclut; i++) {
        p = (u8 *)append_gs_image_upload_dma_packet((u32 *)p, (u32)&st->clut[i * 64], st->tbp2 + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

/* Adds the copy order that sends the map's picture to the graphics chip. Out: where the next order goes. Runs when the
   map is set up (initialize_map_texture_three_palettes).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 *append_map_psm4_texture_upload_reference(MapState *st, u8 *p) {
    return (u8 *)append_gs_image_upload_dma_packet((u32 *)p, *(u32 *)&st->pixels, st->tbp, st->width >> 6, 0x14, 0, 0,
            st->width,
                               st->height);
}

/* Remembers where the files background's list of drawing commands starts (80 bytes into the background's notes). Runs
   when the background is set up (init_files_background).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_files_background_draw_list(void) {
    D_006FF8A4[0] = (u8 *)gFilesBackground + 0x50;
}

/* Finds a character's look number in the list of other characters' looks (the list ends at 999). Out: its place in
   the list, or -1 when it is not there. Runs when a message names a character in another look (show_item_use_message,
   show_item_notice_lines, File 2's save summary), to find the name that goes with the look.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 find_npc_model_name_index(s32 id) {
    Entry358F00 *e = gNpcIdRecords;
    s32 i = 0;

    for (;;) {
        if (e->id == 999) {
            return -1;
        }
        if (e->id == id) {
            return i;
        }
        e++;
        i++;
    }
}

#ifdef VERSION_F2
/* Saves the in-game menu's data so the game can put it back later: clears a 2 KB record and copies the menu's three
   blocks of notes into it (the first cut to 1,472 bytes). Runs when the game takes a copy of its state
   (capture_game_state). File 2 keeps where each copy starts as a count of bytes into the record; File 1's keeps
   their places in memory.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MapData_SaveSnapshot(void *buf) {
    void **blocks;
    Restore *r;

    r = buf; /* match: written as its own line, which builds the original's code. */
    memset(r, 0, 0x800);
    blocks = (void **)&gMapData;
    r->len = D_007209A4[0] + 0x80;
    if (r->len >= 0x5C0) {
        r->len = 0x5C0;
    }
    memcpy((u8 *)r + 0x40, blocks[0], r->len);
    r->src0 = (u8 *)0x40;
    memcpy((u8 *)r + 0x600, blocks[6], 0x80);
    r->src1 = (u8 *)0x600;
    memcpy((u8 *)r + 0x680, gPositionRecords, 0x200);
    r->src2 = (u8 *)0x680;
}
#endif
#ifdef VERSION_F1_PAL
/* SLES_515.89 reads its screen data with one loader, as File 2 does (regional/). */
extern s32 gScreenDataEnd[];   /* where what it read ends */
extern s32 gScreenDataFree[];  /* the next free place after that */
#endif

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/map_screen_loading_f2.c. */
/* Loads the map again when one is open. Runs when a room is marked seen (mark_room_seen).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void reload_map_if_loaded(void) {
    if (gMapDefinition != NULL) {
#ifdef VERSION_F1_PAL
        /* SLES_515.89 gives back the memory after the screen data, as File 2 does. */
        gScreenDataFree[0] = gScreenDataEnd[0];
#else
        Map_LoadFile(gOptions.mapBuf);
#endif
        open_map_view(gMapDefinition);
    }
}

/* Copies text with every byte flipped (each of its eight on/off places turned over), then an end mark: the game keeps
   its texts flipped in the files, and this turns them back into readable letters. Runs whenever a file, item or
   window text is read for the screen.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void String_CopyInverted(s8 *src, s8 *dst) {
    s32 n = strlen((char *)src);
    s32 i;

    for (i = 0; i < n; i++) {
        if (*src == 0) {
            break;
        }
        *dst++ = *src++ ^ 0xFF;
    }
    *dst = 0;
}
#ifdef VERSION_F1_PAL
extern s32 gScreenDataSizes[];
extern s32 gLoadTextMemory[];      /* the word after gOptions: the memory the text window area is in */
void load_screen_data_packs(void);

/* Sets up the text window's loading text. SLES_515.89 has File 2's form (select_loading_message_pack): the load
   messages are entry 9 of the screen data, which mode 0 reads (load_screen_data_packs, regional/), and the map is
   entry 8.
   Games: File 1 only.
   Versions: The PAL release only. */
void load_loading_message(s32 mode) {
    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
        D_0023BFCC = gLoadTextMemory[0] + 0x22000;
        if (mode == 0) {
            if (gScreenDataSizes[9] == 0) {
                D_0023BFC8 = 0;
            } else {
                load_screen_data_packs();
                D_0023BFC8 = gScreenDataEntries[9];
            }
        } else if (gScreenDataSizes[8] == 0) {
            D_0023BFC8 = 0;
        } else {
            D_0023BFC8 = gScreenDataEntries[8];
        }
    }
}
#else

/* Sets up the text window's loading text. Mode 0 loads the scenario's dlmsg%03d.dat (its name built from the scenario
   number; 1 to 8 KB, from the disc or the scenario archive) and points the loading text at it; any other mode loads
   the scenario's map and points it there. It also sets where the text window's work area is. Nothing happens while
   the menu is in its mode 1 (D_0023BB98, not named yet). Runs from LoadingText_Show, which the game
   calls when it changes room and when it shows a message (GamePhase_ChangeRoom, Msg_ShowNext).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void load_loading_message(s32 mode) {
    char name[256];
    u8 *buf;
    s32 size;
    s32 base;

    /* Clear the text window and set its area. */
    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
        base = gOptions.unk48;
        D_0023BFCC = base + 0x236000;
        /* Mode 0: the scenario's loading text, when it fits. */
        if (mode == 0) {
            buf = (u8 *)(base + 0x214000);
            if (gOptions.useArchives == 0) {
                sprintf(name, D_0070DB70, gOptions.scenario);
                size = gfx_decode_image_dispatch(name, buf, 1, 0);
                if (size != 0 && (u32)size <= 0x2000) {
                    D_0023BFC8 = (s32)buf;
                } else {
                    D_0023BFC8 = 0;
                }
            } else {
                sprintf(name, D_0070DB98, gOptions.scenario);
                size = read_room_file(name, buf);
                if (size != 0 && (u32)size <= 0x2000) {
                    D_0023BFC8 = (s32)buf;
                } else {
                    D_0023BFC8 = 0;
                }
            }
        } else {
            /* Other modes: the scenario's map. */
            D_0023BFC8 = gOptions.workMemory;
            if (Map_LoadFile((void *)D_0023BFC8) == 0) {
                D_0023BFC8 = 0;
            }
        }
    }
}
#endif

/* Clears the text window: no text, no work area, its notes emptied, and two options bytes (unk2A and unk3E, not named
   yet) set back to 0, which closes the message.
   Name: worked out from what it does.
   Runs when a message is shown and when the game changes room (Msg_ShowNext, GamePhase_ChangeRoom).
   Games: Both games.
   Versions: Japanese. */
void clear_text_window(void) {
    D_0023BFCC = 0;
    D_0023BFC8 = 0;
    memset(D_007209B0, 0, sizeof(D_007209B0));
    gOptions.unk2A = 0;
    on_text_window_ended();
    gOptions.unk3E = 0;
}

#ifdef VERSION_F1_PAL
extern s16 gMenuInputPad[];    /* gMenu.pad, by its own address (the disc's code does not go through m) */
#endif
#ifdef VERSION_F1_PAL
/* SLES_515.89 has File 2's form: the held buttons are the local player's (the first player's when the session is
   not mode 1 or 2), and no two buttons are swapped.
   Games: File 1 only.
   Versions: The PAL release only. */
void copy_controller_to_menu_input(void) {
    Ctrl *c;
    Menu *m;

    m = &gMenu;
    c = &gMenuPad;
    gMenuInputPad[0] = D_0048C020[0];
    if (is_session_submode_1_or_2() == 1) {
        m->held = gPlayers[gGame.playerNo].ctrl.cur;
    } else {
        m->held = gPlayers[0].ctrl.cur;
    }
    m->repeat = c->repeat;
    m->rx = c->rx;
    m->ry = c->ry;
    m->rmag = c->rmag;
    m->lx = c->lx;
    m->ly = c->ly;
    m->lmag = c->lmag;
}
#else

/* Copies the pad (held buttons, repeats, both sticks) into the menu's state each frame, first swapping the two buttons
   the chosen button layout (gOptions.buttonType) swaps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void copy_controller_to_menu_input(void) {
    Ctrl *c;
    Menu *m;
    u32 b;
    s32 x;
    s32 y;
    u32 r;

    b = gMenuPad.cur;
    m = &gMenu;
    c = &gMenuPad;
    x = D_006FFC90[gOptions.buttonType][0];
    y = D_006FFC94[gOptions.buttonType][0];
    r = 0;

    /* Swap the layout's two buttons. */
    if (x != 0 || y != 0) {
        if (b & x) {
            r |= y;
        }
        if (b & y) {
            r |= x;
        }
        b = r | (b & ~(x | y));
    }
    /* Copy the buttons and sticks. */
    m->pressed = D_0048C020[0];
    m->held = b;
    m->repeat = c->repeat;
    m->rx = c->rx;
    m->ry = c->ry;
    m->rmag = c->rmag;
    m->lx = c->lx;
    m->ly = c->ly;
    m->lmag = c->lmag;
}
#endif

/* On the item, special item and file pages (page 0 to 2 of the item screen), puts the page back at its start: clears
   the menu's step and the three counters after it, and one more mark of the item screen (its byte 0x33B4, not named
   yet). Runs when the player turns to another page (cycle_ui_subpage).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void reset_ui_state_for_previous_subpage(void) {
    u8 *m = (u8 *)&gMenu;

    switch (D_00723F9F[0]) {
    case 0:
    case 1:
    case 2:
        m[3] = 0;
        m[2] = 0;
        m[1] = 0;
        m[0] = 0;
        m[MENU_AT(0x33B4)] = 0;
        break;
    }
}

/* Says whether a menu page is open (1) or not (0). Never while the menu is not set up (gGame.unk63 is 0;
   init_in_game_menu sets it); the map (page 2) counts only while gGame.unk1E is set (not named yet). Many parts of the
   game ask before they act: the text lines, the player's stand checks, item use and the item notices.
   Games: Both games.
   Versions: Japanese. */
s32 func_006AC490(void) {
    u8 open;

    if ((u8)gGame.unk63 == 0) {
        return 0;
    }
    open = gMenu.open;
    if (open == 0) {
        return 0;
    }
    if (open == 2 && gGame.unk1E[0] == 0) {
        return 0;
    }
    return 1;
}

/* Says whether the options page is the open page. The online game asks when it reports a hit (Net_ReportHit).
   Name: worked out from what it does (the code's layout came from Monster Hunter 2's decomp, as the src: tag
   below says).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x008FE980
s32 Menu_IsOptionsPageOpen(void) {
    return gOpenMenuPage[0] == 4;
}

#ifdef VERSION_F1
/* The PAL discs can switch the options page off; the others always have it. */
#ifdef VERSION_F1_PAL
#define OPTIONS_PAGE_ALLOWED (disabled_feature_query_zero(0x54) == 0)
#else
#define OPTIONS_PAGE_ALLOWED 1
#endif

#pragma push
/* match: only level 4 gives the original's steps in the places just after a jump */
#pragma optimization_level 4
/* Runs the in-game menu for one frame during play: reads the pad, updates the virus meter, then acts on the open page
   (see the file's top). While closed it opens the item page with the menu button (CTRL_MENU_CLOSE), and with the
   button whose bit is 0x200 (not named yet) the same page at its second part (through Menu_Open, mode 1);
   online, the button whose bit is 0x4000 opens the options page.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void gameplay_ui_update_dispatch(void) {
    Menu *m = &gMenu;
    DrawObjFull *p;
    s32 r;

    if ((u8)gGame.unk63 == 0) {
        return;
    }
    copy_controller_to_menu_input();
    if (is_session_submode_1_or_2() == 1) {
        p = &gPlayers[gGame.playerNo];
    } else {
        p = gPlayers;
    }
    if (m->open != 1 && m->open < 4) {
        update_virus_meter(m->open);
    }
    switch (m->open) {
    case 0:
        if (gGame.unk1E[0] != 0) {
            break;
        }
        r = (u8)Player_CanOpenMap(p);
        if (OPTIONS_PAGE_ALLOWED && get_session_mode_byte() == 1 && (m->pressed & 0x4000)) {
            if (r != 0) {
                Menu_Open(4, gGame.playerNo);
            }
            break;
        }
        if (r != 1) {
            break;
        }
        if (m->pressed & 0x200) {
            gGame.unk1E[0] = p->kind + 1;
            gGame.unk38 = 0;
            memset(gItemCursor, 0, sizeof(gItemCursor));
            Menu_Open(1, p->kind);
        } else if (m->pressed & 0x8000) {
            m->pressed &= 0x7FFF;
            gGame.unk1E[0] = p->kind + 1;
            gGame.unk38 = 0;
            memset(gItemCursor, 0, sizeof(gItemCursor));
            Char_TidyItems(p);
            Menu_Open(0, p->kind);
            gItemCursor[0] = 0;
        }
        break;
    case 1:
        cycle_ui_subpage();
        update_files_background_tint();
        switch (D_00723F9E[0]) {
        case 0:
            update_item_page();
            break;
        case 1:
            update_special_item_list_page();
            break;
        case 2:
            update_file_reader_page();
            break;
        default:
            if (m->pressed & 0x10) {
                close_status_menu();
            } else if (gMenu.pressed & 0x400) {
                m->changePage = 1;
            } else if (m->pressed & 0x800) {
                m->changePage = 2;
            }
            break;
        }
        break;
    case 2:
        Map_RunScreen();
        break;
    case 3:
        break;
    case 4:
        update_options_screen();
        break;
    case 5:
        SuspendScreen_Run();
        break;
    }
}
#pragma pop
#endif

/* hide_virus_meter: takes the virus meter off the screen.

   What the player sees: the meter that shows how far the virus infection has gone (a percentage; at 100 the
   character dies) pops up by itself at certain marks and above 95. This puts it away again.
   When the game runs it: from update_virus_meter, below, when the meter's time is up or the meter is switched off.
   In: nothing. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void hide_virus_meter(void) {
    /* Stop drawing the percentage each frame. */
    unregister_render_callback(Inventory_DrawVirusPercent);
    /* Clear the meter's two notes: unkB0 (1 while the meter is up by itself) and unkB1 (the meter's stage: 0
       watching the percentage, 1 or 2 showing). */
    gGame.unkB0 = 0;
    gGame.unkB1 = 0;
}

/* Shows the virus meter by itself each frame during play: when the virus percent reaches 95, or one of the marks of
   a table of 12 marks (unless something holds the virus back). Once up, it goes away below 95 when its time is up.
   Nothing shows while gGame.unkBD (not named yet) is set. The mode it is given is not used.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void update_virus_meter(u8 mode) {
    GameState *g = &gGame;
    f32 v = Player_GetVirusPercent();
    s16 pct = v;
    s32 i;
    u32 t;

    if (gGame.unkBD != 0) {
        hide_virus_meter();
        return;
    }
    /* The percent to one decimal place, to compare with the marks. */
    t = 10.0f * v;
    switch (g->unkB1) {
    case 0:
        /* Watching: show the meter at 95 or at a mark. */
        if (!(v < 95.0f)) {
            show_virus_meter();
            return;
        }
        for (i = 0; i < 12; i++) {
            if (t == (u32)(10.0f * D_006FFCB0[i])) {
                if (gPlayers[gGame.playerNo].virusHold1 != 0
                        || gPlayers[gGame.playerNo].virusHold2 != 0 ||
                    gPlayers[gGame.playerNo].virusHold3 != 0) {
                    return;
                }
                show_virus_meter();
                return;
            }
        }
        break;
    case 1:
        /* Showing: stay up while the map is open; else count down and hide below 95. */
        update_files_background_tint();
        if (gMenu.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (gMenu.open != 1 && pct < 0x5F) {
            g->unkB2--;
            if (g->unkB2 <= 0) {
                hide_virus_meter();
            }
        }
        break;
    case 2:
        /* Stage 2: the same. */
        update_files_background_tint();
        if (gMenu.open == 2) {
            g->unkB2 = 1;
            return;
        } else if (gMenu.open != 1 && pct < 0x5F) {
            if (--g->unkB2 <= 0) {
                goto close;
            }
        }
        break;
    }
    return;
close:
    unregister_render_callback(Inventory_DrawVirusPercent);
    g->unkB0 = 0;
    g->unkB1 = 0;
}

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/item_notices_f2.c. */
/* Closes the open page of the in-game menu: frees the item picked up, takes the shown item away and resets the menu. It
   also clears the player's mark 0x8000 (not named yet). Pages 1 (the item screen with its file tabs) and 2 (the map)
   play a closing sound. The item confirm screens, the file pages, the room change and the font code call it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void close_status_menu(void) {
    Menu *m;
    s32 k = gGame.playerNo;

    m = &gMenu;
    gPlayers[k].status &= ~0x8000;
    switch (m->open) {
    case 0:
        return;
    case 1:
        /* The item page: hand back an item being picked up and clear its message. */
        if (gUiScreen->unk310D != 0) {
            clear_answer_and_send_item_message((u8 *)&gPlayers[k], 2,
                    gPlayers[k].pickUpItem);
        }
        gItemModelShown[0] = 0;
        clear_item_message();
        request_bank_zero_sound_event_one();
        gGame.unkB0 = 0;
        break;
    case 2:
        request_bank_zero_sound_event_one();
        break;
    }
    /* Closed: stop drawing the menu and hide the virus meter. */
    m->open = 0;
    unregister_menu_draw();
    gGame.unk_1E = 0;
    MenuPage_SetShown(0);
    hide_virus_meter();
}

/* Fills the item text record (whose item it is, its name and its description) for item a, and gives its
   description. Runs when an item's text is shown (ItemAction_ShowText).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *get_item_cell_text(s32 a) {
    fill_item_cell_text(a, D_007205E0);
    return D_007205E0 + 0x54;
}

/* Counts how many of character n's four bag places (a table of each character's own item places) are in use (not
   -1). Runs when the player opens a bag on the item screen (ItemMenu_Run).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 count_row_entries_in_use(s32 n) {
    s16 *p = D_006FFC30[n];
    s32 c = 0;
    s32 i;

    for (i = 1; i < 5; i++, p++) {
        if (*p != -1) {
            c++;
        }
    }
    return c;
}

/* Starts picking an item: back to the page's first part, with picking switched on. Runs when the item screen moves
   the cursor into a box or a bag (ItemMenu_RunBox).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_item_selection(void) {
    gItemPagePart[0] = 0;
    gItemSelecting[0] = 1;
}

/* Says whether the picked item cell differs from (a, b, c): its first two bytes and the number after them. Out: 1 when
   it differs. Runs on the item screen (ItemMenu_Run), to see whether the cell under the cursor changed (another
   player may have taken the item).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 selected_cell_differs(s32 a, s32 b, s32 c) {
    u8 *p = gItemCellA[0];

    if (p[0] != a) {
        return 1;
    }
    if (FIELD(p, u16, 0x2) != c) {
        return 1;
    }
    return p[1] != b;
}

/* Draws the 40 by 16 dot marker at the place a table gives for item cell n. Runs each frame the item counts are drawn
   (draw_item_counts, both games).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void draw_held_item_marker(s32 n) {
    Sprite2 s;

    s.id = 0x12;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDA0[n].x;
    s.y = D_006FEDA0[n].y;
    s.w = 0x28;
    s.h = 0x10;
    draw_ui_sprites(&s, 1, -1);
}

/* Writes the picked record's name (its text from 8 bytes in) into a text line and gives it, or a stand-in text when
   none is picked. It also clears the count of frames the item page's words wait. Runs when an item is used on a
   character (ItemScreen_UseOnCharacter).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *format_selected_item_text(void) {
    if (gUiScreen->selectedRecord != NULL) {
        sprintf(D_007204E0, D_0070DDD0, gUiScreen->selectedRecord + 8);
    } else {
        strcpy(D_007204E0, D_0070DDE8);
    }
    gUiScreen->wordsWait = 0;
    return D_007204E0;
}

/* Counts how many of the scenario's files the player has found. The first byte of the file texts is the number of
   files; each has a found mark (all count as found while the developer switch 0x5B is on). It also notes the number of
   files on the item screen. Runs when the files page opens (update_file_reader_page, File 2's update_file_pages_menu).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 count_found_files(void) {
    s32 n;
    s32 i;

    if (D_0023BFB4 == 0) {
        return 0;
    }
    gUiScreen->fileCount = *(u8 *)D_0023BFB4;
    for (i = 0, n = 0; i < gUiScreen->fileCount; i++) {
        if (disabled_feature_query_zero(0x5B) == 0) {
            if (FlagBank_Test(i) == 1) {
                n++;
            }
        } else {
            n++;
        }
    }
    return n;
}


/* Draws the menu's backdrop: a full-screen colour and the scrolling background, then calls Loading_Request, which
   does nothing here (an empty function left in the game), each with its drawing settings. Runs every frame a menu
   page is drawn (draw_menu_page, draw_menu_backdrop_and_border).
   Name: worked out from what it does.

   How the games differ: File 2 sets the blending again after Loading_Request and ends with set_blend_mode.

   Games: Both games.
   Versions: Japanese. */
void draw_menu_backdrop(void) {
    flSetRenderState(RS_ZWRITE, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
#ifdef VERSION_F2
    queue_menu_background((s32)gUiScreen);
#else
    queue_menu_background((s32)gUiScreen);
    flSetRenderState(RS_ZWRITE, 1);
#endif
    Loading_Request();
#ifdef VERSION_F2
    flSetRenderState(RS_BLEND_OP, 0);
#endif
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
#ifdef VERSION_F2
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
#endif
}

/* A text this file uses. */
char D_0070DDE8[] = "\216g\227p\202\265\202\334\202\265\202\275";   /* 使用しました: "used it" */
