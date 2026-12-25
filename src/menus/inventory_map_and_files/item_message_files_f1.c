/* FILE 1 ONLY | menus > inventory map and files > item_message_files_f1.c */
/* File 1's loading of the item message files (the item names and texts the menus show), where the other players were
   last seen for the map, the special items' names and texts, and small helpers of the in-game menu (a voice, the item
   counts, the menu's background). The files are in data\rom\scene\item_msg\: itmsg.dat, the scenario's
   itmsg<number>.dat and spitem.dat; the names with "e" (itmsge.dat) are the ones for the other language setting.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "ver.h"
#include "item.h"
#include "collection_f2.h"
#include "actor_steps_f2.h"
#include "caterpillar_init_f1.h"
#include "item_msg_bg.h"
#include "room_change_decls.h"
#include "menus_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_decls.h"

/* Names inside the room archive, selected by the message language. */
char D_0070DB08[] = "itmsg%03d.dat";
char D_0070DB18[] = "itmsg%03de.dat";

typedef struct {
    s32 size;
    void *map;
    void *door;
    void *frame;
} MapSnapshot;

typedef struct {
    s32 loaded;
    u8 *end;
    s32 *rooms;
    u8 unkC[0xC];
    u8 *seen;
} MapData;

/* Where the players that are not ours were last seen: their room, a countdown and their position. */
typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x44];
    u8 room[4];
    s32 wait[4];
    f32 x[4];
    f32 y[4];
    f32 z[4];
} FarPlayers;

extern MapData gMapData;
extern FarPlayers *gMapDefinition;

extern s32 D_0023BFB4;
extern u8 D_0070D9B0[];

s32 open_map_view(void *map);

void collect_unowned_flagged_item_positions(void);

extern PosPoolEntry gPositionRecords[];

/* Stores a position record in the 64-entry pool, reusing the slot of an active record with the same id, or the first
   free slot, or the last slot after shifting the others down. */
void store_position_record(PosPoolEntry *rec);
u8 *ItemSlot_GetInfo(u8 id, void *base);


/* Answers 1 when the map is loaded and the player has seen room (gMapData.seen), else 0; the map screen draws only the
   rooms you have been in. Name: worked out from what it does.
   Called every frame of the map screen, for each room and door.
   Games: File 1 only.
   Versions: Japanese. */
s32 test_room_seen(s32 unused, s32 room) {
    MapData *m = &gMapData;

    if (gMapData.loaded != 0 && m->seen[room] != 0) {
        return 1;
    }
    return 0;
}

/* Loads the item message files: itmsg.dat (into D_0023BFC0), the scenario's itmsg<number>.dat (D_0023BFC4; from the
   room archive when the game reads archives) and spitem.dat (D_0023BFD0). which 1 first opens the map (the map screen's
   own load); 0, 2 and 3 load them with the menu's icon pictures; -1 loads again whichever was loaded last. The names
   with "e" are the ones for the other language setting. The scenario's set-up, the results screens and a player action
   step call it. Nothing loads while an event scene plays (the game's event-scene mark). Name: worked out from what it
   does.
   Games: File 1 only.
   Versions: Japanese. */
