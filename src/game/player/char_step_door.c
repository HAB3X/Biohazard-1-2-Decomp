// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > char_step_door.c */
/* A character going through a door.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "char_step_door.h"

/* The sideways, up and forward part of a vector. match: read through its address, as the original keeps it in a
   register. */
#define X(v) (((f32 *)&(v))[0])
#define Y(v) (((f32 *)&(v))[1])
#define Z(v) (((f32 *)&(v))[2])

/* Gives the gathered move to the model's first bone: to its place now and to the one its animation has, in the
   model's own size.
   Both games. */
#define ROOT(model) ((FlBone *)(model)->unk828)
#define ADD_GATHERED_MOVE(o, model, d) \
    do { \
        d.x = (o)->moveSum[0] * (1.0f / (o)->scale[1]); \
        d.y = (o)->moveSum[1] * (1.0f / (o)->scale[1]); \
        d.z = (o)->moveSum[2] * (1.0f / (o)->scale[1]); \
        ROOT(model)->cur[2][0] += X(d); \
        ROOT(model)->cur[2][1] += Y(d); \
        ROOT(model)->cur[2][2] += Z(d); \
        ROOT(model)->local[3][0] += X(d); \
        ROOT(model)->local[3][1] += Y(d); \
        ROOT(model)->local[3][2] += Z(d); \
    } while (0)

/* Gives back v unchanged. match: it orders the two numbers of a sum.

   Games: Both games.
   Versions: Japanese. */
static inline f32 same(f32 v) {
    return v;
}

/* Clears the animation's own movement of this frame.

   Games: Both games.
   Versions: Japanese. */
static inline void stop_root(DrawObjFull *o) {
    o->rootMove[0] = 0.0f;
    o->rootMove[1] = 0.0f;
    o->rootMove[2] = 0.0f;
}

/* Lets the character stand again, its animation blended in over so many frames.

   Games: Both games.
   Versions: Japanese. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    o->motionKind = 0;
    o->actionFlags &= ~1;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 1;
    o->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    Actor_SetTrackRestartMarks(o);
}

/* Goes through a door: the character gets to the door's spot, plays the door's animation while the door opens, and
   fades out for the room change. Runs every frame while the character is in action 1, step 0x17 (both games' step
   tables; Zone_StepDoor sets it up). You see the character open the door and step through. In: o, the character. Out:
   nothing.
   Name: worked out from what it does.

   Pieces (act[2]): 0     the spot and heading to reach (standPos, standHeading) 1-3   getting there
   (Char_StepToDoorSpot) 4     exactly there; the door's animation (from the table of door actions, by doorAction;
   blended in over 10 sixtieths of a second with the minus sign's other blend style after a side step, else over 2); a
   player leaving its room tells the others; status bit 0x10000 (File 2: 0x2000000) 5, 6  the animation plays, its own
   moves gathered and given to the bones (ADD_GATHERED_MOVE, so the model stays in step with the door); at the door's
   frame (by motion set) the door model's program starts (the door opens); at the "open" frame a player gets its stop
   status; when it ends, the character is moved by the gathered move and fades over 15 frames (at 30 a second) 7
   offline, a player waits for the fade and takes its partner through (Npc_TakePartnerThroughDoor); else it stands
   (blend 20 frames) match: the model is kept in the variable that first holds the answer of Char_StepToDoorSpot, and
   the gathered move is read back through its address, as the original's registers show.

   Games: Both games.
   Versions: Japanese. */
void Char_StepDoor(DrawObjFull *o) {
    f32 m[4][4];
    Vec3 v;
    Vec3 d;
    ObjModel *model;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x38;
        o->startingMotion = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        model = (ObjModel *)Char_StepToDoorSpot(o, 1);
        if (model) {
            o->act[2] = 4;
            o->motionKind = 0xA;
        }
        break;
    case 4:
        o->act[2]++;
        o->motionKind = 0xA;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->rot[1] = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -10.0f);
            break;
        default:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 2.0f);
            break;
        }
        if (o->atDoor != 0 && o->type == ACTOR_TYPE_PLAYER) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= VER(0x10000, 0x2000000);
        break;
    case 5:
        o->act[2]++;
        model = o->model;
        o->moveSum[0] = 0;
        o->moveSum[1] = 0;
        o->moveSum[2] = 0;
        o->moveSum[0] += o->rootMove[0];
        o->moveSum[1] = (f32)o->moveSum[1] + o->rootMove[1];
        o->moveSum[2] = (f32)o->moveSum[2] + o->rootMove[2];
        ADD_GATHERED_MOVE(o, model, d);
        stop_root(o);
        break;
    case 6:
        if (Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].frame[(u8)o->motionGroup], o->motionSpeed)) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (o->type == ACTOR_TYPE_PLAYER &&
            Motion_PassesFrame(o, 0, D_006E78F0[o->doorAction].open, o->motionSpeed)) {
            Char_SetStopStatus(o);
        }
        if ((s8)Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            flmatInit(m);
            Mtx_SetAngles(0, o->rot[1], 0, (Mat44 *)m);
            flvecApplyMat33(&v, o->moveSum, m);
            o->pos[0] += v.x;
            o->pos[1] += Y(v);
            o->pos[2] += Z(v);
            o->act[2]++;
            Char_StartColorFade(o, 0xFF, gOptions.halfRate ? 15 : 30);
            stop_root(o);
        } else {
            model = o->model;
            o->moveSum[0] = same(o->moveSum[0]) + o->rootMove[0];
            o->moveSum[1] = (f32)o->moveSum[1] + o->rootMove[1];
            o->moveSum[2] = (f32)o->moveSum[2] + o->rootMove[2];
            ADD_GATHERED_MOVE(o, model, d);
            stop_root(o);
        }
        break;
    case 7:
        if (is_session_offline() == 1 && o->type == ACTOR_TYPE_PLAYER) {
            if (o->fadeTime == 0) {
                Npc_TakePartnerThroughDoor(o);
            }
        } else {
            stand_again(o, 20.0f);
        }
        break;
    }
}
