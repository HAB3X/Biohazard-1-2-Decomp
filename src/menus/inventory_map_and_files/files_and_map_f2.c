/* FILE 2 ONLY | menus > inventory map and files > files_and_map_f2.c */
/* File 2's own functions among the menu code: the item icon and file icon palette uploads, the sprite packet
   writers, the scenario and room tests the map and item screens ask, the menu border, and a few actor and enemy
   functions (the scene stream start, the enemy action runners, the kill flag) that have no better file yet. */

/* File 2's own functions (no File 1 twin) in GAME.BIN that compile from the C of the engine's tarpad01.c: two calls
   each. From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/fl/tarpad01.c. */

#include "common.h"
#include "capcom/render_state.h"
#include "world_state.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "actord.h"
#include "vu0.h"
#include "options.h"
#include "effect.h"
#include "job.h"
#include "ctrl.h"
#include "sprite2d.h"
#include "actor_steps_f2.h"
#include "caterpillar_init_f1.h"
#include "item_msg_bg.h"
#include "engine_text_decls.h"
#include "game_items_inventory_decls.h"
#include "menus_decls.h"
#include "shared_decls.h"
#include "enemy_splash.h"
#include "libgraph.h"
#include "capcom/lobby_a.h"
#include "menus_inventory_map_and_files_types.h"
#include "inventory_map_and_files_f2_decls.h"
#include "enums/scenario.h"

extern u8 D_0070D868[];
extern u8 D_0070D878[];
extern u8 D_0070D888[];

s32 strcmp(const s8 *a, const s8 *b);
s8 *strcpy(s8 *dst, const s8 *src);
s32 find_demo_stream_name(u8 *key);
extern void (*D_0073F160[])(Thing *);
extern void (*D_0073F190[])(Thing *);
s32 get_first_room_owner(s32 room);
extern u8 gPositionRecords[];
extern void *gFilesBackground;
void init_files_background(s32 a, s32 b, s32 c, s32 d, s32 e);

extern u8 *gMapDefinition;


extern MapSeen gMapData;

extern SoundTable *gMapFile[];
extern u8 gOptionsRoom[];
void decode_ff_xor_message_string(u8 *src, u8 *dst);

extern Ctrl gMenuPad;
extern s16 D_00723EA0[];

s32 Sprite2D_DrawRectScreen(Rect2D *r);
void draw_menu_border(void);
void draw_menu_backdrop(void);

/* Gets the voice of the message on screen ready to play, as File 1's prepare_message_demo_stream does: it builds the
   message's key from three numbers of the current message (the scenario and scene picked, kept by the message code),
   looks up its sound file and, when there is one, starts reading it on sound channel 0. The player then hears the
   character speak the shown line. Runs when such a message starts (func_005C1F60, not named yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void prepare_message_demo_stream_f2(void) {
    u8 path[128];
    u8 name[128];
    s32 id;

    sprintf(name, D_0070D868, D_00361810[0], D_00361811[0], D_00361812[0]);
    if ((id = find_demo_stream_name(name)) != 0) {
        memset(path, 0, 0x80);
        sprintf(path, D_0070D878, D_0070D888, id);
        prepare_stream_channel_afs_start(0, 0, (s32)path, 0);
    }
}

/* One frame of an enemy that does not move by itself: runs the step of its current action (from a table of
   actions), marks it to be left alone by the movement code (move mark 4) when it has no shadow or no health left,
   adds it to the list of things that can be hit, and puts it back where it was at the frame's start, so it stays in
   place. The game's per-frame update of enemies calls it from its table (update_slots_f2.c); it sits in this file
   only because the original program has it here.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunActionAndRestorePos(Thing *t) {
    t->moveFlags = 0x13;
    t->noFloor = 1;
    D_0073F160[t->act[0]](t);
    if (t->shadowDef == NULL) {
        t->moveFlags |= 4;
    } else if (t->hp <= 0) {
        t->moveFlags |= 4;
    }
    Enemy_AddToHittableList(t);
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
}

/* One frame of an enemy by its kind: runs the step for its kind (from a table), and when its health is gone sends it
   to action 2 (dying) and tells the other consoles (Enemy_SendChangedMessage, change 2). The game calls it from a
   table of enemy updates.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunVariantHandler(Thing *t) {
    t->noHitTimer = 0;
    D_0073F190[t->unk4](t);
    if (t->hp <= 0) {
        t->act[0] = 2;
        t->act[3] = 0;
        t->act[2] = 0;
        t->act[1] = 0;
        Enemy_SendChangedMessage(t, 2);
    }
}

/* Kills the actor (health 0) when this console looks after its room (online, the first player in a room runs its
   enemies) and the story mark the actor names is on (bank 6 of the world's marks; 0 names none). The game calls it
   from a table of enemy updates; the enemy then falls once the story reaches that point.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_KillOnEventFlag(ActorF2 *a) {
    u8 me = gGamePlayerNo[0];
    u8 id;

    if (me == get_first_room_owner(a->room)) {
        id = a->unkBCC;
        if (id != 0) {
            u32 word = gWorldState.flagBanks[6][id >> 5];

            if (word & (1 << (id & 0x1F))) {
                a->hp = 0;
            }
        }
    }
}

/* An empty function: it does nothing. A table of the game's functions names it (game_ptr_tables_f2.c), so a place in
   that table that needs no work calls this.
   Games: File 2 only.
   Versions: Japanese. */
