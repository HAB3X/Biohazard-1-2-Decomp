// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > map_doors_draw.c */
/* GAME.BIN: draws the doors on the map screen, as small coloured bars on the edges of the rooms you have seen. A door
   is red once you have found it locked, blue once you have found it open, and yellow before you have tried it.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "capcom/render_state.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"
#include "map_floor_draw.h"
#include "map_doors_draw.h"
#include "world_state.h"

/* Draws the doors of the rooms you have seen on floor floor of the map screen. The floor's corner is at screen dot (x,
   y) and scale is its zoom; size is not used. Each door is a bar: a slanted one (two triangles, turned 1/8 or 1/16 of a
   turn either way) for door kinds 2, 3, 5 (File 1), 6 and 7, else a flat or upright box. Its colour comes from the
   room's two door words in gWorldState.rooms: the second word's bit says you have tried the door (set when you go
   through it), the first's that it is locked (the partners' route finding will not pass it). The map screen runs it
   every frame for the floor on screen, after the rooms. Colours are 0xAARRGGBB: 0xFFFF0000 red, 0xFF0000FF blue,
   0xFFFFFF00 yellow. Widths are in screen dots, at least 2 wide and 1 tall; across the screen they are squeezed to 0.8
   for the TV's shape; boxes off the 640 by 448 screen are not drawn.
   Name: worked out from what it does.

   How the games differ: File 1 skips parts with no room and draws kind 5 slanted; File 2 draws kind 5 as a tall thin
   box (3 by 22).

   match: the jumps (draw, flat, next) join the paths of a door where the game joins them.

   Games: Both games.
   Versions: Japanese. */
