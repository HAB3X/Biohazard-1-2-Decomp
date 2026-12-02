/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/game/charmove.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
/* Character odds and ends run each frame. */

/* The point at 0x1AC: last frame's kept, then moved towards its target over unkCB2 frames. */
void func_0062CD00(DrawObjFull *o);
void func_0062CC50(DrawObjFull *o);
#include "model.h"
#include "vu0.h"
#include "model.h"
#include "thing.h"
#include "relation.h"
#define OBJ_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))
#define ANG(r) ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)
void func_00633BC0(DrawObjFull *o);
#include "vu0.h"
/* Moves a character by its velocity (0x4E4, in its own frame: through its rotation and its
   x/z scale, times its speed factor). */
void func_0062CA30(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
void func_005E9220(DrawObjFull *o);
/* Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on
   bones 0 and 2 toward the matching points on the other one, and kept out of the capsules
   between bones 0-1 and 2-3. */
void func_005EA470(DrawObjFull *o);
/* Sets up the character's face for its expression table (as func_005E9220, with the other
   links; online players by 0xFAC, the zombie forms by 0x54D). */
void func_005E9390(DrawObjFull *o);
#include "zone.h"
/* The floor switches (zones of kind 0x85 whose switch is armed) a character steps on. */
void func_005516D0(DrawObjFull *o);
#include "item.h"
s32 func_005924E0(Zone *z, DrawObjFull *o);
/* Moves o's collision sphere (0x1AC: its offset and radius) with it, from where it was (its
   last position plus the offset then, 0x1CC) to where it is, and pushes o out of the walls it
   meets (0x16C bit 0, with what func_005E63E0 found at 0x154 and 0x160). */
void func_005A9AC0(DrawObjFull *o);
s32 func_00633D80(DrawObjFull *o);
/* The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and
   the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) applied. */
void func_0062CB30(DrawObjFull *o);
s32 func_0062E880(DrawObjFull *o);
s32 func_001AF540(DrawObjFull *o);
s32 QuestNet_IsRunning(DrawObjFull *o);
void func_0062E2D0(DrawObjFull *o);
void func_0082C640(DrawObjFull *o);     /* SINGLE.BIN */
/* Our player's virus (0xBAC) for this frame: it grows by the character's rate once a second
   (every frame, faster, while 0x10 or the character's grapple holds it), less what the three
   anti-virus timers (0xBB6-0xBBA, set by 0xBA4 8, 0x10, 0x20) hold back. At 100% it turns:
   1 when it did. */
s32 func_006359D0(DrawObjFull *o);
s32 func_00585EF0(DrawObjFull *o);
s8 func_00582220(u8 item, DrawObjFull *o);
/* The item in hand's per-frame work (bit 31 of unkBA0 asked for it). */
void func_0062D2C0(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
/* Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A
   bit 1) whose step is in the other floor's table takes the same step from this one's (set 1 on
   kind 3). Stepping onto kind 3 with no such step starts step 0's; when hit (0xBA0 0x88) it goes
   back to where it was instead. */
void func_00634670(DrawObjFull *o);
s32 func_0061E020(DrawObjFull *o);
void func_0058C0C0(DrawObjFull *o);
/* Squashes the model when its head is under something low (0x874's height): the root's 0x74
   by how far, scaled to the character. */
void func_005A6720(DrawObjFull *o);
void func_0062F130(DrawObjFull *o);
s32 func_001AF540(DrawObjFull *o);
/* (Ours, when 0x48BF7E holds our player number + 1, 1-4) the map's request: done once
   func_006AC490 says so. */
void func_005C41A0(DrawObjFull *o);
extern void (*D_006DDA80[])(DrawObjFull *o);    /* the reactions */
extern void (*D_006DDB30[])(DrawObjFull *o);    /* action 1's steps */
s32 func_0061D9A0(DrawObjFull *o);
s32 func_0061D090(DrawObjFull *o);
s32 func_0061E810(DrawObjFull *o);
s32 func_0061D0F0(DrawObjFull *o);
s32 func_0061DEF0(DrawObjFull *o);
s32 func_0061D1E0(DrawObjFull *o);
s32 func_0061D1F0(DrawObjFull *o);
s32 func_0061DE60(DrawObjFull *o);
s32 func_0061E3E0(DrawObjFull *o);
s32 func_0061E3F0(DrawObjFull *o);
s32 func_0061CE50(DrawObjFull *o);
s32 func_0061CF40(DrawObjFull *o);
s32 func_0061D000(DrawObjFull *o);
s32 func_0062D6A0(DrawObjFull *o);
s32 func_0061DB40(DrawObjFull *o);
s32 func_0067D6C0(DrawObjFull *o);
void func_00637B90(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
s32 func_006332D0(DrawObjFull *o);
void func_006321D0(DrawObjFull *o);
/* (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing
   0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's
   none (out of those steps it is put at the end at once). 0x54A & 0x4000: func_006332D0 says it
   can't be pushed (any push is dropped). */
s32 func_00632DC0(DrawObjFull *o);
/* Turns the player's left stick into direction buttons (0xF80's low 4 bits: 1 forward, 2 back,
   4 and 8 turning; 0x10 running), by the stick's angle against the camera and the heading:
   8 ways for the motions that use them, otherwise by sectors (D_006DEBF0). */
void func_006307E0(DrawObjFull *o);
s32 func_0061D9A0(DrawObjFull *o);
extern void (*jtbl_006DEC90[])(DrawObjFull *o);    /* per action: its step */
extern void (*jtbl_006DECD0[])(DrawObjFull *o);    /* per action: after the step */
void func_0062E0F0(DrawObjFull *o);
DrawObjFull *func_006350A0(DrawObjFull *o);
s32 func_001AF540(DrawObjFull *o);
void func_0055C4E0(DrawObjFull *o);
void func_0062F130(DrawObjFull *o);
void func_00639D50(DrawObjFull *o);
void func_0058C240(DrawObjFull *o);
#include "item.h"
void func_0062CDA0(DrawObjFull *o);
void func_00634BE0(DrawObjFull *o);
void func_00635340(DrawObjFull *o);
void func_00636F90(DrawObjFull *o);
s32 func_0062EFC0(DrawObjFull *o);
/* A hit taken this frame (0x13F set): falls in a pit (kind-2 floor, 9), bleeds (status 0x80),
   or takes the damage (0x138) and reacts with action 3 (or 5 for strong hits, 0x13D >= 0x80). */
void func_0062F130(DrawObjFull *o);
void func_0058C380(DrawObjFull *o);
void func_0058C6B0(DrawObjFull *o);
void func_0058C880(DrawObjFull *o);
void func_0058CA60(DrawObjFull *o);
void func_0058CCB0(DrawObjFull *o);
void func_0058CD90(DrawObjFull *o);
void func_0058CE70(DrawObjFull *o);
void func_0058CF40(DrawObjFull *o);
void func_0058D170(DrawObjFull *o);
void func_0058D250(DrawObjFull *o);
void func_0058D300(DrawObjFull *o);
void func_0058D420(DrawObjFull *o);
void func_0058D500(DrawObjFull *o);
void func_0058D740(DrawObjFull *o);
void func_0058D8F0(DrawObjFull *o);
void func_00639DF0(DrawObjFull *o);
/* A character's step, by its action (act[0]) and then the action's kind (act[1]): tables of
   handlers, each reached by a tail call. */
typedef void (*CharStep)(DrawObjFull *o);
void func_005E91A0(DrawObjFull *o);
s32 func_00635970(DrawObjFull *o);
s32 func_0061DF00(DrawObjFull *o);
void func_00635950(DrawObjFull *o);
void func_00639DF0(DrawObjFull *o);
/* Kind 0: standing (its motion started, then looped). */
void func_00639E20(DrawObjFull *o);
/* How fast the character turns this frame (0x10000 a turn): by its action, condition and
   weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn. */
s16 func_0062DBC0(DrawObjFull *o);
void func_0055C520(DrawObjFull *o);
void func_00635920(DrawObjFull *o);
u8 func_005A6070(DrawObjFull *o);
void func_0055C520(DrawObjFull *o);
void func_0063A4D0(DrawObjFull *o);
void func_005A7320(DrawObjFull *o);
/* Kinds 3-8 of action 1: walking (6), and walking while turning (7, 8). */
/* Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed. */
void func_0063A5F0(DrawObjFull *o);
void func_0063A940(DrawObjFull *o);
/* The actions a character may start this frame, first come first served (players only for
   most). */
s32 func_0061DF00(DrawObjFull *o);
s32 func_0061EDC0(DrawObjFull *o);
s32 func_0061EA40(DrawObjFull *o);
s32 func_0061EDF0(DrawObjFull *o);
s32 func_0061E8B0(DrawObjFull *o);
s32 func_0061EE40(DrawObjFull *o);
/* Whether a player (not an NPC) is in func_0061D9A0's state. */
s32 func_0061AC60(DrawObjFull *o);
#define PICKUP_DONE(o) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    func_00635920(o); \
    func_005A4490(o, 0x2050, 0.0f, 10.0f); \
    func_0055C4E0(o)
/* Action 1/0x16: picking up item unkC7A (func_00637810): (0-2) the motion for its height (or a
   carried one's), (3) until the frame it's taken, then asks for it (online: the server answers
   in unkB34, 4), (5) partners wait and take it (func_008340C0), players until func_005C3C70 says,
   (6) the rest of the motion, (7) back to standing. */
void func_0063B470(DrawObjFull *o);
s16 func_005C1240(void *o);
/* Action 1/0x2F: taking item unkC7F in hand (func_00637510): (0) the motion, the item into the
   hand (or put away if it's the one held), its effect's frames; (1) until the motion ends, then
   standing (or action 0x40 if asked). */
void func_00641190(DrawObjFull *o);
s32 func_0061F060(DrawObjFull *o);
s32 func_0067D590(u8 thing, DrawObjFull *o);
void func_00637B90(DrawObjFull *o);
void func_006373F0(DrawObjFull *o);
#define DOOR_ROOT(o) \
    do { \
        f32 d[3]; \
        f32 *r; \
        (o)->unkC40[0] += *(f32 *)&(o)->unk4E4[0]; \
        (o)->unkC40[1] += *(f32 *)&(o)->unk4E4[1]; \
        (o)->unkC40[2] += *(f32 *)&(o)->unk4E4[2]; \
        d[0] = (o)->unkC40[0] * (1.0f / (o)->unkB4[1]); \
        d[1] = (o)->unkC40[1] * (1.0f / (o)->unkB4[1]); \
        d[2] = (o)->unkC40[2] * (1.0f / (o)->unkB4[1]); \
        r = (f32 *)(o)->model->unk828; \
        r[0x11C / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x120 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x124 / 4] += d[2]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x70 / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x74 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x78 / 4] += d[2]; \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)
/* Going through a door (func_00591160 set it up): (0) stands where it should,
   (1-3) func_0063C1B0 until (4) the door motion (D_006E78F0 by unkAB9), (5) its root moves
   start, (6) until the door opens (func_00540260) and the motion's done (then it's moved by the
   root moves, func_00633D00), (7) the room change (online the partner waits, func_006373F0),
   then standing. */
void func_0063CAD0(DrawObjFull *o);
s32 func_0063BCB0(DrawObjFull *o);

void func_0063AB00(DrawObjFull *o);

/* A player's frame counter unkD28 (File 2's 0xD2C): counting unless stopped (-1). */
void func_0063AB00(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}
