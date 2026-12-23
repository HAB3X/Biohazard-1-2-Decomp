/* FILE 1 ONLY | game > not sorted yet > zone_and_code_entry_jobs_f1.c */
/* GAME.BIN (File 1): a job that runs a zone for our player, the code entry's cell writer (its menus are in
   code_entry_menus_f1.c), what touching a door or pick-up does, and a job that gives a player an event. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "vu0.h"
#include "game_not_sorted_yet_types.h"

extern DrawObjFull gPlayers[];
typedef union {
    f32 f;
    u8 b[4];            /* the same word, a byte per player */
} PlayerBytes;
extern PlayerBytes D_0023A878;
u8 *Zone_FindKind1ById(u8 id);
void Zone_RunKindCallback(u8 *proxy);
void Job_Clear(void *j);

/* Hands the kind-1 zone with id 0 to this machine's player (stores the player in it), runs the zone's function and
   ends the job.
   File 1 only. */
void Job_RunKind1ZoneForLocalPlayer(void *job) {
    PlayerBytes v = D_0023A878;
    u8 *proxy;

    proxy = Zone_FindKind1ById(0);
    *(s32 *)(proxy + 0x48) = v.b[*(u8 *)0x48BF7D];
    *(u8 **)(proxy + 0x34) = (u8 *)gPlayers + *(u8 *)0x48BF7D * 0x10E0;
    proxy[0x3E] = proxy[0x31];
    Zone_RunKindCallback(proxy);
    Job_Clear(job);
}
typedef struct {
    u8 pad0[0x12];
    s16 cursor;                 /* 0x12 */
    s16 digit[4];               /* 0x14 */
} CodeEntry;



extern CodeLine *D_0070E2A4[];
extern u8 D_0023A860[2];
extern u8 D_0023A864[2];

/* The two-byte character code step places after the pair's first one.
   File 1 only. */
static inline u16 DigitCode(const u8 *pair, u8 step) {
    u16 hi = pair[0] << 8;
    u16 code = hi | pair[1];

    return code + step;
}

/* match: built as -O4,s */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Fills the four cells of the code line: the selected one in the highlight style, each with the glyph code of its
   digit (digits from 10 up use the second table).
   File 1 only. */
void CodeEntry_WriteCellsWithLetters(CodeEntry *e) {
    s32 i;
    CodeLine *line = D_0070E2A4[0];

    for (i = 0; i < 4; i++) {
        s16 d;
        u16 code;

        line->cell[i].style = i == e->cursor ? 0x31 : 0x37;
        d = e->digit[i];
        code = d < 10 ? DigitCode(D_0023A860, d) : DigitCode(D_0023A864, d - 10);
        line->cell[i].hi = (u16)code >> 8;
        line->cell[i].lo = (u16)code;
    }
}
#pragma pop
s32 is_locally_controlled_actor(void *o);
#include "room.h"
#include "job.h"
#include "message.h"
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "actor_step.h"
#include "game_flow_flags_and_messages_decls.h"
#include "tentacle_tip.h"
#include "zone_and_code_entry_jobs_f1_decls.h"

/* The actor a door or pickup contact proxy acts on. */
typedef struct {
    u8 pad0[0x2 - 0x0];
    u8 unk2;                    /* 0x2: the contact's group */
    u8 player;                  /* 0x3 */
    u8 pad4[0x34 - 0x4];
    struct ContactOwner *owner; /* 0x34 */
    u8 pad38[0xAB8 - 0x38];
    s8 unkAB8;                  /* 0xAB8 */
    u8 unkAB9;                  /* 0xAB9: the message */
    s8 unkABA;                  /* 0xABA */
    s8 unkABB;                  /* 0xABB: the model */
    f32 stand[3];               /* 0xABC */
    s32 unkAC8;                 /* 0xAC8 */
    f32 unkACC;                 /* 0xACC */
    s8 unkAD0;                  /* 0xAD0 */
    s8 unkAD1;                  /* 0xAD1 */
    u8 padAD2[0xC82 - 0xAD2];
    u8 unkC82;                  /* 0xC82: the item slot in hand */
} ContactActor;

struct ContactOwner {
    u8 pad0[0x85C];
    s32 unk85C;                 /* 0x85C */
};

