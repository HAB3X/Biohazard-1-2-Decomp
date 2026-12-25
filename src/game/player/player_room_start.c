// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > player_room_start.c */
/* The players when a room starts (set up, placed at the start points, their following effects), and the players'
   update once a frame and after it. Frames are 30 a second.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "thing.h"
#include "gamedecl.h"
#include "game_player_f2_decls.h"
#include "partner_ai_talking.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "collection_f2.h"
#include "enemy_ai.h"
#include "enemy_placement.h"
#include "enemy_update.h"
#include "game_effects_decls.h"
#include "game_rooms_objects_decls.h"
#include "offline_mode_decls.h"
#include "game_setup.h"
#include "tentacle_tip.h"
#include "game_player_movement_decls.h"
#include "game_enemies_placement_decls.h"
#include "online_front_end_small_decls.h"
#include "game_player_decls.h"
#include "player_room_start_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#include "world_state.h"

void deactivate_type_four_position_records(u8 a);
void collect_item_positions(u16 scenario);

/* Sets up this machine's own player (offline: player 0) as a new room starts: it is in the room and shown, and what it
   does next is picked from how it arrived.
   When it runs: once for that player each time a room starts (Player_RoomStart in File 1, Char_ResetForRoomChange in
   File 2).
   Steps (1 always, then the first of 2 to 8 that applies):
     1. Offline, the item slots' reservations are cleared. Playing Jim, the map's item places are gathered again
        (collect_item_positions).
     2. It came through a door (doorPending): the door's zone action runs and the other machines are told.
     3. Dead (action 4) or lying down (motion kind 0x28): flag 4 is set and it stays as it was.
     4. Status bit 0x40000 (File 2: 0x100000): it dies at once (Player_ForceDead).
     5. Status bits 0x4A0 (File 2: 0x70): it drops what it holds and goes to action 4, step 8 (dying).
     6. No health left: its end action is picked (Char_PickEndAction).
     7. Flag 1 (it was just put at a start point): it starts fresh, standing (action 1, step 0).
     8. Otherwise flag 4 is set.
   In: p, the player. Out: nothing.
   Name: worked out from what it does.
   How the games differ: File 2 clears the reservations and box pushes only for a player (not a partner), also resets
   the partners' modes for the room (Partner_SetModesForRoom), and uses its own status bits (in brackets above).

   Games: Both games.
   Versions: Japanese. */
void Player_RoomStartOwn(DrawObjFull *p) {
    p->room = gOptions.room;
    p->visible = 1; /* drawn */
    /* 1. Offline: no item slot is reserved any more. Jim: the map's item places again. */
    if (is_session_offline() == 1) {
#ifdef VERSION_F2
        /* File 2 clears the reservations only for a player, and resets the partners' modes. */
        if (p->isNpc == 0) {
            ItemSlot_ClearAllReservations();
            Grid_ClearPushes();
        }
        Partner_SetModesForRoom();
#else
        ItemSlot_ClearAllReservations();
#endif
    }
    if (p->character == CHARACTER_JIM && p->isNpc == 0) {
        deactivate_type_four_position_records(p->character);
        collect_item_positions(p->room);
    }
    /* 2. Came through a door: the door's zone action. */
    if (p->doorPending != 0) {
        Char_DoZoneAction(p, 1);
        Char_SendUpdate(p, 3); /* (online) tell the other players' machines (update kind 3) */
        Char_SendUpdate(p, 1); /* (online) send its new step to the other players' machines */
        return;
    }
    /* 3 to 8: by what it is doing. */
    switch (p->act[0]) {
    case 4:
        p->flags |= 4;
        return;
    case 1:
    case 2:
    case 3:
    case 5:
    default:
        if (p->motionKind == 0x28) {
            p->flags |= 4;
            return;
        }
        if (p->status & VER(0x40000, 0x100000)) {
            VER(Player_ForceDead, kill_player_actor)(0);
            Char_SendUpdate(p, 1); /* (online) send its new step to the other players' machines */
            return;
        }
        if (p->status & VER(0x4A0, 0x70)) {
            Char_DropHeldItems(p, 0); /* drop what it holds */
            p->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            p->act[0] = 4;
            p->act[1] = 8;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p); /* remember where it stands as this begins */
            p->status |= VER(0x1000, 0x400000);
            Char_SendUpdate(p, 1); /* (online) send its new step to the other players' machines */
            return;
        }
        if (p->hp == 0 && !(p->status & VER(0x18, 0x8))) {
            Char_PickEndAction(p, 0);
            return;
        }
        if (p->flags & 1) {
            p->flags &= ~1;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p); /* remember where it stands as this begins */
            Char_SendUpdate(p, 1); /* (online) send its new step to the other players' machines */
            return;
        }
        p->flags |= 4;
        return;
    }
}

