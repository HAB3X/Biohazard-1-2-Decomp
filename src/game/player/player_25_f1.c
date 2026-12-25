/* FILE 1 ONLY | game > player > player_25_f1.c */
/* File 1's pieces of the player and NPC code not yet sorted: special hurt steps, firing while held, facing a wall,
   a player whose virus gauge filled, a player's once-a-frame update and what runs after all players moved (head,
   face, play record), round-by-round loading, member notices, the update of NPC models 0x64 and 0x6A, and four near
   misses kept for later work. A "near miss" is C that does not yet rebuild the original byte for byte; the game uses
   the original machine code for it, and this C is built only when the project is asked for drafts. Frames: 30 a
   second. Distances are in game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "enemy.h"
#include "game.h"
#include "options.h"
#include "vu0.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "effect_pool.h"
#include "enemy_placement.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "engine_starting_up_decls.h"
#include "game_items_decls.h"
#include "game_player_commands_decls.h"
#include "game_types.h"
#include "game_player_f1_decls.h"
#include "game_player_decls.h"
#include "player_25_f1_decls.h"
#include "ctrl_bits.h"
#include "enums/actor_type.h"

typedef struct {
    u8 base;
    u8 stride;
    u16 pad2;
    u16 slot[1];
} MotionSlots;

s32 Motion_IsLayoutCompatible(Thing *t, s64 slot);

s8 advance_motion_with_temp_track_ids(f32 tick, DrawObjFull *o);

/* A weapon kind's record: its flags. */

/* An actor as the hit reactions see it: the height class of the hit, in what object.h has as the last part flags. */
typedef struct {
    u8 pad0[0x140];
    s8 heightClass;
} HitView;

/* A custom actor's record: its id and the table indexes of its health, size and speed bands. */

/* A health band: the least and the most health an actor of the band can have. */

/* Per actor id (0x14 bytes each): two bytes and two floats copied into the actor. */

/* The members of an actor that object.h does not name yet: bytes and floats at 0xAA8, 0xB99, 0xBBE, 0xBC0 and 0xBC4. */
typedef struct {
    u8 pad0[0xAA8];
    f32 unkAA8;
    u8 padAAC[0xB99 - 0xAAC];
    u8 unkB99;
    u8 unkB9A;
    u8 padB9B[0xBBE - 0xB9B];
    u8 unkBBE;
    u8 padBBF;
    f32 unkBC0;
    f32 unkBC4;
} CustomView;

/* The alignment target of an actor, which object.h does not name yet. */
typedef struct {
    u8 pad0[0xC34];
    f32 target[3];
    u8 padC40[0xC4C - 0xC40];
    s16 targetYaw;
} AlignView;

/* The player members that object.h does not name. */
typedef struct {
    u8 pad0[0x194];
    s32 unk194;
} PlayerFrameView;

s32 Grid_FindUnder(u8 *area, f32 *pos);
void Char_SendOwnUpdate(DrawObjFull *o, u8 kind);

/* The play record: distance moved and frames spent in each condition. */

/* The members of an actor's motion state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x20C];
    f32 unk20C;
    u8 pad210;
    s8 unk211;
} MotionView;

void Quat_AlignToAxis(void *a, void *b, s32 mode);

s16 IdList_IndexOf(s32 id);

/* One member of each player's 0x10E0-byte record, as an array over the players. */

void show_item_notice_lines(u16 a, u8 b, u8 c);

void Npc64_UpdateNormal(Npc *n);
s32 Player_StepReduced(Npc *n);

s32 Npc_GetLifeStatus(Npc *n);
void dispatch_class64_script_phases(Npc *n);
s32 Npc_StepConversationTurn(Npc *n, u8 *c);

/* 1 word differs: after the first switch the original jumps to a shared return-0 with a nop, mine fills the delay slot
   with the return-0 load */
#ifdef NON_MATCHING