void func_006B5390(void) {
}

/* Sets up the files page's moving background: clears the background's notes (1,428 bytes, at a place the scenario's
   loaded data gives), remembers them, and builds the background (init_files_background) on its picture, which
   starts just after the notes on a multiple of 64 bytes. Runs when the scenario's screen data loads
   (load_screen_data_packs).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_files_background(void) {
    s32 base = D_0076A70C[0];

    gFilesBackground = (void *)base;
    memset(gFilesBackground, 0, 0x594);
    init_files_background(0, (base + 0x5D3) / 64 * 64, 0x20, *(u16 *)0x313806 + 0x400, 0);
}

/* Tells whether the map closes without its sound in this scenario: 1 for every scenario except scenario 0, Wild
   Things, End of the Road, Desperate Times, Underbelly, Flashback and the training ground. When the map page closes
   (close_status_menu), the closing sound plays only for those listed (the answer 0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 scenario_silences_map_close(void) {
    u16 s = gOptions.scenario;

    if (s == 0) {
        return 0;
    }
    if (s == SCENARIO_WILD_THINGS) {
        return 0;
    }
    if (s == SCENARIO_END_OF_THE_ROAD) {
        return 0;
    }
    if (s == SCENARIO_DESPERATE_TIMES) {
        return 0;
    }
    if (s == SCENARIO_UNDERBELLY) {
        return 0;
    }
    if (s == SCENARIO_FLASHBACK) {
        return 0;
    }
    return s != SCENARIO_TRAINING_GROUND;
}

/* Says whether the map's floor id cannot be chosen now: 1 for floor 11 in the Underbelly scenario (always), when the
   floor belongs to another group of floors than the one shown, or when it has no group (255). Runs when the player
   changes floor on the map (Map_RunScreen), which skips floors that answer 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 MapView_DiffersFromCurrent(s32 id) {
    u8 *p;
    u8 cur;

    if (gOptions.scenario == SCENARIO_UNDERBELLY && id == 0xB) {
        return 1;
    }
    p = gMapDefinition;
    cur = p[id + 0x48];
    if (*(s16 *)(p + 0x68) != cur) {
        return 1;
    }
    return cur == 0xFF;
}

/* Returns 1 in the Underbelly scenario's room 4 when the local player is Jim (character 2), else 0. The map asks each
   frame (Map_RunScreen, Map_DrawScreen): there the floor buttons do nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 is_jim_in_underbelly_room_4(void) {
    if (gOptions.scenario == SCENARIO_UNDERBELLY && gOptions.room == 4 && gPlayers[gGamePlayerNo[0]].character == 2) {
        return 1;
    }
    return 0;
}

/* Adds copy orders that send an item icon's colour lists (palettes) to the graphics chip, one block of 16 by 16 colours
   each, and gives where the next order goes. Runs when the item pictures' memory is set up
   (setup_image_packet_buffers, both games).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u32 *append_item_icon_clut_upload_reference(u8 *o, u32 *p) {
    u32 i;
    s32 dbp = *(s32 *)(o + 0x3C);

    for (i = 0; i < *(u32 *)(o + 0x14); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0x1C) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* Adds copy orders that send a file picture's colour lists (palettes) to the graphics chip, one block of 16 by 16
   colours each, and gives where the next order goes. Runs when the file pictures' memory is set up
   (setup_file_image_packet_buffers, both games).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u32 *append_file_clut_upload_reference(u8 *o, u32 *p) {
    u32 i;
    s32 dbp = *(s32 *)(o + 0xC8);

    for (i = 0; i < *(u32 *)(o + 0xA0); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0xA8) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* Writes the graphics chip's see-through settings for the menu's background picture: blend (0 to 5) picks how the
   picture mixes with what is behind it, and mode picks the chip's test settings (which dots are drawn at all). Runs
   when the menu's background picture is drawn (append_background_sprite).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u64 *append_sprite_blend_state(u64 *p, u32 blend, s32 mode) {
    /* The packet's header (a DMA tag and a GIF tag: what follows goes to the GS), then for modes 0, 2 and 3 the depth
       and alpha test setting (register 0x47, TEST); mode 1 leaves the test alone. */
    switch (mode) {
    case 0:
        ((u32 *)p)[0] = 0x10000004;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000004;
        p[2] = 3 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    case 1:
        ((u32 *)p)[0] = 0x10000002;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000002;
        p[2] = 1 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p += 4;
        break;
    case 2:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3400F;
        p[5] = 0x47;
        p += 6;
        break;
    case 3:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    }
    /* The blend setting (how the picture mixes with what is behind it): one of six values. */
    switch (blend) {
    case 0:
        p[0] = 0xA1 | ((u64)0x80 << 32);
        p++;
        break;
    case 1:
        p[0] = 0x68 | ((u64)0x80 << 32);
        p++;
        break;
    case 2:
        p[0] = 0x58;
        p++;
        break;
    case 3:
        p[0] = 0x44;
        p++;
        break;
    case 4:
        p[0] = 0x54;
        p++;
        break;
    case 5:
        p[0] = 0x54;
        p++;
        break;
    }
    p[0] = 0x42;
    p++;
    if (mode == 0) {
        p[0] = 0;
        p[1] = 8;
        p += 2;
    }
    return p;
}