/* A contact proxy: its door, its answer and what the touch costs or sets. */
typedef struct {
    u8 pad0[0x34 - 0x0];
    ContactActor *actor;        /* 0x34 */
    u8 pad38[0x3E - 0x38];
    u8 kind;                    /* 0x3E */
    u8 pad3F;
    s32 slot;                   /* 0x40 */
    u8 part;                    /* 0x44 */
    u8 pad45[0x48 - 0x45];
    s32 door;                   /* 0x48 */
    s32 heading;                /* 0x4C */
    s32 id;                     /* 0x50 */
    u8 pad54[0x58 - 0x54];
    s32 mode;                   /* 0x58 */
    u8 pad5C[0x64 - 0x5C];
    s16 hp;                     /* 0x64 */
    s16 power;                  /* 0x66 */
    u16 text;                   /* 0x68 */
    s32 item;                   /* 0x6C */
    u8 pad70[0x72 - 0x70];
    s8 unk72;                   /* 0x72 */
    u8 pad73;
    u16 unk74;                  /* 0x74 */
} ContactProxy;

extern u8 D_004747C1[][0x60];
extern u16 gRoomItemId[][0x1E];
extern Vec3 D_006D7600[];
extern Vec3 D_006D7630[];
extern Vec3 D_006D7660[];
extern Vec3 D_006D7690[];

void RoomCamera_SetOverride(s8 s);
s32 is_locally_controlled_actor(void *o);
void Char_UseItemById(DrawObjFull *o, u16 item);
void route_eight_byte_type_seven_three(s32, s32, s32);
void set_missing_session_flag(s32 kind, s32 number);

#define CONTACT_MTX(p) ((f32 *)&D_00470090.partMtx[(p)->part])
#ifdef NON_MATCHING /* 151 words off: repeated reloads, pose blocks and filled delay slots differ; same paths */
/* Works out what a door zone does when a character touches it: the character's door action (open, locked, needs a
   key, lock-picking, breakable and so on), whether it answers, and where it stands to go through, by door state and
   mode. A draft: 151 instructions differ.
   File 1 only. */
