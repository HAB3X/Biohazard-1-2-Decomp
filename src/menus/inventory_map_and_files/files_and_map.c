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
extern u8 D_00723F9E;
#ifdef VERSION_F2
extern DrawObjFull gPlayers[8];
#endif
extern u8 D_007209B0[0xE8]; /* the text window's state (LoadingText_Show shows a text) */
extern Entry358F00 gNpcIdRecords[]; /* ends with id 999 */

void reload_map_if_loaded(void);
void list_room_map_parts(s32 room, s32 *parts);
u8 *append_palette_uploads(MapState *st, u8 *p);
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size);
s32 load_files_screen_data(void);
void initialize_map_texture_three_palettes(s32 a, u8 *p, u16 tbp, MapView *m);
s32 find_floor_of_room(u8 room, s16 y);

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

/* Loads the files page's background picture (once per room) and the room's file texts after it, past the map in the map
   buffer. Runs when the map opens. Out: where the file texts are, or 0 when they did not load.

   Not matching yet: memset's argument is read again from the global in the original.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* memset's argument is reloaded from the global in the original */
s32 load_files_screen_data(void) {
    char name[256];
    u8 *buf;
    s32 n;

    /* First time: put the background after the map, 64-byte aligned. */
    if (gGame.filesScreenLoaded == 0) {
        gFilesBackground = (FilesBackground *)(buf = (u8 *)(((s32)gOptions.mapBuf + 0x8003F) / 64 * 64));
        memset(gFilesBackground, 0, 0x594);
        buf = (u8 *)(((s32)buf + 0x5D3) / 64 * 64);
        /* Read the background's picture and set it up. */
        n = gfx_decode_image_dispatch(D_0070D970, buf, 1, 0);
        if (n == 0) {
            gFilesBackground = NULL;
        } else {
            init_files_background(0, buf, 0x20, gOptions.unk_56 + 0x400, n);
            gGame.filesScreenLoaded = 1;
        }
        if (gFilesBackground != NULL) {
            buf += (gFilesBackground->used + 0x3F) & ~0x3F;
        }
        /* Then the room's file texts, by the language. */
        if (gOptions.language == 0) {
            sprintf(name, D_0070D998, D_0070D9B0, gOptions.scenario);
        } else {
            sprintf(name, D_0070D9D0, D_0070D9B0, gOptions.scenario);
        }
        if (gfx_decode_image_dispatch(name, buf, 0x10001, 0) == 0) {
            buf = NULL;
        }
    } else {
        /* Already loaded: give the texts loaded before. */
        buf = (u8 *)D_0023BFB4;
    }
    return (s32)buf;
}
#endif

/* Sets the files page's background up from its picture: 16 palettes after the picture (built from colour tables), two
   upload packets after them, and 32 sparks placed at random.

   Not matching yet: the frame and loops match; the tbp argument is kept in s1 and the packet pointer in s2 (the
   original swaps them), and the colour table loops compare into v1 where the original uses at.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void init_files_background(s32 a, u8 *img, s32 count, s32 tbp, s32 size) {
    FilesBackground *bg = gFilesBackground;
    u32 *src;
    u8 *b;
    u8 *q;
    FileBgPart *e;
    u32 *c;
    u8 *p;
    s32 i;
    s32 j;
    s32 bw;
    s32 x;
    s32 vtbp;
    u8 *vsrc;

    if (bg == NULL) {
        return;
    }
    /* Note the picture and put the palettes after it. */
    bg->nclut = 16;
    bg->unk44 = count;
    bg->src = img;
    img = (u8 *)(((u32)img + size + 0x3F) & ~0x3F);
    bg->clut = (u32 *)img;
    c = (u32 *)bg->clut;
    p = (u8 *)(((u32)img + bg->nclut * 64 + 0x3F) & ~0x3F);
    memset(c, 0, 4);
    src = D_006FF680;
    /* Palettes 0 to 2 copied whole from the table. */
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *src++;
        }
    }
    /* Palettes 3 to 12: one colour, then the next fifteen times. */
    for (; i < 13; i++) {
        *c++ = src[0];
        for (j = 1; j < 16; j++) {
            *c++ = src[1];
        }
        src += 2;
    }
    b = D_006FF790;
    /* Palette 13: white at the table's strengths; 14 and 15 black at them. */
    for (; i < 14; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = (*b++ << 24) | 0xFFFFFF;
        }
    }
    for (; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            *c++ = *b++ << 24;
        }
    }
    bg->tbp = tbp;
    bg->tbp2 = tbp + 0x140;
    /* The two upload packets: the palettes, then each part of the picture. */
    for (i = 0; i < 2; i++) {
        bg->pkt[i] = p;
        q = append_palette_uploads((MapState *)bg, p);
        p += 0x8000;
        for (e = D_006FF7C0, vtbp = bg->tbp, vsrc = bg->src; e->w != 0; e++) {
            bw = e->w / 64;
            if (bw == 0) {
                bw = 1;
            }
            q = (u8 *)append_gs_image_upload_dma_packet((u32 *)q, (u32)(vsrc + e->ofs), vtbp
                    + e->tbp, bw, 0x14, 0, 0, e->w, e->h);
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
    /* The sparks: a random turn, speed and place near (542, 368). */
    for (i = 0; i < 32; i++) {
        bg->ang[i] = (u16)((random_number(1) & 0xFFFF) % 16 << 12);
        bg->unk42C[i] = 0;
        bg->unk4AC[i] = 0;
        bg->step[i].x = 0;
        bg->step[i].y = 0;
        bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
        bg->vel[i].x = 0.5f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        bg->vel[i].y = 0.5f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        bg->ofs[i][0] = (s32)(16.0f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) + 4;
        bg->ofs[i][1] = (s32)(16.0f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f)) - 8;
        x = 0x21E;
        bg->pos[i].x = x + bg->ofs[i][0];
        bg->pos[i].y = 368.0f + bg->ofs[i][1];
    }
}
#endif

