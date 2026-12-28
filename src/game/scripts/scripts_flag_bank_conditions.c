/* BOTH GAMES | game > scripts > scripts_flag_bank_conditions.c */
/* Room script commands that test flags, change counters, and switch trigger zones on and off.

   Words used here. The "room script" is the list of commands that runs a room's events; each function below is one
   command, and "args" are the numbers written after the command in the script. A "trigger zone" is an invisible box in
   a room that sets something off when a character steps in; "armed" (on = 1) is switched on, "disarmed" is off. Zones
   come in kinds, numbered 0 to 13. File 1's table of what each kind does (D_006D6D00) gives: 0 a door, 1 a door you
   walk through, 2 a door you touch, 3 sets a flag, 4 an item, 5 a message spot you check, 6 starts a reaction (the
   lift and ladder spots are kind 6), 7
   starts an action (Zone_StartInteractionForCharacter), 8 and 11 set room marks, 9 a sound, 10 nothing, 12 switches
   itself off, 13 a shutter that can hit you. Some details of each are not worked out yet, so the code names kinds by
   number. A
   "flag" is one yes/no bit; 32 of them are kept in one word, so "n >> 5" (n divided by 32) picks the word and "1 << (n
   & 0x1F)" the bit in it.

   Every command returns 0 to let the script go on to its next command; the "if" commands return 2 when they have
   skipped ahead.

   How the games differ: File 2 has eight script counters where File 1 has four.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "script_args.h"
#include "script.h"
#include "ver.h"
#include "effect.h"
#include "uiscreen.h"
#include "zone.h"
#include "sgl.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"

extern u32 D_0048ACD0[]; /* bank 3 of the world's flags (gWorldState.flagBanks[3]) */


extern u16 D_0048AFBA[][6]; /* the sixth number kept for each room (gWorldState.rooms[room][5]) */

extern s32 gScriptRoom; /* the room the script runs for (set from the character's room) */
extern s32 gScriptOwner; /* 0: ours, 1: another player's */

