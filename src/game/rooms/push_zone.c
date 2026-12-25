/* BOTH GAMES | game > rooms > push_zone.c */
/* Pushing a heavy object (a crate, a shelf) across the floor squares of the room: what the push zone round the
   object does when a character touches it. A "zone" is an invisible area of the room that runs a function when a
   character is in it. A room object has three kinds of zone (Grid_MakeAreas, objects.c), whose functions are the
   rows 1 to 3 of the zone table D_006D6D40 (File 1): the area round it (zone kind 0x81, Count_PushContact), its two
   side areas (0x82, Zone_MarkTouchingCharacter: climbing on) and the area on top of it (0x83,
   Char_TurnToGridExitSide: climbing down). gPushForward is the way a character faces before it is turned (straight
   ahead along z).

   Games: Both games.
   Versions: Japanese. */
#include "push_zone.h"
#include "vu0.h"
#include "enums/actor_type.h"

Vec3 gPushForward = { 0.0f, 0.0f, 1.0f };

/* Each frame a player stands in an object's push zone facing it (within 45 degrees, an eighth of a turn) from a side
   it can be pushed from, counts the frames (pushFrames, up to 255; a plain count, 30 a second) and remembers which
   object (pushObject). The push steps use the count to start a push.
   An enemy in the zone only notes that it touches a push object.
   What the player sees: walking into a box and holding against it starts a push.
   When the game runs it: every frame a character is in the area round a pushable object (zone kind 0x81).
   In: data, the zone.
   Name: worked out from what it does.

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

/* Offers the character in an object's side area a climb onto it: it asks for action kind 1 (actionAskedKind; the
   action button then starts step 0x36, climbing on, Char_CheckActionButton) with the zone's argument, and remembers
   the object, when the object has room for one more on it (File 1: Grid_HasCapacity; File 2: Grid_CanStartPush, which
   also wants the character's square free), unless the character already stands on that object (mark 0x4000 of its
   status in File 1, 0x1000000 in File 2: standing on an object).
   What the player sees: at the side of a box, the action button climbs onto it.
   When the game runs it: every frame a character is in an object's side area (zone kind 0x82).
   In: data, the zone.
   Name: worked out from what it does (first given by a fan's label list; "touching" is the character in the zone).

   How the games differ: File 1 asks Grid_HasCapacity, File 2 Grid_CanStartPush; the "standing on an object" mark is
   0x4000 in File 1 and 0x1000000 in File 2.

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

/* Offers the character on top of an object a climb down: it finds the side of the object the character faces
   (Zone_FindFacedBoxSide: one of four marks), and when the squares beyond that side are free (File 1:
   Grid_IsPushPathFree; File 2: Grid_CanPushFromCell) it asks for action kind 2 (the action button then starts step
   0x37, climbing down) and sets the heading to climb down with (standHeading): side 1 heading 0, 2 a quarter turn
   (0x4000), 4 a half turn (0x8000), 8 three quarters (0xC000). It does this while the character stands on an object
   (mark 0x4000 of its status in File 1, 0x1000000 in File 2), or is in the zone of another object than its own.
   What the player sees: at the edge of a box's top, the action button climbs down that side.
   When the game runs it: every frame a character is in the area on top of an object (zone kind 0x83).
   In: data, the zone.
   Name: worked out from what it does (the exit side is the side it climbs down).

   How the games differ: File 1 asks Grid_IsPushPathFree, File 2 Grid_CanPushFromCell; the "standing on an object"
   mark is 0x4000 in File 1 and 0x1000000 in File 2.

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
