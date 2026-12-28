/* FILE 1 ONLY | game > player > hurt > char_step_zero_hp_crawl_f1.c */
/* How a character of File 1 goes down when its health runs out. */

#include "common.h"
#include "game.h"
#include "char_step_zero_hp_crawl_f1_decls.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

/* Goes down with no health left and lies there: action 4, step 0. Plays the fall for the character's condition, then
   lies on its front or back, whichever way it fell (act[3] 0 or 1). An NPC or a computer partner offline drops what it
   holds and goes straight to its final pose (step 1). A player lies until the wait is over or the virus gauge is full
   (Char_EnterDownOrDead), or, with status bit 0x800 or 0x40000000, drops what it holds and dies (step 4).
   Name: File 2's copy of the same function has it (fall_and_collapse_steps_f2.c).
   Games: File 1 only.
   Versions: Japanese. */
void Char_StepCollapse(DrawObjFull *o) {
    u8 condition = o->condition;
    f32 len;

    if (o->status & 8) {
        condition = 3; /* zero */
    }
    o->moveFlags |= 0x18;
    o->noHitTimer = NO_HIT_FOREVER;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible == 0) {
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->startingMotion = 1;
        o->status |= 0x20;
        Char_SaveStart(o);
        set_head_node_height_by_mode(o, 0);
        Player_StartVibration(o, 4);
        o->hp = 0;
        /* fallthrough */
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        if (o->status & 0x18) {
            o->act[3] = 0;
            Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
        } else {
            switch (o->motion) {
            case 0x1043:
                o->act[3] = 0;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            case 0x1044:
                o->act[3] = 1;
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            default:
                o->act[3] = 0;
                switch (condition) {
                case CONDITION_FINE:
                case CONDITION_CAUTION:
                    Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                    break;
                case CONDITION_DANGER:
                    Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                    break;
                case 3: /* zero */
                    Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                    break;
                }
                break;
            }
        }
        o->actionFlags |= 1;
        o->tilt = 0.0f;
        if (gOptions.halfRate) {
            len = o->motionTracks[0].endFrame / 2.0f;
        } else {
            len = o->motionTracks[0].endFrame;
        }
        o->tiltStep = 1.0f / len;
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 10;
        }
        break;
    case 10:
        o->act[2]++;
        o->motionKind = 0xA0;
        o->startingMotion = 1;
        Char_SaveStart(o);
        set_head_node_height_by_mode(o, 0);
        o->status |= 0x20;
        o->hp = 0;
        or_primary_motion_track_flags_82(o);
        if ((u16)(Geom_HeadingTo(o->pos, ((TerminalModelView *)o->model)->bone21->trans) - o->rot[1] + 0x4000) <
            0x8000) {
            Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            o->act[3] = 0;
        } else {
            Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            o->act[3] = 1;
        }
        Actor_SetTrackRestartMarks(o);
        /* 2 frames with an empty virus gauge, else 1 */
        o->collapseWait = (u32)(1.0f + (1.0f - Player_GetVirusPercent() / 100.0f));
        if (o->type == ACTOR_TYPE_NPC) {
            o->status |= 0x60;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            start_step(o, 4, 1);
        }
        if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc != 0) {
            o->status |= 0x60;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            start_step(o, 4, 1);
        }
        break;
    case 11:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->status & 0x40000800) {
            o->status |= 0x120;
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            start_step(o, 4, 4);
            Char_SendUpdate(o, 1);
        } else {
            if ((u32)o->virus >= gVirusMax[o->character]) {
                o->collapseWait = 0;
            }
            if (o->collapseWait == 0) {
                Char_EnterDownOrDead(o, o->act[3]);
            } else {
                o->collapseWait--;
            }
        }
        break;
    }
}