/* A near miss kept for later work (see the file top). Answers 1 when the character's animation `slot` suits the
   one-layer trick of advance_motion_with_temp_track_ids: no such animation, or a player or NPC whose animation's
   layout number (the second number of its record) is 0x16, or 0x49 in form 1 and 0x24 otherwise; else 0.
   When it runs: from advance_motion_with_temp_track_ids, each time a character's animation moves on. The player sees
   nothing of it.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 Motion_IsLayoutCompatible(Thing *t, s64 slot) {
    MotionSlots *set = t->motions[0];
    s16 *m;
    s32 n = (s16)slot;
    s32 h = set->slot[(n / 100) * 200 + (n % 100) * set->stride - set->base];

    if (h == 0) {
        return 1;
    }
    m = (s16 *)mflRetrieve(h);
    if (t->type != ACTOR_TYPE_NPC && t->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (t->form == 1) {
        switch (m[1]) {
        case 0x16:
        case 0x49:
            return 1;
        }
    } else {
        switch (m[1]) {
        case 0x16:
        case 0x24:
            return 1;
        }
    }
    return 0;
}
#endif
#ifdef NON_MATCHING   /* 3 of 59 words: the original keeps the step result in v0 across the restore call. It matches
when Model_RestoreBoneParts is a static function of this file, so it belongs in that function's
unit */

/* Code note: 3 of its 59 machine words still differ. It rebuilds exactly when the bone-part helper it calls sits in
   this same file, so it belongs with that helper; the game uses the original machine code meanwhile.
   A near miss kept for later work (see the file top). Moves a character's animation layers on by `tick`
   animation frames and answers what the first layer's move answers (above 0: it ended). With a one-layer set that suits
   (Motion_IsLayoutCompatible) it hides some bone parts for the move and puts them back after. scripted_actor_motion.c
   and player_3.c call it.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s8 advance_motion_with_temp_track_ids(f32 tick, DrawObjFull *o) {
    u8 *set = o->motions[0];
    s32 i;
    s8 r;

    if (set[1] == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, (s16)o->unk1F2)) {
            Model_ClearBonePartsForMotion((Enemy *)o, (s16)o->unk1F2);
            r = advance_track_and_extract_motion(o, 0, tick);
            Model_RestoreBoneParts((Enemy *)o);
            return r;
        }
        return Actor_AdvanceMainMotion(o, tick);
    }
    for (i = set[0] + 1; (u32)i < (u32)(set[0] + set[1]); i++) {
        advance_track_and_extract_motion(o, i, tick);
    }
    return advance_track_and_extract_motion(o, set[0], tick);
}
#endif

/* When a character is hit during some special animations, this picks the hurt step at once instead of the usual one,
   and answers 1 (player.c's hit handling calls it): motionKind 0xB in step 0x47 falls (action 3, step 0, height class
   2); 0x31 goes to hurt step 0x15; 0x27 to 0x14; 0x1A to 0x12; 0x30 in step 0xC5 or 0xC8 goes on to step 0xC7 or 0xCA
   of action 1; 0x28 only loses all health. Else it answers 0. (motionKind is what others see the character doing:
   0x1A going through a door or lift, 0x27 the cry-and-animation step, 0x31 falling off an edge.)
   What the player sees: a character hit in one of these moves reacts in the move's own way, for example falling from
   the edge it stood on, instead of the usual flinch.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 override_hit_reaction(DrawObjFull *o) {
    switch (o->motionKind) {
    case 0xB:
        if (o->act[1] == 0x47) {
            ((HitView *)o)->heightClass = 2;
            o->act[0] = 3;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        break;
    case 0x31:
        o->act[0] = 3;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    case 0x27:
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    case 0x30:
        if (o->act[1] == 0xC5) {
            o->act[0] = 1;
            o->act[1] = 0xC7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        if (o->act[1] == 0xC8) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return 1;
        }
        break;
    case 0x28:
        o->hp = 0; /* no health left */
        return 1;
    case 0x1A:
        o->act[0] = 3;
        o->act[1] = 0x12;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        return 1;
    }
    return 0;
}

