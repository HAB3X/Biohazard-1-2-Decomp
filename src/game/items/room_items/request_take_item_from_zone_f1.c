/* FILE 1 ONLY | game > items > room items > request_take_item_from_zone_f1.c */
/* Sets the pending pick-up and its height band on the character in an item spot. */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "game.h"
#include "item.h"
#include "model.h"
#include "motionm.h"
#include "request_take_item_from_zone_f1_decls.h"


/* Sets the pending pick-up and its height band on the character in an item spot.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void request_take_item_from_zone(void *arg) {
    ItemSpotActor *a;
    DrawObjFull *o;
    s32 i;
    f32 h;

    if (arg == NULL) {
        return;
    }
    o = ((ItemSpotActor *)arg)->who;
    a = arg;
    if (!test_zone_who_matches(a, o)) {
        if (a->msg != 0xFFFF) {
            TimedText_ShowMode0WithPriority(a->msg, 0x3C, 3);
        }
        return;
    }
    o->pickUpAsked = 1;
    o->pickUpItem = a->item;
    h = 0.5f * (f32)(a->bottom + a->top) - o->pos[1];
    for (i = 0; i < 4; i++) {
        if (h < D_006E76E0[i]) {
            break;
        }
    }
    o->pickUpHeight = i;
    if (!Item_CanTake(o->kind, a->item)) {
        o->pickUpAsked = 3;
    }
}
