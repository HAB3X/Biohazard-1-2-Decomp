// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > zone_trigger_f2.c */
/* How File 2 finds the zone someone sets off. */

#include "common.h"
#include "zone_trigger_f2.h"
#include "enums/actor_type.h"
#include "enums/item_id.h"

/* A player's character or an NPC who is dying (status bit 8).
   match: here and below the visitor is read as a Person, which it is only once its type is known. Read as the
   Character it comes in as, or in an inline function, the compiler keeps the values in registers and 9 to 20
   instructions change in number. */
#define IS_DYING_PERSON(o)                                                                      \
    ((((Person *)(o))->type == ACTOR_TYPE_PLAYER || ((Person *)(o))->type == ACTOR_TYPE_NPC) && \
     (((Person *)(o))->status & 8))

/* Sets off the zone of the room that someone stands in, such as a door, a message or an item's place. `way` is how it
   is being set off, and a zone says which way it takes: 2 is an item used on it, which must be the one the
   zone names; 6 one of the four lockpicks; 4 takes ways 0, 2, 4, 5 and 6; way 8 is only for zones of kinds 1, 6 and
   0x84, which way 1 leaves out; any other zone takes its own way alone. A dying person sets off no zone that takes
   ways 0, 2, 4 or 6, except kind 0x80 in way 0. The zone must also hold the place `pos`, from 200 units under its top.
   Of all that fit, the one with the lowest order number is set off.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 way) {
    Zone *z = gZoneList;
    u8 k = way;
    f32 y;
    Zone *best = NULL;
    s32 hit;
    f32 top;

    /* match: every zone passed over steps on by itself; as a for loop, 2 instructions fewer. */
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (z->blocked != 0) {
            z = z->next;
            continue;
        }
        switch (z->forWhom) {
        case 4:
            if (IS_DYING_PERSON(o)) {
                z = z->next;
                continue;
            }
            switch (k) {
            case 4:
            case 6:
            case 5:
            case 2:
            case 0:
                break;
            default:
                z = z->next;
                continue;
            }
            break;
        case 2:
            if (IS_DYING_PERSON(o)) {
                z = z->next;
                continue;
            }
            if (z->forWhom != k) {
                z = z->next;
                continue;
            }
            if (z->itemNeeded != gRoomItems[((Person *)o)->usedSlot].itemId) {
                z = z->next;
                continue;
            }
            break;
        case 6:
            if (IS_DYING_PERSON(o)) {
                z = z->next;
                continue;
            }
            switch (k) {
            case 6:
            case 2:
                break;
            default:
                z = z->next;
                continue;
            }
            if (gRoomItems[((Person *)o)->usedSlot].itemId >= ITEM_LOCKPICK_I &&
                gRoomItems[((Person *)o)->usedSlot].itemId <= ITEM_LOCKPICK_P) {
                break;
            }
            z = z->next;
            continue;
        case 0:
            if (IS_DYING_PERSON(o) && z->kind != 0x80) {
                z = z->next;
                continue;
            }
            if (k != 0) {
                z = z->next;
                continue;
            }
            break;
        case 1:
            if (k == 8) {
                switch (z->kind) {
                case 1:
                case 6:
                case 0x84:
                    break;
                default:
                    z = z->next;
                    continue;
                }
                break;
            }
            switch (z->kind) {
            case 1:
            case 6:
            case 0x84:
                z = z->next;
                continue;
            }
            if (z->forWhom != k) {
                z = z->next;
                continue;
            }
            break;
        default:
            if (z->forWhom != k) {
                z = z->next;
                continue;
            }
            break;
        }
        if (Zone_ContainsCharacter((ActorF2 *)o, (DoorZoneModels *)z, (Vec3 *)pos, r) != 1) {
            z = z->next;
            continue;
        }
        top = z->top;
        y = pos[1];
        hit = 0;
        if (top > y) {
            if (top <= y + 200.0f) {
                hit = 1;
            }
        } else if (top < y) {
            if (z->bottom >= y) {
                hit = 1;
            }
        } else {
            hit = 1;
        }
        if (hit) {
            if (best != NULL) {
                if (best->order > z->order) {
                    best = z;
                }
            } else {
                best = z;
            }
        }
        z = z->next;
    }
    if (best != NULL) {
        best->who = o;
        best->visitorKind = way;
        Zone_RunKindCallback(best);
    }
}
