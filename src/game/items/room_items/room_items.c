// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > room items > room_items.c */
/* The items of a scenario: setting up the item slots as it starts (the placement files item%03d%02d.tbl, one per
   difficulty, and the item file item%03d.dat with the item rows and spots), giving the computer-played characters
   their items, making the 3D objects and pick-up areas of items lying in the room, the story script's commands on an
   item at a numbered place (show it, take it, make it glint), and each item object's update once a frame.

   Words: an item slot is one entry of gRoomItems (256, 60 bytes each), the item in play; its object (ItemObj) is the
   3D model drawn in the room; its pick-up area is the zone (a box on the floor) that lets a character pick it up. A
   place is the item's number in the placement file (numbered from 1), which the story scripts use. Slot flag 1:
   placed in the room (in play); 0x800: it glints; 0x400: the glint is stopped; 0x200000: no pick-up area yet (its
   model can be shown, but it cannot be taken until a script clears the flag); 0x20000: shown in a hand; 0x20000000:
   gone. "NULL" is the empty answer: no slot, no object. Item numbers from 10000 up are the scenarios' own items; the
   game's item list gives them no name.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "model.h"
#include "gamedecl.h"
#include "vu0.h"
#include "collection_f2.h"
#include "actor_step.h"
#include "game_setup.h"
#include "engine_maths_decls.h"
#include "game_items_decls.h"
#include "player_movement.h"
#include "game_items_room_items_decls.h"

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
#define D_00341EB0 Actor_DrawByKind
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk716100;

/* Item spots: {3, n, n * 0x24 byte spots}, matched to the placed items by place. */
typedef struct {
    u16 unk0;
    u16 place;          /* 0x02 */
    f32 pos[3];         /* 0x04 */
    u16 unk10;
    u16 unk12;
    u8 unk14;
    u8 unk15;
    u16 unk16;
    f32 unk18[3];       /* 0x18 */
} ItemSpot;

/* What the NPCs carry (D_006EF550 per NPC model: {item, count}). */
typedef struct {
    u16 item;
    u16 count;
} NpcItem;

typedef struct {
    f32 v[3];
} ItemVec3;

typedef struct {
    u16 v;
    u8 unk2[2];
} Unk6EF3A0;

/* Per item shape (D_006EF080, 0x28 bytes): its footprint's corners (x, z) and its top and
   bottom. */
typedef struct {
    s32 corner[4][2];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
} ItemShape;

/* An item spot zone's who-may-take test (0x44: 0 anyone, 1 the player numbered 0x46, 2 the
   character 0x46; 0x48 says whether that must or mustn't be so). */
typedef struct {
    u8 unk0[0x44];
    u16 test;           /* 0x44 */
    u16 val;            /* 0x46 */
    u16 want;           /* 0x48 */
} ZoneWho;

extern u8 gItemCombos[0x300];
extern u8 D_007175A0[0x200];
extern u8 D_00716770[0x204];
extern u8 D_0048BDE2[0x20];
extern Unk716100 gItemTypeProps[0x81];
extern NpcItem D_006EF550[];

extern void *D_006D5C30[];
#ifdef VERSION_F2
/* File 2 keeps the item kind of each type in this table (the first byte of an 0x18-byte row) */
extern u8 D_0075D114[][0x18];
#endif
extern Unk6EF3A0 D_006EF3A0[][7];
extern ItemShape D_006EF080[];

s32 Item_LoadPlacesOnline(u16 room);
s32 Item_LoadTypes(s32 *p);
s32 Item_LoadSpots(s32 *p);
s32 copy_counted_resource_property_rows(s32 *p);
s32 Char_GetItemRoom(DrawObjFull *obj);
void Char_AddItem(DrawObjFull *obj, u8 slot);
#ifdef VERSION_F2
s16 RoomModel_LoadBlockSet(ItemObj *o, s16 id);
#endif
void Item_SpawnPickUpEffect(ItemObj *o, s32 a);
#ifdef VERSION_F2
void func_005B1910(ItemObj *o, s32 a);
#endif
void *ItemSlot_MakeActor(ItemSlot *e);
ItemInfo *ItemSlot_GetInfo(u8 i);
void ItemSlot_MakeArea(ItemSlot *e);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
s32 Zone_Free();
s32 create_active_type80_proxy(s32 index, s32 (*corners)[2], s32 top, s32 bottom);

void ItemSlot_GetCorners(ItemSlot *e, s8 shape, s32 (*out)[2]);

void ItemSlot_RemoveActor(u8 i);
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);
ItemSlot *ItemSlot_FindOwned(s16 id, u16 *who);
DrawObjFull *Npc_FindByModel(s32 i);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
#ifdef VERSION_F2
void *Item_StartDelayedUpdate(u16 id, s32 a, s32 b);
#else
void *Item_StartDelayedUpdate(u16 id, s32 a);
#endif


f32 Angle_Sin16(s16 a);
void ItemActor_UpdateGlint(ItemObj *o);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);

