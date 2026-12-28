// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_icon_uploads.c */
/* GAME.BIN: the item message window's icon drawing and the drawing of one floor of the map, with the small file-local
   helpers they share above them (the screen offset, the palette and colour settings, and a picture row's address). A
   packet here is a block of drawing orders for the graphics chip. The callers keep their arguments in the same
   registers across the helper calls only because the helpers are static and defined above (a match need).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "map_floor_draw.h"
#include "menus_inventory_map_and_files_decls.h"

void *append_item_icon_sprite();

/* flAdjustScreen: fl stands for Capcom's low-level library.
   Sets the screen offset (x, y in pixels) the next lists of picture drawing commands are drawn at. The map and the item
   message use it for each piece they place.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00186D10
static void flAdjustScreen(s32 x, s32 y) {
    gSysDispAdjX[0] = x;
    gSysDispAdjY[0] = y;
}

/* Sets which palette (colour set) the next map or icon packet uses: on the map, 0 a room not yet seen, 1 a room seen, 2
   the room the player is in.
   Name: worked out from what it does (first given by a fan's label list).
   Runs when an item icon or the map's floor picture is added to the frame (append_consecutive_item_icon_uploads,
   Map_DrawFloor).
   Games: Both games.
   Versions: Japanese. */
static void set_item_icon_palette(s32 v) {
    gMapScreen.palette = v;
}

/* Sets the colour word (red, green, blue, alpha) of the next map or icon packets: 0x80808080 is full strength,
   0x40808080 half see-through.
   Name: worked out from what it does (first given by a fan's label list).
   Runs when an item icon or the map's floor picture is added to the frame (append_consecutive_item_icon_uploads,
   Map_DrawFloor).
   Games: Both games.
   Versions: Japanese. */
static void set_item_icon_color(s32 v) {
    gMapScreen.rgba = v;
}

/* Answers where icon y of the picture starts (each row of the picture holds one icon).
   append_consecutive_item_icon_uploads uses it for each icon.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
static u8 *get_item_icon_row(MapState *tex, s32 y) {
    return tex->pixels + tex->stride * y;
}

/* Adds count item icons to the item message's drawing, one after another from left to right, starting at picture row
   first, with that palette and screen offset; flag 1 draws them solid, else half see-through. Nothing while the packet
   area is missing or the item message is not up. Runs every frame while the item message shows icons.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void append_consecutive_item_icon_uploads(s32 first, s32 palette, s32 count, s32 adjX, s32 adjY, s32 flag) {
    s32 i;
    MapState *m = &gMapScreen;
    u8 *cur;
    u8 *p;
    u8 *src;

    if (gImagePacketBase[0] != 0 && *(u8 *)VER(0x3065D5, 0x3137F5) == 1) {
        set_item_icon_palette(palette);
        flAdjustScreen(adjX, adjY);
        if (flag == 1) {
            set_item_icon_color(0x80808080);
        } else {
            set_item_icon_color(0x40808080);
        }
        /* One icon packet each, moving right by the icon's width. */
        for (i = 0; i < count; i++) {
            cur = m->cursor;
            src = get_item_icon_row(m, first);
            p = append_item_icon_sprite(m, cur, src, 0);
            first++;
            m->npackets++;
            m->spriteX += m->spriteW;
            m->cursor = p;
        }
    }
}

/* Whether the scenario's rooms are on the map: in File 2 unless scenario_silences_map_close says no; in File 1 only
   for scenarios 0 to 2, 0x1C, 0x23 and 0x29.
   Both games. */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
#define HAS_ROOM_MAPS (scenario_silences_map_close() == 0)
#else
#define HAS_ROOM_MAPS \
    (gOptions.scenario == 0x1C || gOptions.scenario == 0x29 || (u32)gOptions.scenario <= 2 || gOptions.scenario == 0x23)
#endif