/* Script "if": goes on only when flag n of the world's flags is as asked.

   When the game runs it: when the room script reaches this command.
   In: args[0], the flag's number; args[1], 1 to ask "is it set", 0 to ask "is it clear".
   Out: 0 when the answer is yes (the script runs the block that follows); 2 when no (the block was skipped).

   It is row 227 of the room script op table gScriptOpHandlers in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_IfFlagMain(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    gScript.ifDepth[(u8)gScript.cur]++; /* one "if" deeper for the script thread that is running */
    if (v != 0) {
        /* Asked for "set" and the flag is clear: skip to the matching "else" or "end if". */
        if (((1 << (n & 0x1F)) & gWorldState.flags[n >> 5]) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        /* Asked for "clear" and the flag is set: skip the same way. */
        if ((1 << (n & 0x1F)) & gWorldState.flags[n >> 5]) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* script_op_condition_byte_index_flag_bank: script_op_ stands for room script command.
   Script "if": the same test as Script_IfFlagMain above, on flag bank 3, and with the flag's number cut to one byte
   (0 to 255). The world state keeps eight banks of 512 flags: banks 0 to 2 are the first set of the room script's
   flags for each of the first three characters, banks 3 to 5 the second set, 6 the event flags and 7 the game-wide
   flags. Bank 3 is the first character's second set.

   In: args[0], the flag's number; args[1], 1 for "is it set", 0 for "is it clear".
   Out: 0 when the answer is yes; 2 when the block was skipped.

   When the game runs it: when the room script reaches this command. It is row 239 of the room script op table
   gScriptOpHandlers in both games.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_condition_byte_index_flag_bank(u32 *args) {
    u8 n = args[0];
    u8 v = args[1];
    s32 k;
    u32 *w;

    gScript.ifDepth[(u8)gScript.cur]++;
    if (v != 0) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: both branches below
           fetch the flag's word through "w" in the same way. Written as one shared fetch, the result differs from
           the original game's code. */
        k = n;
        w = &D_0048ACD0[k >> 5];
        if ((*w & (1 << (k & 0x1F))) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        k = n;
        w = &D_0048ACD0[k >> 5];
        if (*w & (1 << (k & 0x1F))) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script command: lets one of a room's switch timers run again. Each room keeps 16 marks in its sixth number of the
   world state (gWorldState.rooms[room][5]), one per switch; while a switch's mark is on, its timer does not count
   down when you hold the switch (RoomCounter_Decrease; op 0xF4 turns a mark on). This turns mark args[1] off, so the
   timer counts again.

   In: args[0], the room; args[1], which bit (0 to 15).
   Out: 0.

   When the game runs it: when the room script reaches this command. It is row 245 of gScriptOpHandlers and row 490
   of gScriptOpHandlersPerPlayer in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_ClearRowBit(u32 *args) {
    s32 row = args[0];
    s32 bit = args[1];

    D_0048AFBA[row][0] &= ~(1 << bit);
    return 0;
}

/* Room script command: arms trigger zones (the spots on the floor that set something off when a character steps on
   them). See Script_DisarmZones below, which is the same with "off" for "on".

   In: args[0], the kind of zone; args[1], the id to look for; args[2], a second id (kinds 2 and 3 only).
   Out: 0.

   Apart from on and off, the two do the same: the disarming command's kind 2 runs on into kind 3's test where this one
   stops, but that run-on is never reached (its comment says why).

   What the player sees: stepping into those zones sets something off again. When the game runs it: when the room
   script reaches this command. It is row 260 of the room script op table gScriptOpHandlers in both games.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Script_ArmZones(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    /* gFreeZoneCount is 0x80 (128) when every zone is free: the room has none, so there is nothing to do. */
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    /* Go through the room's zones, one after another ("next"), and look only at those of the kind asked for. */
    z = gZoneList;
    while (z != NULL) {
        if (kind != z->kind) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 1:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            /* Kind 2 must match both ids. Written this way so it rebuilds the original exactly; the game plays the
               same. match: the kind is tested a second time here, as the original does; the test is always true. */
            case 2:
                if (z->kind == 2) {
                    if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                        z->on = 1;
                    }
                    z = z->next;
                    break;
                }
                z = z->next;
                break;
            case 3:
                if (z->u.id == id && (z->unk44 & 1) == id2) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 4:
                if (z->unk44 == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 6:
                if (FIELD(z, s32, 0x54) == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 7:
                if (FIELD(z, s32, 0x70) == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 11:
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            case 13:
                if (z->unk44 == id) {
                    z->on = 1;
                }
                z = z->next;
                break;
            default:
                z = z->next;
                break;
            }
        }
    }
    return 0;
}

/* Script command: disarms trigger zones.

   What the player sees: stepping into those zones no longer sets anything off.
   When the game runs it: when the room script reaches this command.
   In: args[0], the kind of zone; args[1], the id to look for; args[2], a second id (kinds 2 and 3 only).
   Out: 0.

   Which zones are switched off, by kind (each kind keeps its id in a different place):
        0, 1, 11  those whose id is args[1]
        2         those whose id is args[1] and whose second number (kept 0x50 bytes into the zone) is args[2]
        3         those whose id is args[1] and whose sub-kind (the zone's type within kind 3) is odd when args[2]
                  is 1, even when it is 0
        4, 13     those whose second id (the number kept 0x44 bytes into the zone) is args[1]
        6         those whose number kept 0x54 bytes into the zone is args[1]
        7         those whose number kept 0x70 bytes into the zone is args[1]
   Other kinds are left alone.

   It is row 261 of the room script op table gScriptOpHandlers in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Script_DisarmZones(u32 *args) {
    s32 kind;
    s32 id;
    s32 id2;
    Zone *z;

    kind = SCR_NEXT(args, 0);
    id = SCR_NEXT(args, 1);
    id2 = SCR_NEXT(args, 2);
    /* gFreeZoneCount is 0x80 (128) when every zone is free: the room has none, so there is nothing to do. */
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    /* Go through the room's zones, one after another ("next"), and look only at those of the kind asked for. */
    z = gZoneList;
    while (z != NULL) {
        if (kind != z->kind) {
            z = z->next;
        } else {
            switch (z->kind) {
            case 0:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 1:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            /* Kind 2 must match both ids. Written this way so it rebuilds the original exactly; the game plays the
               same. match: the kind is tested a second time, as the original does; the test is always true, so the
               lines after it (which would run on into kind 3) are never reached. */
            case 2:
                if (z->kind == 2) {
                    if (z->u.id == id && FIELD(z, s32, 0x50) == id2) {
                        z->on = 0;
                    }
                    z = z->next;
                    break;
                }
                z = z->next; /* never reached; no "break": it would run on into case 3 */
            case 3:
                if (z->u.id == id && (z->unk44 & 1) == id2) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 4:
                if (z->unk44 == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 6:
                if (FIELD(z, s32, 0x54) == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 7:
                if (FIELD(z, s32, 0x70) == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 11:
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            case 13:
                if (z->unk44 == id) {
                    z->on = 0;
                }
                z = z->next;
                break;
            default:
                z = z->next;
                break;
            }
        }
    }
    return 0;
}

/* Script command: adds a number to one of the script's counters (numbers a room's script keeps for its own use, such
   as how many times something has happened; each scenario's script decides what each one counts).

   In: args[0], which counter (0 to 3; File 2: 0 to 7); args[1], the number to add.
   Out: 0. A counter number past the last one is ignored.

   How the games differ: File 2 has eight counters, File 1 four.

   When the game runs it: when the room script reaches this command. It is row 273 of the room script op table
   gScriptOpHandlers in both games.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_add_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    /* A counter number past the last one: do nothing. */
    if (i > VER(3, 7)) {
        return 0;
    }
    gScriptCounters[i] += v;
    return 0;
}

/* Script command: takes a number away from one of the script's counters (the scenario script's own numbers, as in
   script_op_add_counter_four above). The same as that command, with minus for plus.

   In: args[0], which counter; args[1], the number to take away.
   Out: 0.

   How the games differ: File 2 has eight counters, File 1 four.

   When the game runs it: when the room script reaches this command. It is row 274 of the room script op table
   gScriptOpHandlers in both games.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_subtract_counter_four(u32 *args) {
    u32 i = args[0];
    s32 v = args[1];

    /* A counter number past the last one: do nothing. */
    if (i > VER(3, 7)) {
        return 0;
    }
    gScriptCounters[i] -= v;
    return 0;
}

/* Script command: changes the key of the doors with one id (kind-0 zones are doors). You then need that item to open
   them.

   In: args[0], the id; args[1], the item that opens the door (-2: none; the zone keeps it 0x6C bytes in); args[2],
   whether the door on the other side follows this one (one byte, 0x72 bytes in).
   Out: 0.

   How it works, and the five commands below work the same way: the change is made in two places. When the script runs
   for our own player (gScriptOwner is 0), the zones of the room we are in are changed. Then the stored switches of the
   script's room (gPartnerRooms: what the room's offline script file sets up for each room) are changed too; they get
   only the first value, not the second. One exception: when the script runs for our own player and the room we are in
   has no zones at all, the command stops at once and the stored switches are not changed either.

   When the game runs it: when the room script reaches this command. It is word 168 of gScriptOpHandlersPerPlayer
   (two words per command, its function and its settings, so command 84, 0x54) in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 script_op_set_zone_value(u32 *args) {
    s32 id;
    s32 v;
    u8 w;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = SCR_NEXT(args, 0);
    v = SCR_NEXT(args, 1);
    w = SCR_NEXT(args, 2);
    /* Our own player's script: change the live zones. No zones in the room: stop here. */
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->unk6C = v;
                    z->unk72 = w;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    /* The stored switches of the script's room: every kind-0 switch that is on and has this id gets the value. */
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->on != 0 && e->kind == 0 && e->id == id) {
            e->val = v;
        }
    }
    return 0;
}