/* Empties every item table as a scenario starts (Scenario_ReloadItemSlots): the item slots, the item rows and
   combinations, the table that turns an item number into its kind (gItemTypeById; 0xFF: none), the 129 item screen
   display rows (model size 50, half size, and no turns) and the 32 bytes of picked-up marks (D_0048BDE2).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void ItemSlot_ClearAll(void) {
    s32 i;

    memset(gRoomItems, 0, sizeof(gRoomItems));
    gItemSlotsUsed = 0;
    D_0023BF6C = 0;
    memset(gItemCombos, 0, sizeof(gItemCombos));
    memset(D_007175A0, 0, sizeof(D_007175A0));
    memset(gItemInfo, 0, 0xC18);
    memset(D_00716770, 0, sizeof(D_00716770));
    memset(gItemTypeById, 0xFF, sizeof(gItemTypeById));
    for (i = 0; i < 129; i++) {
        gItemTypeProps[i].unk0 = 0x32;
        gItemTypeProps[i].unk4 = 0;
        gItemTypeProps[i].unk2 = 0;
        gItemTypeProps[i].unk6 = 0;
    }
    memset(D_0048BDE2, 0, sizeof(D_0048BDE2));
}

/* Takes a free item slot (slot 0 is never used) and sets it up for item id at place, in room a (the room it lies in;
   0 for an item someone carries).
   Used by every function that brings a new item into play.
   Out: the slot, or nothing (NULL) when all 255 are in use.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id) {
    s32 i;
    ItemSlot *found = NULL;
    ItemSlot *e;

    if (gItemSlotsUsed >= 0xFF) {
        return NULL;
    }
    for (i = 1; i < 256; i++) {
        e = &gRoomItems[i];
        if (e->active == 0) {
            memset(e, 0, sizeof(ItemSlot));
            e->active = 1;
            e->room = a;
            e->place = place;
            e->index = i;
            e->itemId = id;
            e->inRoom = 1;
            found = e;
            e->type = Item_TypeOfId(e->itemId);
            gItemSlotsUsed++;
            break;
        }
    }
    return found;
}

/* Puts the scenario's items in their places for an online game, by chance.

   What the player sees: online, the same spot can hold a different item each time the scenario is played.
   When the game runs it: as the scenario loads (Scenario_ReloadItemSlots), online.
   In: room, the scenario's number. Out: 1 when placed, 0 when the file is missing or not a placement file.

   Pieces: pick one of four lists for this difficulty (difficulty x 4 + a random 0-3) and roll one number 0-99 for the
   whole scenario; read the list file; each spot holds three choices, each an item number, a count and a chance in
   percent: the roll picks the choice whose share of the 100 it falls in (item number 0xFFFF: the spot stays empty).
   The timed item 0x3717 (a Decisions, Decisions item of its own) gets a count of 600 frames at the game's 30 a
   second (20 seconds; 1200 in the 60-a-second branch).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_LoadPlacesOnline(u16 room) {
    s32 table;
    s32 left;
    s32 i;
    s32 n;
    u8 *pick;
    u8 *spot;
    s32 *buf;
    s32 k;
    s32 r;
    ItemSlot *e;
    char name[64];
    s32 size;

    table = gGame.difficulty * 4 + (random_number(2) & 3);
    r = random_number(0) % 100;
    buf = (s32 *)gOptions.workMemory;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00709810, D_00709830, room, table);
        size = flFileLength(name);
        if (size == 0) {
            return 0;
        }
        if (flFileRead(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, table);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 0xC) {
        pick = spot;
        left = r;
        for (k = 0; k < 3; k++, pick += 4) {
            left -= pick[3];
            if (left < 0) {
                if (*(u16 *)pick != 0xFFFF) {
                    e = ItemSlot_New(0, i + 1, 0);
                    if (e != NULL) {
                        e->itemId = *(u16 *)pick;
                        e->count = (s8)pick[2];
                        e->flags = 0x800;
                        if (e->itemId == 0x3717) {
                            e->count = gOptions.halfRate != 0 ? 600 : 1200;
                        }
                    }
                }
                break;
            }
        }
    }
    return 1;
}

/* Puts the scenario's items in their places for an offline game, from the fixed list for this difficulty (file number
   difficulty + 16, 0x10). Each spot names an item and its count (item number 0xFFFF: empty); the timed item 0x3717 (a
   Decisions, Decisions item of its own) gets a count of 20 seconds (600 frames at 30 a second; 1200 in the
   60-a-second branch). It stops when the item slots run out.
   Runs as the scenario loads (Scenario_ReloadItemSlots), offline.
   Out: 1 when placed, 0 when the file is missing or not a placement file.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_LoadPlacesOffline(u16 room) {
    char name[64];
    ItemSlot *e;
    s32 lang = gGame.difficulty + 0x10;
    s32 i;
    s32 n;
    u8 *spot;
    s32 *buf = (s32 *)gOptions.workMemory;
    s32 size;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00709810, D_00709830, room, lang);
        size = flFileLength(name);
        if (size == 0) {
            return 0;
        }
        if (flFileRead(name, buf, size) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_00709850, room, lang);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 4) {
        if (*(u16 *)spot != 0xFFFF) {
            e = ItemSlot_New(0, i + 1, 0);
            if (e == NULL) {
                break;
            }
            e->itemId = *(u16 *)spot;
            e->count = (s8)spot[2];
            e->flags = 0x800;
            if (e->itemId == 0x3717) {
                e->count = gOptions.halfRate != 0 ? 600 : 1200;
            }
        }
    }
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/items/room_items/room_items_reload_room_f2.c. */
/* Reads the scenario's item file into the work area (from the game's packed archive files on the disc, the AFS files,
   or as a loose file in development) and hands its three tables to their loaders: the item rows, the item spots and
   the item screen display rows. The file's start gives, for each table, where it begins in the file and how long it
   is; a table with either number 0 is skipped.
   Runs as the scenario loads, from Scenario_ReloadItemSlots.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Item_LoadRoomFile(u16 room) {
    char name[64];
    u8 *buf = (u8 *)gOptions.workMemory;
    s32 *f;
    s32 size;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00709870, D_00709830, room);
        if ((size = flFileLength(name)) == 0) {
            return;
        }
        if (flFileRead(name, buf, size) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00709880, room);
        if (read_room_file(name, buf) == 0) {
            return;
        }
    }
    f = (s32 *)gOptions.unk60;
    if (f[0] != 0 && f[1] != 0) {
        Item_LoadTypes((s32 *)((u8 *)f + f[0]));
    }
    if (f[2] != 0 && f[3] != 0) {
        Item_LoadSpots((s32 *)(gOptions.unk60 + f[2]));
    }
    if (f[4] != 0 && f[5] != 0) {
        copy_counted_resource_property_rows((s32 *)(gOptions.unk60 + f[4]));
    }
}

/* Loads the item file's item rows. The table starts with four numbers: 3 (this kind of table), n (how many item rows),
   m (how many combination numbers) and k (how many glint distances). Then come four places in the file where each
   part starts: the n item rows (24 bytes each, into gItemInfo), one height per row (how far above its spot an item
   sits, D_00716770), the k glint distances (D_007175A0) and the m combination numbers (two bytes each, into
   gItemCombos). Last it fills the table that turns an item number into its kind (an item number of 10000 or more
   counts as 500 plus its last two digits; numbers 0-599 only).
   Runs as the scenario loads (Item_LoadRoomFile).
   Out: 1 when loaded, 0 when it is not an item-row table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Item_LoadTypes(s32 *p) {
    s32 t = p[0];
    s32 n = p[1];
    s32 m = p[2];
    s32 k = p[3];
    s16 id;
    s32 i;
    s32 off;
    s32 *buf = p;

    p += 4;
    if (t != 3 || n == 0) {
        return 0;
    }
    D_0023BF6C = n;
    if ((off = *p++) != 0 && n > 0) {
        memcpy(gItemInfo, (u8 *)buf + off, n * 0x18);
    }
    if ((off = *p++) != 0 && n > 0) {
        memcpy(D_00716770, (u8 *)buf + off, n * 4);
    }
    if ((off = *p++) != 0 && k > 0) {
        memcpy(D_007175A0, (u8 *)buf + off, k * 4);
    }
    if ((off = *p++) != 0 && m > 0) {
        memcpy(gItemCombos, (u8 *)buf + off, m * 2);
    }
    for (i = 0; i < n; i++) {
        if (gItemInfo[i].id >= 10000) {
            id = gItemInfo[i].id % 100 + 500;
        } else {
            id = gItemInfo[i].id;
        }
        if (id >= 0 && id < 600) {
            gItemTypeById[id] = i;
        }
    }
    return 1;
}

/* Loads the item file's spots. The table starts with 3 (this kind of table) and n, how many spots; then n spots of 36
   bytes each. Each spot gives the item at its place its room, position, turn, pick-up shape (its look number) and how
   it lies on the floor, and marks it placed (slot flag 1).
   Runs as the scenario loads (Item_LoadRoomFile).
   Out: 1 when loaded, 0 when it is not a spot table.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Item_LoadSpots(s32 *p) {
    s32 i;
    s32 n = p[1];
    ItemSpot *s = (ItemSpot *)(p + 2);
    ItemSlot *e;
    s32 k;

    if (p[0] != 3 || n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++, s++) {
        for (k = 0, e = gRoomItems; k < 256; k++, e++) {
            if (e->active != 0 && e->place == s->place) {
                e->room = s->unk0;
                *(Vec3 *)e->pos = *(Vec3 *)s->pos;
                e->unk14 = s->unk10;
                e->unk16 = s->unk12;
                e->unk2C = s->unk14;
                e->unk2D = s->unk15;
                e->unk2E = s->unk16;
                *(Vec3 *)e->unk30 = *(Vec3 *)s->unk18;
                e->flags |= 1;
                e->type = Item_TypeOfId(e->itemId);
                break;
            }
        }
    }
    return 1;
}

/* Loads the item file's item screen display rows into the item screen's display table (gItemTypeProps): the table
   starts with how many rows there are, then that many rows of 8 bytes (model size, two turns and a height). Runs as
   the scenario loads (Item_LoadRoomFile).
   Out: 1 when loaded, 0 when the count is 0.
   Name: worked out from what it does (first given by a fan's label list).

   Games: Both games.
   Versions: Japanese. */
