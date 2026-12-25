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

/* Starts the stream channel for the scene named by the current scenario and scene key, when it has a sound file.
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

/* Runs the handler for the enemy's action, sets flag 4 when it has no unk1A8 or no health left, and puts it back where
   it was this frame after queueing it.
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

/* Runs the handler for the enemy's variant and, when its health is gone, sends it to action 2 and passes event 2 on.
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

/* Kills the actor (health 0) when we own its room and the event flag in its byte at 0xBCC is up.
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

/* Empty function.
   Games: File 2 only.
   Versions: Japanese. */
void func_006B5390(void) {
}

/* Clears the 0x594-byte block whose address is in D_0076A70C, remembers it in gFilesBackground and starts
   init_files_background on the
   64-aligned end of the block.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void start_files_background(void) {
    s32 base = D_0076A70C[0];

    gFilesBackground = (void *)base;
    memset(gFilesBackground, 0, 0x594);
    init_files_background(0, (base + 0x5D3) / 64 * 64, 0x20, *(u16 *)0x313806 + 0x400, 0);
}

/* Tells whether the current scene is none of 0, 6, 0xA, 0xF, 0x14, 0x1A and 0x28.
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

/* Whether map view id is not the current one: 1 for id 0xB in room 0xA, when the view's entry differs from the current
   one (0x68), or when it has none (0xFF).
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

/* Returns 1 in room 0xA variant 4 when the local player is character 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 is_jim_in_underbelly_room_4(void) {
    if (gOptions.scenario == SCENARIO_UNDERBELLY && gOptions.room == 4 && gPlayers[gGamePlayerNo[0]].character == 2) {
        return 1;
    }
    return 0;
}

/* Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet.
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

/* Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet.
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

/* Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register
   value.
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

/* Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its
   palette at cbp, optionally preceded by a texture flush; the log2 sizes are worked out from w and h.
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

/* Returns the start of the loaded scenario data: the first of its ten entries.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *get_first_screen_pack(void) {
    return D_0076A6E0[0];
}

/* Tells whether the map is loaded and has seen the given room.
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

/* Copies the name of the current room (gOptionsRoom) from the map's room records (0x58 bytes each; the second form
   of the name when D_003137DD is set) into the buffer; an empty name when the map is not loaded.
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

/* Copies the local player's held buttons (or the first player's when the session is not mode 1 or 2) and the current
   controller state into the menu's input record.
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

/* Returns the 16-bit value at offset 6 of the current map view record when its check passes and gOpenMenuPage is 2,
   otherwise -1.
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

/* Calls start_object_stream with the D_00740AD0 entry of the actor's character, or with 0xBD when it has an NPC model
   (0xBC8) other than 0x5B.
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

/* Finds the first <xy> tag of the text that equals tag, copies the text after it to out and cuts the text there; out is
   empty when no tag matches.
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

/* Clears 0x174 bytes of an object, marks it as in use and sets its id to -1.
   Games: File 2 only.
   Versions: Japanese. */
void func_006BDE30(u8 *p) {
    memset(p, 0, 0x174);
    p[4] = 1;
    *(s16 *)(p + 6) = -1;
}

/* Whether an inventory entry's detail is shown (File 1's version of the same name, plus item 0x13, which never is,
   and 0x9B).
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

/* Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen.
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

/* Runs draw_menu_backdrop, then draws the 16 pixel border of the screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
// src: MH1 0x00194DF0
void draw_menu_backdrop_and_border(void) {
    draw_menu_backdrop();
    draw_menu_border();
}

/* Empty function.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void empty_context_callback(void) {
}

/* Marks the local player's item work: sets bit 0x80 of what it did with items this frame and the byte at 0x491340.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void mark_own_items_changed(DrawObjFull *o) {
    if (o == &gPlayers[gGamePlayerNo[0]]) {
        o->itemEvents |= 0x80;
        *(u8 *)0x491340 = 1;
    }
}

/* Clears a 0x200-byte work area.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void clear_position_records_f2(void) {
    memset(gPositionRecords, 0, 0x200);
}

/* Collects the positions of the room's flagged items that nobody owns.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 collect_item_positions(s32 room) {
    return collect_unowned_flagged_item_positions(room);
}
