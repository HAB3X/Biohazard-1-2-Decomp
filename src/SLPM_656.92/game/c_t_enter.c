#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"

void Char_SaveStart(DrawObjFull *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o);
s32 check_inventory_content_198_and_remove_inactive_first_match(DrawObjFull *o);

/* Everyone has seen the message to its end (offline: we have). */
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o) {
    switch (FIELD(o, u8, 0xBB0)) {
    case 0:
        o->act[0] = 2;
        o->act[1] = 0x1E;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 1:
        o->act[0] = 2;
        o->act[1] = 0x1F;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 2:
        o->act[0] = 2;
        o->act[1] = 0x20;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 3:
        o->act[0] = 2;
        o->act[1] = 0x21;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 4:
        if (check_inventory_content_198_and_remove_inactive_first_match(o)) {
            o->act[0] = 2;
            o->act[1] = 0x22;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 5:
        o->act[0] = 2;
        o->act[1] = 0x23;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 6:
        o->act[0] = 2;
        o->act[1] = 0x24;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->act[3] = 0;
        return 1;
    case 7:
        o->act[0] = 2;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}
