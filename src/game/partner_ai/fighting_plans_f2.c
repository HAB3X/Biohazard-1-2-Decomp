/* FILE 2 ONLY | game > partner ai > fighting_plans_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partners offline: two helpers for the fight (goal 5,
   Partner_RunFightThink in fighting_plans.c) and the place File 2's partners may go to instead of fighting. You see
   a partner break off a fight and go and stand at a spot in the room.

   Distances are in game units.

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"
#include "enemy_set_routes_f2.h"

typedef struct {
    f32 x, y, z;
} Point3;


/* Every frame of a fight plan: puts on the "target changed" mark (the 2 in aiFlags, the partner's yes-or-no marks)
   when the most dangerous enemy (dangerEnemy) is no longer the one the partner watches, or there is none (0xFF).
   The plan's tasks then end and a new plan is chosen: you see the partner turn to the new threat.
   Name: worked out from what it does.
   How the games differ: File 1's twin is mark_policy_target_changed (fighting_plans.c).
   Games: File 2 only.
   Versions: Japanese. */
void mark_partner_watching_other(DrawObjFull *o) {
    if ((u8)o->dangerEnemy == 0xFF) {
        o->aiFlags |= 2;
    } else if (gEnemyPool[(u8)o->dangerEnemy] != (u8 *)o->watched) {
        o->aiFlags |= 2;
    }
}

/* Whether the partner leaves the fight to go to a place (fight step 4 in Partner_RunFightThink). Answers 1 half the
   time (a 50 per cent chance) when its place timer (the number at 0x106E, which Partner_Restart also sets) has run
   out and a place is near (find_nearest_kind7_zone). The fight sets that timer to 3 to 10 seconds afterwards, so
   this cannot happen again at once.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_007E3A20(DrawObjFull *o) {
    f32 p[4];

    *(Point3 *)p = *(Point3 *)o->pos;
    /* The timer still runs. */
    if (FIELD(o, u16, 0x106E) != 0) {    /* (File 2; object.h has no field there) */
        return 0;
    }
    if (find_nearest_kind7_zone(p) == NULL) {
        return 0;
    }
    return random_number(1) % 100 < 50;
}

/* Whether height y fits zone z: 1 when y is at the zone's top height, up to 200 game units below it, or above it
   but not past the zone's bottom height; else 0. Only find_nearest_kind7_zone uses it, to skip spots on another
   floor. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 ZoneAtHeight(Zone *z, f32 y) {
    s32 r = 0;

    if (z->top > y) {
        if (z->top <= 200.0f + y) {
            r = 1;
        }
    } else if (z->top < y) {
        if (!(z->bottom < y)) {
            r = 1;
        }
    } else {
        r = 1;
    }
    return r;
}

/* The nearest place a File 2 partner may go and stand at: a zone (an area of the room the game marks out) of kind 7
   whose number at 0x4C is 4, switched on, with byte 0x3D at 0, and at pos's height (ZoneAtHeight), within 10000 game
   units. What kind 7 and number 4 stand for beyond "a partner's standing spot" is not known yet. pos is moved to the
   middle of the zone's top (the four corners' average). Answers the zone, or nothing (NULL, pos unchanged). Used by
   the fight (func_007E3A20) and fight action 23 (run_partner_go_to_place_step).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
Zone *find_nearest_kind7_zone(f32 *pos) {
    Zone *z;
    Zone *found = NULL;
    f32 min = 10000;
    Vec3 at;
    Vec3 best;
    f32 d;
#ifndef VERSION_F2_PAL
    f32 *py;
    f32 *pz;
#endif

    best = *(Vec3 *)pos;
    z = gZoneList;
#ifdef VERSION_F2_PAL
#define py (&at.y)
#define pz (&at.z)
#else
    /* Written this way so it rebuilds the original exactly; the game plays the same. Code note: the original keeps
       the places of the centre's height (y) and depth (z) at hand from here and writes them through those. */
    py = &at.y;
    pz = &at.z;
#endif
    /* Every zone of the room: skip the ones that are off, not kind 7 or not of id 4. */
    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (z->unk3D != 0) {
            z = z->next;
            continue;
        }
        if (z->kind != 7) {
            z = z->next;
            continue;
        }
        if (z->unk4C != 4) {
            z = z->next;
            continue;
        }
        /* The middle of its top, and its distance from pos; keep the nearest. */
        if (ZoneAtHeight(z, pos[1])) {
            at.x = (z->corner[0][0] + z->corner[1][0] + z->corner[2][0] + z->corner[3][0]) / 4;
            *py = z->top;
            *pz = (z->corner[0][1] + z->corner[1][1] + z->corner[2][1] + z->corner[3][1]) / 4;
            d = flvecCalcDistance(pos, &at.x);
            if (d <= min) {
                min = d;
                found = z;
                best = at;
            }
        }
        z = z->next;
    }
    *(Vec3 *)pos = best;
    return found;
}