/* Script command (number 0x59): disarms two sorts of switch zone with one id: kind-3 zones (flag zones) of sub-kind
   (their type within kind 3) 1 or 3, and kind-4 zones (item zones) whose number kept 0x64 bytes into the zone is 1
   (what that number marks is not known yet). The stored switches of kind 3 are switched off as well. You then set
   nothing off by stepping there.

   In: args[0], the id. Out: 0.
   How it works: in two places, as script_op_set_zone_value above explains.

   When the game runs it: when the room script reaches this command. It is word 178 of gScriptOpHandlersPerPlayer
   (two words per command, its function and its settings, so command 89, 0x59) in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 script_op_disarm_switch_zones_b(u32 *args) {
    s32 id;
    Zone *z;
    SglSwitch *e;
    s32 i;

    id = args[0];
    /* Our own player's script: the live zones. */
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 3 && (z->unk44 == 1 || z->unk44 == 3)) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 4 && FIELD(z, s32, 0x64) == 1) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    /* The stored switches of the script's room. */
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 3 && e->id == id && (e->id2 == 1 || e->id2 == 3)) {
            e->on = 0;
        }
    }
    return 0;
}

/* Script command: arms the kind-1 trigger zones with one id, and the stored switches that match.

   In: args[0], the id. Out: 0.
   How it works: in two places, as script_op_set_zone_value above explains.

   When the game runs it: when the room script reaches this command. It is word 182 of gScriptOpHandlersPerPlayer
   (two words per command, its function and its settings, so command 91, 0x5B) in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 script_op_arm_zones_1(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    /* Our own player's script: the live zones. */
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 1) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    /* The stored switches of the script's room. */
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 1 && e->id == id) {
            e->on = 1;
        }
    }
    return 0;
}