/* Reads the room's map file into buf, from the disc folder or the scenario archive. Out: its size, or 0 when it is
   missing or bigger than 0x78000 bytes.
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

/* Opens the map when the player looks at it: loads the map file (once per room), reads its header, notes which floors
   the player may see, and starts on the floor the player is on. Out: where the file texts are (load_files_screen_data),
   or 0 when the map is not ready or did not load.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 open_map_view(MapView *m) {
    u8 cnt[16];
    u8 *buf;
#ifndef VERSION_F2
    MapFloor *r;
#endif
    s32 *hdr;
    u8 *q;
    s32 i;
#ifdef VERSION_F2
    MapFloor *r;
    s32 r2;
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
    Movie_SetFullScreenVram();
    /* The map is not ready (gOptions.unk45). */
    if (gOptions.unk45 != 1) {
        return 0;
    }
    buf = gOptions.mapBuf;
    memset(&gMapScreen, 0, 0xD4);
    if (gGame.mapLoaded == 0) {
        if (VER(Map_LoadFile, func_006B6110)(buf) == 0) {
            return 0;
        }
        gGame.mapLoaded = 1;
    }
    /* Read the header: where the picture, rooms and floors are in the file. */
    m->file = buf;
    hdr = (s32 *)buf;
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
    r2 = func_006B6110(0, q, gOptions.unk_56, m);
    r = gMapScreen.floors;
#else
    initialize_map_texture_three_palettes(0, q, gOptions.unk_56, m);
    r = gMapScreen.floors;
#endif
    m->nused = 0;
    /* Floors the player has not seen are hidden (0xFF). */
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
    return VER(load_files_screen_data(), r2);
}

/* Sets the map screen (gMapScreen) up from the opened map: its tables, its picture size, three palettes (the second
   colour is dark green in the second and dark red in the third) and two upload packets after them in p.

   Not matching yet: register allocation.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING /* register allocation */
