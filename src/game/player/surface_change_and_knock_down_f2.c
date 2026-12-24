// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > surface_change_and_knock_down_f2.c */
/* A character's step after the surface under it changes, and being knocked down. File 2's copies. */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "face_bones.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "surface_change_and_knock_down_f2_decls.h"
#include "enums/actor_type.h"

/* Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A
   bit 1) whose step is in the other floor's table takes the same step from this one's (set 1 on
   kind 3). Stepping onto kind 3 with no such step starts step 0's; when hit (0xBA0 0x88) it goes
   back to where it was instead.
   File 2 has 12 steps a set and does not step back onto its old spot for status bits 0x88.
   File 2 only. */
void func_00639F40(void *enemy) {
    DrawObjFull *o = (DrawObjFull *)enemy;
    Vec3 p;
    u8 kind;
    u8 was;
    u8 i;

    if (!(o->moveFlags & 2) && o->act[0] == 1) {
        p = *(Vec3 *)o->pos;
        p.y += 50.0f;
        was = o->floorKind;
        Coll_GetFloorHeight(&p.x, &kind, 0xFF);
        switch (was) {
        case 2:
        case 0:
        case 1:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            case 3:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            case 3:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            }
        }
    }
}

/* File 2's knock-down (0x0063C500): Char_KnockDown with a second argument. When it is set the motion starts with no
   blend, and act[3] keeps whether it was. "Out" is status 0x20 here.
   File 2 only. */
void func_0063C500(DrawObjFull *o, s32 quick) {
    s32 front = (u16)((s16)Geom_HeadingTo(o->pos, ((FlBone **)((Slot1468 *)o->model)->blockTable)[21]->world[3]) -
                      o->unk92 + 0x4000) < 0x8000;

    if (o->hp == 0 && !(o->status & 0x20)) {
        if (o->type == ACTOR_TYPE_NPC) {
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            Char_PickEndAction(o, 10);
        }
        switch (o->motion) {
        case 0x1043:
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        case 0x1044:
            Actor_AdvanceMotionTracks(o, 1.0f);
            break;
        default:
            or_primary_motion_track_flags_82(o);
            if (front) {
                Char_StartMotion(o, 0x1043, 0.0f, quick ? 0.0f : 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, quick ? 0.0f : 10.0f);
            }
            break;
        }
    } else {
        o->act[0] = 3;
        o->act[1] = front ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    o->act[3] = quick != 0;
    Char_SendUpdate(o, 1);
}