/* Script command: disarms the kind-1 trigger zones with one id, and the stored switches that match. The opposite of
   script_op_arm_zones_1 above.

   In: args[0], the id. Out: 0.

   When the game runs it: when the room script reaches this command. It is word 184 of gScriptOpHandlersPerPlayer
   (two words per command, its function and its settings, so command 92, 0x5C) in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 script_op_disarm_zones_1(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    /* Our own player's script: the live zones. */
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 1) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    /* The stored switches of the script's room. */
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if (e->kind == 1 && e->id == id) {
            e->on = 0;
        }
    }
    return 0;
}

/* Script command: arms the kind-0 and kind-2 trigger zones with one id, and the stored switches that match.

   In: args[0], the id. Out: 0.
   How it works: in two places, as script_op_set_zone_value above explains.

   When the game runs it: when the room script reaches this command. It is word 186 of gScriptOpHandlersPerPlayer
   (two words per command, its function and its settings, so command 93, 0x5D) in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 script_op_arm_zones_0_2(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    /* Our own player's script: the live zones. */
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id) {
                    z->on = 1;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    /* The stored switches of the script's room. */
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if ((e->kind == 0 || e->kind == 2) && e->id == id) {
            e->on = 1;
        }
    }
    return 0;
}

/* Script command: disarms the kind-0 and kind-2 trigger zones with one id, and the stored switches that match. The
   opposite of script_op_arm_zones_0_2 above.

   In: args[0], the id. Out: 0.

   When the game runs it: when the room script reaches this command. It is word 188 of gScriptOpHandlersPerPlayer
   (two words per command, its function and its settings, so command 94, 0x5E) in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 script_op_disarm_zones_0_2(u32 *args) {
    s32 id;
    Zone *z;
    s32 i;
    SglSwitch *e;

    id = args[0];
    /* Our own player's script: the live zones. */
    if (gScriptOwner == 0) {
        if (gFreeZoneCount == 0x80) {
            return 0;
        }
        z = gZoneList;
        while (z != NULL) {
            if (z->kind == 0) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else if (z->kind == 2) {
                if (z->u.id == id) {
                    z->on = 0;
                }
                z = z->next;
            } else {
                z = z->next;
            }
        }
    }
    /* The stored switches of the script's room. */
    e = gPartnerRooms[gScriptRoom].sw;
    for (i = 0; i < gPartnerRooms[gScriptRoom].n; i++, e++) {
        if ((e->kind == 0 || e->kind == 2) && e->id == id) {
            e->on = 0;
        }
    }
    return 0;
}