void initialize_map_texture_three_palettes(s32 a, u8 *p, u16 tbp, MapView *m) {
    MapState *st = &gMapScreen;
    u8 *c;
    u32 *src;
    u8 *q;
    u32 i;
    s32 j;
    s32 k;
    s32 size;

    gMapScreen.nfloors = m->nfloors;
    gMapScreen.unk70 = m->unk34;
    gMapScreen.rooms = (MapRoom *)m->unk38;
    gMapScreen.floors = (MapFloor *)m->unk3C;
    gMapScreen.width = (u16)m->unk40 << 8;
    gMapScreen.height = (u16)m->unk42 << 8;
    /* The picture's width and height as powers of two (256 to 1024). */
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
    /* Three palettes from the table; colour 1 changed in the second and third. */
    for (i = 0; i < st->nclut; i++) {
        src = D_006FF640;
        for (j = 0; j < 16; j++, src++, c += 4) {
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
    size = (st->unk44 * 0x90 + (st->nclut * 0x90 + 0x11F)) & ~0x3F;
    st->tbp = tbp;
    st->tbp2 = tbp + 0x600;
    /* Two upload packets: a header, the palettes, then the picture. */
    for (k = 0; k < 2; k++) {
        q = p;
        st->pkt[k] = p;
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
        st->pktEnd[k] = append_map_psm4_texture_upload_reference(st, append_palette_uploads(st, q + 0x40));
    }
    /* Start drawing from the first packet, colours at full. */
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
/* Lists the map parts (byte 1 of each) on the floor of the room that belong to the room the player is in, for the five
   scenarios whose rooms have such parts. Not used by File 2 (its own is not finished yet).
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

/* Finds which floor of the map a room is on, at height y: the first floor whose parts include the room, among the
   floors of a building that y is below the next one of. Out: the floor, or -1 when none.

   Not matching yet: the original works the next floor out again from its number.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING /* the next floor is recomputed from its index in the original */
s32 find_floor_of_room(u8 room, s16 y) {
    u8 *buf = gOptions.mapBuf;
    MapState *st = &gMapScreen;
    u32 n = gMapScreen.nfloors;
    MapFloor *f;
    u8 *p;
    u32 i;
    u32 j;
    s32 k;

    for (i = 0; i < n; i++) {
        f = &st->floors[i];
        if (i == n - 1 || st->floors[j = i + 1].group != f->group || y < (s16)(s32)st->floors[j].height) {
            p = (u8 *)(f->parts + (s32)buf);
            for (k = 0; k < f->nparts; p += 6, k++) {
                if (room == st->rooms[p[0]].id) {
                    return i;
                }
            }
        }
    }
    return -1;
}
#endif

/* Copies each floor's level number into out (at most 16).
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

/* Gives floor n's map scale.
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

/* Adds one upload packet for each palette of the map or of the files background. Out: the next free byte.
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

/* Adds the upload packet for the map's picture. Out: the next free byte.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u8 *append_map_psm4_texture_upload_reference(MapState *st, u8 *p) {
    return (u8 *)append_gs_image_upload_dma_packet((u32 *)p, *(u32 *)&st->pixels, st->tbp, st->width >> 6, 0x14, 0, 0,
            st->width,
                               st->height);
}

/* Remembers where the files background's draw list starts (0x50 bytes into the background).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_files_background_draw_list(void) {
    D_006FF8A4[0] = (u8 *)gFilesBackground + 0x50;
}

/* Finds a character id in gNpcIdRecords. Out: its place in the list, or -1 when it is not there.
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
/* Saves the in-game menu's data for a restore: clears a 0x800-byte record and copies three blocks into it (the first
   cut to 0x5C0 bytes). File 2 keeps where each copy starts as a number of bytes into the record; File 1's keeps
   pointers.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void MapData_SaveSnapshot(void *buf) {
    void **blocks;
    Restore *r;

    r = buf; /* match: assigned as its own statement, which keeps the original's register order */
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

/* NOT USED BY FILE 2: its own is in menus/inventory_map_and_files/map_screen_loading_f2.c. */
/* Loads the map again when one is open. Not used by File 2 (its own is in map_screen_loading_f2.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void reload_map_if_loaded(void) {
    if (gMapDefinition != NULL) {
        Map_LoadFile(gOptions.mapBuf);
        open_map_view(gMapDefinition);
    }
}

/* Copies text with every byte flipped (each bit turned over), then an end mark.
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

/* Sets up the text window for a room. Mode 0 points the loading text (D_0023BFC8) at the room's dlmsg%03d.dat (1 to
   0x2000 bytes, from the disc or the scenario archive); any other mode points it at the room's map. It also sets the
   text window's area (D_0023BFCC). The original reads the options by fixed address.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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
        /* Mode 0: the room's loading text, when it fits. */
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
            /* Other modes: the room's map. */
            D_0023BFC8 = gOptions.workMemory;
            if (Map_LoadFile((void *)D_0023BFC8) == 0) {
                D_0023BFC8 = 0;
            }
        }
    }
}