s32 copy_counted_resource_property_rows(s32 *p) {
    s32 n = p[0];

    if (n <= 0) {
        return 0;
    }
    memcpy(gItemTypeProps, p + 1, n * 8);
    return 1;
}

/* Gives each computer-played person (person numbers 1 to 152, 0x98) the one item it starts with, from the program's
   table of starting items (D_006EF550: one entry per person number, an item and a count; item 0xFFFF: none), when it
   has room. The whole hand-out stops when the item slots run out. Runs as the scenario loads
   (Scenario_ReloadItemSlots).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Item_GiveNpcItems(void) {
    u16 item;
    ItemSlot *e;
    s32 i;
    u16 k;
    NpcItem *ni;
    u16 count;
    DrawObjFull *obj;

    for (i = 0, obj = gPlayers; i < (s32)gCharacterCount; i++, obj++) {
        if (obj->npcModel == 0 || obj->npcModel >= 0x99) {
            continue;
        }
        k = obj->npcModel - 1;
        if (Char_GetItemRoom(obj) == 0) {
            continue;
        }
        ni = &D_006EF550[k];
        item = ni->item;
        count = ni->count;
        if (item == 0xFFFF || count == 0) {
            continue;
        }
        e = ItemSlot_New(0, 0, item);
        if (e == NULL) {
            return;
        }
        e->flags = 1;
        e->inRoom = 0;
        e->count = count;
        e->owner = i + 1;
        Char_AddItem(obj, e->index);
    }
}

/* Makes the 3D object for item id: its model, and the function that moves it each frame (picked by the item row's
   kind from the table D_006D5C30), at the room's centre until placed. a is passed on to the starter of the effect some
   items carry where they lie (File 1: Item_SpawnPickUpEffect, where 0 starts item 0x3200's effect at once; File 2:
   func_005B1910).
   Used whenever an item must be seen: lying in the room, in a hand, moving along a path.
   Out: the object, or nothing (NULL) when none is free.

   How the games differ: File 2 reads the item's kind from its own table (D_0075D114) and loads the model's parts
   (RoomModel_LoadBlockSet); File 1 finds the model in the room's model list and copies the places of its movable
   parts.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemObj *ItemActor_New(s32 id, s32 a) {
    u8 kind = 0;
    ItemObj *o;
    u8 type;
    s32 i;
    s16 sid;

    if ((o = ItemActor_Alloc(1)) == NULL) {
        return NULL;
    }
    sid = id;
    type = Item_TypeOfId(sid);
    if (type != 0xFF) {
#ifdef VERSION_F2
        kind = D_0075D114[type][0];
#else
        kind = gItemInfo[type].unk14;
#endif
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = D_00341EB0;
    o->unk238 = 0xFF;
    o->update = D_006D5C30[kind];
#ifdef VERSION_F2
    o->unk218 = 0.0f;
    if (RoomModel_LoadBlockSet(o, sid) >= 0) {
        o->modelLoaded = 1;
    } else {
        o->modelLoaded = 0;
    }
#else
    o->model = RoomModel_FindRoot(sid);
    if (o->model >= 0) {
        o->modelLoaded = 1;
        for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
            o->partOn[i] = 1;
            o->parts[i] = D_0039A3D0.world[o->model][i];
        }
    } else {
        o->modelLoaded = 0;
    }
#endif
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
#ifdef VERSION_F2
    func_005B1910(o, a);
#else
    Item_SpawnPickUpEffect(o, a);
#endif
    return o;
}

/* Makes the item objects again after a room loads (Room_FinishLoading). First the store of item objects is emptied
   (ItemActor_ResetPool); then a carried item (slot flag 0x20000, "in a hand") gets a new object for its holder's hand,
   and a placed item lying in this room with no holder gets its object and pick-up area.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemActor_RemakeRoom(void) {
    s32 i;
    ItemSlot *e;
    u8 *o;

    ItemActor_ResetPool();
    for (i = 0, e = gRoomItems; i < 256; i++, e++) {
        if (e->active == 0) {
            continue;
        }
        e->obj = NULL;
        if (e->flags & 0x20000) {
            e->obj = ItemActor_New(e->itemId, 0);
            if ((o = e->obj) != NULL) {
                *(s32 *)(o + 0x23C) = e->flags;
                ((u8 *)e->obj)[0x240] = (u8)e->index;
            }
        }
        e->proxy = 0;
        if ((e->flags & 1) && (u16)e->owner == 0 && gOptions.room == (u8)e->room) {
            ItemSlot_MakeActor(e);
        }
    }
}

#ifdef VERSION_F2
typedef struct {
    u16 v;
    u8 unk2[2];
} PoseEntry;
extern PoseEntry D_00730390[][4];
#endif
/* Makes the 3D object of the item lying in slot e (again), and its pick-up area.

   What the player sees: the item appears on the floor or on a shelf; a glinting item (slot flag 0x800) first glints
   after 60 to 91 frames (2 to 3 seconds at 30 a second).
   When the game runs it: when a room loads, when a script shows an item, when an item is swapped onto the floor, and
   when a waiting item appears.
   Out: the object, or nothing (NULL) when none is free.

   Pieces: its place and turn from the slot. The items players put down are only set on the floor (File 1: the
   Leech Man's item 0x3200; File 2: the Desperate Times item 0x2CF7, the item 0x2B01 that enemies eat, and the placed
   time bomb 0xA1). Any other unheld item: a dropped one (not from the placement file) takes how it lies from the
   pose table (by where it lies and its kind) when there is an entry (lying at an angle, its glint point some way off,
   from the glint distances D_007175A0); else it is raised by its row's height (D_00716770). A dropped item always
   gets its pick-up area (flag 0x200000 is cleared). Then the pick-up area, the first glint wait and the floor under
   it.

   How the games differ: File 2's pose table is D_00730390, File 1's D_006EF3A0.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void *ItemSlot_MakeActor(ItemSlot *e) {
    s8 posed = 0;
    ItemObj *o;
    s8 col;
    s8 k;
    u16 v;

    /* Replace any old object, and set the new one at the slot's place and turn. */
    if (e->obj != NULL) {
        ItemActor_Free(e->obj);
        e->obj = NULL;
    }
    o = ItemActor_New(e->itemId, 0);
    if (o == NULL) {
        return NULL;
    }
    *(ItemVec3 *)o->pos = *(ItemVec3 *)e->pos;
    o->rot[2] = e->unk14;
    o->rot[1] = e->unk16;
    o->flags = e->flags;
    o->index = e->index;
    e->obj = o;
    if (
#ifdef VERSION_F2
        e->itemId == 0x2CF7 || e->itemId == 0x2B01 || e->itemId == 0xA1
#else
        e->itemId == 0x3200
#endif
    ) {
        Coll_GetFloorSubKind(o->pos, o->unk241, 0xFF);
    } else if ((u16)e->owner == 0) {
        /* An unheld item: each frame its turn and size set its shape (flag 0x80000); a dropped one may lie posed. */
        o->flags |= 0x80000;
        col = ItemSlot_GetInfo(e->index)->unkC;
        k = ItemSlot_GetInfo(e->index)->unkD;
        if (e->inRoom == 0) {
#ifdef VERSION_F2
            v = D_00730390[(s8)e->unk2D][col].v;
#else
            v = D_006EF3A0[(s8)e->unk2D][col].v;
#endif
            if (v != 0) {
                o->rot[2] = v;
                posed = 1;
                o->unk218 = ((f32 *)D_007175A0)[k];
            }
        }
        if (posed == 0) {
            o->pos[1] += ((f32 *)D_00716770)[e->type];
            o->unk218 = 0.0f;
        }
        if (e->inRoom == 0) {
            e->flags &= ~0x200000;
            o->flags &= ~0x200000;
        }
        if (!(e->flags & 0x200000)) {
            ItemSlot_MakeArea(e);
        }
        /* The first glint comes after 60 + 0-31 frames. */
        if (o->flags & 0x800) {
            o->unkE = (s16)(random_number(1) & 0x1F) + 0x3C;
            o->unk12 = 0;
        }
        Coll_GetFloorSubKind(o->pos, o->unk241, 0xFF);
    }
    return o;
}

