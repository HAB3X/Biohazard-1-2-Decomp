// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_falls_and_wall_steps_f2.c */
/* File 2's characters: falling to a hit, collapsing of the virus, turning along a wall, going to a door's spot, and
   starting to pick an item up. */

#include "common.h"
#include "enums/actor_type.h"
#include "char_falls_and_wall_steps_f2.h"

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Falls to the side the hit came from: at no health for good (a computer-run one drops what it holds), else it is
   knocked down.
   File 2 only. */
void Char_FallByHitSide(DrawObjFull *o, s32 now) {
    s16 to = Geom_HeadingTo(o->pos, &((ModelHead *)o->model)->head->pos.x);
    s32 front = (u16)(to - o->rot[1] + 0x4000) < 0x8000;

    if (o->hp == 0 && !(((ActorF2 *)o)->unkBB8 & 0x20)) {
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
            Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
            break;
        case 0x1044:
            Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
            break;
        default:
            or_primary_motion_track_flags_82(o);
            if (front) {
                Char_StartMotion(o, 0x1043, 0.0f, now ? 0.0f : 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, now ? 0.0f : 10.0f);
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
    o->act[3] = now != 0;
    Char_SendUpdate(o, 1);
}

/* Collapses when the virus is at its end: healed for a time in which it can only crawl, knocked down forward or back,
   or left standing. Offline it is the end.
   File 2 only. */
void Player_CollapseOfVirus(DrawObjFull *o, s32 how) {
    o->status &= ~0x48;
    o->status |= 0x20;
    o->deathWait = gOptionsHalfRate[0] != 0 ? 0x4650 : 0x8CA0;
    Char_Heal(o, 5);
    if (is_locally_controlled_actor(o) == 1) {
        ItemMenu_CloseStatus();
    }
    if (is_session_offline() == 1) {
        o->status &= ~0x20;
        o->status |= 0x10000;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        start_step(o, 4, 0);
        Char_SendUpdate(o, 1);
        Char_DropHeldItems(o, 0);
        return;
    }
    Player_SetHealthClass(o);
    ((ActorF2 *)o)->unkBB3 = 2;
    switch ((u8)how) {
    case 0:
        start_step(o, 3, 0x11);
        break;
    case 1:
        start_step(o, 3, 0x10);
        break;
    case 2:
    default:
        o->motionKind = 0;
        ((ActorF2 *)o)->unk544 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
    Char_SendUpdate(o, 1);
    Char_DropHeldAndSetFlag400(o);
}

/* Motion kind 0x31: turns to the left or right along a wall; stops for a wall on that side, or goes on past the end of
   it.
   File 2 only. */
void Char_StepTurnAlongWall(DrawObjFull *o) {
    o->moveFlags |= 0x17;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x31;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &D_0071DD10[o->act[1] == 0x82 ? 2 : 3]);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f);
        switch (Char_FindSideOfRoomModel(o, o->act[1] == 0x82 ? 0xC000 : 0x4000)) {
        case 0:
            break;
        case 4:
            break;
        case 1:
        case 3:
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            break;
        case 2:
            if (Char_LookUpMotionVariantEntry(o, 0x304) != 0 || Char_LookUpMotionVariantEntry(o, 0x311) != 0) {
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
            } else {
                start_step(o, 1, 0x80);
                Char_SendUpdate(o, 1);
            }
            break;
        }
        break;
    }
}

/* Motion kind 0x33: goes to the spot of a door or thing and plays the motion of the action, the second set for a
   condition of 2.
   File 2 only. */
void Char_StepToSpotAndPlay(DrawObjFull *c) {
    ActorF2 *o = (ActorF2 *)c;
    u16 row;
    u16 add;
    MotRef *m;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        c->moveStart[0] = o->standPos[0];
        c->moveStart[2] = o->standPos[2];
        c->moveStart[1] = o->pos[1];
        c->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        row = o->act[1] == 0x8E ? 0 : 5;
        row += (u16)(o->unkBB2 == 2 ? 3 : 0);
        Char_StartMotionRef(c, 0.0f, 20.0f, &D_006DC270[row]);
        Actor_SetTrackRestartMarks(o);
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0x8E ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* Starts picking an item up, by hand height or from another's hands. Returns 1 when it cannot.
   File 2 only. */
s32 Char_StartPickUpItem(DrawObjFull *o, s32 item) {
    f32 y;
    u32 i;
    ItemPlace *m;

    if (gRoomItems[(u8)item].active == 0) {
        return 1;
    }
    if (Char_IsBusyForItem(o, item) != 0) {
        return 1;
    }
    o->motionKind = 9;
    start_step(o, 1, 0x16);
    o->pickUpItem = item;
    if (D_003967F8[(u8)item].v != 0) {
        o->pickUpHeight = 2;
    } else {
        m = D_003967EC[(u8)item].v;
        if (m != NULL && m->unk220 == 0) {
            y = m->y - o->pos[1];
        } else {
            y = gRoomItems[(u8)item].pos[1] +
                (D_006EF0A0[(s8)gRoomItems[(u8)item].unk2C].b + D_006EF0A0[(s8)gRoomItems[(u8)item].unk2C].a) / 2 -
                o->pos[1];
        }
        if ((((ActorF2 *)o)->unkBB8 & 8) && y > D_00728E70[0]) {
            return 1;
        }
        for (i = 0; i < 4; i++) {
            if (y < D_00728E70[i]) {
                break;
            }
        }
        o->pickUpHeight = i;
    }
    return 0;
}
