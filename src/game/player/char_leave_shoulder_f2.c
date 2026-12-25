// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_leave_shoulder_f2.c */
/* A File 2 character that comes down from a shoulder. */

#include "common.h"
#include "enums/actor_type.h"
#include "char_leave_shoulder_f2.h"

/* Has the character stand again.
   File 2 only. */
static inline void Char_StandUp(ActorF2 *o) {
    o->motionKind = 0;
    o->unk544 &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion((DrawObjFull *)o, 0x2050, 0.0f, 10.0f);
    Actor_SetTrackRestartMarks(o);
}

/* Comes down from the shoulder of the one who carried it, with some health when it had none, and stands.
   Runs as entry 173 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_StepComeOffShoulder(ActorF2 *o) {
    ActorF2 *other = (ActorF2 *)Char_GetLinked(o);

    o->moveFlags |= 0x1C;
    o->unk544 &= ~1;
    if (o->unkBB8 & 8) {
        o->unkBB8 &= ~8;
        o->unkBB2 = 2;
        o->unkBB3 = 2;
        if (o->hp == 0) {
            Char_ChangeHealthIfOurs(o, (s16)(random_number(1) % 10 + 10), 1);
            if (is_locally_controlled_actor(o) == 1) {
                D_0038AE0C[0]++;
                if (other != NULL && other->type == ACTOR_TYPE_PLAYER) {
                    Log_EventRecordWithValues(14, ((o->set & 0xF) << 12) | (o->unkBC8 & 0xFFF), 0);
                }
            }
        }
    }
    if (Char_TakeMotionChange(o)) {
        o->unkBB8 &= ~0x8000000;
        Char_StandUp(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3B;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        o->unkBB8 &= ~0x8000000;
        if (o->act[3] == 1) {
            o->noHitTimer = gOptions.halfRate ? 30 : 60;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef((DrawObjFull *)o, 0.0f, 20.0f, (MotRef *)&gShoulderPartnerMotions[o->act[3] ? 8 : 1]);
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unkBB8 &= ~0x8000000;
        Char_StandUp(o);
        break;
    }
}