/* The four floor corners of item e's pick-up box in the room (x, z, in game units): its shape's corners (from the
   program's table of pick-up shapes, D_006EF080) turned by the item's heading and moved to its place.
   Used by ItemSlot_MakeArea.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_GetCorners(ItemSlot *e, s8 shape, s32 (*out)[2]) {
    f32 m[16];
    f32 v[3];
    s32 i;

    for (i = 0; i < 4; i++) {
        Mtx_SetAngles(0, e->unk16, 0, (Mat44 *)m);
        v[0] = D_006EF080[shape].corner[i][0];
        v[1] = 0.0f;
        v[2] = D_006EF080[shape].corner[i][1];
        flvecApplyMat33_2(v, m);
        out[i][0] = e->pos[0] + v[0];
        out[i][1] = e->pos[2] + v[2];
    }
}

/* Makes item e's pick-up area again (the zone a character must stand in to pick it up): its shape's box from the floor
   corners and its top and bottom heights, replacing any old one.
   Runs when the item's object is made, and when a script places it again.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_MakeArea(ItemSlot *e) {
    s32 c[4][2];
    s32 top;
    s32 bottom;
    s32 y;

    if (e == NULL) {
        return;
    }
    ItemSlot_GetCorners(e, e->unk2C, c);
    y = e->pos[1];
    top = y + D_006EF080[(s8)e->unk2C].top;
    bottom = y + D_006EF080[(s8)e->unk2C].bottom;
    if (e->proxy != 0) {
        Zone_Free(e->proxy);
    }
    e->proxy = create_active_type80_proxy(e->index, c, top, bottom);
}

/* The slot of the item at place (places are numbered from 1), in use or not; nothing (NULL) when none.
   Used by the story script's item commands below.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static ItemSlot *find_logical_resource(s16 place) {
    ItemSlot *e;
    s32 i;

    if (place <= 0) {
        return NULL;
    }
    for (i = 0, e = gRoomItems; i < 256; i++, e++) {
        if (e->place == place) {
            return e;
        }
    }
    return NULL;
}

/* A note on the place commands below: each gives back the slot only when the slot is not in use; otherwise it ends
   without giving anything back, as the original does (no caller uses the answer). */