/* Sets up any other player as a new room starts in File 1: another machine's player online, or a partner offline.
   When it runs: once for each such player each time a room starts (Player_RoomStart).
   Steps:
     1. Not online: it is put in the room, shown, standing.
     2. An offline partner: with status bit 0x40 it keeps what it does (flag 4); without flag 0x80, or with flag 1, it
        starts fresh, standing.
     3. Down (status bits 0x120): status bit 0x40 is set.
     4. In the room shown: in step 0xD7 flag 1 is dropped. With flag 1 (just put at a start point) it stands, unless it
        is dead or in step 0x60 (flag 4), or in action 6 or 7 (left as it is). Without flag 1: flag 4.
     5. Otherwise flag 1 (with status bit 0x40) or flags 0x81 are dropped.
   In: p, the player. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Player_RoomStartOther(DrawObjFull *p) {
    /* 1. Not online: here, shown, standing. */
    if (is_session_submode_1_or_2() == 0) {
        p->room = gOptions.room;
        p->visible = 1; /* drawn */
        p->motionKind = 0; /* what others see it doing: nothing special */
        p->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        p->act[0] = 1;
        p->act[1] = 0;
        p->act[2] = 1;
        p->act[3] = 0;
        Char_SaveStart(p); /* remember where it stands as this begins */
        Char_StartMotion(p, 0x2050, 0.0f, 0.0f); /* the standing animation, blended in over 0 frames */
        Actor_SetTrackRestartMarks(p); /* mark every animation layer to start over */
        return;
    }
    /* 2. An offline partner. */
    if (is_session_offline() == 1 && p->isNpc != 0) {
        if (p->status & 0x40) {
            p->flags |= 4;
            return;
        }
        if (!(p->flags & 0x80) || (p->flags & 1)) {
            p->flags &= ~0x81;
            p->act[0] = 1;
            p->act[1] = 0;
            p->act[2] = 0;
            p->act[3] = 0;
            Char_SaveStart(p); /* remember where it stands as this begins */
            return;
        }
    }
    /* 3. Down. 4. In the room shown. */
    if (p->status & 0x120) {
        p->status |= 0x40;
    }
    if (p->room == gOptions.room) {
        if (p->act[0] == 1 && p->act[1] == 0xD7) {
            p->flags &= ~1;
        }
        if (p->flags & 1) {
            p->flags &= ~1;
            switch (p->act[0]) {
            case 4:
                p->flags |= 4;
                return;
            case 1:
                if (p->act[1] == 0x60) {
                    p->flags |= 4;
                    return;
                }
                /* fall through: any other step of action 1 stands */
            case 0:
            case 2:
            case 3:
            case 5:
            default:
                p->act[0] = 1;
                p->act[1] = 0;
                p->act[2] = 0;
                p->act[3] = 0;
                Char_SaveStart(p); /* remember where it stands as this begins */
                return;
            case 6:
            case 7:
                break;
            }
        } else {
            p->flags |= 4;
            return;
        }
    }
    /* 5. Drop the start-point flag. */
    if (p->status & 0x40) {
        p->flags &= ~1;
    } else {
        p->flags &= ~0x81;
    }
}

/* Resets one player for a new room in File 1: clears its animation layers, its fade, its tilt and some status bits,
   then sets it up as this machine's own player (Player_RoomStartOwn) or as another (Player_RoomStartOther). Offline, a
   partner also enters the room (Partner_EnterOrLeaveRoom). Then the game mode program is told the player is in the
   room.
   When it runs: once for each player each time a room starts (Players_RoomStart). Players not in the game are skipped.
   In: p, the player. Out: nothing.
   Name: worked out from what it does.
   How the games differ: File 2 does this in Char_ResetForRoomChange (player_34_f2.c).

   Games: File 1 only.
   Versions: Japanese. */
