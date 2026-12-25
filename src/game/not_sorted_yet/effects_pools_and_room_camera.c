/* BOTH GAMES | game > not sorted yet > effects_pools_and_room_camera.c */
/* Effects, the shot pool, the room camera's special views and small character actions. A catch-all file whose subjects
 * are not split yet.
 *
 * The room camera's override (RoomCamera_UpdateOverride, once a frame) has five kinds: 1 follow a character using an
 * item, 2 look through a door (RoomCamera_RunItemOrDoorView runs both), 3 and 4 a timed forced camera, 5 a task with
 * four values (Camera_AskForKind5View).
 *
 * Other groups: effects (those that spawn the scenario 1 room effects, end the flagged ones, show one after a delay,
 * and find the first of a kind); the joint effect (JointEffect_Update, JointEffect_UpdateParts); shots (Shot_Alloc,
 * Shot_HideAndFree, Shot_ShowOnFirstFrame); character actions that
 * start or play a short motion (Char_StartStepD9 and its kin, Char_PlayShortMotionThenStand, the one that walks to a
 * door's spot, Char_StartPush); the sliding model (SlidingModel_Update, SlidingModel_FinishCycle); and zone functions
 * (Zone_SetRoomBitOnEntry, Zone_SetOrClearRoomBit, Zone_TurnOff).
 *
 * Games: Both games.
 * Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "shot.h"
#include "actor_step.h"
#include "cam_height_step.h"
#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "zombie_f1.h"
#include "prompt_wait_step.h"
#include "game_setup.h"
#include "regis_licker.h"
#include "room_model_turn.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_placement_decls.h"
#include "alpha_hunter_actions.h"
#include "game_partner_ai_decls.h"
#include "and_scripted_tilt_and_turn_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "effects_pools_and_room_camera_decls.h"
#include "enums/condition.h"
#include "enums/actor_type.h"
#ifdef VERSION_F2
#include "effects_pools_and_room_camera_f2_names.h"
#endif

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern void *D_0023BD48;
extern void *D_0023BD4C;
extern u8 *gScreenWorkMem[];
extern Obj250L *gRoomModelList;
extern void (*D_006D5680[])(DrawObjFull *o);
extern u8 D_003AEF52[];
extern u8 D_003AEF75[];
void Shot_Free(void *p);
s32 Effect_UpdateOnJoint(DrawObjFull *o);
void Task_FlickerThenFadeLight();
void Job_SetStepOfOwnJob(DrawObjFull *o, s32 cat, u8 phase);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Effect_SpawnRoom17Scrollers(void);
void JointEffect_FadeOutWhenOwnerGone(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);

typedef struct Rec40 {
    struct Rec40 *next; /* 0x00 */
    struct Rec40 *prev; /* 0x04 */
    u8 pad[0x38];
} Rec40;

/* The six phase handlers, copied to a local array by the original (D_006D5FF0 is the data the compiler made for its
   initialiser). */
typedef struct {
    void (*f[6])(Thing *t);
} Phase6;
extern s16 D_0023BD98;      /* how many 0x40-byte records are free */
extern Rec40 *D_0023BD9C;   /* the list's back */
extern Rec40 *D_0023BDA0;   /* its front */
extern Rec40 *D_00386750[]; /* the free ones */
extern Shot *gShotLast;    /* the last shot */
extern Shot *gShotFirst;    /* the first */
extern Shot *gFreeShotStack[];
extern Shot gShots[];
extern Phase6 D_006D5FF0;
extern void (*D_006D5E70[])(Job *j, DrawObjFull *p);
extern u8 D_0048C019[];
extern u8 gCharacterModelSlots[];
s32 Player_IsBusy(void);
#ifdef VERSION_F2
s32 func_0058EBD0(void);
#endif

typedef struct {
    u8 unk0[2];
    s8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05: the entry running (0xFF: none) */
    u16 timer;          /* 0x06: 0xFFFF, 0xFFFE: no count-down */
    u8 unk8[0x24 - 8];
    u8 player;          /* 0x24 */
    s8 mode;            /* 0x25 */
    u8 unk26;
    u8 unk27;           /* 0x27 */
    u8 unk28[4];
    s16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    f32 unk30;          /* 0x30 */
    struct {
        s8 active;      /* 0x00 */
        u8 unk1[0x198 - 1];
    } entries[1];       /* 0x34 */
} ItemUse;

/* The camera task that follows a player while it uses an item. */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04: 1 behind our player, 2 at the door it went through */
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[0x30 - 9];
    f32 m[16];          /* 0x30: (kind 1) the player's turn when it started, inverted */
    f32 at[3];          /* 0x70: (kind 1) what the camera looked at then */
} CamFollow;

typedef struct {
    u8 unk0[0x54];
    s32 unk54;          /* 0x54: which view (D_006D7A60, D_006D7A90) */
} DoorDef;

extern ItemUse gRoomCameras;
extern u8 D_00470090[];

void RoomCamera_RunItemOrDoorView();
void Task_PlaceDoorLight(void);
s32 Room_FindModelIndex(u8 door);
void *Zone_FindDoor(u8 id);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

#ifdef VERSION_F2
extern f32 D_00249800; /* (kind 2) the eye's height over the player's scale (95 in File 1; in danger D_00249804) */

extern f32 D_00249804;
#endif

#ifdef VERSION_F2
extern u16 D_24980A;
#endif
s32 Char_TooBusyToUseItem(DrawObjFull *o, u8 item);
void Zombie_SetWait();
void Enemy_Wither(Thing *t);
void Enemy_StartReactionTimerAtStep(Thing *t, u8 motion);