/* Writes the graphics chip's picture settings for a picture of width w and height h: where the picture is in the
   chip's memory (tbp) and where its colour list is (cbp), with an order to forget the old picture first when flush
   is set. The chip wants each size as a power of two, so it works those out from w and h. Runs when the menu's
   background picture is drawn (append_background_sprite).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u64 *append_sprite_texture_setup(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
    s32 tw;
    s32 th;
    s32 tbw;

    /* The picture's width and height as powers of two (the GS wants them so; at most 1024 wide). */
    th = 0;
    tw = 0;
    if (w > 0x200) {
        tw = 10;
    } else {
        s32 t = w;
        for (;;) {
            t = t >> 1;
            if (t <= 1) {
                break;
            }
            tw++;
        }
        tw++;
    }
    for (;;) {
        h = h >> 1;
        if (h <= 1) {
            break;
        }
        th++;
    }
    /* The packet's header, with a texture flush first when asked (so the GS forgets the old one). */
    if (flush == 1) {
        p[0] = 3 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p[2] = 0;
        p[3] = 0x3F;
        p += 4;
    } else {
        p[0] = 2 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p += 2;
    }
    /* TEX0: where the picture and its palette are in video memory and its size; TEX1: smoothing on or off (filter). */
    tbw = w / 64;
    p[0] = ((u64)cbp << 37)
           | (((u64)(th + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32))
           | ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}

