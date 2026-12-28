// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > not sorted yet > zone_start_reaction_on_touch_f1.c */
/* How a character of File 1 reacts to the zone it touches. */

#include "common.h"
#include "ver.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "gamedecl.h"
#include "vu0.h"
#include "zone_start_reaction_on_touch_f1_decls.h"
#include "enums/actor_type.h"


/* Decides how a player or enemy that touches a room object's zone (kinds 2, 4, 5 and 6; kind 3 does nothing) reacts:
   ladder or door route when motionKind is 0x1A, otherwise a stand position and facing when not walking away.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zone_StartReactionOnTouch(ZoneReact *z) {
    f32 ofs[3];
    f32 dir[3];
    f32 pos[3];
    f32 stand[3];
    Vec3 fwd = D_006D6D80;
    Mat44 m;
    DrawObjFull *o = z->who;

    if (o->type != ACTOR_TYPE_PLAYER && o->type != ACTOR_TYPE_NPC) {
        return;
    }
    if (z->state == 3) {
        return;
    }
    Mtx_SetAngles(0, z->dir, 0, m.m[0]);
    flmatGetTrans(pos, D_00470090.mats[z->model]);
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->motionKind == 0x1A) {
            switch (z->state) {
            case 2:
            case 6:
                return;
            case 4:
                if (is_locally_controlled_actor(o) != 0) {
                    gGame.unk35 = z->id2 | 0x80;
                    gGame.unk37 = 4;
                    gOptions.unk20 = gOptions.scenario;
                    gOptions.nextRoom = z->room2;
                }
                o->doorAction = 0xF;
                o->atDoor = 1;
                o->doorPending = 1;
                return;
            case 5:
                if (is_locally_controlled_actor(o) != 0) {
                    gGame.unk35 = z->id2;
                    gGame.unk37 = 4;
                    gOptions.unk20 = gOptions.scenario;
                    gOptions.nextRoom = z->room2;
                }
                o->doorAction = 0x10;
                o->atDoor = 1;
                o->doorPending = 1;
                return;
            default:
                o->doorAction = 0xE;
                flvecCopy((Vec3 *)o->standPos, (Vec3 *)pos);
                o->standPos[1] = z->unk20[0];
                break;
            }
        } else {
            switch (z->state) {
            case 2:
                flvecApplyMat33(ofs, D_006D77B8, m.m[0]);
                break;
            case 6:
                flvecApplyMat33(ofs, D_006D77D0, m.m[0]);
                break;
            case 4:
                return;
            default:
                flvecApplyMat33(ofs, D_006D77A0, m.m[0]);
                break;
            }
            Vec3_Add(stand, pos, ofs);
            flvecNormalize((Vec3 *)ofs);
            Mtx_SetAngles(0, o->unk92, 0, m.m[0]);
            flvecApplyMat33(dir, &fwd.x, m.m[0]);
            if (flvecInnerProduct((Vec3 *)ofs, (Vec3 *)dir) > 0.0f) {
                return;
            }
            flvecCopy((Vec3 *)o->standPos, (Vec3 *)stand);
            switch (z->state) {
            case 2:
                o->doorAction = 0xD;
                break;
            case 6:
                o->doorAction = 0x16;
                break;
            default:
                o->doorAction = 0xB;
                break;
            }
        }
        break;
    case ACTOR_TYPE_NPC:
        if (o->motionKind == 0x1A) {
            if (z->state == 2) {
                return;
            }
            switch (z->state) {
            case 2:
                return;
            case 4:
                o->doorAction = 0xF;
                o->doorPending = 1;
                return;
            case 5:
                o->doorAction = 0x10;
                o->doorPending = 1;
                return;
            default:
                o->doorAction = 0xE;
                flvecCopy((Vec3 *)o->standPos, (Vec3 *)pos);
                o->standPos[1] = z->unk20[0];
                break;
            }
        } else {
            switch (z->state) {
            default:
                flvecApplyMat33(ofs, D_006D77A0, m.m[0]);
                break;
            case 2:
                flvecApplyMat33(ofs, D_006D77B8, m.m[0]);
                break;
            case 4:
                return;
            }
            Vec3_Add(stand, pos, ofs);
            flvecNormalize((Vec3 *)ofs);
            Mtx_SetAngles(0, o->unk92, 0, m.m[0]);
            flvecApplyMat33(dir, &fwd.x, m.m[0]);
            if (flvecInnerProduct((Vec3 *)ofs, (Vec3 *)dir) > 0.0f) {
                return;
            }
            flvecCopy((Vec3 *)o->standPos, (Vec3 *)stand);
            switch (z->state) {
            default:
                o->doorAction = 0xB;
                break;
            case 2:
                o->doorAction = 0xD;
                break;
            }
        }
        break;
    }
    o->doorPending = 1;
    o->standHeading = z->dir;
    o->doorModel = z->model;
}
