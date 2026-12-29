// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > grid_areas_and_push_f2.c */
/* File 2's areas of a room's placed things: made again where one stands, and who may push it. */

#include "common.h"
#include "grid_areas_and_push_f2.h"
#include "room_objects.h"

/* Makes the areas of a placed thing again where it stands now: its own, its two sides' and the one on top.
   Runs when func_00688950 calls it. */
void Grid_RefreshAreas(RoomExtraSlot *s) {
    s32 c[4][2];
    s32 b[4][2];
    s32 y;
    s32 top;

    if (s == NULL || s->obj == NULL) {
        return;
    }
    y = s->obj->pos[1];
    top = y + s->height * 50 - 1;
    if (s->pushNeed > 0 && (s->sides & 0xF)) {
        Grid_GetFootprintCorners(s, c);
        if (s->area != NULL) {
            Zone_Free(s->area);
        }
        s->area = (s32)create_active_type81_proxy(s->obj, c, y, top);
    }
    if (s->mostStanding > 0) {
        Grid_GetSideAreaQuads(s, c, b);
        if (s->sideAreaA != NULL) {
            Zone_Free(s->sideAreaA);
        }
        if (s->sideAreaB != NULL) {
            Zone_Free(s->sideAreaB);
        }
        s->sideAreaA = (s32)create_active_type82_proxy(s->obj, c, y, top, 0);
        s->sideAreaB = (s32)create_active_type82_proxy(s->obj, b, y, top, 1);
        Grid_BuildFootprintQuad(s, c);
        if (s->topArea != NULL) {
            Zone_Free(s->topArea);
        }
        s->topArea = (s32)create_active_type83_proxy(s->obj, c, top, top + 50);
    }
}

/* Online: whether a player may push a placed thing from the side they face: only while no more players than its limit
   push from that side. Notes the player there.
   No caller found yet. */
s8 Grid_MayPushFromSide(u8 n, u16 yaw, u8 who) {
    RoomExtraSlot *o;
    s8 ok = 0;
    u8 side;
    s32 i;
    s32 count;
    s32 all;
    if (is_session_submode_1_or_2() == 0) {
        return 0;
    }
    o = &gRoomObjects[n & 0x1F];
    if (o->used == 0) {
        return 0;
    }
    if (o->flags & 0x30) {
        return 0;
    }
    if (o->standing != 0) {
        return 0;
    }
    side = (1 << (((yaw + 0x2000) / 0x4000) & 3)) & o->sides;
    if (side != 0) {
        if ((o->helperSide == 0) || (o->helperSide == side)) {
            all = o->helpers | (1 << who);
            for (count = 0, i = 0; i < ((u32)gCharacterCount); i++) {
                if (all & (1 << i)) {
                    count++;
                }
            }

            if (count <= o->mostPushers) {
                ok = 1;
            }
        }
        if (ok == 1) {
            o->helperSide = side;
            o->helpers |= (u8)(1 << who);
        }
    }
    return ok;
}