/* Returns the start of the loaded scenario screen data: the first of its ten parts (which part is what is not known
   yet). Runs when the results screen opens (ResultsScreen_Init, ResultScreen_Init).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *get_first_screen_pack(void) {
    return D_0076A6E0[0];
}

/* Tells whether the map is loaded and has seen the given room. The first input is not used. Runs each frame the map
   draws a floor or its doors (Map_DrawFloor, Map_DrawDoors); rooms not seen yet are drawn differently.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 test_room_seen(s32 a, s32 room) {
    MapSeen *m = &gMapData;

    if (gMapData.loaded == 0) {
        return 0;
    }
    return m->seen[room] != 0;
}

/* Copies the name of the current room from the map's room records (88 bytes each) into dest; the name in the second
   language when the player's language is not Japanese; an empty name when the map is not loaded. Runs when the save
   summary text is built (build_save_summary_text); you see the room's name in the save's summary.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void copy_map_room_name(void *dest) {
    u8 *out = dest;
    s32 i;
    u8 *entry;
    u8 key;

    i = 0;
    /* No map loaded: an empty name. */
    if (D_0076A6C0[0] == 0) {
        out[0] = 0;
        return;
    }
    entry = (u8 *)gMapFile[0];
    entry += gMapFile[0]->entries;
    key = gOptionsRoom[0];
    /* Find the room's record (at most 127). */
    while (entry[1] != key) {
        i++;
        entry += 0x58;
        if (i >= 0x7F) {
            return;
        }
    }
    /* Decode the name (stored scrambled): its first form, or its second. */
    if (D_003137DD[0] == 0) {
        decode_ff_xor_message_string(entry + 8, out);
    } else {
        decode_ff_xor_message_string(entry + 0x28, out);
    }
}

/* Copies the local player's held buttons (or the first player's, when the game is in neither of its online modes, 1
   and 2) and the current controller state into the menu's input notes, with one more menu setting (D_00491360, not
   named yet). Unlike File 1's twin it does not swap buttons for the button layout. Runs every frame of play
   (gameplay_ui_update_dispatch).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void copy_controller_to_menu_input_f2(void) {
    Ctrl *c;
    Menu *in;

    in = &gMenu;
    c = &gMenuPad;
    D_00723EA0[0] = D_00491360[0];
    if (is_session_submode_1_or_2() == 1) {
        in->held = gPlayers[gGamePlayerNo[0]].ctrl.cur;
    } else {
        in->held = gPlayers[0].ctrl.cur;
    }
    in->repeat = c->repeat;
    in->rx = c->rx;
    in->ry = c->ry;
    in->rmag = c->rmag;
    in->lx = c->lx;
    in->ly = c->ly;
    in->lmag = c->lmag;
}

/* Returns a number kept in the map's notes (2 bytes, from byte 6; what it is is not known yet) while the map page is
   open, otherwise -1. A gameplay check asks it (func_005CDC80, not named yet).
   Games: File 2 only.
   Versions: Japanese. */
s16 func_006BBCB0(void) {
    if (gMapDefinition == NULL) {
        return -1;
    }
    if (func_006AC490() != 0 && gOpenMenuPage[0] == 2) {
        return *(s16 *)(gMapDefinition + 6);
    }
    return -1;
}

/* Starts a character's voice (a sound read from the disc as it plays): the voice its character set has, or sound
   189 (0xBD) when it wears another character's look (any look but 0x5B). Runs when an item's confirm screen or
   notice shows (the character says a line).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_PlayVoiceStream(ActorF2 *a) {
    s32 id = a->unkBC8;

    if (id == 0 || (u16)id == 0x5B) {
        start_object_stream(a, 0, D_00740AD0[a->set]);
    } else {
        start_object_stream(a, 0, 0xBD);
    }
}

/* Finds the first mark in the text of the form <xy> that equals tag (such as <I>, where an item's name goes), copies
   the text after it to out and cuts the text there; out is empty when no mark matches. Runs when an item notice or
   the "Obtained" line is built.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void split_text_at_tag(s8 *text, s8 *out, s8 *tag) {
    while (*text != 0) {
        if (*text == 0x3C) {
            out[0] = *text;
            out[1] = text[1];
            out[2] = text[2];
            out[3] = 0;
            if (strcmp(out, tag) == 0) {
                strcpy(out, text + 3);
                *text = 0;
                return;
            }
        }
        text++;
    }
    out[0] = 0;
}

/* Clears an object's notes (372 bytes), marks it in use and sets its id to -1 (none yet). Which objects is not known
   yet; two functions not yet named call it (func_0070F180, func_0070FE50).
   Games: File 2 only.
   Versions: Japanese. */
