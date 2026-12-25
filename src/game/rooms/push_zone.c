/* BOTH GAMES | game > rooms > push_zone.c */
/* Pushing a heavy object (a crate, a shelf) across the floor squares of the room: what the push zone round the
   object does when a character touches it. A "zone" is an invisible area of the room that runs a function when a
   character is in it.

   Games: Both games.
   Versions: Japanese. */
#include "push_zone.h"
#include "vu0.h"
#include "enums/actor_type.h"

Vec3 gPushForward = { 0.0f, 0.0f, 1.0f };

/* Each frame a player stands in an object's push zone facing it (within 45 degrees) from a side it can be pushed
   from, counts the frames (up to 0xFF) and remembers which object.
   An enemy in the zone only notes that it touches a push object.
   In: data, the zone.

   Games: Both games.
   Versions: Japanese. */
void Count_PushContact(void *data) {
    Vec3 forward = gPushForward;
    f32 toObject[3];
    f32 world[3];
    Mat44 rot;
    Character *who;
    Zone *z = data;
    ItemObj *object;
    f32 facing;

    who = z->who;
    switch (who->type) {
    case ACTOR_TYPE_PLAYER:
        /* How far the player's facing is from the line to the object (1: straight at it). */
        object = (ItemObj *)z->u.def;
        PointToPoint(toObject, object->pos, who->pos);
        flvecNormalize(toObject);
        Mtx_SetAngles(0, who->rot[1], 0, &rot);
        flvecApplyMat33(world, &forward, &rot);
        facing = flvecInnerProduct(toObject, world);
        if (!(facing < Angle_Cos16(0x2000)) && Grid_IsAtPushSide(who, object->index)) {
            if (who->pushFrames != 0xFF) {
                who->pushFrames++;
            }
            who->pushObject = z->push.id;
        }
        break;
    case ACTOR_TYPE_ENEMY:
        ((Enemy *)who)->touchingPushObject = 1;
        break;
    }
}

/* Asks the character in the push zone to start pushing the zone's object (asked action kind 1), when the object may
   move (File 1: the grid has room; File 2: a push can start from where the character stands), unless it is already
   pushing that object.
   In: data, the zone.

   How the games differ: File 1 asks Grid_HasCapacity, File 2 Grid_CanStartPush; the "pushing" status bit is 0x4000 in
   File 1 and 0x1000000 in File 2.

   Games: Both games.
   Versions: Japanese. */
void Zone_MarkTouchingCharacter(void *data) {
    Character *who;
    Zone *z = data;
    s8 allowed;

    who = z->who;
#ifdef VERSION_F1
    allowed = (s8)Grid_HasCapacity(z->push.id);
#else
    allowed = (s8)Grid_CanStartPush(z->push.id, who->pos, who->kind);
#endif
    if (allowed) {
        if (who->status & VER(0x4000, 0x1000000)) {
            if (who->pushObject == z->push.id) {
                return;
            }
        }
        who->actionAsked = 1;
        who->actionAskedKind = 1;
        who->actionAskedArg = z->push.arg;
        who->pushObject = z->push.id;
    }
}

/* Turns the character to face the object from the side it stands at, when the object can be pushed that way, and
   asks for push action kind 2. Sides: 1 faces heading 0, 2 a quarter turn (0x4000), 4 a half turn, 8 three quarters.
   In: data, the zone.

   How the games differ: File 1 asks Grid_IsPushPathFree, File 2 Grid_CanPushFromCell; the "pushing" status bit is
   0x4000 in File 1 and 0x1000000 in File 2.

   Games: Both games.
   Versions: Japanese. */
void Char_TurnToGridExitSide(void *data) {
    Character *who;
    Zone *z = data;
    f32 out[4];
    s32 side;
    s8 allowed;

    who = z->who;
    if ((who->status & VER(0x4000, 0x1000000)) || who->pushObject != z->push.id) {
        side = Zone_FindFacedBoxSide(who->pos, who->rot[1], z, out) & 0xFF;
#ifdef VERSION_F1
        allowed = (s8)Grid_IsPushPathFree(
            z->push.id, side);
#else
        allowed = (s8)Grid_CanPushFromCell(who->pos, side);
#endif
        if (allowed) {
            who->actionAsked = 1;
            who->actionAskedKind = 2;
            who->pushObject = z->push.id;
            switch (side & 0xFF) {
            case 2:
                who->standHeading = 0x4000;
                break;
            case 8:
                who->standHeading = 0xC000;
                break;
            case 1:
                who->standHeading = 0;
                break;
            case 4:
                who->standHeading = 0x8000;
                break;
            }
        }
    }
}