/* Story script command: the item at place is placed again (flag 1, no longer hidden), and gets its object and pick-up
   area when it lies in this room unheld and has none.
   Runs from the scripts' "restore item" command (Scr_RestoreItem).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemPlace_Restore(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (e->obj == NULL || e->proxy == 0) {
                if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                    ItemSlot_MakeActor(e);
                    return;
                }
            }
        }
    }
}

/* Story script command: the item at place is taken away: no longer placed or hidden, and its object and pick-up area
   go. Runs from the scripts' "take item" command, and when a computer partner picks it up.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemPlace_Take(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags &= ~0x200001;
            if (e->obj != NULL || e->proxy != 0) {
                ItemSlot_RemoveActor(e->index);
            }
        }
    }
}

/* Makes a new item that a character is holding (not one lying in a room).

   What the player sees: nothing by itself; the item is now in that character's pockets.
   When the game runs it: when a character is given an item.
   In: who, the character's number; id, which item it is (handgun, herb and so on); count, how many of it (rounds in a
   gun, for example).
   Out: the new item's record in the table of items in play, or NULL (nothing) when the table is full.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count) {
    ItemSlot *e = ItemSlot_New(0, 0, id); /* take a free record in the table for this kind of item */

    /* The table is full: no item. */
    if (e == NULL) {
        return NULL;
    }
    e->flags = 1; /* flag 1 only (what flag 1 is for is not known yet) */
    e->inRoom = 0; /* it does not lie in a room */
    e->count = count;
    e->owner = who + 1; /* owners are numbered from 1, so that 0 can stand for "nobody" */
    return e;
}