void func_006BDE30(u8 *p) {
    memset(p, 0, 0x174);
    p[4] = 1;
    *(s16 *)(p + 6) = -1;
}

/* Whether an item cell shows its count, as File 1's item_shows_count, with two changes: item 0x13 never shows one,
   and the empty bottle (0x9B) does. Unless the rule mark 1 is on (then none does), the count shows for weapons (ids
   below 0x64, Kevin's .45 and Mark's handgun) with the cell's mark 1, any cell with marks 0xC02, the bottles, the
   firebomb, the wrench, the vinyl tape, the junk parts and the medicines. Runs each frame the item counts are drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 item_shows_count(s32 flags, s32 id) {
    if (!(gRuleBits[0] & 1)) {
        if (id == 0x13) {
            return 0;
        }
        if (((flags & 1) && (id < 0x64 || (u32)(id - 0x190) <= 1)) || (flags & 0xC02)) {
            return 1;
        }
        if (id >= 0x9B && id < 0xA0) {
            return 1;
        }
        if (id == 0x72) {
            return 1;
        }
        if (id == 0x198) {
            return 1;
        }
    }
    if (id >= 0x199 && id < 0x19B) {
        return 1;
    }
    if ((u32)(id - 0x136) <= 1 || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    return 0;
}

/* Draws four solid black strips, 16 dots wide, along the top, bottom, left and right edges of the 640 by 448 dot
   screen. Runs each frame a menu page is drawn (draw_menu_backdrop_and_border and the menu pages).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void draw_menu_border(void) {
    Rect2D r;

    flSetRenderState(RS_BLEND_OP, 0);
    flSetRenderState(RS_ALPHA_TEST, 5);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
    set_blend_mode(4, 5);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x10;
    r.color = 0xFF000000;
    /* The four black bars in turn: top, bottom, left and right. */
    Sprite2D_DrawRectScreen(&r);
    r.x0 = 0;
    r.y0 = 0x1B0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    r.x0 = 0;
    r.y0 = 0;
    r.x1 = 0x10;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    r.x0 = 0x270;
    r.y0 = 0;
    r.x1 = 0x280;
    r.y1 = 0x1C0;
    r.color = 0xFF000000;
    Sprite2D_DrawRectScreen(&r);
    flSetRenderState(RS_ZWRITE, 1);
}

/* Draws the menu's backdrop (draw_menu_backdrop), then the 16-dot black border of the screen. Runs each frame the
   results screens and the menu pages draw their frame.
   Name: worked out from what it does (the code's layout came from Monster Hunter 1's decomp, as the src: tag below
   says).
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 0x00194DF0
void draw_menu_backdrop_and_border(void) {
    draw_menu_backdrop();
    draw_menu_border();
}

/* An empty function: it does nothing. The item screen hands it over where a function is wanted but no work is needed
   (ItemMenu_Run).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void empty_context_callback(void) {
}

/* Notes that the local player's items changed this frame: sets mark 0x80 of what the player did
   with items, and one more menu mark (the byte at 0x491340, not named yet).
   Runs when the player combines items or uses the item screen (combine_selected_items, ItemMenu_RunScreen).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void mark_own_items_changed(DrawObjFull *o) {
    if (o == &gPlayers[gGamePlayerNo[0]]) {
        o->itemEvents |= 0x80;
        *(u8 *)0x491340 = 1;
    }
}

/* Clears the map's item place records (512 bytes: the places of items the map marks). Runs when a scenario's
   resources load (Scenario_LoadAllResources).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void clear_position_records_f2(void) {
    memset(gPositionRecords, 0, 0x200);
}

/* Collects the places of the room's marked items that nobody owns, for the map's item marks. Runs when the player's
   own character starts in a room (Player_RoomStartOwn).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 collect_item_positions(s32 room) {
    return collect_unowned_flagged_item_positions(room);
}
