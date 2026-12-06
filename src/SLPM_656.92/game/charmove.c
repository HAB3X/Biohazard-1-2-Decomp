/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/game/charmove.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#define OBJ_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))
#define ANG(r) ((s16)(0.5f + 65536.0f * (r) / D_00239E18) & 0xFFFF)
#include "zone.h"
#include "item.h"

/* A character's step, by its action (act[0]) and then the action's kind (act[1]): tables of
   handlers, each reached by a tail call. */
typedef void (*CharStep)(DrawObjFull *o);

#define PICKUP_DONE(o) \
    (o)->unk54F = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f); \
    activate_actor_animation_track_banks(o)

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

extern void (*D_006DDA80[])(DrawObjFull *o);    /* the reactions */
extern void (*D_006DDB30[])(DrawObjFull *o);    /* action 1's steps */
extern void (*jtbl_006DEC90[])(DrawObjFull *o);    /* per action: its step */
extern void (*jtbl_006DECD0[])(DrawObjFull *o);    /* per action: after the step */

/* The point at 0x1AC: last frame's kept, then moved towards its target over unkCB2 frames. */

/* Moves a character by its velocity (0x4E4, in its own frame: through its rotation and its
   x/z scale, times its speed factor). */

void Char_SaveStart(DrawObjFull *o);

/* Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on
   bones 0 and 2 toward the matching points on the other one, and kept out of the capsules
   between bones 0-1 and 2-3. */

/* Sets up the character's face for its expression table (as Char_LinkFace, with the other
   links; online players by 0xFAC, the zombie forms by 0x54D). */

/* The floor switches (zones of kind 0x85 whose switch is armed) a character steps on. */

/* Moves o's collision sphere (0x1AC: its offset and radius) with it, from where it was (its
   last position plus the offset then, 0x1CC) to where it is, and pushes o out of the walls it
   meets (0x16C bit 0, with what query_swept_sphere_grid_and_collect_contacts_candidate found at 0x154 and 0x160). */

/* The character's world matrix (at 0x50) from its angles and position, its facing (0xA8), and
   the frame's pushes (0xD8 in its own frame, 0xE4 in the world's) applied. */

/* Our player's virus (0xBAC) for this frame: it grows by the character's rate once a second
   (every frame, faster, while 0x10 or the character's grapple holds it), less what the three
   anti-virus timers (0xBB6-0xBBA, set by 0xBA4 8, 0x10, 0x20) hold back. At 100% it turns:
   1 when it did. */

/* The item in hand's per-frame work (bit 31 of unkBA0 asked for it). */

/* Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A
   bit 1) whose step is in the other floor's table takes the same step from this one's (set 1 on
   kind 3). Stepping onto kind 3 with no such step starts step 0's; when hit (0xBA0 0x88) it goes
   back to where it was instead. */

/* Squashes the model when its head is under something low (0x874's height): the root's 0x74
   by how far, scaled to the character. */

/* A hit taken this frame (0x13F set): falls in a pit (kind-2 floor, 9), bleeds (status 0x80),
   or takes the damage (0x138) and reacts with action 3 (or 5 for strong hits, 0x13D >= 0x80). */

/* (Ours, when 0x48BF7E holds our player number + 1, 1-4) the map's request: done once
   func_006AC490 says so. */

/* (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing
   0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's
   none (out of those steps it is put at the end at once). 0x54A & 0x4000: test_actor_action_one_substate_admission_set_candidate says it
   can't be pushed (any push is dropped). */

/* Turns the player's left stick into direction buttons (0xF80's low 4 bits: 1 forward, 2 back,
   4 and 8 turning; 0x10 running), by the stick's angle against the camera and the heading:
   8 ways for the motions that use them, otherwise by sectors (D_006DEBF0). */

void activate_actor_animation_track_banks(DrawObjFull *o);

/* The actions a character may start this frame, first come first served (players only for
   most). */

/* Kind 0: standing (its motion started, then looped). */

/* How fast the character turns this frame (0x10000 a turn): by its action, condition and
   weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn. */

/* Kinds 3-8 of action 1: walking (6), and walking while turning (7, 8). */
/* Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed. */

/* Whether a player (not an NPC) is in Char_CheckZonesAndIdle's state. */

/* Action 1/0x16: picking up item unkC7A (Char_StartPickUp): (0-2) the motion for its height (or a
   carried one's), (3) until the frame it's taken, then asks for it (online: the server answers
   in unkB34, 4), (5) partners wait and take it (execute_single_inventory_admission_result_candidate), players until pickup_confirmation_ui_service says,
   (6) the rest of the motion, (7) back to standing. */

/* Action 1/0x2F: taking item unkC7F in hand (Char_StartUseItem): (0) the motion, the item into the
   hand (or put away if it's the one held), its effect's frames; (1) until the motion ends, then
   standing (or action 0x40 if asked). */

/* Going through a door (collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate set it up): (0) stands where it should,
   (1-3) Char_StepToDoorSpot until (4) the door motion (D_006E78F0 by unkAB9), (5) its root moves
   start, (6) until the door opens (select_actor_scene_matrix_program_argument_preserving_tail_adapter_candidate) and the motion's done (then it's moved by the
   root moves, Char_StartColorFade), (7) the room change (online the partner waits, execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate),
   then standing. */

/* Character odds and ends run each frame. */

/* A player's frame counter unkD28 (File 2's 0xD2C): counting unless stopped (-1). */
void func_0063AB00(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}