/* Makes the room effects of scenario 1's room 23 (mode 0: Effect_SpawnRoom17Scrollers) or room 20 (mode 1:
   Effect_SpawnRoom14Followers). The room script op and the event scenes (Msg_RunEffects) start them.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Room_StartEffectSet(s32 mode) {
    switch (mode) {
    case 0:
        Effect_SpawnRoom17Scrollers();
        break;
    case 1:
        Effect_SpawnRoom14Followers();
        break;
    }
}

/* Sends every room effect with the end flag (0x20000) to its last step (2), so it goes away. The room script op that
   ends effects calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effects_EndFlaggedEffects(void) {
    Obj250L *p;

    for (p = gRoomModelList; p != NULL; p = p->next) {
        if (p->flags & 0x20000) {
            p->act[0] = 2;
        }
    }
}

/* Each frame of an effect waiting to appear: counts its wait (timer0, frames, 30 a second) down, then shows it and runs
   its first moving step (step 2).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Effect_WaitThenShow(DrawObjFull *o) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the s16 temporary gives
       the original's sign re-extension of the decremented halfword. */
    s16 n = o->timer0 - 1;

    o->timer0 = n;
    if (n < 0) {
        o->act[0] = 2;
        o->visible = 1; /* drawn */
        Effect_UpdateRoomMotionTrack(o);
    }
}

/* Puts the character in action 1, step 0xD9 and saves where it starts (what the step does is not known yet). The game
   runs it from an action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStepD9(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xD9);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Puts the character in action 1, step 0xDA, saves where it starts and tells the other players' machines (update kind
   3). The game runs it from an action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStepDASynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDA);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Puts the character in action 1, step 0xDB and saves where it starts (what the step does is not known yet). The game
   runs it from an action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStepDB(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDB);
    Char_SaveStart(o); /* remember where it stands as this begins */
}

/* Puts the character in action 1, step 0xDC, saves where it starts and tells the other players' machines (update kind
   3). The game runs it from an action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStepDCSynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDC);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Puts the character in action 1, step 0xDF, saves where it starts and tells the other players' machines (update kind
   3). The game runs it from an action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStepDFSynced(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xDF);
    Char_SaveStart(o); /* remember where it stands as this begins */
    Char_SendUpdate(o, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Every frame of a short action: plays the animation D_0023A7D0 with no blend, waits for it to end, then stands the
   character (the standing animation blended in over 10 frames). Others see motion kind 0x26. The game runs it from an
   action table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_PlayShortMotionThenStand(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x26; /* what others see it doing: number 0x26 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->act[2]++; /* on to the next piece */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D0);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Every frame of an action at a door: walks the character to its spot in front of the door (Char_StepToDoorSpot), plays
   the animation D_0023A7D8 there, then stands it. Others see motion kind 0x35. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_WalkToDoorSpotThenPlayMotion(DrawObjFull *o) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, it moves as far as its animation
       does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x35; /* what others see it doing: number 0x35 (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 0);
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_0023A7D8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    }
}

/* Every frame of an action at a spot (others see motion kind 0x10): walks the character there (unless it is within 40
   game units), slides it into place over 10 frames (a third of a second) while animation D_006D54D0 plays, plays
   D_006D54E0 and holds it for 217 frames (about 7 seconds), then plays D_006D54F0 and stands. Starting the hold puts on
   player flag unkAD6 (when below 0x200) for this console's player. Told to change its animation, it stands at once. The
   game runs it from an action table.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_WalkToSpotThenHoldMotionWithFlag(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    /* for this frame: walls do not stop it, nothing can hit it, it moves as far as its animation does, flag 0x10 (not
       known yet) */
    o->moveFlags |= 0x1D;
    o->unk31[1] = 0xFF;
#ifdef VERSION_F2
    o->status |= 0x800;
#endif
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x10; /* what others see it doing: number 0x10 (not named yet) */
        o->unkD10[0] = 1;
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 2;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 2;
        }
        break;
#ifdef VERSION_F2
    case 2:
        o->act[2]++; /* on to the next piece */
        Char_StartMotion(o, 0x2051, 0.0f, ((ActorF2 *)o)->unkBB2 == 2 ? -16.0f : -8.0f);
        break;
    case 3:
        if (((ActorAltF2 *)o)->unk1F1 & 0x10) {
            o->act[2]++;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
#endif
    case VER(2, 4):
        o->act[2]++;
        o->motionKind = 0x10; /* what others see it doing: number 0x10 (not named yet) */
        o->motionSpeed = 1.0f; /* animations play at normal speed */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, VER(10.0f, -8.0f), D_006D54D0);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((void **)((Slot1468 *)o->model)->blockTable)[1]);
        flvecRotY(v, VER(D_00239D30, kGpTwoPi) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case VER(3, 5):
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case VER(4, 6):
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 4.0f, VER(D_006D54E0, D_006D54D0 + (o->act[3] != 0 ? 2 : 1) * 8));
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (*(u16 *)o->unkAD6 < 0x200 && o->kind == gGamePlayerNo[0]) {
            PlayerFlag_Put(*(u16 *)o->unkAD6, 1, o->kind);
        }
        o->timer0 = gOptions.halfRate ? 0xD9 : 0x1B2;
        break;
    case VER(5, 7):
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        if (o->timer0-- == 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case VER(6, 8):
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case VER(7, 9):
        o->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 4.0f, D_006D54F0);
        break;
    case VER(8, 10):
        if (Actor_AdvanceMotionTracks(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case VER(9, 11):
    case 0xFF:
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, VER(10.0f, -8.0f));
        Actor_SetTrackRestartMarks(o);
        break;
    }
}