void Player_RoomStart(DrawObjFull *p) {
    u8 i;

    if (p->active == 0) {
        return;
    }
    /* Clear what belongs to the last room: animation layers, fade, tilt, some status bits. */
    p->status &= ~0x10000;
    p->fired = 0;
    clear_motion_links_over_node_tree(*(void **)((u8 *)p->model + 0x820));
    /* The animation must not move it this frame. */
    p->rootMove[0] = 0;
    p->rootMove[1] = 0;
    p->rootMove[2] = 0;
    for (i = 0; i < 12; i++) {
        memset((u8 *)p + 0x1E4 + i * 0x20, 0, 0x20);
    }
    p->flags |= 0x08000000;
    p->unkBD0 = 0;
    p->fadeColor = -1;
    p->fadeStep = 0;
    p->fadeTime = 0;
    p->flags &= ~0xC000;
    p->status &= 0xDBD7FFFF;
    p->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
    p->tilt = 0;
    p->motion = 0;
    p->unkF4[0x13F - 0xF4] = 0;
    p->unkC64 = 0;
    if ((p->flags & 0x80) && p->reactionPending == 2) {
        p->reactionPending = 0;
    }
    /* Ours or another's; offline a partner enters the room too. */
    if (is_session_offline() == 1) {
        if (p->kind == 0) {
            Player_RoomStartOwn(p);
        } else {
            Player_RoomStartOther(p);
        }
        if (p->isNpc != 0) {
            Partner_EnterOrLeaveRoom(p, 0);
        }
    } else if (p->kind == gGame.playerNo) {
        Player_RoomStartOwn(p);
    } else {
        Player_RoomStartOther(p);
    }
    route_session_op_two_zero_args(p->kind);
}

/* Sets up all the players as a new room starts, then what goes with them: offline the room script's set-up runs around
   it (func_00825E30, modes 2 and 0). Each player in the room shown gets its following effects (File 1 only), a poisoned
   one its poison effect, and our player counts one more of each enemy type now in the room (a byte per type, from 0xFB0
   in File 1, 0xFCC in File 2; it stops at 0xFF).
   When it runs: once each time a room starts (game_setup.c).
   Name: worked out from what it does.
   How the games differ: File 2 resets each player with Char_ResetForRoomChange and has no following effects here.

   Games: Both games.
   Versions: Japanese. */
void Players_RoomStart(void) {
    DrawObjFull *p;
    Thing *t;
    u8 i;

    if (is_session_offline() == 1) {
        func_00825E30(2);
    }
    for (i = 0; i < gCharacterCount; i++) {
#ifdef VERSION_F2
        Char_ResetForRoomChange((ActorF2 *)&gPlayers[i]);
#else
        Player_RoomStart(&gPlayers[i]);
#endif
    }
    if (is_session_offline() == 1) {
        func_00825E30(0);
    }
    /* Following effects (File 1) and poison effects. */
    for (i = 0; i < gCharacterCount; i++) {
        p = &gPlayers[i];
#ifndef VERSION_F2
        if (gOptions.room == p->room) {
            Effect_SpawnPlayerFollowers(p);
        }
#endif
        if (p->status & 2) {
            Effect_NewPoisonEffect(p);
        }
    }
    /* Our player counts each enemy type it meets in this room (one byte per type, up to 0xFF). */
    p = &gPlayers[gGame.playerNo];
    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->active != 0 && t->visible != 0) {
            if (*(u8 *)((s32)p + t->kind + VER(0xFB0, 0xFCC)) != 0xFF) {
                (*(u8 *)((s32)p + t->kind + VER(0xFB0, 0xFCC)))++;
            }
        }
    }
}

#ifdef VERSION_F2
/* File 2's room objects as Players_Update reads them (0x40 bytes each): who (0x19) holds a bit (1 << kind) for each
   player whose stepping off the object is sent to the server. */
typedef struct {
    u8 unk0[0x19];
    u8 who;             /* 0x19 */
    u8 unk1A[0x40 - 0x1A];
} AreaDef;

extern AreaDef gRoomObjects[];
void Player_Step(DrawObjFull *o);
void nudge_actor_by_surface_offset(DrawObjFull *p);

/* File 2's update of every player, once a frame: what each one does, its movement, and the room object it stands on.
   When it runs: once a frame while you play (game_phase_playing.c, game_setup.c).
   Steps, for each player in the game:
     1. Clear this frame's flags; offline the player counts as "us" while it runs, and a partner thinks first
        (Partner_StepFrame).
     2. Out of the room shown: hidden; offline its bleeding and poison still go on (Player_UpdateStatusEffects).
     3. Its face, its controls (online, another machine's player gets none here), its held-still check and its step
        (Player_Step); then its movement (an online slide, Char_StepNetPush's copy Player_StepBeingMoved, or its own
        move), its collision sphere and drawing.
     4. Standing on a room object (a box, a lift: Grid_FindOccupantUnder): its height is added, walls do not stop it; on
        stepping off (or at once with status bit 0x100), players the object lists send notice 6
        (clear_answer_and_send_item_message).
     5. Its colour fade; the item events of the frame are sent to the others (update kind 7).
   Name: worked out from what it does.
   How the games differ: File 1's copy (below) moves the box grid itself (Grid_FindUnder, Grid_MoveChar) and has no
   notices.

   Games: File 2 only.
   Versions: Japanese. */