void load_item_message_files(s32 which) {
    char name[256];
    char *p;
    u8 *buf;
    s32 n;

    if (D_0048BF88[0] == 0) {
        /* Note which kind is loaded now (D_0048C00C[0] the menu's, [1] the map's); -1 picks the last one and loops
           once. */
        for (;;) {
            s32 a;

            switch (which) {
            case 0:
            case 2:
            case 3:
                D_0048C00C[1] = 0;
                break;
            case 1:
                D_0048C00C[0] = 0;
                break;
            case -1:
                a = D_0048C00C[0];
                if (a == 0 && D_0048C00C[1] == 0) {
                    which = 0;
                } else if (a != 0) {
                    which = 0;
                } else {
                    which = 1;
                }
                D_0048C00C[0] = 0;
                D_0048C00C[1] = 0;
                D_0048C00C[2] = 0;
                continue;
            }
            break;
        }
        /* The map: open the map view, then the three files. */
        if (which == 1) {
            if (gMapDefinition != NULL) {
                D_0023BFB4 = open_map_view(gMapDefinition);
            }
            gMapDefinition->unk2C = 0;
            gMapDefinition->unk2E = 0;
            if (D_0023BFB4 == 0) {
                D_0048C00C[1] = 0;
                return;
            }
            D_0023BFC0 = NULL;
            buf = D_00306610[0];
            D_0023BFC4 = NULL;
            if (gOptionsLanguage[0] == 0) {
                sprintf(name, (char *)D_0070DAB8, D_0070D9B0);
            } else {
                sprintf(name, (char *)D_0070DAC8, D_0070D9B0);
            }
            p = name;
            n = gfx_decode_image_dispatch(p, buf, 1, 0);
            if (n != 0) {
                D_0023BFC0 = buf;
            }
            buf += n;
            if (gOptionsUseArchives[0] == 0) {
                if (gOptionsLanguage[0] == 0) {
                    sprintf(name, (char *)D_0070DAE0, D_0070D9B0, gOptionsScenario[0]);
                } else {
                    sprintf(name, (char *)D_0070DAF0, D_0070D9B0, gOptionsScenario[0]);
                }
                n = gfx_decode_image_dispatch(p, buf, 1, 0);
                if (n != 0) {
                    D_0023BFC4 = buf;
                }
            } else {
                if (gOptionsLanguage[0] == 0) {
                    sprintf(name, D_0070DB08, gOptionsScenario[0]);
                } else {
                    sprintf(name, D_0070DB18, gOptionsScenario[0]);
                }
                n = read_room_file(name, buf);
                if (n != 0) {
                    D_0023BFC4 = buf;
                }
            }
            buf += n;
            n = gfx_decode_image_dispatch((char *)D_0070DB30, buf, 1, 0);
            if (n != 0) {
                D_0023BFD0 = buf;
            }
            D_0048C00C[1] = 1;
            return;
        }
        /* The menu's files are already in: only load the icon pictures again. */
        if (D_0048C00C[0] != 0) {
            D_0023BFB4 = load_menu_icon_images();
            return;
        }
        /* The menu: the three files, then the icon pictures. */
        D_0023BFC0 = NULL;
        buf = D_00306610[0];
        D_0023BFC4 = NULL;
        if (gOptionsLanguage[0] == 0) {
            sprintf(name, (char *)D_0070DAB8, D_0070D9B0);
        } else {
            sprintf(name, (char *)D_0070DAC8, D_0070D9B0);
        }
        p = name;
        n = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (n != 0) {
            D_0023BFC0 = buf;
        }
        buf += n;
        if (gOptionsUseArchives[0] == 0) {
            if (gOptionsLanguage[0] == 0) {
                sprintf(name, (char *)D_0070DAE0, D_0070D9B0, gOptionsScenario[0]);
            } else {
                sprintf(name, (char *)D_0070DAF0, D_0070D9B0, gOptionsScenario[0]);
            }
            n = gfx_decode_image_dispatch(p, buf, 1, 0);
            if (n != 0) {
                D_0023BFC4 = buf;
            }
        } else {
            if (gOptionsLanguage[0] == 0) {
                sprintf(name, D_0070DB08, gOptionsScenario[0]);
            } else {
                sprintf(name, D_0070DB18, gOptionsScenario[0]);
            }
            n = read_room_file(name, buf);
            if (n != 0) {
                D_0023BFC4 = buf;
            }
        }
        buf += n;
        sprintf(name, (char *)D_0070DB58, D_0070D9B0);
        n = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (n != 0) {
            D_0023BFD0 = buf;
        }
        D_0023BFB4 = load_menu_icon_images();
    }
}

/* Answers the name of special item n from spitem.dat: the file keeps it with every byte flipped (each of its on/off
   places turned over), so it is decoded into D_00720770. NULL when the file is not loaded. Entries are 0x108 bytes; the
   name starts at byte 4. Called when the special item list or the results show an item's name.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
u8 *SpecialItem_CopyName(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    String_CopyInverted((s8 *)D_0023BFD0 + n * 0x108 + 4, (s8 *)D_00720770);
    return D_00720770;
}

/* As SpecialItem_CopyName, for the entry's second text (its description, 24 bytes into the entry), decoded into a text
   line. Name: worked out from what it does. Called every frame of the special item list.
   Games: File 1 only.
   Versions: Japanese. */
u8 *copy_special_item_description(s32 n) {
    if (D_0023BFD0 == NULL) {
        return NULL;
    }
    String_CopyInverted((s8 *)D_0023BFD0 + n * 0x108 + 0x18, (s8 *)D_00720680);
    return D_00720680;
}

/* Starts a character's voice (a sound streamed from the disc), picked by which character it is (D_006FFCE0). Name:
   worked out from what it does.
   Called when an item's confirm screen or notice shows (the character says a line).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_PlayVoiceStream(DrawObjFull *o) {
    return request_actor_voice_stream(o, 0, D_006FFCE0[o->character]);
}

/* Keeps another player's room and position (not ours) for the map, with a 90-frame count (3 seconds) (wait) the map
   reads. Name: worked out from what it does.
   Runs when another player's update arrives during an online game (Char_ReceiveUpdate).
   Games: File 1 only.
   Versions: Japanese. */
void remember_far_player_position(s32 p) {
    DrawObjFull *o;

    if (p != gGamePlayerNo[0] && gMapDefinition != NULL) {
        o = &gPlayers[p];
        gMapDefinition->room[p] = o->room;
        gMapDefinition->x[p] = o->pos[0];
        gMapDefinition->y[p] = o->pos[1];
        gMapDefinition->z[p] = o->pos[2];
        gMapDefinition->wait[p] = 0x5A;
    }
}