/* Returns the room model number for entry id (below 16) of the room data's first table; 0 for a higher id. The
   Leechman's door test and the room script ops that show or hide room parts use it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Room_ModelOfTableEntry(u8 id) {
    if (id >= 16) {
        return 0;
    }
    return (*(u8 **)(gScreenWorkMem[0] + 0x8000))[id];
}

/* A new (cleared) shot with its place in the pool, put last in the list, or first when last is 0; NULL when none is
   free. A shot is the short-lived object of an attack (a bullet, a swing); the shot makers (Shot_Create and others)
   call this.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Shot *Shot_Alloc(s32 last) {
    Shot *t;

    if (gFreeShotCount == 0) {
        return NULL;
    }
    gFreeShotCount--;
    t = gFreeShotStack[gFreeShotCount];
    memset(t, 0, sizeof(Shot));
    t->index = (u32)((u8 *)t - (u8 *)gShots) / sizeof(Shot);
    if (gShotFirst == NULL) {
        gShotLast = t;
        gShotFirst = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = gShotFirst;
        t->prev = NULL;
        gShotFirst->prev = t;
        gShotFirst = t;
    } else {
        t->next = NULL;
        t->prev = gShotLast;
        gShotLast->next = t;
        gShotLast = t;
    }
    return t;
}

/* Hides a shot (active and visible off) and gives it back to the free shots. The shot and effect tasks call it at their
   end.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Shot_HideAndFree(u8 *w) {
    w[0] = 0;
    w[1] = 0;
    Shot_Free(w);
}

/* The first frame of a shot's object (Shot_Update): shows it; later frames do nothing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Shot_ShowOnFirstFrame(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1; /* drawn */
        break;
    case 1:
        break;
    }
}

/* Ends the fade of a joint effect when its owner is gone (JointEffect_FadeOutWhenOwnerGone), then runs the effect's
   step. Each frame of an effect stuck to a character's joint (Effect_InitOwnerEffect makes it); the step comes from
   D_006D5680.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void JointEffect_Update(DrawObjFull *o) {
    JointEffect_FadeOutWhenOwnerGone(o);
    D_006D5680[o->act[0]](o);
}

/* Updates the parts of an effect on a joint and moves it to its last step once they are through. The game runs it from
   an effect table.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void JointEffect_UpdateParts(DrawObjFull *o) {
    if (Effect_UpdateOnJoint(o)) {
        o->act[0] = 3;
    }
}

/* A control check for step 8 of action 2 (holding an item ready): answers 1 when the player character steps into a zone
   or goes idle (Char_CheckZonesAndIdle), else 0. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ItemStep8ZoneCheck(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* The same check as Char_ItemStep8ZoneCheck, for step 12 of action 2. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ItemStep12ZoneCheck(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    return 0;
}

/* Finds which of a character's four item places holds a given item with the smallest count (mode 0) or the largest
   (mode 1), leaving out counts of 0; returns 0xFF when none does. Char_FindItemPlaceForUse uses it to pick which of
   several stacks of one item to use.
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: `q >= bestq` for the maximum
   search (the compare lands in v1, not $at).
   Games: Both games.
   Versions: Japanese. */
u8 Char_FindItemPlaceByCount(DrawObjFull *o, u8 mode, u16 id) {
    u16 q;
    u8 slot;
    ItemSlot *e;
    u8 best = 0xFF;
    u8 i;
    u16 bestq = 0xFFFF;

    switch (mode) {
    case 0:
        break;
    case 1:
        bestq = 0;
        break;
    }
    for (i = 0; i < 4; i++) {
        slot = o->items[i];
        if (slot != 0) {
            e = &gRoomItems[slot];
            if (id == e->itemId) {
                switch (mode) {
                case 0:
                    q = (u16)e->count;
                    if (!(q > bestq) && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                case 1:
                    q = (u16)e->count;
                    if (q >= bestq && q != 0) {
                        bestq = q;
                        best = i;
                    }
                    break;
                }
            }
        }
    }
    return best;
}

/* Tells whether another active player is in action 1, step 0xC5 or 0xC8; always 0 for a job whose first argument is 10.
   Job_End uses it, so a job does not end while another player is in one of those steps.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Job_IsOtherPlayerInStepC5OrC8(Job *j, DrawObjFull *self) {
    DrawObjFull *p;

    if (j->args[0] != 0xA) {
        for (p = gPlayers; p < (DrawObjFull *)gCharacterModelSlots; p++) {
            if (p == self) {
                continue;
            }
            if (p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Runs a pose job's step; the job is cut short when the control lock is set. Each frame of a pose job (a job that holds
   a character in a pose). The control lock test is Player_IsBusy in File 1. For our own player (not a computer
   character) it sets D_0048C019 to 3. The steps come from D_006D5E70.
   Name: worked out from what it does.
   How the games differ: File 2 tests func_0058EBD0 for the control lock in place of Player_IsBusy.
   Games: Both games.
   Versions: Japanese. */
void PoseJob_Run(Job *j) {
    DrawObjFull *p = &gPlayers[j->player];

#ifdef VERSION_F2
    if (func_0058EBD0()) {
        j->step = 2;
        FIELD(j, s16, 0xC) = 0;
    }
#else
    if (Player_IsBusy()) {
        j->step = 2;
        FIELD(j, s16, 0xC) = 0;
    }
#endif
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    }
    D_006D5E70[j->step](j, p);
}