/* Draws floor `floor` of the map at (x, y) on screen, its rooms' sizes times `scale` (`size` is not used): the rooms
   the player has seen, the room they are in lit, and the others when the level is shown. It also leaves in
   gMapDefinition the names of the floor and of the room in the middle of the screen, the edges of what was drawn, and
   which marks, position records and other players are in the rooms drawn. Runs every frame while the map screen is up;
   answers 0.
   The steps: clear what the map screen reads; count the room marks down; for each room part choose its palette (or
   skip it), place it, widen the edges, skip it when it is off screen, take the middle room's name, note the position
   records and players in it, and add its packet; then the area and floor names.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Map_DrawFloor(s32 floor, s32 x, s32 y, f32 size, f32 scale) {
    MapState *map = &gMapScreen;
    s32 nparts;
    MapPart *part;
    MapRoom *room;
    PositionRecord *rec;
    u8 *found;
    MapFloor *f;
    u8 *next;
    s8 *to;
    s32 top;
    s32 i;
    s32 k;
    s32 n;
    s32 shown;
    s32 drawn;
    s32 j;
    s32 left;
    s8 *in;
    s8 *out;
    s32 right;
    s32 bottom;

    /* Clear what the map screen reads: names, edges, records, players. */
    gMapDefinition->areaName[0] = 0;
    gMapDefinition->roomName[0] = 0;
    gMapDefinition->right = 0;
    gMapDefinition->left = 0;
    gMapDefinition->bottom = 0;
    gMapDefinition->top = 0;
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    gMapDefinition->room = -1;
#endif
    for (i = 0; i < 64; i++) {
        gMapDefinition->records[i] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        gMapDefinition->playerAt[i] = 0xFF;
    }
    /* No map picture, or the screen effects are off (the options' byte 0x45): nothing to draw. */
    if (map->pixels == NULL) {
        return 0;
    }
    if (gOptions.unk45 != 1) {
        return 0;
    }
    /* Each room mark counts down a frame; at 0 it is gone. Marks are found again below. */
    if (gMapDefinition != NULL) {
        for (k = 0; k < 4; k++) {
            if (gMapDefinition->markTime[k] != 0) {
                gMapDefinition->markTime[k]--;
                if (gMapDefinition->markTime[k] == 0) {
                    gMapDefinition->markRoom[k] = 0;
                }
            }
            gMapDefinition->markShown[k] = 0;
        }
    }
    /* This floor's room parts; is its level shown (all rooms, seen or not)? */
    f = map->floors;
    f += floor;
    shown = Map_IsLevelShown(f->level);
    part = (MapPart *)MAP_FILE_AT(f->parts);
    drawn = 0;
    nparts = f->nparts;
    set_item_icon_color(0x80808080);
    /* Each room part of the floor. */
    for (j = 0; j < nparts; part++, j++) {
        /* Its palette: not seen (only when the level is shown), the player's room, or seen; note the marks in it. */
        if (HAS_ROOM_MAPS) {
            room = map->rooms + part->room;
            if (room->id != 0) {
                if (VER(1, f->level != 0xFF) && !test_room_seen(part->roomKey, room->id)) {
                    if (!shown) {
                        continue;
                    }
                    set_item_icon_palette(0);
                } else if (gOptions.room == room->id) {
                    set_item_icon_palette(2);
                } else {
                    set_item_icon_palette(1);
                }
                if (gMapDefinition != NULL) {
                    for (i = 0; i < 4; i++) {
                        if (room->id == gMapDefinition->markRoom[i] && gMapDefinition->markTime[i] != 0) {
                            gMapDefinition->markShown[i] = 1;
                        }
                    }
                }
            } else {
                if (!shown || room->w == 0 || room->h == 0) {
                    continue;
                }
                set_item_icon_palette(0);
            }
        } else {
            set_item_icon_palette(0);
        }
        /* Its place on screen (File 2's level 0xFF floors sit at the floor's own place). */
        drawn++;
        room = map->rooms + part->room;
#ifdef VERSION_F2
        if (f->level == 0xFF) {
            left = f->x;
            top = f->y;
        } else
#endif
        {
            left = x + (s32)(part->x * scale);
            top = y + (s32)(part->y * scale);
        }
        flAdjustScreen(left, top);
        map->u = room->u + room->page % 4 * 256;
        map->v = (u32)room->v + (s32)((u32)room->page >> 2 << 8);
        map->uw = room->w;
        map->vh = room->h;
        map->spriteW = room->w * scale;
        map->spriteH = room->h * scale;
        /* Widen the edges of what was drawn, in map units. */
        if (drawn == 1) {
            gMapDefinition->left = part->x;
            gMapDefinition->top = part->y;
            gMapDefinition->right = part->x + room->w;
            gMapDefinition->bottom = part->y + room->h;
        } else {
            if (part->x < gMapDefinition->left) {
                gMapDefinition->left = part->x;
            }
            if (part->y < gMapDefinition->top) {
                gMapDefinition->top = part->y;
            }
            if (gMapDefinition->right < part->x + room->w) {
                gMapDefinition->right = part->x + room->w;
            }
            if (gMapDefinition->bottom < part->y + room->h) {
                gMapDefinition->bottom = part->y + room->h;
            }
        }
        /* Off the 640 by 448 screen: skip it. */
        right = left + map->spriteW;
        if (right < 0 || left >= 640) {
            continue;
        }
        bottom = top + map->spriteH;
        if (bottom < 0 || top >= 448) {
            continue;
        }
        /* The room under the middle of the screen: decode its name (each byte is stored flipped, every on/off place
           turned over), in Japanese or the other language. */
        if (room->id != 0 && left <= 320 && right >= 320 && top <= 224 && bottom >= 224) {
            s32 c;
            s32 len;
            s8 *src;
            s8 *dst;
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
            gMapDefinition->room = room->id;
#endif
            if (gOptions.language == 0) {
                src = room->nameJp;
                len = 0x20;
            } else {
                src = room->name;
                len = 0x30;
            }
            dst = gMapDefinition->roomName;
            for (c = 0; c < len; c++) {
                if (*src == 0) {
                    break;
                }
                *dst++ = *src++ ^ 0xFF;
            }
            *dst = 0;
            to = (s8 *)strchr((char *)gMapDefinition->roomName, '\n');
            if (to != NULL) {
                *to = ' ';
            }
        }
        /* The position records in this room, added after the ones found already. */
        rec = gPositionRecords;
        found = gMapDefinition->records;
        for (i = 0; i < 64; i++, found++) {
            if (*found == 0xFF) {
                break;
            }
        }
        for (i = 0; i < 64; i++, rec++) {
            if ((rec->flags & 0x80) && (u16)rec->a == room->id) {
                *found++ = i;
            }
        }
        /* Other players in this room: 1 or 2 by their state bits. */
        for (i = 0; i < 4; i++) {
            if (i != gGame.playerNo) {
                if ((gPlayers[i].status & VER(0x4A0, 0x70)) && room->id == gPlayers[i].room &&
                    gMapDefinition->playerAt[i] == 0xFF) {
                    gMapDefinition->playerAt[i] = 1;
                } else if ((gPlayers[i].status & VER(0x18, 8)) && room->id == gPlayers[i].room &&
                           gMapDefinition->playerAt[i] == 0xFF) {
                    gMapDefinition->playerAt[i] = 2;
                }
            }
        }
        /* Add the room's packet. */
        next = Map_AddRoomSprite(map, map->cursor);
        map->npackets++;
        map->cursor = next;
    }
    next = map->cursor;
    map->npackets++;
    map->cursor = next;
    /* Decode the area's and the floor's names. */
    set_item_icon_palette(0);
    in = f->area;
    out = gMapDefinition->areaName;
    n = strlen(in);
    for (i = 0; i < n; i++) {
        *out++ = *in++ ^ 0xFF;
    }
    *out = 0;
    in = f->name;
    out = gMapDefinition->floorName;
    n = strlen(in);
    for (i = 0; i < n; i++) {
        *out++ = *in++ ^ 0xFF;
    }
    *out = 0;
    return 0;
}