void Zone_OnDoorTouched(ContactProxy *p) {
    f32 pos[3];
    f32 dir[3];
    ContactActor *a = p->actor;
    s32 told = 0;

    switch (a->unk2) {
    case 0:
        if (p->mode == 2) {
            if (D_004747C1[p->slot][0] == 1) {
                return;
            }
            goto enter;
        }
        if (D_004747C1[p->slot][0] == 0 && !(gWorldState.rooms[gOptionsRoom[0]][2] & (1 << p->slot))) {
        enter:
        a->unkAD0 = p->slot;
        if (p->kind == 5) {
            if (a->player == gGamePlayerNo[0] && p->mode == 0 && D_004747C1[p->slot][0] == 0
                && !(gWorldState.rooms[gOptionsRoom[0]][3] & (1 << p->slot))) {
                a->doorPending = 1;
                a->unkAD0 = p->slot;
                a->unkAD1 = p->id;
                a->unkAB9 = D_0023A8F0[p->door] + 0x18;
                if (!(gWorldState.rooms[gOptionsRoom[0]][5] & (1 << p->slot))) {
                    FlagWord_SetTold(gOptionsRoom[0], p->slot, 3);
                }
                D_00476DC5[gGamePlayerNo[0]] = 1;
                if (is_locally_controlled_actor(a) != 0) {
                    gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
                }
                goto place;
            }
            return;
        }
        if (gWorldState.rooms[gOptionsRoom[0]][0] & (1 << p->slot)) {
            if (p->mode != 0) {
                a->unkAB9 = 0;
            } else {
                switch (p->kind) {
                case 2: {
                    u16 held = gRoomItemId[a->unkC82][0];

                    if (held >= 0x19E && held < 0x1A2) {
                        a->unkAB9 = D_0023A8F0[p->door] + 0x21;
                        a->doorPending = 1;
                        p->hp = 0xC8;
                        if (is_locally_controlled_actor(a) != 0) {
                            gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
                        }
                        ItemMenu_CloseStatus();
                    } else if (p->item == held) {
                        if (is_locally_controlled_actor(a) != 0) {
                            RoomCamera_SetOverride(1);
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                            gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
                        }
                        a->unkAB9 = D_0023A8F0[p->door] + 3;
                        a->doorPending = 1;
                        FlagWord_ClearTold(gOptionsRoom[0], p->slot, 0);
                        Char_UseItemById((DrawObjFull *)a, p->item);
                        ItemMenu_CloseStatus();
                    } else {
                        a->unkAB9 = 0;
                    }
                    break;
                }
                case 6:
                    if (p->hp != 0) {
                        if (!(gWorldState.rooms[gOptionsRoom[0]][5] & (1 << p->slot))) {
                            p->hp -= Lockpick_RollProgress(p->power, a->unkC82);
                        }
                        if (p->hp <= 0) {
                            a->unkAB9 = D_0023A8F0[p->door] + 0x25;
                            if (is_locally_controlled_actor(a) != 0) {
                                TimedText_ShowMode2Delayed(2, 0x1E, 0x28);
                            }
                            FlagWord_ClearTold(gOptionsRoom[0], p->slot, 0);
                            a->doorPending = 1;
                        } else {
                            a->unkAB9 = D_0023A8F0[p->door] + 0x23;
                            a->doorPending = 0;
                            request_bank1_sound_no_owner(a->owner->unk85C + 0x30, Door_ChooseSoundCode(p->part, 1));
                        }
                    }
                    break;
                default:
                    if (is_locally_controlled_actor(a) != 0) {
                        RoomCamera_SetOverride(1);
                        gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
                    }
                    if (p->item == -2) {
                        if (is_locally_controlled_actor(a) != 0) {
                            TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                        }
                        a->unkAB9 = D_0023A8F0[p->door] + 9;
                        FlagWord_ClearTold(gOptionsRoom[0], p->slot, 0);
                    } else {
                        a->unkAB9 = D_0023A8F0[p->door] + 5;
                        if (is_locally_controlled_actor(a) != 0) {
                            if (p->text != 0xFFFF) {
                                TimedText_ShowMode0Delayed(p->text, 0x14, 0x28, 3);
                            }
                            RoomCamera_SetOverride(1);
                            gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
                        }
                    }
                    a->doorPending = 1;
                    break;
                }
            }
            a->atDoor = 0;
            goto place;
        }
        if (p->kind == 2 || p->kind == 6) {
            return;
        }
        switch (p->mode) {
        case 0:
            if (is_locally_controlled_actor(a) != 0) {
                RoomCamera_SetOverride(1);
                gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
            }
            if (gWorldState.rooms[gOptionsRoom[0]][3] & (1 << p->slot)) {
                a->unkAB9 = D_0023A8F0[p->door] + 0x27;
                told = 1;
                if (is_locally_controlled_actor(a) != 0) {
                    TimedText_ShowMode2Delayed(1, 0x28, 0x3C);
                }
            } else {
                a->unkAB9 = D_0023A8F0[p->door] + 1;
                FlagWord_ClearTold(gOptionsRoom[0], p->slot, 3);
                told = 1;
            }
            goto answer;
        case 1:
            if (is_locally_controlled_actor(a) != 0) {
                RoomCamera_SetOverride(1);
                gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
            }
            a->walkOn = 168.0f;
            told = 1;
            a->unkAB9 = 0x1A;
            goto answer;
        case 2:
            if (D_004747C1[p->slot][0] == 0) {
                route_eight_byte_type_seven_three(gOptionsRoom[0], p->slot, 1);
                Door_SetLockedTold(gOptionsRoom[0], p->slot, 1);
                a->unkAB9 = 0x1D;
            } else {
                route_eight_byte_type_seven_three(gOptionsRoom[0], p->slot, 0);
                Door_SetLockedTold(gOptionsRoom[0], p->slot, 0);
                a->unkAB9 = 0x1E;
            }
            goto answer;
        case 3:
            if (is_locally_controlled_actor(a) != 0) {
                RoomCamera_SetOverride(1);
                gWorldState.rooms[gOptionsRoom[0]][1] |= (u16)(1 << p->slot);
            }
            a->walkOn = 168.0f;
            told = 1;
            a->unkAB9 = 0x29;
        answer:
            a->doorPending = 1;
            a->atDoor = 0;
            a->unkAD0 = p->slot;
            a->unkAD1 = p->id;
        place:
            flmatGetTrans(pos, CONTACT_MTX(p));
            if (a->unkAB9 == 0x1A || a->unkAB9 == 0x29) {
                flvecApplyMat33(dir, &D_006D7630[p->door].x, CONTACT_MTX(p));
            } else {
                flvecApplyMat33(dir, &D_006D7600[p->door].x, CONTACT_MTX(p));
            }
            if (told != 0 && p->unk72 == 1) {
                p->unk72 = -1;
                set_missing_session_flag((s32)(p->unk74 & 0xF000) >> 12, p->unk74 & 0x1FF);
            }
            break;
        }
        goto tail;
        } else {
            return;
        }
    case 1:
        a->atDoor = 0;
        a->unkAD0 = p->slot;
        a->unkAD1 = p->id;
        if (gWorldState.rooms[gOptionsRoom[0]][0] & (1 << p->slot)) {
            a->unkAB9 = D_0023A8F0[p->door] + 5;
        } else {
            a->unkAB9 = D_0023A8F0[p->door] + 1;
        }
        flmatGetTrans(pos, CONTACT_MTX(p));
        if (a->unkAB9 == 0x1A || a->unkAB9 == 0x29) {
            flvecApplyMat33(dir, &D_006D7630[p->door].x, CONTACT_MTX(p));
        } else {
            flvecApplyMat33(dir, &D_006D7600[p->door].x, CONTACT_MTX(p));
        }
        goto tail;
    case 2:
        switch (D_004747C1[p->slot][0]) {
        case 1:
            break;
        case 0:
            if (gWorldState.rooms[gOptionsRoom[0]][0] & (1 << p->slot)) {
                a->unkAB9 = D_0023A8F0[p->door] + 0x27;
            } else {
                switch (p->mode) {
                case 0:
                    if (gWorldState.rooms[gOptionsRoom[0]][2] & (1 << p->slot)) {
                        a->unkAB9 = 7;
                    } else if (gWorldState.rooms[gOptionsRoom[0]][3] & (1 << p->slot)) {
                        a->unkAB9 = D_0023A8F0[p->door] + 0x27;
                    } else {
                        a->unkAB9 = D_0023A8F0[p->door] + 1;
                    }
                    break;
                case 1:
                    a->walkOn = 168.0f;
                    a->unkAB9 = 0x1A;
                    break;
                case 2:
                    break;
                case 3:
                    a->walkOn = 168.0f;
                    a->unkAB9 = 0x29;
                    break;
                default:
                    return;
                }
            }
            flmatGetTrans(pos, CONTACT_MTX(p));
            switch (a->player) {
            case 1:
            case 0x16:
            case 0x1B:
            case 0x29:
                if (a->unkAB9 == 0x27 || a->unkAB9 == 0x28) {
                    flvecApplyMat33(dir, &D_006D7690[p->door].x, CONTACT_MTX(p));
                } else {
                    flvecApplyMat33(dir, &D_006D7660[p->door].x, CONTACT_MTX(p));
                }
                break;
            }
            a->doorPending = 1;
            goto tail;
        case 2:
            a->unkAB9 = 7;
            a->doorPending = 1;
            flmatGetTrans(pos, CONTACT_MTX(p));
            switch (a->player) {
            case 1:
            case 0x16:
            case 0x1B:
            case 0x29:
                flvecApplyMat33(dir, &D_006D7660[p->door].x, CONTACT_MTX(p));
                break;
            }
            goto tail;
        default:
            goto tail;
        }
        break;
    default:
    tail:
        Vec3_Add(a->stand, pos, dir);
        a->unkAC8 = p->heading;
        a->doorPending = 1;
        a->unkABB = p->part;
        break;
    }
}
#endif