/* A pose job's first step: goes to step 1, with step 3 to go back to, and gives the character reaction 5. The game runs
   it from a job table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void PoseJob_Start(Job *j, DrawObjFull *o) {
    j->step = 1;
    j->unk5 = 0;
    j->count = 0;
    j->unk3 = 3;
    Actor_QueueReaction(o, 5);
}

/* A job that starts room model fades for an event scene: for event 0x2F (47) fade 1 (ends at event flag 0x12D); for
   event 0x29 (41) fade 0 (flag 0x130) or fade 2 (flag 0x131) by args[3]. Then it ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_FadeRoomModelsByEvent(Job *j) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives the
       original's branch over the return. */
    switch (j->step) {
    case 0:
        if (j->args[4] == 0x2F) {
            spawn_fade_effect51(1, 0x12D);
        }
        if (j->args[4] == 0x29) {
            if (j->args[3] == 0) {
                spawn_fade_effect51(0, 0x130);
            }
            if (j->args[3] == 1) {
                spawn_fade_effect51(2, 0x131);
            }
        }
        Job_Clear(j);
        break;
    }
}

/* Each frame of a sliding room object (a moving wall or shelf): runs its step (one of six, by act[1]), then pushes
   anything touching it out of its rectangle (x and z) so nothing ends up inside.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void SlidingModel_Update(Thing *t) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a struct copy of the
       table stands for the original's local array initialiser */
    Phase6 phases = D_006D5FF0;

    phases.f[t->act[1]](t);
    push_shape_contacts_outside_sliding_model_xz_rectangle_candidate(t);
}

/* A sliding room object's last step: clears event flag 0x60 if set, plays sound 0x7B where it is and goes back to
   action 1 (waiting).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void SlidingModel_FinishCycle(DrawObjFull *o) {
    if (gWorldState.flagBanks[6][3] & 1) {
        EvFlag_PutAsOurs(0x60, 0);
    }
    o->act[0] = 1;
    request_bank2_sound_remapped(o->pos, 0x7B);
}

/* In an online game, tells the other players about an enemy set (event 0x49), unless it is scripted. Enemy_UpdateAll
   calls it every frame for each set; the message is 4 bytes.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void EnemySet_SendEvent49(EnemySet *rec) {
    if (is_session_submode_1_or_2()) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x49;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A004[0] = 0xFF;
        Session_SendMessage(8, gNetMsg, 0, 4);
    }
}

/* A job step that ends the job (only calls Job_Clear), the entry for job kind 20. The game runs it from a job table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_EndKind20(void *j) {
    Job_Clear(j);
}

/* Sends this console's player's job of kind 3 to step 7 (Job_SetStepOfOwnJob). A push step
   (play_resource_release_descriptors2d7_26e) calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Job_SendKind3ToStep7(void *h) {
    Job_SetStepOfOwnJob(h, 3, 7);
}

/* Sends this console's player's job of kind 4 to step 5. A step of action 1 (actor_action_one_step1b_root_distance)
   calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_SendOwnKind4ToStep5(void *h) {
    Job_SetStepOfOwnJob(h, 4, 5);
}

/* A job step that ends the job (only calls Job_Clear), for a second job kind. The game runs it from a job table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_EndRegistered(void *j) {
    Job_Clear(j);
}

/* Sets a push that moves a character to a point over a number of frames (at least 1), with no movement or turn per
   frame yet. Frames are 30 a second. apply_auxiliary_actor_descriptor calls it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartPush(Person *o, f32 *pos, s32 frames) {
    s32 n = 1;

    if (frames != 0) {
        n = (u16)frames;
    }
    o->pushTime = n;
    *(Vec3 *)o->pushEnd = *(Vec3 *)pos;
    o->pushStep[0] = 0.0f;
    o->pushStep[1] = 0.0f;
    o->pushStep[2] = 0.0f;
    o->pushTurn = 0;
}

/* Every frame of play (Game_UpdateFrame), runs the room camera's special views (gRoomCameras.mode): 1 follows our
   player while it uses an item (motion kinds 0xA and 0x3A) and 2 looks through the door it opens (motion kind 0xA),
   both by starting RoomCamera_RunItemOrDoorView and a door light; 3 ends a forced camera at once; 4 counts a forced
   camera's time down (frames, 30 a second; 0xFFFF and 0xFFFE never run out; any time but 0xFFFE also ends when the
   player's status bit 0x20000 is set); 5 starts the height curve (Task_StepCamHeightCurve). Then it picks the normal
   room camera.
   Name: worked out from what it does.
   A draft, not yet matching: in File 1, 145 of the original's 228 instructions differ; in File 2, 160 of 204.
   Games: Both games.
   Versions: Japanese. */