/* Story script command: the item at place appears: it is placed (slot flag 1) and gets its model when it lies in this
   room unheld, but it also gets flag 0x200000, so it has no pick-up area yet: the player sees it but cannot take it
   until a later "restore" or "place again" command clears the flag. Runs from the scripts' "show item" command
   (Scr_ShowItem).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemPlace_Show(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 0x200001;
            if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                ItemSlot_MakeActor(e);
            }
        }
    }
}

/* Story script command: the item at place is placed again (flag 1, no longer hidden) and, lying in this room unheld,
   gets its pick-up area. Runs from the scripts' "place item again" command.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemSlot_PlaceAgain(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 1;
            e->flags &= ~0x200000;
            if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                ItemSlot_MakeArea(e);
            }
        }
    }
}

/* Story script test: whether the item at place has been taken (it is in play but no longer lies in a room, or its slot
   was freed as gone). Out: 1 taken, 0 not. Runs from the scripts' "if item taken" command.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 ItemPlace_IsTaken(s16 place) {
    ItemSlot *e = find_logical_resource(place);

    if (e == NULL) {
        return 0;
    }
    if (e->active != 0 && e->inRoom == 0) {
        return 1;
    }
    if (e->active == 0 && (e->flags & 0x20000000)) {
        return 1;
    }
    return 0;
}

/* Frees item slot i when it is used up or taken out of the game: no longer in use or placed, marked gone (flag
   0x20000000) for ItemPlace_IsTaken.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemSlot_Free(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        e->active = 0;
        e->flags &= ~1;
        e->flags |= 0x20000000;
        gItemSlotsUsed--;
    }
}

/* Story script command: item id is taken away from whoever carries it (players 0-3, then computer-played characters):
   its object goes, the holder lets go of it and the slot is freed. Runs from the scripts' item commands.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Item_TakeFromHolder(s16 id) {
    u16 who;
    ItemSlot *e = ItemSlot_FindOwned(id, &who);
    DrawObjFull *o;

    if (e != NULL) {
        if (e->obj != NULL) {
            ItemSlot_RemoveActor(e->index);
        }
        if (who < 4) {
            o = &gPlayers[who];
        } else {
            o = Npc_FindByModel(who - 4);
        }
        Char_LetGoOfItem(o, e->index);
        Char_TidyItems(o);
        ItemSlot_Free(e->index);
    }
}

/* Story script command: turns the glint of the item at place on (on 1) or off (on 0), on the slot and on its object
   (flag 0x800). Runs from the scripts' "item glint" command.
   Out: the slot, NULL when no item has that place.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemPlace_SetGlint(s16 place, s32 on) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            if (on != 0) {
                e->flags |= 0x800;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) |= 0x800;
                }
            } else {
                e->flags &= ~0x800;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) &= ~0x800;
                }
            }
        }
    }
    return e;
}

/* Story script command: stops (on 1) or allows (on 0) the glint of the item at place, on the slot and on its object
   (flag 0x400). Out: the slot, NULL when no item has that place.
   Runs from the scripts' "stop item glint" command (File 1's script_op_resource_signed_byte_adapter, File 2's
   Script_SetItemNoGlint).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemPlace_SetNoGlint(s16 place, s32 on) {
    ItemSlot *e = find_logical_resource(place);

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            if (on != 0) {
                e->flags |= 0x400;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) |= 0x400;
                }
            } else {
                e->flags &= ~0x400;
                if (e->obj != NULL) {
                    *(s32 *)((u8 *)e->obj + 0x23C) &= ~0x400;
                }
            }
        }
    }
    return e;
}

/* Story script command: the item at place is put back in the room and appears after a wait of a sixtieths of a second
   (an object started by Item_StartDelayedUpdate, which halves the number into frames in normal play), when it lies in
   this room unheld and has no object. Runs from Script_PutBackItem.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
ItemSlot *ItemPlace_PutBack(s16 place, s32 a) {
    ItemSlot *e = find_logical_resource(place);
    u8 *o;

    if (e != NULL) {
        if (e->active == 0) {
            return e;
        }
        if (e->inRoom != 0) {
            e->flags |= 1;
            if (e->obj == NULL) {
                if (gOptions.room == (u8)e->room && (u16)e->owner == 0) {
                    e->flags &= ~0x200000;
                    #ifdef VERSION_F2
                    o = Item_StartDelayedUpdate(e->itemId, a, 0);
#else
                    o = Item_StartDelayedUpdate(e->itemId, a);
#endif
                    if (o != NULL) {
                        o[0x240] = e->index;
                        e->obj = o;
                        return;
                    }
                }
            }
        }
    }
}

/* Which of the flags asked about (mask) item object o's kind has in its row of facts (gItemInfo); 0 when o or its row
   is missing.
   When it runs: once a frame for each item drawn (RoomItems_DrawAll asks it for flag 0x04000000, the kinds drawn in
   order of distance).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
u32 ItemActor_GetTypeFlags(ItemObj *o, u32 mask) {
    u8 t;

    if (o == NULL) {
        return 0;
    }
    t = gItemTypeById[Item_TypeOfId(o->id)];
    if (t == 0xFF) {
        return 0;
    }
    return mask & gItemInfo[t].flags;
}

/* Makes a lying item glint now and then, so the player can spot it.

   What the player sees: a small sparkle on the item for 4 frames, then a wait, then another.
   When the game runs it: once a frame from the item's update, while it glints (flag 0x800) and the glint is not
   stopped (0x400). The three herbs never glint (green, blue and red, 0x12C-0x12E), nor File 2's concrete piece (0x76),
   nor some scenarios' own items (File 1's 0x27A6; File 2's 0x299A-0x299C, 0x2B2A-0x2B2C and 0x2CF5).

   Steps (o->glint):
     0  count the wait down by one a frame (30 a second; the object's counter at byte 0xE); at the end, mark the item
        lit (flag 0x1000, so the drawing lights it), spark at the item (or, for an item lying at an angle, at its glint
        point, that far along its turn) and go to 1
     1  shine for 4 frames, then clear the lit mark and wait again: the wait Effect_SpawnGlint chose (its low 12 bits,
        at most 4095 frames)
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void ItemActor_UpdateGlint(ItemObj *o) {
    s16 z;
    f32 p[3];

    switch (o->id) {
    case 0x12C:
    case 0x12E:
    case 0x12D:
#ifdef VERSION_F2
    case 0x299A:
    case 0x299B:
    case 0x299C:
    case 0x2B2A:
    case 0x2B2B:
    case 0x2B2C:
    case 0x2CF5:
    case 0x76:
#else
    case 0x27A6:
#endif
        break;
    default:
        switch (o->glint) {
        case 0:
            if (--o->unkE < 0) {
                o->flags |= 0x1000;
                o->glint = 1;
                o->unkE = 0;
                if (o->unk218 != 0.0f && (z = o->rot[2]) != 0) {
                    p[0] = o->pos[0] + o->unk218 * (Angle_Cos16(o->rot[1]) * Angle_Cos16(z));
                    p[1] = o->pos[1] + -o->unk218 * Angle_Sin16(o->rot[2]);
                    p[2] = o->pos[2] + o->unk218 * (Angle_Sin16(o->rot[1]) * Angle_Cos16(o->rot[2]));
                    Effect_SpawnGlint(p, &o->unk12);
                } else {
                    Effect_SpawnGlint(o->pos, &o->unk12);
                }
            }
            break;
        case 1:
            o->unkE++;
            if (o->unkE >= 4) {
                o->flags &= ~0x1000;
                o->unkE = o->unk12 & 0xFFF;
                o->glint = 0;
            }
            break;
        }
        break;
    }
}

/* Each item object's update, once a frame (File 1).

   What the player sees: an item in a character's hand shows only while that character is in this room and drawn (and
   not while the camera switch hides it); a lying item glints and stays posed.
   Pieces: the model's "hidden" flag (0x80000000) keeps it from being drawn. A carried item (flag 0x20000, "in a
   hand"): put away when its holder is gone or down (any of the status marks 0x5E0, the downed and similar states);
   hidden when the holder is in another room, not drawn, or seen through the camera switch; else it takes the kind of
   floor its holder stands on (for its lighting). A lying item: its glint, its removal when marked (flag 0x100000),
   and its shape from its turn and size (flag 0x80000).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void ItemActor_Update(ItemObj *o) {
    s16 c;
    DrawObjFull *h;

    if (o == NULL || o->active == 0) {
        return;
    }
    /* Shown unless the hidden-model bit is set. */
    o->modelLoaded = 1;
    if (o->flags & 0x80000000) {
        o->modelLoaded = 0;
    }
    /* A carried item: find its holder (owner number - 1: players 0-3, then computer-played characters). */
    if (o->flags & 0x20000) {
        c = (u16)gRoomItems[o->index].owner - 1;
        if (c < 0) {
            o->modelLoaded = 0;
            return;
        }
        if (c < 4) {
            h = &gPlayers[c];
        } else {
            h = Npc_FindByModel(c - 4);
        }
        if (h == NULL || h->active == 0 || (h->status & 0x5E0)) {
            ItemSlot_PutAway(o->index);
            return;
        }
        if (gOptions.room != h->room) {
            o->modelLoaded = 0;
            return;
        }
        if (h->visible == 0) {
            o->modelLoaded = 0;
            return;
        }
        /* Hidden while the camera switch shows this player's view (or another player's). */
        if (c < 4 && ((gWorldState.cameraSwitch[0] != 0 && gGame.playerNo == c) || (gWorldState.cameraSwitch[1] != 0
                && gGame.playerNo != c))) {
            o->modelLoaded = 0;
            return;
        }
        o->unk241[0] = h->floorSubKind;
        return;
    }
    /* A lying item: glint, go when marked, and keep its shape in step with its turn and size. */
    if ((o->flags & 0x800) && !(o->flags & 0x400)) {
        ItemActor_UpdateGlint(o);
    }
    if (o->flags & 0x100000) {
        release_marked_instance(o);
    }
    if (o->flags & 0x80000) {
        flmatSetXZY33(o->mat, flConvertStoR((u16)o->rot[0]), flConvertStoR((u16)o->rot[1]),
                      flConvertStoR((u16)o->rot[2]));
        flmatScaleVector33(o->mat, o->scale);
    }
}