/* Clears the text window: no text, no area, and the message closed.
   Name: worked out from what it does.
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

/* Copies the pad (held buttons, repeats, both sticks) into the menu's state each frame, first swapping the two buttons
   the chosen button layout (gOptions.buttonType) swaps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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

/* On the item, special item and file pages (D_00723F9F 0 to 2), clears the menu state's first four bytes and byte
   0x33B4.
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
        m[0x33B4] = 0;
        break;
    }
}

/* Says whether a menu page is open (1) or not (0). Never while gGame.unk63 is 0; the map (2) counts only when
   gGame.unk1E is set.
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

/* Says whether the options page is the open page.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x008FE980
s32 Menu_IsOptionsPageOpen(void) {
    return gOpenMenuPage[0] == 4;
}

/* Runs the in-game menu for one frame during play: reads the pad, updates the virus meter, then acts on the open page
   (see the file's top). While closed it opens the item page with the menu button (CTRL_MENU_CLOSE), and with button
   0x200 the same page at its second part (func_006AE420 1); online, button 0x4000 opens the options page.

   Not matching yet: 6 extra instructions. The original fills the branch delay slots (lui of the pointer table, the
   first argument of Player_CanOpenMap, the reload of 1 before the session-mode test) that ours leaves as nops or moves
   into the call's slot; the registers, jump table and frame match.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void gameplay_ui_update_dispatch(void) {
    Menu *m = &gMenu;
    DrawObjFull *p;
    s32 r;

    if ((u8)gGame.unk63 == 0) {
        return;
    }
    /* Read the pad; online, act for the local player. */
    copy_controller_to_menu_input();
    if (is_session_submode_1_or_2() == 1) {
        p = &gPlayers[gGame.playerNo];
    } else {
        p = gPlayers;
    }
    /* The virus meter, while the item pages and the options page are shut. */
    if (m->open != 1 && m->open < 4) {
        update_virus_meter(m->open);
    }
    switch (m->open) {
    case 0:
        /* Closed: open a page when the player may (Player_CanOpenMap). */
        if (gGame.unk1E[0] != 0) {
            break;
        }
        r = (u8)Player_CanOpenMap(p);
        if (get_session_mode_byte() == 1 && (m->pressed & 0x4000)) {
            if (r != 0) {
                func_006AE420(4, gGame.playerNo);
            }
            return;
        }
        if (r != 1) {
            break;
        }
        /* Button 0x200: the page at its second part. */
        if (m->pressed & 0x200) {
            gGame.unk38 = 0;
            gGame.unk1E[0] = p->kind + 1;
            memset(gItemCursor, 0, sizeof(gItemCursor));
            func_006AE420(1, p->kind);
        } else if (m->pressed & CTRL_MENU_CLOSE) {
            /* The menu button (it also shuts the menu): the item page, items tidied. */
            m->pressed &= 0x7FFF;
            gGame.unk38 = 0;
            gGame.unk1E[0] = p->kind + 1;
            memset(gItemCursor, 0, sizeof(gItemCursor));
            Char_TidyItems(p);
            func_006AE420(0, p->kind);
            gItemCursor[0] = 0;
        }
        break;
    case 1:
        /* The item and file pages. */
        cycle_ui_subpage();
        update_files_background_tint();
        switch (D_00723F9E) {
        default:
            /* A page with no code: cancel closes, the page buttons turn the page. */
            if (m->pressed & CTRL_MENU_CANCEL) {
                close_status_menu();
            } else if (gMenu.pressed & CTRL_MENU_NEXT_PAGE) {
                m->changePage = 1;
            } else if (m->pressed & CTRL_MENU_PREV_PAGE) {
                m->changePage = 2;
            }
            break;
        case 0:
            update_item_page();
            break;
        case 1:
            update_special_item_list_page();
            break;
        case 2:
            update_file_reader_page();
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
   D_006FFCB0 (unless something holds the virus back). Once up, it goes away below 95 when its time is up. Nothing shows
   while gGame.unkBD is set.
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
/* Closes the open page of the in-game menu: frees the item picked up, takes the shown item away and resets the menu.
   Page 1 is the item screen with its file tabs; page 2 (the map) plays a sound. The item confirm screens, the file
   pages, the room change and the font code call it. Not used by File 2 (its own is in item_notices_f2.c).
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

/* Fills the item cell text for item a into D_007205E0. Out: the text's part at 0x54.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 *get_item_cell_text(s32 a) {
    fill_item_cell_text(a, D_007205E0);
    return D_007205E0 + 0x54;
}

/* Counts how many of row n's four entries of D_006FFC30 are in use (not -1).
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

/* Starts picking an item: back to the page's first part, with picking switched on.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void start_item_selection(void) {
    gItemPagePart[0] = 0;
    gItemSelecting[0] = 1;
}

/* Says whether the picked item cell (gItemCellA) differs from (a, b, c): its bytes 0 and 1 and its word at 2. Out: 1
   when it differs.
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

/* Draws the 40 by 16 marker at the place the table gives for item cell n.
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

/* Writes the picked record's text into D_007204E0 (its name, or D_0070DDE8 when none is picked) and gives it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
char *format_selected_item_text(void) {
    if (gUiScreen->selectedRecord != NULL) {
        sprintf(D_007204E0, D_0070DDD0, gUiScreen->selectedRecord + 8);
    } else {
        strcpy(D_007204E0, D_0070DDE8);
    }
    gUiScreen->unk3073 = 0;
    return D_007204E0;
}

/* Counts how many of the room's files the player has found. The first byte of the file texts (D_0023BFB4) is the number
   of files; each has a found flag (all count as found while feature 0x5B is on). It also notes the number of files on
   the item screen (fileCount).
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


/* Draws the menu's backdrop: a full-screen colour and the scrolling background, then Loading_Request (empty), each with
   its drawing settings.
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