void Players_Update(void) {
    u8 i;
    DrawObjFull *p;
    s8 area;

    if (is_session_offline() == 1) {
        Players_UpdateDanger();
    }
    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        /* 1. This frame's flags start clear. */
        D_0023BF0C = 0;
        p->collMask = 0x1FFFF;
        *(s32 *)p->unk194 = 0;
        p->usedSlot = 0;
        p->itemEvents = 0;
        p->unkBB5[1] = 0;
        p->moveFlags = 0;
        p->headAngleSet[0] = 0;
        p->headAngleSet[1] = 0;
        p->actionFlags &= ~2;
        p->status &= 0xFBFF77FF;
        p->flags &= ~0x40;
        p->castsShadow = 1;
        p->loadShown = 0;
        p->unkFAB = 0;
        if (p->noHitTimer == 0xFF) {
            p->noHitTimer = 0;
        }
        if (is_session_offline() == 1) {
            gGame.playerNo = p->kind;
            if (p->isNpc != 0) {
                Partner_StepFrame(p);
            }
        }
        /* 2. Not in the room shown: hidden (no update while a message plays). */
        if (gGame.msgPlaying == 0) {
            if (p->room != gOptions.room) {
                p->visible = 0; /* not drawn */
                if (is_session_offline() == 1) {
                    Player_UpdateStatusEffects(p);
                }
                p->hasTarget = 0;
                p->status &= ~0x2000;
                p->status &= 0xFEFFFFFF;
                p->flags &= 0xFA9CFEFF;
                continue;
            }
            if (!(p->status & 0x100)) {
                p->visible = 1; /* drawn */
            }
        }
        /* 3. Face, controls, step and movement. */
        Char_LinkFace(&p->person);
        copy_mapped_input_to_actor(p);
        p->flags &= 0xFA9DFFFF;
        if (is_session_submode_1_or_2() == 1 && p->kind != gGame.playerNo) {
            memset(&p->ctrl, 0, sizeof(Ctrl));
        }
        Player_StepHeldStill(p);
        Player_Step(p);
        if (Player_StepBeingMoved(p) != 0) {
            Char_UpdateMatrix(p);
            p->moveFlags |= 4; /* for this frame: nothing can hit it */
        } else {
            Char_RotatedDisplacement(p);
            Char_UpdateMatrix(p);
        }
        Char_StepCollSphere(p);
        Actor_QueueTagged(&p->actor);
        if (p->flags & 0x08000000) {
            p->flags &= ~0x08000000;
            Character_TurnSphereCentre(p);
        }
        nudge_actor_by_surface_offset(p);
        /* 4. On a room object: its height, and the notice when the player steps off. */
        if (Grid_FindOccupantUnder(&area, p->pos) != 0) {
            p->floorY += func_0068B270(p->unkCB0);
            p->moveFlags |= 1; /* for this frame: walls do not stop it */
            if (p->status & 0x100) {
                p->status &= 0xFEFFFFFF;
                if ((1 << (p->kind & 3)) & gRoomObjects[p->unkCB0].who) {
                    func_0068AA90(p->unkCB0, p->kind);
                    clear_answer_and_send_item_message(p, 6, p->unkCB0);
                }
            } else {
                p->status |= 0x1000000;
            }
        } else if ((p->status & 0x1000000) && !(p->moveFlags & 2)) {
            if ((1 << (p->kind & 3)) & gRoomObjects[p->unkCB0].who) {
                func_0068AA90(p->unkCB0, p->kind);
                clear_answer_and_send_item_message(p, 6, p->unkCB0);
            }
            p->status &= 0xFEFFFFFF;
        }
        /* 5. Colour fade, and the frame's item events to the others. */
        Char_UpdateColourFade(p);
        if (p->itemEvents != 0) {
            Char_SendUpdate(p, 7); /* (online) tell the other players' machines (update kind 7) */
            p->itemEvents = 0;
        }
        p->hasTarget = 0;
        FIELD(p, u8, 0x10D1) = 0;   /* (its unk10A9: File 2's fields past 0xFB0 aren't all mapped) */
        if (disabled_feature_query_zero(8)) {
            p->status |= 0x10000000;
        } else {
            p->status &= 0xEFFFFFFF;
        }
        func_0063E070(p, 0);
        if (p->kind == gGame.playerNo) {
            gGame.unkB9 = 0;
        }
    }
    if (is_session_offline() == 1) {
        gGame.playerNo = 0; /* offline, "us" is player 0 again */
    }
}
#else
/* File 1's update of every player, once a frame: what each one does, its movement, and the box it stands on.
   When it runs: once a frame while you play (game_phase_playing.c, game_setup.c, and while a message plays:
   game_phase_play_message_f1.c).
   Steps, for each player in the game:
     1. Clear this frame's flags; offline the player counts as "us" while it runs, and a partner thinks first
        (Partner_StepFrame).
     2. Out of the room shown: hidden; offline its bleeding and poison still go on (Player_UpdateStatusEffects).
     3. Its face, its controls (online, another machine's player gets none here), its held-still check and its step
        (Player_Step); then its movement (an online slide, Char_StepNetPush, or its own move), its collision sphere
        and drawing.
     4. Standing on a box (Grid_FindUnder): status bit 0x4000, the box's height added, walls do not stop it, and the
        box list knows who stands where (Grid_MoveChar). Stepping off clears it.
     5. Its colour fade; the item events of the frame are sent to the others (update kind 7).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Players_Update(void) {
    u8 i;
    DrawObjFull *p;
    s8 area;

    if (is_session_offline() == 1) {
        Players_UpdateDanger();
    }
    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active == 0) {
            continue;
        }
        /* 1. This frame's flags start clear. */
        D_0023BF0C = 0;
        p->collMask = 0x1FFFF;
        *(s32 *)p->unk194 = 0;
        p->usedSlot = 0;
        p->itemEvents = 0;
        p->unkB9D[1] = 0;
        p->moveFlags = 0;
        p->headAngleSet[0] = 0;
        p->headAngleSet[1] = 0;
        p->status &= 0xDDFDFFFF;
        p->flags &= ~0x40;
        p->castsShadow = 1;
        if (p->noHitTimer == 0xFF) {
            p->noHitTimer = 0;
        }
        if (is_session_offline() == 1) {
            gGame.playerNo = p->kind;
            if (p->isNpc != 0) {
                Partner_StepFrame(p);
            }
        }
        /* 2. Not in the room shown: hidden (no update while a message plays). */
        if (gGame.msgPlaying == 0) {
            if (p->room != gOptions.room) {
                p->visible = 0; /* not drawn */
                if (is_session_offline() == 1) {
                    Player_UpdateStatusEffects(p);
                }
                p->hasTarget = 0;
                p->status &= 0xFF7FFFFF;
                p->status &= ~0x4000;
                p->flags &= 0xFA9CFEFF;
                continue;
            }
            if (!(p->status & 0x100)) {
                p->visible = 1; /* drawn */
            }
        }
        /* 3. Face, controls, step and movement. */
        Char_LinkFace(&p->person);
        copy_mapped_input_to_actor(p);
        p->flags &= 0xFA9DFFFF;
        if (is_session_submode_1_or_2() == 1 && p->kind != gGame.playerNo) {
            memset(&p->ctrl, 0, sizeof(Ctrl));
        }
        Player_StepHeldStill(p);
        Player_Step(p);
        if (Char_StepNetPush(p) != 0) {
            Char_UpdateMatrix(p);
            p->moveFlags |= 4; /* for this frame: nothing can hit it */
        } else {
            Char_RotatedDisplacement(p);
            Char_UpdateMatrix(p);
        }
        Char_StepCollSphere(p);
        Actor_QueueTagged(&p->actor);
        if (p->flags & 0x08000000) {
            p->flags &= ~0x08000000;
            Character_TurnSphereCentre(p);
        }
        /* 4. On a box: its height, and the box list follows who stands on it. */
        if (Grid_FindUnder(&area, p->pos) != 0) {
            p->status |= 0x4000;
            if (p->unkCB0 != area) {
                Grid_MoveChar(area, p->unkCB0);
                p->unkCB0 = area;
            }
            p->floorY += Grid_GetLift(p->unkCB0);
            p->moveFlags |= 1; /* for this frame: walls do not stop it */
        } else {
            if ((p->status & 0x4000) && !(p->moveFlags & 2)) {
                Grid_MoveChar(-1, p->unkCB0);
                p->unkCB0 = 0;
            }
            p->status &= ~0x4000;
        }
        /* 5. Colour fade, and the frame's item events to the others. */
        Char_UpdateColourFade(p);
        if (p->itemEvents != 0) {
            Char_SendUpdate(p, 7); /* (online) tell the other players' machines (update kind 7) */
            p->itemEvents = 0;
        }
        p->hasTarget = 0;
        p->unk10A9 = 0;
        p->status &= 0xFFBFFFFF;
        if (p->kind == gGame.playerNo) {
            gGame.unkB9 = 0;
        }
    }
    if (is_session_offline() == 1) {
        gGame.playerNo = 0; /* offline, "us" is player 0 again */
    }
}
#endif

