// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > items > inventory > item_record_combine_in_file_f1.c */
/* One function of File 1: Item_RecordCombineInFile. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "shot.h"
#include "options.h"
#include "item_record_combine_in_file_f1_decls.h"
#include "enums/character.h"


/* Records a combination in the player's file (the game's log of what each player did; Log_EventRecordWithValues),
   for the ones the file lists.

   Not finished: this C does not rebuild the original yet (the original reaches its list of item cases with a
   slightly different instruction), so the build uses the original's machine code.
   When the game runs it: after Item_Combine combined two items.
   In: kind, the combination kind; arg, the item made; x, the item that went in (for George's medicines); o, the
   character. Out: nothing. Only the player at this machine records anything.
   George (kinds 15 and 16) records each medicine he mixes, one event each: 19 recovery medicine, 20 antidote, 21
   hemostat, 22 large recovery medicine, 23 antivirus, 24 large antivirus (0x13-0x18). David (kinds 17-19) records each
   weapon he makes: 26 spear, 27 flame spray, 28 hammer, 29 a handgun (handgun or handgun SG), 30 shotgun
   (0x1A-0x1E). Anyone making the firebomb (kinds 9 and 10) records event 25 (0x19).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Item_RecordCombineInFile(s32 kind, s16 arg, s16 x, DrawObjFull *o) {
    u8 c;

    if (is_locally_controlled_actor(o) == 0) {
        return;
    }
    c = o->character;
    if (c == CHARACTER_GEORGE && (kind == 15 || kind == 16)) {
        switch (arg) {
        case 0x136:
            Log_EventRecordWithValues(0x13, (u16)x, 0);
            break;
        case 0x13A:
            Log_EventRecordWithValues(0x14, (u16)x, 0);
            break;
        case 0x137:
            Log_EventRecordWithValues(0x15, (u16)x, 0);
            break;
        case 0x13B:
            Log_EventRecordWithValues(0x16, (u16)x, 0);
            break;
        case 0x13C:
            Log_EventRecordWithValues(0x17, (u16)x, 0);
            break;
        case 0x13D:
            Log_EventRecordWithValues(0x18, (u16)x, 0);
            break;
        }
    } else if (c == CHARACTER_DAVID && (kind == 0x11 || kind == 0x12 || kind == 0x13)) {
        switch (arg) {
        case 0x71:
            Log_EventRecordWithValues(0x1A, 0, 0);
            break;
        case 0x1D:
            Log_EventRecordWithValues(0x1B, 0, 0);
            break;
        case 0x73:
            Log_EventRecordWithValues(0x1C, 0, 0);
            break;
        case 0:
        case 1:
            Log_EventRecordWithValues(0x1D, 0, 0);
            break;
        case 0xB:
            Log_EventRecordWithValues(0x1E, 0, 0);
            break;
        }
    } else if (kind == 9 || kind == 10) {
        switch (arg) {
        case 0x72:
            Log_EventRecordWithValues(0x19, 0, 0);
            break;
        }
    }
}