s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
/* A job that decides which player an event belongs to and sets the event and player flags for that player; then, if
   another player is still in the game in room 20, it sets that player's flags. With first argument 0x18 player 0
   gets the event 3 times in 4 and nobody otherwise; with others the first of players 1 and 2 who is in the game and
   in one of five rooms gets it. Ends at once when event flag 47 is set.
   File 1 only. */
void Job_GiveEventToPlayer(Job *j) {
    s32 who = 0;
    s32 i;
    s32 k;
    u32 bit;
    DrawObjFull *p;

    if (gWorldState.flagBanks[6][2] & 0x8000) {
        Job_Clear(j);
        return;
    }
    if (j->args[0] == 0x18) {
        if (random_number(1) & 3) {
            EvFlag_PutAsOurs(j->args[3], 1);
            PlayerFlag_Put(j->args[4], 1, 0);
            PlayerFlag_Put(0x85, 1, 0);
            bit = j->args[2];
            who = 1;
            gWorldState.flagBanks[3][bit >> 5] |= 1 << (bit & 0x1F);
        }
    } else {
        for (i = 1; i < 3; i++) {
            p = &gPlayers[i];
            if ((u8)Char_IsOutOfGame(p, 0) || (p->status & 8)) {
                continue;
            }
            for (k = 0; k < 5; k++) {
                if (D_0023A880[k] == gPlayers[i].room) {
                    EvFlag_PutAsOurs(j->args[3], 1);
                    gWorldState.flagOwner[j->args[3]] = i + 1;
                    PlayerFlag_Put(j->args[4], 1, i);
                    PlayerFlag_Put(i + 0x85, 1, 0);
                    who = i + 1;
                    k = 100;
                    i = 100;
                }
            }
        }
    }
    if (who != 0) {
        for (i = 0; i < 3; i++) {
            p = &gPlayers[i];
            if (!(u8)Char_IsOutOfGame(p, 0) && p->room == 0x14 && i != who - 1) {
                if (who != 1) {
                    PlayerFlag_Put(0x54, 1, 0);
                }
                PlayerFlag_Put(0x8B, 1, 0);
                PlayerFlag_Put(D_00477969[i * 0x10E0] + 0x88, 1, 0);
                PlayerFlag_Put(j->args[4], 0, who - 1);
                break;
            }
        }
    }
    Job_Clear(j);
}