/* While a character is held (action 5, flag 0x800000) and aims (an offline computer partner aims at once), this checks
   whether the gun in hand can be fired while held (weapon flag 0x800) and has rounds: then it marks the character's
   struggle count (the presses still needed to get free) with its top bit, the note that a shot is wanted, and
   answers 1, else 0. player.c and File 2's copy call it.
   What the player sees: a held character can shoot its way free instead of struggling.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 ready_held_item_use(DrawObjFull *o) {
    s32 item;

    if (o->act[0] != 5) {
        return 0;
    }
    if (!(o->flags & 0x800000)) {
        return 0;
    }
    if (o->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && o->isNpc != 0 && (o->flags & 0x800000)) {
        o->ctrl.cur |= CTRL_AIM_ANY;
    }
    if (o->ctrl.cur & CTRL_AIM_ANY) {
        item = o->handItem;
        if (item != 0 && (gWeapons[(u16)o->weaponKind].flags & 0x800) && gRoomItemCount[(u8)item][0] != 0) {
            /* match: (kept this way to rebuild the original exactly) the byte is read as a signed number, as the
               original does; the game plays the same. */
            *(s8 *)&o->struggle |= ~0x7F;
            return 1;
        }
    }
    return 0;
}
/* 35 words (the original keeps the element addresses of both vectors in saved registers); next: try pointer locals for
   the three components */
#ifdef NON_MATCHING

/* A near miss kept for later work (see the file top). Puts `out` part way from `from` to `to`, eased in
   and out (a Hermite curve): `elapsed` out of `total` frames of the move (all the way when total is 0). The walks to a
   spot and paired grabs use it; you see the character glide smoothly into place.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total) {
    f32 delta[3];
    f32 progress;
    f32 dist;

    if (total == 0.0f) {
        progress = 1.0f;
    } else {
        progress = elapsed / total;
    }
    progress = plFCVFcurveInterpolateHermite(progress, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    delta[0] = to[0] - from[0];
    delta[1] = to[1] - from[1];
    delta[2] = to[2] - from[2];
    dist = progress * flAbs(flvecCalcLength(delta));
    flvecNormalize(delta);
    delta[0] *= dist;
    delta[1] *= dist;
    delta[2] *= dist;
    out[0] = from[0] + delta[0];
    out[1] = from[1] + delta[1];
    out[2] = from[2] + delta[2];
}
#endif

/* Works out where a character should stand to face the wall it touches: `radius` game units out from the touch point,
   facing the wall. With a `tolerance` (an angle; 0x10000 is a full turn) it answers 0 when the character faces further
   than that from the wall, else 1. action_checks.c uses it before pushing or using a wall.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
s32 prepare_contact_alignment(DrawObjFull *o, s32 tolerance, f32 radius) {
    AlignView *v = (AlignView *)o;
    s32 zero[3];
    s32 yaw;

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;
    yaw = Geom_HeadingTo((f32 *)zero, o->probeNormal);
    if ((s16)tolerance != 0) {
        if (!(flAbs((f32)(s16)(o->rot[1] - ((s16)yaw + 0x8000))) <= (f32)tolerance)) {
            return 0;
        }
    }
    v->target[0] = o->probeHit[0] + radius * func_3400C0(yaw);
    v->target[2] = o->probeHit[2] + radius * func_340100(yaw);
    v->target[1] = o->pos[1];
    v->targetYaw = (s16)yaw + 0x8000;
    return 1;
}
/* 78 words (the original keeps five saved registers for the record walk and the table rows); next: try the table rows
   as pointers advanced with the record */
#ifdef NON_MATCHING