#ifdef NON_MATCHING
void RoomCamera_UpdateOverride(void) {
    ItemUse *f = &gRoomCameras;
    DrawObjFull *p = &gPlayers[gRoomCameras.player];
    u8 *o;

    switch (gRoomCameras.mode) {
    case 1:
        switch (f->step) {
        case 0:
            if (p->motionKind != 0xA && p->motionKind != 0x3A) {
                break;
            }
            f->step++;
        case 1:
            if (p->motionKind != 0xA && p->motionKind != 0x3A) {
                f->mode = 0;
                break;
            }
            o = create_callback_task(0, RoomCamera_RunItemOrDoorView);
            if (o != NULL) {
                o[4] = 1;
                create_callback_task(0, Task_PlaceDoorLight);
                f->unk3 = 0xFF;
                f->step++;
            } else {
                f->mode = 0;
            }
            Camera_SendToRenderer();
            return;
        case 2:
            if (p->motionKind == 0xA || p->motionKind == 0x3A) {
                Camera_SendToRenderer();
                return;
            }
            f->mode = 0;
            break;
        default:
            Camera_SendToRenderer();
            return;
        }
        break;
    case 2:
        switch (f->step) {
        case 0:
            f->step++;
            RoomCam_ChooseAndUpdate();
        case 1:
            if (p->motionKind == 0xA) {
                o = create_callback_task(0, RoomCamera_RunItemOrDoorView);
                if (o != NULL) {
                    o[4] = 2;
                    create_callback_task(0, Task_PlaceDoorLight);
                    f->unk3 = 0xFF;
                    f->step++;
                } else {
                    f->mode = 0;
                }
            }
            Camera_SendToRenderer();
            return;
        case 2:
            if (p->motionKind == 0xA) {
                Camera_SendToRenderer();
                return;
            }
            f->mode = 0;
            break;
        default:
            Camera_SendToRenderer();
            return;
        }
        break;
    case 3:
        if (f->timer != 0) {
            f->entries[f->cur].active = 0;
            f->cur = 0xFF;
            f->timer = 0;
            f->mode = 0;
            break;
        }
        Camera_SendToRenderer();
        f->mode = 0;
        return;
    case 4:
        if (f->timer != 0) {
            gGame.unkB9 = 1;
            if (f->timer != 0xFFFF && f->timer != 0xFFFE) {
                gRoomCameras.timer--;
            }
            if (f->timer != 0xFFFE && (p->status & 0x20000)) {
                f->timer = 0;
            }
            if (f->timer == 0) {
                f->entries[f->cur].active = 0;
                f->cur = 0xFF;
                f->mode = 0;
            }
        } else {
            f->mode = 0;
            f->unk3 = 0xFF;
        }
        break;
    case 5:
        switch (f->step) {
        case 0:
            o = create_callback_task(0, Task_StepCamHeightCurve);
            if (o != NULL) {
                o[4] = f->unk27;
                *(s16 *)(o + 0x10) = f->unk2C;
                *(s16 *)(o + 0x12) = f->unk2E;
                *(f32 *)(o + 0x70) = f->unk30;
                f->step++;
            } else {
                f->mode = 0;
            }
            break;
        case 1:
            break;
        }
        break;
    }
    RoomCam_ChooseAndUpdate();
}
#endif

/* Asks for the room camera's kind 5 view, which starts on the next frame: a height curve (bank b of D_0023A91C, scale
   d) that RoomCamera_UpdateOverride hands to Task_StepCamHeightCurve with a and c. Thanatos bursting in, a sliding door
   stopping and the scripted camera moves use it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Camera_AskForKind5View(s16 a, u8 b, s16 c, f32 d) {
    D_003AEF77[0] = b;
    D_003AEF7E[0] = c;
    D_003AEF75[0] = 5;
    D_003AEF7C[0] = a;
    D_003AEF80[0] = d;
    D_003AEF52[0] = 0;
}

/* When an event scene loads (Msg_LoadResources): forgets the two camera records RoomCamera_RememberRecord keeps, ends
   the forced camera's time and clears the four camera switches.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomCamera_ClearOverrides(void) {
    s32 i;

    D_0023BD48 = NULL;
    D_0023BD4C = NULL;
    gForcedCameraTime[0] = 0;
    for (i = 3; i >= 0; i--) {
        gWorldState.cameraSwitch[i] = 0;
    }
}

/* Keeps an event scene's camera record in one of two places, by its byte 1 (0: the first). Msg_RunSectionMoves calls
   it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void RoomCamera_RememberRecord(s8 *p) {
    if (p[1] == 0) {
        D_0023BD48 = p;
    } else {
        D_0023BD4C = p;
    }
}

/* When an event scene loads (Msg_LoadResources): clears the event camera's work (gMsgCut).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void CutWork_Clear(void) {
    memset(&gMsgCut, 0, sizeof(CutWork));
}

/* A zone's function: a player's character that steps in sets the room flag bit that the zone names, when its id is 0.
   The game runs it when a character enters such a zone (a zone: an invisible area of the room that does something when
   touched).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zone_SetRoomBitOnEntry(Zone *z) {
    if (((DrawObjFull *)z->who)->type == ACTOR_TYPE_PLAYER) {
        switch (z->u.id) {
        case 0:
            TimerRunningBit_Set(z->unk48);
            break;
        case 1:
            break;
        }
    }
}

/* A zone's function: sets or clears the room flag bit that the zone names (by the zone's value) and turns the zone off
   unless it is marked to stay on. The game runs it when a character enters such a zone.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zone_SetOrClearRoomBit(Zone *z) {
    if (z->unk44 != 0) {
        TimerRunningBit_Set(z->unk48);
    } else {
        TimerRunningBit_Clear(z->unk48);
    }
    if (z->unk4C == 0) {
        z->on = 0;
    }
}

/* A zone's function: turns the zone off, so it does nothing more. The game runs it when a character enters it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zone_TurnOff(Zone *z) {
    z->on = 0;
}

/* Puts the character in action 1, step 0xF without saving where it starts. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStepF(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

/* Sets event flags on the first two motion tracks of a character: the low four bits of the byte go to the first and the
   high four to the second. Char_ApplyMotionRef uses it when it starts an animation.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_OrMotionTrackEvents(DrawObjFull *o, s8 packed) {
    s8 lo = packed & 0xF;
    s8 hi = (packed & 0xF0) >> 4;

    o->motionTracks[0].event |= lo;
    o->motionTracks[1].event |= hi;
}

/* Each frame of an orange light (create_orange_light_task) tied to a character: ends it once that character leaves
   action 2, step 0xB, then runs the flicker step (Task_FlickerThenFadeLight).
   Games: Both games.
   Versions: Japanese. */