void Map_DrawDoors(s32 floor, s32 x, s32 y, f32 size, f32 scale) {
    s32 count;
    Rect2D rect;
    Vec3 a;
    Vec3 b;
    Vec3 c;
    Vec3 d;
    s32 px;
    s32 py;
    u8 drawn[128];
    FlatTri2D tri;
    s32 j;
    MapFloor *f;
    MapPart *part;
    s32 nparts;
    MapState *map = &gMapScreen;
    s32 k;
    MapRoom *room;
    u16 open;
    u16 known;
    s32 turn;
    u8 kind;
    MapDoor *door;
    s32 i;
    f32 w;
    f32 h;
    f32 unit;
    f32 l;
    f32 t;
    f32 angle;

    if (gImagePacketBase[0] != 0 && *(u8 *)VER(0x3065D5, 0x3137F5) == 1) {
        /* Only when the map's pictures are ready and the map setting byte is 1. Draw over everything (no depth). */
        flSetRenderState(RS_ZWRITE, 0);
        f = map->floors;
        f += floor;
        part = (MapPart *)MAP_FILE_AT(f->parts);
        nparts = f->nparts;
        /* No door drawn yet (0xFF in each of the 128 places). */
        for (i = 127; i >= 0; i--) {
            drawn[i] = 0xFF;
        }
        /* Each part of the floor: skip rooms you have not seen. */
        for (i = 0; i < nparts; part++, i++) {
#if !defined(VERSION_F2) && !defined(VERSION_F1_PAL)
            if (part->room == 0) {
                continue;
            }
#endif
            room = map->rooms + part->room;
            if (!test_room_seen(part->roomKey, room->id)) {
                continue;
            }
            /* match: gRoomState is reached through the block it sits in, as the original. */
            /* The room's door words: bit n is door n (first: locked, second: tried). */
            open = gWorldState.rooms[room->id][0];
            known = gWorldState.rooms[room->id][1];
            door = get_or_mark_marker_group(part->roomKey, &count);
            /* Each door of the room; one with no place (-1, -1) is skipped. */
            for (j = 0; j < count; door++, j++) {
                if (door->x == -1 && door->y == -1) {
                    goto next;
                }
                /* A door two rooms share is drawn once, except in the room you are in, which draws all of its own. */
                for (k = 0; k < 128; k++) {
                    if (drawn[k] == 0xFF) {
                        drawn[k] = door->id;
                        goto draw;
                    }
                    if (room->id != gOptions.room && drawn[k] == door->id) {
                        goto next;
                    }
                }
                goto next;
            draw:
                /* The door's kind (its top four bits) picks the shape. */
                kind = (door->kind & 0xF0) >> 4;
                switch (kind) {
                case 2:
                case 3:
#ifndef VERSION_F2
                case 5:
#endif
                case 6:
                case 7:
                    /* Tried: red when locked, blue when not; kind 7 then shows as a flat bar. Not tried: yellow (kind 7
                       not shown). */
                    if (known & 1) {
                        if (kind == 7) {
                            kind = 0;
                            goto flat;
                        }
                        if (open & 1) {
                            tri.color = 0xFFFF0000;
                        } else {
                            tri.color = 0xFF0000FF;
                        }
                    } else {
                        if (kind == 7) {
                            goto next;
                        }
                        tri.color = 0xFFFFFF00;
                    }
                    /* A slanted bar 8 by 3 units of the floor's size (unit), centred on the door. */
                    unit = f->size / 6.0f;
                    w = 8.0f * scale * unit;
                    h = 3.0f * scale * unit;
                    if (w < 2.0f) {
                        w = 2.0f;
                    }
                    if (h < 1.0f) {
                        h = 1.0f;
                    }
                    px = (s16)(0.8f * ((door->x + 1) * scale));
                    py = (s16)((door->y - 1) * scale);
                    l = -(w / 2.0f);
                    a.x = l;
                    t = -(h / 2.0f);
                    a.y = t;
                    a.z = 0.0f;
                    b.x = a.x + w;
                    b.y = t;
                    b.z = 0.0f;
                    c.x = l;
                    c.y = a.y + h;
                    c.z = 0.0f;
                    d.x = a.x + w;
                    d.y = a.y + h;
                    d.z = 0.0f;
                    /* How far to turn it: kind 2 1/8 of a turn (0x2000 of 0x10000), 3 the other way, 5 1/16, 6 1/16 the
                       other way. */
                    switch (kind) {
                    case 2:
                        turn = 0x2000;
                        break;
                    case 3:
                        turn = 0xE000;
                        break;
                    case 5:
                        turn = 0x1000;
                        break;
                    case 6:
                        turn = 0xF000;
                        break;
                    }
                    /* Turn the four corners (6.2831855 turns the 0x10000-to-a-turn angle into radians). */
                    angle = 6.2831855f * (u32)(u16)turn / 65536.0f;
                    flvecRotZ((f32 *)&a, angle);
                    flvecRotZ((f32 *)&b, angle);
                    flvecRotZ((f32 *)&c, angle);
                    flvecRotZ((f32 *)&d, angle);
                    /* Two triangles make the bar; each is drawn only when it is on screen. */
                    tri.x0 = (s16)(0.8f * x) + ((s16)a.x + px);
                    tri.y0 = (s16)y + ((s16)a.y + py);
                    tri.x1 = (s16)(0.8f * x) + ((s16)b.x + px);
                    tri.y1 = (s16)y + ((s16)b.y + py);
                    tri.x2 = (s16)(0.8f * x) + ((s16)c.x + px);
                    tri.y2 = (s16)y + ((s16)c.y + py);
                    if (tri.x1 >= 0 && tri.x0 < 640 && tri.y1 >= 0 && tri.y0 < 448) {
                        emit_flat_screen_triangle(&tri);
                        tri.x0 = (s16)(0.8f * x) + ((s16)b.x + px);
                        tri.y0 = (s16)y + ((s16)b.y + py);
                        tri.x1 = (s16)(0.8f * x) + ((s16)c.x + px);
                        tri.y1 = (s16)y + ((s16)c.y + py);
                        tri.x2 = (s16)(0.8f * x) + ((s16)d.x + px);
                        tri.y2 = (s16)y + ((s16)d.y + py);
                        if (tri.x1 >= 0 && tri.x0 < 640 && tri.y1 >= 0 && tri.y0 < 448) {
                            emit_flat_screen_triangle(&tri);
                        }
                    }
                    goto next;
#ifdef VERSION_F2
                case 5:
                    /* File 2's kind 5: a tall thin box, 3 by 22 units. */
                    unit = f->size / 6.0f;
                    px = (s16)((door->x + 1) * scale);
                    py = (s16)((door->y - 1) * scale);
                    w = 3.0f * scale * unit;
                    h = 22.0f * scale * unit;
                    break;
#endif
                default:
                    /* Kinds with the 0x10 bit (odd kinds): an upright box, 3 by 7 units. */
                    if (door->kind & 0x10) {
                        unit = f->size / 6.0f;
                        px = (s16)((door->x + 1) * scale);
                        py = (s16)((door->y - 1) * scale);
                        w = 3.0f * scale * unit;
                        h = 7.0f * scale * unit;
                    } else {
                    flat:
                        /* Otherwise a flat box, 8 by 3 units (kind 4: 16 wide), at the door's corner. */
                        if (kind == 4) {
                            unit = f->size / 6.0f;
                            w = 16.0f * scale * unit;
                        } else {
                            unit = f->size / 6.0f;
                            w = 8.0f * scale * unit;
                        }
                        h = 3.0f * scale * unit;
                        px = (s16)(door->x * scale);
                        py = (s16)(door->y * scale);
                    }
                    break;
                }
                /* At least 2 dots wide and 1 tall. */
                if (w < 2.0f) {
                    w = 2.0f;
                }
                if (h < 1.0f) {
                    h = 1.0f;
                }
                rect.x0 = px + (s16)x;
                rect.y0 = py + (s16)y;
                rect.x1 = rect.x0 + (s16)w;
                rect.y1 = rect.y0 + (s16)h;
                /* Draw the box when it is on screen, in the door's colour. */
                if (rect.x1 >= 0 && rect.x0 < 640 && rect.y1 >= 0 && rect.y0 < 448) {
                    if (known & 1) {
                        if (open & 1) {
                            rect.color = 0xFFFF0000;
                        } else {
                            rect.color = 0xFF0000FF;
                        }
                    } else {
                        rect.color = 0xFFFFFF00;
                    }
                    Sprite2D_DrawRectScreen(&rect);
                }
            next:
                /* The next door's bits. */
                open >>= 1;
                known >>= 1;
            }
        }
        /* Depth back on. */
        flSetRenderState(RS_ZWRITE, 1);
    }
}