#ifdef NON_MATCHING
/* Once a frame after the players' update: for each player in the room shown it checks the floor switches under it, its
   head look (where it turns its head, by what it is doing) and its face; for this machine's player it keeps the play
   record (distance moved; frames spent bleeding, poisoned, or fine, caution and danger by health share).
   When it runs: once a frame while you play (game_phase_playing.c, game_setup.c).
   Name: worked out from what it does.
   Code note: a draft (NON_MATCHING): File 1 has 99 of its 225 instructions different, File 2 193 of 238. File 1's
   matching copy is in player_25_f1.c.

   Games: Both games.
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
        /* In the room shown: floor switches, then the head look by what it is doing. */
        Zone_CheckFloorSwitches(p);
        VER(Char_RemapStep, Char_SwapWadingWalkF2)(p);
        if (p->type == ACTOR_TYPE_PLAYER) {
            if (p->act[0] == 1 && !(p->status & 0x80)) {
                switch (p->motionKind) {
                case 0:
                    if (p->act[1] != 0) {
                        Char_ReadHeadTurn(p, 1);
                    } else {
                        Char_UpdateHeadLook(p, 1);
                    }
                    break;
                case 1:
                case 3:
                case 25:
                    Char_UpdateHeadLook(p, 1);
                    break;
                case 2:
                    switch (p->motion) {
                    default:
                        Char_UpdateHeadLook(p, 1);
                        break;
                    case 0x2011:
                    case 0x2014:
                        Char_ReadHeadTurn(p, 1);
                        break;
                    }
                    break;
                default:
                    Char_ReadHeadTurn(p, 1);
                    break;
                }
            } else {
                Char_ReadHeadTurn(p, 1);
            }
        }
        Char_UpdateFace(p);
        /* The play record of this machine's player: distance, and a frame in its condition. */
        if (is_locally_controlled_actor(p) == 1 && !(p->status & 4)) {
            gScoreRecords.dist += flAbs(*(f32 *)&p->unk4E4[2]);
            if (p->status & 1) {
                gScoreRecords.status1++;
            } else if (p->status & 2) {
                gScoreRecords.status2++;
            } else {
                h = (f32)p->hp / (f32)(p->maxHp < p->hp ? p->hp : p->maxHp);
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
        gGame.playerNo = 0; /* offline, "us" is player 0 again */
    }
}
#endif

/* Takes the room's start points (f: a count, then the points) and puts each player that is in the game, not placed yet
   and not in status bits 0x5E0 (dead and down among them) at its own point, facing the point's way. Each one placed
   gets flag 1, so its room start makes it stand fresh (Player_RoomStartOwn).
   When it runs: when a room's start points are loaded (no caller in our C yet).
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Players_PlaceAtStartPoints(s32 *f) {
    DrawObjFull *p;
    StartPoint *s;
    u8 i;
    u32 n;

    /* Keep the room's start points. */
    D_0023BE10 = f[0];
    flMemcpy(D_00489C10, f + 1, D_0023BE10 * sizeof(StartPoint));
    n = gCharacterCount;
    for (i = 0; i < n; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && gWorldState.players[i].placed == 0 && !(p->status & 0x5E0)) {
            /* At its own point, facing the point's way; flag 1 for its room start. */
            s = &D_00489C10[gWorldState.players[i].point];
            p->pos[0] = s->x;
            p->pos[1] = s->y;
            p->pos[2] = s->z;
            p->rot[0] = 0;
            p->rot[1] = s->angle;
            p->rot[2] = 0;
            gWorldState.players[i].placed = 1;
            p->flags |= 1;
        }
    }
}