void func_005A7D30(DrawObjFull *o) {
    DrawObjFull *t = (DrawObjFull *)o->unk24;

    if (t != NULL) {
        if (t->act[0] != 2 || t->act[1] != 0xB) {
            o->act[0] = 3;
        }
    }
    Task_FlickerThenFadeLight();
}

/* Each frame of an orange light from construct_actor_surface_tagged_orange: only runs the flicker step
   (Task_FlickerThenFadeLight).
   Games: File 1 only.
   Versions: Japanese. */
void func_005A7D70(void) {
    Task_FlickerThenFadeLight();
}

#ifdef VERSION_F1
/* The step of a flickering light (from func_005A7D30 and func_005A7D70): for 22 frames (about three quarters of a
   second) its red and green swing with a sine of the phase around D_00239CF4 and D_00239CF8, then they fade to nothing
   over 10 frames (a third of a second), and the light is freed and the task ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Task_FlickerThenFadeLight(FlickerTask *task) {
    FlickerLight *l = task->light;
    f32 *from = task->from;

    switch (task->state) {
    case 0:
        task->state++;
        task->flickerTime = gOptions.halfRate ? 0x16 : 0x2C;
        task->phase = gOptions.halfRate ? 0xF : 0x1E;
        task->fadeLeft = gOptions.halfRate ? 0xA : 0x14;
        task->fadeTime = task->fadeLeft;
        /* fall through */
    case 1:
        if (--task->phase < 0) {
            task->phase = gOptions.halfRate ? 0xF : 0x1E;
        }
        l->color[0] = D_00239CF4 + D_00239CF0 * Angle_SinEighthTurns(task->phase & 7);
        l->color[1] = D_00239CF8 + D_00239CF0 * Angle_SinEighthTurns(task->phase & 7);
        if (--task->flickerTime < 0) {
            from[0] = l->color[0];
            from[1] = l->color[1];
            task->state++;
        }
        break;
    case 2:
        if (--task->fadeLeft < 0) {
            task->state++;
            break;
        }
        l->color[0] = from[0] * ((f32)task->fadeLeft / (f32)task->fadeTime);
        l->color[1] = from[1] * ((f32)task->fadeLeft / (f32)task->fadeTime);
        break;
    case 3:
        Light_FreeSlot(l);
        Task_Free(task);
        break;
    }
}
#endif

/* Each frame, holds the room camera on this machine's player: behind and turning with the character while it uses an
   item (kind 1), or looking through the door it opens (kind 2). Ends when the forced camera ends.
   RoomCamera_UpdateOverride starts it. It turns the camera switches to this view each frame.
   Name: worked out from what it does.
   How the games differ: File 2 puts the eye higher by its own number (D_00249800, or D_00249804 for a player in danger)
   where File 1 uses 95 game units, picks the danger view from D_006D7A60's second half, and has its own lens width
   (D_24980A).
   Games: Both games.
   Versions: Japanese. */