/* A near miss kept for later work (see the file top). Sets an NPC up from its model's records: its health (a random
   maximum in its health band, times its start fraction), speed, turn rate, size and three more values the code copies
   without showing their use (two bytes and a number at 0xAA8, 0xB99 and 0xBBE). Runs
   when an NPC or a picture model is set up (player_model_slots.c, screen_pictures.c).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void initialize_custom_actor(DrawObjFull *o) {
    CustomView *v = (CustomView *)o;
    CustomRecord *rec = gNpcIdRecords;
    s32 id;
    s32 hi;
    s32 lo;
    CustomIdRow *row;
    f32 size;

    if (o->npcModel != 0) {
        id = o->npcModel - 1;
        while (rec->id != 0x3E7 && rec->id != id) {
            rec++;
        }
        lo = D_006E6C10[rec->healthBand & 7].lo;
        hi = D_006E6C10[rec->healthBand & 7].hi;
        row = &gNpcModelTable[id];
        o->maxHp = lo + random_number(0) % (hi - lo + 1);
        o->hp = (f32)o->maxHp * D_0023AE68[rec->healthFraction & 7];
        v->unkBBE = rec->flagByte;
        v->unkBC0 = D_006E6BD0[rec->speedBand & 7];
        v->unkBC4 = rec->turnRate;
        v->unkB99 = row->byte2;
        v->unkB9A = row->byte3;
        v->unkAA8 = row->value;
        size = row->size;
        o->scale[2] = size;
        o->scale[1] = size;
        o->scale[0] = size;
    }
}
#endif

/* A player's virus gauge is full: the character dies and is out of play (its gauge set to the maximum). Runs from the
   item screen, the map and the online messages when that happens.
   Steps: for another machine's player, it leaves its room, drops its item claims and lets go of any push box or floor
   grid it held. Then (once: status bit 4, "out of play", stops it running again) it is set down, drops what it holds
   and starts dying (what others see it doing: 0xA0, "dying"): the dead action at its first step, step 0, when it was
   free to fall at once (in our room with flag 0x100, or elsewhere in a normal action 1 step), else the dead action's
   step 8 with status bit 0x1000 (what that bit is for is not known yet). This machine's own player tells the others.
   What the player sees: the character collapses and dies; that player is out.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_BecomeZombie(DrawObjFull *o) {
    u8 area;

    if (is_locally_controlled_actor(o) == 0) {
        announce_player_left_room(o->kind);
        ItemSlot_ClearReservations(o->kind);
        if (o->motionKind == 8) {
            s32 held = o->unkCB0;
            if (held != 0) {
                u8 me = gGamePlayerNo[0];
                u8 *slot = D_00477A80[me];
                if ((u8)held == *slot) {
                    *slot = 0;
                }
                Grid_ResetRequest(o->unkCB0);
                o->unkCB0 = 0;
                o->status &= ~0x04000000;
            }
        }
        if (o->status & 0x4000) {
            o->status &= ~0x4000;
            o->unkCB0 = 0;
            if (o->room == gOptions.room) {
                if (Grid_FindUnder(&area, o->pos) != 0) {
                    Grid_DecrementCount(area);
                }
            }
        }
    }
    if (!(o->status & 4)) {
        o->status &= ~0x18;
        Char_Recover(o, 5);
        o->status &= ~0x80;
        o->status |= 0x40000020;
        o->status |= 4;
        o->virus = gVirusMax[o->character];
        if (is_locally_controlled_actor(o) == 0) {
            Char_DropHeldItems(o, 1);
        }
        if (o->room == gOptions.room) {
            if (o->flags & 0x100) {
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
            } else {
                o->status |= 0x1000;
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->status |= 0x1000;
            }
        } else {
            switch (o->act[0]) {
            case 1:
                switch (o->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 21:
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                    break;
                default:
                    o->status |= 0x1000;
                    Char_DropHeldItems(o, 0); /* drop what it holds */
                    o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                    o->act[0] = 4;
                    o->act[1] = 8;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o); /* remember where it stands as this begins */
                    o->status |= 0x1000;
                    break;
                }
                break;
            case 4:
                break;
            default:
                o->status |= 0x1000;
                Char_DropHeldItems(o, 0); /* drop what it holds */
                o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
                o->act[0] = 4;
                o->act[1] = 8;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o); /* remember where it stands as this begins */
                o->status |= 0x1000;
                break;
            }
        }
        if (is_locally_controlled_actor(o) == 1) {
            announce_own_player_left_room(o->kind); /* tell the other players' machines it has left its room */
            Char_SendOwnUpdate(o, 1);
            Char_SendOwnUpdate(o, 7);
        }
    }
}

