// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): what a character does on a door's trigger zone. */

#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"

typedef struct {
    u8 pad0[0x40];
    s32 id;             /* 0x40: the door's switch */
    s32 room2;          /* 0x44: the room on the other side */
    s32 id2;            /* 0x48: its switch there */
    s32 model;          /* 0x4C */
    u8 pad50[8];
    s32 dir;            /* 0x58 */
    u8 pad5C[0x6A - 0x5C];
    u16 callArg;        /* 0x6A */
    u8 pad6C[0x73 - 0x6C];
    s8 call;            /* 0x73 */
} DoorEntry;

typedef struct {
    u8 pad0[0x34];
    DrawObjFull *who;   /* 0x34 */
    u8 pad38[0x40 - 0x38];
    DoorEntry *door;    /* 0x40 */
    u8 pad44[0x54 - 0x44];
    s32 type;           /* 0x54 */
} DoorTouch;

extern u16 D_0048AFB0[][6];
extern u8 D_0023A8F0[];
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void set_missing_session_flag_or_notify_missing_primary_flag_candidate(s32 a, s32 b);

/* A character stands on a door's trigger zone: by its kind it gets the door's prompt (message, heading and model) and, for the
   local player, the room change and the zone's seen flag; once, a door with a call flag reports it to the session. */
void collision_proxy_publish_kind_zero_interaction_and_optional_room_transition_candidate(DoorTouch *z) {
    DoorEntry *door = z->door;
    DrawObjFull *who = z->who;

    switch (who->type) {
    case 0:
        if (who->kind != D_0048BF60.unk1D) {
            return;
        }
        if (is_locally_controlled_actor_candidate(who) != 0) {
            D_00306590.unk20 = D_00306590.unk1A;
            D_00306590.unk22 = door->room2;
            D_0048BF60.unk35 = door->id2;
            D_0048BF60.unk37 = 5;
            D_0048AFB0[D_00306590.unk1C][1] |= (u16)(1 << door->id);
        }
        who->unkACC = 140.0f;
        who->unkAB9 = D_0023A8F0[z->type] + 0x1F;
        who->unkAB8 = 1;
        who->unkABA = 1;
        who->unkAD0 = door->id;
        who->unkAD1 = 0xFF;
        break;
    case 1:
        return;
    case 2:
        who->unkAB9 = 7;
        who->unkAB8 = 1;
        who->unkACC = 168.0f;
        who->unkAD1 = 0xFF;
        break;
    }
    who->unkAC8 = (door->dir - 0x8000) & 0xFFFF;
    who->unkABB = door->model;
    if (who->type == 0 && who->kind == D_0048BF60.unk1D && door->call == 1) {
        door->call = -1;
        set_missing_session_flag_or_notify_missing_primary_flag_candidate((door->callArg & 0xF000) >> 12, door->callArg & 0x1FF);
    }
}
