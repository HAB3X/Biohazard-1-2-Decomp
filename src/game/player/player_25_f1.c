/* FILE 1 ONLY | game > player > player_25_f1.c */
/* File 1's pieces of the player and NPC code not yet sorted: special hurt steps, firing while held, facing a wall,
   a player whose virus gauge filled, a player's once-a-frame update and what runs after all players moved (head,
   face, play record), round-by-round loading, member notices, and the update of NPC models 0x64 and 0x6A. Frames: 30 a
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
    u8 padAAC[CHR(0xB99) - CHR(0xAAC)];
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
    u8 pad0[CHR(0xC34)];
    f32 target[3];
    u8 padC40[0xC4C - 0xC40];
    s16 targetYaw;
} AlignView;

/* The player members that object.h does not name. */
typedef struct {
    u8 pad0[0x194];
    s32 unk194;
} PlayerFrameView;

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


/* Sets up an NPC that has a custom id (o->npcModel, counted from 1): gives it its health, its three modifiers and
   its size from the tables for that id.
   When it runs: when an NPC or a picture model is set up (player_model_slots.c, screen_pictures.c); the player sees
   the NPC at its own size.
   In: o, the NPC. Nothing happens when npcModel is 0.
   The id's record (gNpcIdRecords, which ends at id 999) names a health band; the full health is drawn at random
   between the band's lowest and highest (D_006E6C10), and the health it starts with is that times a fraction
   (D_0023AE68). unkBBE, unkBC0 and unkBC4 come from the record, unkB99, unkB9A, unkAA8 and the size (the same on
   all three axes) from the id's row of gNpcModelTable; what the unk members are for is not known yet.
   Code note (match): the id is narrowed to 16 bits before 1 is taken off, the random number is used as 16 bits, and
   the row is indexed again at each use; all three give the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void initialize_custom_actor(DrawObjFull *o) {
    CustomView *v = (CustomView *)o;
    CustomRecord *rec = gNpcIdRecords;
    s32 npc;
    s32 id;
    s32 band;
    s16 lo;

    npc = o->npcModel;
    if (npc != 0) {
        /* Find the id's record; the list ends at id 999, whose record serves any id not listed. */
        id = (u16)npc - 1;
        while (rec->id != 0x3E7) {
            if (rec->id == id) {
                break;
            }
            rec++;
        }
        /* Health: a random amount inside the record's band, then the starting fraction of it. */
        band = rec->healthBand & 7;
        lo = D_006E6C10[band].lo;
        o->maxHp = lo + (u16)random_number(0) % (D_006E6C10[band].hi - lo + 1);
        o->hp = (f32)o->maxHp * D_0023AE68[rec->healthFraction & 7];
        /* Modifiers from the record and from the id's row. */
        v->unkBBE = rec->flagByte;
        v->unkBC0 = D_006E6BD0[rec->speedBand & 7];
        v->unkBC4 = rec->turnRate;
        v->unkB99 = gNpcModelTable[id].byte2;
        v->unkB9A = gNpcModelTable[id].byte3;
        v->unkAA8 = gNpcModelTable[id].value;
        /* Size, the same on all three axes. */
        o->scale[0] = o->scale[1] = o->scale[2] = gNpcModelTable[id].size;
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
    Quat_AlignToAxis((u8 *)t + ENM(0xD18), (u8 *)t + ENM(0xD00), FIELD(t, s8, CHR(0xBA3)));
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
        Npc_StepConversationTurn(n, (u8 *)n + CHR(0x10A4));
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