/* A player's once-a-frame update: clears the things that last one frame (item events, used slot, move flags, head turn,
   being hit), gives it a shadow unless the room has none, wipes another machine's player's controls online (they come
   by message), then runs its step (Player_Step), its move and its matrix (the numbers that place and turn its model).
   What the player sees: each character moving, one frame at a time.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void reset_player_frame_and_step(DrawObjFull *o) {
    D_0023BF0C = 0;
    o->collMask = 0x1FFFF;
    ((PlayerFrameView *)o)->unk194 = 0;
    o->usedSlot = 0;
    o->itemEvents = 0;
    o->unkB9D[1] = 0;
    o->moveFlags = 0;
    o->headAngleSet[0] = 0;
    o->headAngleSet[1] = 0;
    if (D_0048BF88[0] == 0) {
        o->castsShadow = 1;
    }
    if (is_session_submode_1_or_2() == 1) {
        if (o->type == ACTOR_TYPE_PLAYER && o->kind != gGamePlayerNo[0]) {
            memset(&o->ctrl, 0, 0x30);
        }
    }
    o->noHitTimer = 0;
    Player_Step(o);
    Char_RotatedDisplacement(o);
    Char_UpdateMatrix(o);
}

/* Runs once a frame after all the players have moved: for each player in our room it checks floor switches, turns the
   head (by what it is doing), updates the face, and adds to this player's play record (distance walked, and frames
   spent in each health state: Fine, Caution, Danger, or bleeding or poisoned, status 1 or 2). It also swaps the
   walking steps for water (Char_RemapStep) and, for a character holding an item ready (status bit 0x80000000),
   updates the held item (Char_UpdateHeldItem). Both the play phase and the room start call it.
   What the player sees: characters turn their heads to look about, and the results screen's play record grows.
   Code note: match: (kept this way to rebuild the original exactly) some head calls pass one number fewer than the
   function takes, as the original does; the game plays the same.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Players_AfterUpdate(void) {
    DrawObjFull *p;
    f32 h;
    u32 i;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        if (is_session_offline() == 1) {
            gGame.playerNo = p->kind;
        }
        p->flags &= ~0x80;
        if (p->status & 0x80000000) {
            Char_UpdateHeldItem(p);
        }
        if (p->room != gOptions.room) {
            continue;
        }
        Zone_CheckFloorSwitches(p);
        Char_RemapStep(p);
        if (p->type == ACTOR_TYPE_PLAYER) {
            if (p->act[0] == 1 && !(p->status & 0x80)) {
                switch (p->motionKind) {
                case 0:
                    if (p->act[1] != 0) {
                        Char_ReadHeadTurn(p);
                    } else {
                        Char_UpdateHeadLook(p);
                    }
                    break;
                case 1:
                case 3:
                case 25:
                    Char_UpdateHeadLook(p, 1);
                    break;
                case 2:
                    switch (p->motion) {
                    case 0x2011:
                    case 0x2014:
                        Char_ReadHeadTurn(p);
                        break;
                    default:
                        Char_UpdateHeadLook(p);
                        break;
                    }
                    break;
                default:
                    Char_ReadHeadTurn(p, 1);
                    break;
                }
            } else {
                Char_ReadHeadTurn(p);
            }
        }
        Char_UpdateFace(p);
        if (is_locally_controlled_actor(p) == 1 && !(p->status & 4)) {
            gScoreRecords.dist += flAbs(*(f32 *)&p->rootMove[2]);
            if (p->status & 1) {
                gScoreRecords.status1++;
            } else if (p->status & 2) {
                gScoreRecords.status2++;
            } else {
                h = (f32)p->hp / (f32)(p->maxHp >= p->hp ? p->maxHp : p->hp);
                if (h >= 0.75f) {
                    gScoreRecords.fine++;
                } else if (h >= 0.5f) {
                    gScoreRecords.caution++;
                } else if (h >= 0.25f) {
                    gScoreRecords.caution++;
                } else {
                    gScoreRecords.danger++;
                }
            }
        }
    }
    if (is_session_offline() == 1) {
        gGame.playerNo = 0;
    }
}

/* Step 0x38's round-by-round loading for loading style 0x20 (Char_StepReload): one round goes in when the hands'
   animation reaches a set frame (kept in the animation layer, unk20C); at the animation's end it goes on to `nextAct`
   when the gun is full, the rounds ran out, or this machine's player let go of the use-item button.
   What the player sees: the character pushes rounds in one at a time until full or you let go.
   Code note: match: (kept this way to rebuild the original exactly) the let-go case ends in a way of its own, as in
   the original.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void advance_item_use_phase_a(DrawObjFull *o, ItemSlot *it, u8 nextAct) {
    MotionView *v = (MotionView *)o;

    if (Motion_PassesFrame(o, 1, v->unk20C, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->items[o->loadPlace], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    Actor_AdvanceMotionTracks(o, o->motionSpeed); /* move the animation on by one frame */
    if (v->unk211 & 0x40) {
        if (it->count == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == gGame.playerNo && !(o->ctrl.cur & CTRL_USE_ITEM)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
            /* match: (kept this way to rebuild the original exactly) this case ends in a way of its own, as in the
               original; the game plays the same. */
            return;
        }
    }
}