void RoomCamera_RunItemOrDoorView(CamFollow *t) {
    DrawObjFull *p = &gPlayers[gRoomCameras.player];
    f32 m[16];
    f32 b[3];
    f32 a[3];
    DoorDef *d;

    if ((u8)gRoomCameras.mode == 0 || (u8)gRoomCameras.mode == 4) {
        Task_Free(t);
        return;
    }
    switch (t->kind) {
    case 1:
        switch (t->step) {
        case 0:
            t->step++;
            flmatGetTrans((f32 *)&gCamera.target, (f32 *)p->model->unk82C);
            Vec3_Add((f32 *)&gCamera.target, (f32 *)&gCamera.target, D_006D7AC0);
            if (p->condition != CONDITION_DANGER) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            Mtx_SetAngles(0, p->rot[1], 0, (Mat44 *)m);
            flvecApplyMat33(b, a, m);
            Vec3_Add((f32 *)&gCamera.pos, b, (f32 *)&gCamera.target);
            gCamera.fov = D_0023A918;
            gCamera.roll = 0;
            flmatInvert(t->m, m);
            *(Vec3 *)t->at = gCamera.target;
            break;
        case 1:
            flmatGetTrans(b, (f32 *)p->model->unk82C);
            Vec3_Sub(b, b, t->at);
            flvecApplyMat33(a, b, t->m);
            a[0] = a[1] = 0.0f;
            Mtx_SetAngles(0, p->rot[1], 0, (Mat44 *)m);
            flvecApplyMat33(b, a, m);
            Vec3_Add((f32 *)&gCamera.target, t->at, b);
            if (p->condition != CONDITION_DANGER) {
                *(Vec3 *)a = *(Vec3 *)D_006D7ACC;
            } else {
                *(Vec3 *)a = *(Vec3 *)D_006D7AD8;
            }
            flvecApplyMat33(b, a, m);
            Vec3_Add((f32 *)&gCamera.pos, b, (f32 *)&gCamera.target);
            break;
        }
        break;
    case 2:
        switch (t->step) {
        case 0:
            t->step++;
            d = Zone_FindDoor(Room_FindModelIndex((u8)p->doorModel));
            flmatGetTrans(b, (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
#ifdef VERSION_F2
            if (p->condition != CONDITION_DANGER) {
                b[1] += D_00249800 * p->scale[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            } else {
                b[1] += D_00249804 * p->scale[1];
                flvecApplyMat33(a, D_006D7A60[d->unk54 + 4], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            }
#else
            b[1] += 95.0f * p->scale[1];
            flvecApplyMat33(a, D_006D7A60[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
#endif
            Vec3_Add((f32 *)&gCamera.pos, b, a);
            flvecApplyMat33(a, D_006D7A90[d->unk54], (f32 *)(D_00470090 + (u8)p->doorModel * 64 + 0xB20));
            Vec3_Add((f32 *)&gCamera.target, b, a);
#ifdef VERSION_F2
            gCamera.fov = D_24980A;
#else
            gCamera.fov = D_0023A918;
#endif
            gCamera.roll = 0;
            break;
        case 1:
            break;
        }
        break;
    }
    gWorldState.cameraSwitch[0] = 0;
    gWorldState.cameraSwitch[1] = 1;
    gWorldState.cameraSwitch[2] = 1;
    gWorldState.cameraSwitch[3] = 1;
}

/* Takes a cleared sound slot from the free ones and links it in (at the front when `at` is 0, else at the back); NULL
   when none is free. A sound slot is a 64-byte (0x40) record of a sound playing. Sound_StartFromBank calls it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
Rec40 *SoundSlot_Alloc(s32 at) {
    Rec40 *a;

    if (D_0023BD98 == 0) {
        return NULL;
    }
    D_0023BD98--;
    a = D_00386750[D_0023BD98];
    memset(a, 0, sizeof(Rec40));
    if (D_0023BDA0 == NULL) {
        D_0023BD9C = a;
        D_0023BDA0 = a;
        a->prev = NULL;
        a->next = NULL;
    } else if (at == 0) {
        a->next = D_0023BDA0;
        a->prev = NULL;
        D_0023BDA0->prev = a;
        D_0023BDA0 = a;
    } else {
        a->next = NULL;
        a->prev = D_0023BD9C;
        D_0023BD9C->next = a;
        D_0023BD9C = a;
    }
    return a;
}

/* Makes effect 0x62 (98) at pos and marks it (flag 0x80). Job_WatchRoomCounterWithBurstsB uses it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_Spawn62AtPoint(f32 *pos) {
    Obj250L *e = Effect_Spawn(NULL, pos, 0xC, 0x62, 0, 0x1A193,
                                                                       Effect_UpdateSimple);

    if (e != NULL) {
        e->unk23E = 0x80;
    }
}

/* Answers the first effect of kind kind in the first effect list (gRenderWorkHead[0]), or NULL. Nothing in our C calls
   it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
Obj250L *Effect_FindFirstOfKind(s32 kind) {
    Obj250L *p;

    for (p = gRenderWorkHead[0]; p != NULL; p = p->next) {
        if (p->kind == kind) {
            break;
        }
    }
    return p;
}

/* NOT USED BY FILE 2: its own is in game/player/player_interaction_checks_f2.c. */
/* Tells whether a character cannot do an action now (what: 1 pick up, 3, 9, 6, 7): its status forbids it, it is not
   standing, or it is too busy to use an item (kind 7 is also refused on a floor of kind 1). The item menu and the item
   actions ask it before they start an action.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what) {
    s32 f = o->status;

    if (f & 0x160) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->unkBD0 != 0) {
        return 1;
    }
    if (f & 0x80) {
        return 1;
    }
    if ((f & 0x18) && what != 2) {
        return 1;
    }
    switch (what) {
    case 9:
    case 1:
    case 3:
    case 6:
        if (Char_TooBusyToUseItem(o, what) != 0) {
            return 1;
        }
        break;
    case 7:
        if (Char_TooBusyToUseItem(o, what) != 0) {
            return 1;
        }
        if (o->floorKind == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Sets D_0048C01D to 1, which makes the item-text job end early. The room script op that picks a paired control action
   calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void set_control_gate_4bae8d(void) {
    D_0048C01D[0] = 1;
}

/* The same code as Char_StartStepF (action 1, step 0xF, start not saved), a second copy for another table.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStepFByTable(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xF);
}

/* Puts the character in action 1, step 8 without saving where it starts. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartStep8(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 8);
}

/* While a character is drawn (Actor_DrawByKindF2): when the model part being drawn is the one the character names (its
   byte at 0xCA0 in File 1, 0xCBA in File 2; -1 none), draws it see-through at the stored opacity (render state 0x67,
   white with that opacity).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Char_SetPartOpacity(Thing *t, s32 selector) {
    s8 sel = FIELD(t, s8, VER(0xCA0, 0xCBA));

    if (sel != -1 && sel == selector) {
        flSetRenderState(0x67, (FIELD(t, u8, VER(0xCA1, 0xCBB)) << 24) | 0xFFFFFF);
    }
}

/* Empties the list of the room objects' collision triangles before the room's grid fills it (Grid_SetUpRoom,
   Grid_AddAllCollision).
   Games: Both games.
   Versions: Japanese. */
void func_005E8600(void) {
    gObjectTriCount = 0;
    gObjectTriList[0] = -1;
}

#ifdef VERSION_F2
s32 Zombie_IsDeadToRespawnB(Thing *t);
#endif

/* While its enemy set is flagged to wither, an enemy that is standing (action 1, or action 2 at step 7) loses 5 health
   a frame; when that would kill it, and this machine runs it, it goes down. Kinds 6 and 9 go down in step 6 and 8 in
   File 1, 7 and 9 in File 2. Zombie_Update runs it every frame; 5 health a frame is 150 a second.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_Wither(Thing *t) {
    s32 die = 0;
    u8 m;
    s16 hp;

    if (!(gEnemySets[t->set].dead & 8)) {
        return;
    }
    if (t->act[0] == 1 || (t->act[0] == 2 && t->act[1] == 7)) {
    } else {
        return;
    }
    hp = t->hp;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the two returns as one
       test */
    if (hp == 0x7FFF || hp <= 0) {
        return;
    }
    t->hp = hp - 5;
    if (hp > 0) {
        if (t->hp <= 0) {
            if (Enemy_IsRunByThisMachine(t)) {
                die = 1;
            } else {
                die = 0;
                t->hp = 1;
            }
        }
    }
    if (die) {
        if (t->unk4 == 6) {
#ifdef VERSION_F2
            t->act[1] = 7;
            t->posture = 2;
            m = 8;
#else
            t->act[1] = 6;
            m = 8;
            t->posture = 2;
#endif
        } else if (t->unk4 == 9) {
            m = 9;
            t->act[1] = VER(8, 9);
            t->posture = 1;
        } else {
            t->act[1] = 2;
            t->posture = 1;
#ifdef VERSION_F2
            if (Zombie_IsDeadToRespawnB(t)) {   /* File 2's own version */
                m = 0xB;
            } else {
                m = 2;
            }
#else
            if (Zombie_IsDeadToRespawn(t)) {
                m = 0xB;
            } else {
                m = 2;
            }
#endif
        }
        Enemy_StartReactionTimerAtStep(t, m);
        gEnemySets[t->set].dead = 1;
        t->act[0] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        Zombie_SetWait(t);
        Enemy_SetEventCode(t, 1);
    }
}

/* Does nothing; a function table points at it. Door_SetLockedAndBindPose names it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Overlay_EmptyStub(void) {
}

#ifndef VERSION_F2
/* A zone's function, when a player touches a shutter or a lock: a shutter (kind 2) gets 200 lock points and the
   player's door action 0x2A. A lock (kind 6) loses the lock pick's roll; at 0 it opens (door action 0x2C, message 2 for
   this console's player, the zone's flag set), else it plays sound 0xD (door action 0x2B). The player is set at the
   zone's stand spot and heading.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zone_StepShutterHit(ShutterZone *z) {
    DrawObjFull *o = z->who;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return;
    }
    switch (z->kind) {
    case 2:
        o->doorAction = 0x2A;
        z->lock = 200;
        ItemMenu_CloseStatus();
        o->doorPending = 1;
        break;
    case 6:
        if (z->lock != 0) {
            z->lock -= (s16)Lockpick_RollProgress(z->power, o->usedSlot);
            if (z->lock <= 0) {
                o->doorAction = 0x2C;
                if (is_locally_controlled_actor(o) != 0) {
                    TimedText_ShowMode2Delayed(2, 0x28, 0x3C);
                }
                if (z->flagScope == 0) {
                    EvFlag_PutAsOurs(z->flagId, 1);
                } else if (z->flagScope == 1) {
                    if (is_session_offline() == 1) {
                        PlayerFlag_Put(z->flagId, 1, o->kind);
                    } else {
                        PlayerFlag_Put(z->flagId, 1, 0);
                    }
                }
                o->doorPending = 1;
            } else {
                o->doorAction = 0x2B;
                o->doorPending = 0;
                request_bank1_sound_no_owner(&z->standPos.x, 0xD);
            }
        }
        break;
    }
    o->standHeading = z->standHeading;
    *(ShutterStandPos *)o->standPos = z->standPos;
    o->doorPending = 1;
}
#endif

#ifndef VERSION_F2
/* Each frame of the camera kind 5 view (from Camera_AskForKind5View): after its wait, moves the camera's height
   (gCameraPos[1] and [4]) along the key curve (D_0023A91C, frames and heights, times scale), looping when it runs out,
   until it reaches its time (maxAge frames, -1 for no end) or the kind 5 view ends.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Task_StepCamHeightCurve(void *taskIn) {
    CamHeightTask *t = (CamHeightTask *)taskIn;
    CamHeightKey *k;
    f32 delta;

    if (D_003AEF75[0] != 5) {
        Task_Free(t);
        return;
    }
    switch (t->step) {
    case 0:
        if (--t->age >= 0) {
            break;
        }
        t->frame = 0;
        t->keyIdx = 0;
        t->age = 0;
        t->step++;
    case 1:
        k = &D_0023A91C[t->bank][t->keyIdx];
        delta = ((k[1].val - k[0].val) * (f32)(t->frame - k[0].frame)) / (f32)(k[1].frame - k[0].frame);
        delta += k[0].val;
        delta *= t->scale;
        gCameraPos[1] += delta;
        gCameraPos[4] += delta;
        t->frame++;
        if (t->maxAge != -1) {
            t->age++;
            if (t->age >= t->maxAge) {
                Task_Free(t);
                break;
            }
        }
        if (k[1].frame < t->frame) {
            t->keyIdx++;
            if (k[2].frame == -1) {
                t->frame = 0;
                t->keyIdx = 0;
            }
        }
        break;
    }
}
#endif