/* Clears an object's notes (372 bytes) and marks it in use. Which objects is not known yet; the menu's opener
   (func_006AE420, not named yet) calls it.
   Games: File 1 only.
   Versions: Japanese. */
void func_006AE3D0(u8 *o) {
    memset(o, 0, 0x174);
    FIELD(o, u8, 4) = 1;
}

/* Answers the open menu page's number, counted from 0. Name: worked out from what it does.
   Called while the pick-up question is up.
   Games: File 1 only.
   Versions: Japanese. */
s32 MenuPage_GetIndex(void) {
    return gOpenMenuPage[0] - 1;
}

/* Answers which list of actions an item cell has (its item's action list, from the item's settings: which row of the
   action box's table shows), 0 for an empty cell, and keeps it for the action box. With no base it reads cell idx of
   what the chosen character carries; else cell idx of the bag. Runs when the player confirms on an item
   (ItemMenu_Run); you then see that item's actions (use, combine and the like). Name: worked out from what it
   does.
   Games: File 1 only.
   Versions: Japanese. */
s32 ItemMenu_GetCellListKind(s32 idx, u8 *base) {
    InvCell *slot;
    s32 v;

    if (base == NULL) {
        base = (u8 *)gUiScreen;
        slot = &gUiScreen->items[gUiScreen->sel][idx];
    } else {
        slot = &gUiScreen->storage[idx];
    }
    if (slot->present == 0) {
        v = 0;
    } else {
        v = (s8)ItemSlot_GetInfo(slot->id, base)[0x10];
    }
    gCellListKind[0] = v;
    return v;
}

/* Whether the item page draws an item's count (draw_item_counts asks it). Unless rule bit 1 is set: the cell's flag 1
   shows it for guns and sprays (ids below 0x64, the survival knife's id) and Kevin's .45 and Mark's handgun (0x190 and
   0x191); flags 0xC02 always show it; and so do the four bottles (0x9C to 0x9F), the firebomb (0x72) and the wrench
   (0x198). Always: the vinyl tape and junk parts (0x199 and 0x19A), the recovery medicine, hemostat, antidote, large
   recovery medicine and the two antivirus (0x136, 0x137, 0x13A to 0x13D). Name: worked out from what it does.
   Called every frame of the item page, for each item.
   Games: File 1 only.
   Versions: Japanese. */
s32 item_shows_count(s32 flags, s32 id) {
    if (!(gRuleBits[0] & 1)) {
        if (((flags & 1) && (id < 0x64 || (u32)(id - 0x190) <= 1)) || (flags & 0xC02)) {
            return 1;
        }
        if (id >= 0x9C && id < 0xA0) {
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

/* Draws the in-game menu's background and its border (four strips 16 dots wide). Name: worked out from what it does.
   Called every frame of the item lists and the results screen.
   Games: File 1 only.
   Versions: Japanese. */
void draw_menu_backdrop_and_border(void) {
    draw_menu_backdrop();
    draw_menu_border();
}

/* Does nothing; the game keeps it in a table of scene callbacks (functions a scene calls at set times). Name: worked
   out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void empty_context_callback(void) {
}
#ifdef NON_MATCHING /* 1 word: the original leaves a nop in the delay slot of the type-5 test; ours fills it */

/* Puts a position record (a place on the map to mark) into the table of 64: a kind 5 record goes in as kind 4; a record
   with the same id is replaced when it is kind 4 (else the new one is dropped); when the table is full, the oldest
   record is dropped to make room. The kind's top mark (0x80) marks a record in use. Which map marks kinds 4 and 5 are
   is not known yet. Name: worked out from what it does.
   Called when an item's place is noted for the map.
   Games: File 1 only.
   Versions: Japanese. */
void store_position_record(PosPoolEntry *rec) {
    PosPoolEntry *e;
    s32 i;
    PosPoolEntry *src;
    s32 n;

    if (rec->type == 5) {
        rec->type = 4;
    }
    for (i = 0, e = gPositionRecords; i < 64; i++, e++) {
        if (e->type & 0x80) {
            if (e->id == rec->id) {
                if ((e->type & 0x7F) != 4) {
                    return;
                }
                deactivate_first_position_record(e->id);
                break;
            }
        } else {
            break;
        }
    }
    if (i >= 0x40) {
        e = gPositionRecords;
        src = &gPositionRecords[1];
        for (n = 0; n < 63; n++) {
            *e = *src;
            src++;
            e++;
        }
    }
    *e = *rec;
    e->type = (e->type & 0x7F) | 0x80;
}
#endif

/* Gathers the places of the items nobody holds, for the map (collect_unowned_flagged_item_positions). Name: worked out
   from what it does.
   Runs when the player starts a room (Player_RoomStartOwn).
   Games: File 1 only.
   Versions: Japanese. */
void collect_item_positions(void) {
    collect_unowned_flagged_item_positions();
}