/* In action 1, step 0xF (moving forward on a lift floor), puts the character's place into its matrix (the numbers that
   place and turn its model), turns it to stand along a direction the character keeps (a three-number direction, with
   a mode number beside it that says how) and builds the matrix again. item_use_and_interaction_jobs.c calls it. The
   player sees the character stand along the slope or lift it is on.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void align_actor_up_and_build_matrix(Thing *t) {
    if (t->act[0] == 1 && t->act[1] == 0xF) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    Quat_AlignToAxis((u8 *)t + 0xD18, (u8 *)t + 0xD00, FIELD(t, s8, 0xBA3));
    build_actor_matrix_from_deltas(t);
}

/* Passes on the use of an item on another player (the item screen's confirm boxes call it): offline it shows the
   item's notice lines at once; online, for this machine's player, it sends the notice to the others (a short message,
   kind 0xD, "an item was used on you"), and offline with the other player in the same room it keeps `value` in that
   player's record for 150 frames (5 seconds at 30 a second). The player sees the notice of the item used.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void route_item_notice_to_peers(s32 actor, s32 other, s32 id, s32 value,
                                                                          s32 extra) {
    u8 m[8];

    if (is_session_submode_1_or_2() == 0) {
        show_item_notice_lines(id, actor, extra);
        return;
    }
    if (actor == gGamePlayerNo[0]) {
        m[0] = 0xD;
        m[1] = 8;
        *(s16 *)&m[4] = id;
        m[6] = extra;
        m[2] = 0;
        m[3] = other;
        Session_SendMessage(actor + 1, m, 0, 4);
        if (is_session_offline() == 1) {
            if (D_00477DC0[other].v != 0 && D_00476FB2[actor].v == D_00476FB2[other].v) {
                D_00477E5A[other].v = 0x96;
                D_00477E5C[other].v = value;
            }
        }
    }
}

/* Tells the other players' machines that this player is in the game (a short member message, kind 6 with notice kind
   1, "I am here"). File 1's scenario start (game_phase_scenario_intro_f1.c) sends it. The player sees nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void Room_SendMemberNotice(void) {
    u8 m[8];

    m[0] = 1;
    m[1] = 8;
    m[2] = gGamePlayerNo[0];
    m[3] = 0;
    m[4] = gGamePlayerNo[0];
    Session_SendMessage(6, m, 0, 4);
}

/* Marks a player as present in the session's list of members (a set of yes/no marks, one bit for each player, kept in
   game memory); the player's number is the fifth byte of the member notice p. aq09.c calls it when a member notice
   arrives online. The player sees nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void mark_member_bit(u8 *p) {
    u16 bit = 1 << p[4];

    D_0048C02B[0] &= ~bit;
    D_0048C02B[0] |= bit;
}

/* Makes an effect from the game's list of effect pictures and models (the entry for `id`), with its size and colour
   reset. Out: the effect, or NULL when none is free. player_4.c uses it; the player sees that effect appear. File 2's
   copy is Effect_AllocFromId.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
void *allocate_render_work(s16 id) {
    void *r;
    s16 k = IdList_IndexOf(id);

    if (k != -1) {
        if ((r = Effect_Alloc(NULL, 0, 1)) != NULL) {
            Effect_ResetScaleAndColour(r, k);
        }
        return r;
    }
    return NULL;
}

/* The once-a-frame update of NPC models 0x64 and 0x6A (the NPC pool picks it by model): runs the step for the NPC's
   command state (0 set up, 1 start, 2 normal, 3 hurt, 4 dead, 5 put the saved pose back, 6 walk to the next room, 7
   talk), then the updates every NPC gets. The player sees that person move about, talk and react.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc64_Update(Npc *n) {
    switch (n->state) {
    case 0:
        Npc_InitCommandStep1(n);
        break;
    case 1:
        Npc_EnterCommandStep2(n);
        break;
    case 2:
        Npc64_UpdateNormal(n);
        break;
    case 3:
        Npc64_WaitForLife(n);
        break;
    case 5:
        Npc_StepRestorePoseCmd(n);
        break;
    case 6:
        Npc64_WalkToNextRoom(n);
        break;
    case 7:
        Npc64_ConversationTurn(n);
        break;
    case 4:
        Npc_DeadNoop(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* Command state 2 of NPC models 0x64 and 0x6A: while the NPC is well it runs its room-script phases and its
   conversation turn; when it is hurt (Npc_GetLifeStatus answers 1) it goes to state 3, when dead (any other answer
   but 0, well) to state 4 with no health, and tells the others.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Npc64_UpdateNormal(Npc *n) {
    s32 life = Npc_GetLifeStatus(n);

    if (life == 0) {
        dispatch_class64_script_phases(n);
        Npc_StepConversationTurn(n, (u8 *)n + 0x10A4);
        return;
    }
    if (life == 1) {
        n->state = 3;
    } else {
        n->state = 4;
        n->hp = 0; /* no health left */
        queue_actor_message_with_zero_payload(n->slot);
    }
    Npc_SendActionToOthers(n, 0);
}

/* Mode 0: unless `gate` is set, rolls the timers of the enemies that move between rooms (roll_relocation_timers); mode
   1: unless `gate` is set, passes a and b (two numbers its callers give; what they are is not known yet) to
   func_0069C4C0, a function not decompiled yet. Out: what that answered, else 0. The leech man's target search and
   player_3.c and player_4.c call it. The player sees enemies wander between rooms when their timers run out.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 1 only.
   Versions: Japanese. */
s32 dispatch_relocation_query(s32 a, s32 b, s32 gate, s32 mode) {
    s32 ret = 0;
    s32 m = mode & 0xFF;

    if (m == 0) {
        if (gate & 0xFF) {
            ret = 0;
        } else {
            ret = roll_relocation_timers();
        }
    }
    if (m == 1) {
        if (gate & 0xFF) {
            return ret;
        }
        ret = func_0069C4C0(a, b);
        return ret;
    }
    return ret;
}