/* Whether character o passes an item spot's who-may-take test. The spot keeps three numbers: the test (0 anyone; 1
   one player, by player number; 2 one character), the number it names (val), and whether o must be
   that one (want 1) or must not be (want 0).
   Used before a pick-up at a spot (request_take_item_from_zone) and by computer partners looking for items.
   Out: 1 passes, 0 not.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 test_zone_who_matches(ZoneWho *z, DrawObjFull *o) {
    s32 r = 0;
    s32 m;
    u16 t;

    if (z == NULL || o == NULL) {
        return 0;
    }
    t = z->test;
    if (t == 0) {
        return 1;
    }
    m = (s32)o;
    if (t == 1) {
        if (o->kind == z->val) {
            m = 1;
        } else {
            m = 0;
        }
    } else if (t == 2) {
        if (o->character == z->val) {
            m = 1;
        } else {
            m = 0;
        }
    }
    if (m == z->want) {
        r = 1;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/items/room_items/item_can_take_f2.c. */
/* Whether character who (0-3 a player, 4 and up a character the computer plays) may pick up the item in slot item.
   Runs before any pick-up or swap, for players and computer partners.

   What the player sees: the pick-up is refused when the character already carries the same item and the item's row
   has flag 0x8000000 ("one only"), or, in Below freezing point, when it carries an item of the set that rules it out
   (that scenario's own items: 0x34BE rules out 0x34BC and 0x34BD, and each of those rules out 0x34BE).
   Out: 1 yes, 0 no (also when the slot is not in use or the character is missing).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 Item_CanTake(u16 who, u8 item) {
    ItemSlot *it = &gRoomItems[item];
    DrawObjFull *o;

    if (*(s8 *)it == 0) {
        return 0;
    }
    if (who < 4) {
        o = &gPlayers[who];
    } else {
        o = Npc_FindByModel(who - 4);
    }
    if (o == NULL) {
        return 0;
    }
    if (ItemSlot_TestFlags(item, 0x8000000) && (u8)Char_FindItemSlot(o, it->itemId)) {
        return 0;
    }
    if (gOptionsScenario[0] == 0x23) {
        switch (it->itemId) {
        case 0x34BE:
            if ((u8)Char_FindItemSlot(o, 0x34BC) || (u8)Char_FindItemSlot(o, 0x34BD)) {
                return 0;
            }
            break;
        case 0x34BC:
            if ((u8)Char_FindItemSlot(o, 0x34BE)) {
                return 0;
            }
            break;
        case 0x34BD:
            if ((u8)Char_FindItemSlot(o, 0x34BE)) {
                return 0;
            }
            break;
        }
    }
    return 1;
}
