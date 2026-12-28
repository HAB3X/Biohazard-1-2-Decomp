/* FILE 1 ONLY | game > player > push and scripted > get_revived_f1.c */
/* A character getting up after a partner's help (File 1). */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "game.h"
#include "savedtarget.h"
#include "relation.h"
#include "room.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"
#include "get_revived_f1_decls.h"
#include "enums/actor_type.h"
#include "enums/condition.h"

/* Gets up after a partner's help: a dying character (status 8) becomes danger and, at 0 health, gets 10 to 19 back;
   the local player counts it in D_0038968C and logs event 0xE with the helper's character. Then plays the motion
   D_006DC328 of action 0x3B and returns to the idle state.
   File 2 clears other status bits, logs the revived character's own code, can hold the camera longer, and picks
   entry 8 or 1 of its motion table.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StepGetRevived(DrawObjFull *o) {
    DrawObjFull *link;

    link = Char_GetLinked(o);
    o->moveFlags |= 0x1C;
    o->actionFlags &= ~1;
    if (o->status & 8) {
        o->status &= ~VER(0x18, 0x8);
        o->condition = CONDITION_DANGER;
        o->prevCondition = CONDITION_DANGER;
        if (o->hp == 0) {
            Char_ChangeHealthIfOurs(o, random_number(1) % 10 + 10, 1);
            if (is_locally_controlled_actor(o) == 1) {
                D_0038968C[0]++;
                if (link != NULL && link->type == ACTOR_TYPE_PLAYER) {
#ifdef VERSION_F2
                    /* File 2 logs the revived character's own code */
                    Log_EventRecordWithValues(0xE, (u16)(((o->character & 0xF) << 12) | (o->npcModel & 0xFFF)), 0);
#else
                    Log_EventRecordWithValues(0xE, link->character, 0);
#endif
                }
            }
        }
    }
    if (Char_TakeMotionChange(o)) {
        o->status &= ~VER(0x80000, 0x8000000);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->status &= ~VER(0x80000, 0x8000000);
#ifdef VERSION_F2
        if (o->act[3] == 1) { /* File 2 holds the camera longer for this kind */
            o->unk31[1] = gOptions.halfRate ? 30 : 60;
        }
#endif
        break;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 picks entry 8 of the table when act[3] is set, else entry 1 */
        Char_StartMotionRef(o, 0.0f, 20.0f, D_0071DE40 + (o->act[3] ? 8 : 1) * 8);
#else
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC328);
#endif
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->status &= ~VER(0x80000, 0x8000000);
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    }
}
