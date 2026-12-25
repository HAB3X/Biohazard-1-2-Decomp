// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > room items > render_or_enqueue_active_item.c */
/* Drawing the items lying in the room and the ones characters carry.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "scene.h"
#include "low_detail_zombie.h"

typedef struct Effect {
    s8 active;          /* 0x000 */
    s8 visible;
    u8 unk2[0xE - 2];
    s16 unkE;           /* 0x00E */
    u8 unk10[0x18 - 0x10];
    void (*draw)(struct Effect *e); /* 0x018 */
    struct Effect *next; /* 0x01C */
    u8 unk20[0x200 - 0x20];
    u8 unk200[0x3C];    /* 0x200 */
    u32 flags;          /* 0x23C */
    u8 owner;           /* 0x240 */
} Effect;

typedef struct {
    u8 unk0[0x28];
    u16 player;         /* 0x28: 1-4 */
    u8 unk2A[0x3C - 0x2A];
} EffectOwner;
extern s8 D_0048C02A[];
extern Effect *gLastItemObj;          /* effects in use */
extern EffectOwner gRoomItems[];
extern DrawObjFull gPlayers[8];   /* the players */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: an array, so it is not read
   through gp. */
extern u8 D_003AEF74[];
extern Vec3 D_006D5C00[];

s8 Zone_IsNearCamera(f32 *pos, s8 range);
u32 ItemActor_GetTypeFlags(void *o, u32 mask);   /* game/items/room_items/room_items.c (an ItemObj) */
s32 DrawCb_AddByCameraDistance();
void RoomItem_DrawLit(void *e);
void RoomItems_DrawAll(void);

#ifdef VERSION_F2
#define RoomItems_DrawAll f2_func_00564CA0
DrawObjFull *Npc_FindByModel(s32 n);   /* the characters after the four local players */
#endif

/* Draws every item model in the room, once a frame (the chain of item things from gLastItemObj; the types named
   Effect here are item things). Nothing is drawn while the byte D_0048C02A[0] is set (what sets it is not worked out
   yet).

   Pieces: make a white copy of the first scene light; then for each item that is in use and visible:
   - an item kind whose row has flag 0x04000000 is drawn later, in order of its distance from the camera, by
     RoomItem_DrawLit;
   - an item a character carries (flag 0x20000, "in a hand") is drawn in its holder's fade colour (drawing setting
     0x67, the colour a character fades to);
   - any other item is drawn as it is; when it is lit (flag 0x1000, set while it glints) the white light points along
     one of the directions in the table D_006D5C00, picked by the item's own number at byte 0xE.
   Then the scene's normal light is put back.

   How the games differ: File 1 draws a carried item when its holder is the player whose number is in the byte
   D_003AEF74[0] (not named yet) or is not near the camera, and always draws one held by a computer-run person; File 2
   draws it only while its holder (player or computer-run person) is in use and drawn.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RoomItems_DrawAll(void) {
    Light l;
    Effect *e;
#ifdef VERSION_F2
    s16 p;
#else
    u16 p;
#endif
    DrawObjFull *o;

    if (D_0048C02A[0] != 0) {
        return;
    }
    memcpy(&l, &gSceneLights.b[0], sizeof(Light));
    l.w[3] = 1.0f;
    l.w[2] = 1.0f;
    l.w[1] = 1.0f;
    l.w[11] = 1.0f;
    l.w[10] = 1.0f;
    l.w[9] = 1.0f;
    for (e = gLastItemObj; e != NULL; e = e->next) {
        if (e->active == 0 || e->visible == 0) {
            continue;
        }
        if (ItemActor_GetTypeFlags(e, 0x04000000) != 0) {
            DrawCb_AddByCameraDistance(RoomItem_DrawLit, e, e->unk200);
        } else if (e->flags & 0x20000) {
#ifdef VERSION_F2 /* File 2 draws them only while their owner is seen, whoever it is */
            p = (s16)gRoomItems[e->owner].player - 1;
            if ((s16)p >= 0) {
                if ((s16)p < 4) {
                    o = &gPlayers[(s16)p];
                } else {
                    o = Npc_FindByModel((s16)p - 4);
                }
                if (o != NULL && o->active != 0 && (u8)o->drawn != 0) {
                    flSetRenderState(0x67, o->fadeColor);
                    e->draw(e);
                    flSetRenderState(0x67, -1);
                }
            }
#else
            p = gRoomItems[e->owner].player - 1;
            if (p < 4) {
                o = &gPlayers[p];
                if (o->kind == D_003AEF74[0] || Zone_IsNearCamera(o->pos, 1) == 0) {
                    flSetRenderState(0x67, o->fadeColor);
                    e->draw(e);
                    flSetRenderState(0x67, -1);
                }
            } else {
                e->draw(e);
            }
#endif
        } else {
            if (e->flags & 0x1000) {
                memcpy(&l.w[13], &D_006D5C00[e->unkE], sizeof(Vec3));
                flSetRenderState(0x5A, (u32)&l);
            }
            e->draw(e);
            if (e->flags & 0x1000) {
                publish_base_lighting_block();
            }
        }
    }
    publish_base_lighting_block();
}
