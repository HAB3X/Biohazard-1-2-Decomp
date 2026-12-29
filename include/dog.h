/* BOTH GAMES | include > dog.h */
#ifndef DOG_H
#define DOG_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The dog's steps that other files of the dog call (the dog's prototypes with one type for every caller). */

/* from dog.c */
void Dog_ChooseAfterHit(Thing *t);
void Dog_PickIdleStep(Thing *t);
void Dog_StartReactToTarget(Thing *t);
void Dog_PickStepVariant(Thing *t);

/* from dog_f1.c */
s32 Dog_IsPathBlocked(Thing *t, f32 length);
void Dog_MoveByMotionStep(Thing *t);

/* from dog_motion_and_actions.c */
void Dog_StraightenUpperBody(Thing *t);
void Dog_StartSetupMotion(Thing *t);

/* from dog_update_f1.c */
s8 Dog_ClassifyFloorAhead(Thing *t);
s8 Dog_IsDropAheadTowardTarget(Thing *t);

/* from dog_update_f2.c */
void Dog_ChooseByDistance(Thing *t);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM(0xD00)];
            u8 runFrame;        /* 0xD00: the frame its run repeats from */
        };
    };
} DogRushView;

/* Radians to the game's angle units, 0x10000 to a full turn. */
#define RADIANS_TO_ANGLE(x) (u16)(s16)(s32)(0.5f + 65536.0f * (x) / 6.2831855f)

#define DOG_LEAP_HEIGHT 122.0f /* how high a bone of its back is over the floor when it can bounce off something */
#define DOG_SINK_FRAMES 36.0f  /* sixtieths of a second in which it sinks back to the floor after a bounce */

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM(0xD10)];
            f32 dropStepY;      /* 0xD10 */
        };
    };
} DogLeapView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[ENM_VER(0xC26, 0xC43)];
            u8 targetSlot;      /* 0xC26 / 0xC43 */
            u8 padC27[ENM_VER(0xC38, 0xC56) - ENM_VER(0xC27, 0xC44)];
            u8 prevTargetSlot;  /* 0xC38 / 0xC56 */
            u8 padC39[ENM_VER(0xD01, 0xD19) - ENM_VER(0xC39, 0xC57)];
            u8 trackActive;     /* 0xD01 / 0xD19 */
            s16 trackTimer;     /* 0xD02 / 0xD1A */
            s16 stepX;          /* 0xD04 / 0xD1C */
            s16 stepY;          /* 0xD06 / 0xD1E */
            s16 curX;           /* 0xD08 / 0xD20 */
            s16 curY;           /* 0xD0A / 0xD22 */
        };
    };
} DogHeadTrackView;

#endif
