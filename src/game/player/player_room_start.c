// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > player > player_room_start.c */
/* The players when a room starts. */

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

/* The play record: distance moved and frames spent in each condition. */

/* A start point for the players (room data). */


void deactivate_type_four_position_records(u8 a);
void collect_item_positions(u16 scenario);

/* Us (or, online, a player of this machine).
   File 2 clears the reservations only for a player, also resets the area mode, and uses its own status bits.
   Both games. */
void Player_RoomStartOwn(DrawObjFull *p) {
    p->room = gOptions.room;
    p->visible = 1; /* drawn */
    if (is_session_offline() == 1) {
#ifdef VERSION_F2
        /* File 2 clears the reservations only for a player, and resets the area's mode. */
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
    if (p->doorPending != 0) {
        Char_DoZoneAction(p, 1);
        Char_SendUpdate(p, 3); /* (online) tell the other players' machines (update kind 3) */
        Char_SendUpdate(p, 1); /* (online) send its new step to the other players' machines */
        return;
    }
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

/* The others.
   File 1 only. */
void Player_RoomStartOther(DrawObjFull *p) {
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
    if (p->status & 0x40) {
        p->flags &= ~1;
    } else {
        p->flags &= ~0x81;
    }
}

/* A player's state when a room starts.
   File 1 only. */
void Player_RoomStart(DrawObjFull *p) {
    u8 i;

    if (p->active == 0) {
        return;
    }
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

/* The players when a room starts, then what goes with them.
   Both games. */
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
    p = &gPlayers[gGame.playerNo];
    for (t = gEnemyList; t != NULL; t = t->next) {
        if (t->active != 0 && t->visible != 0) {
            if (*(u8 *)((s32)p + t->kind + VER(0xFB0, 0xFCC)) != 0xFF) {
                (*(u8 *)((s32)p + t->kind + VER(0xFB0, 0xFCC)))++;
            }
        }
    }
}

/* Once a frame: each active player's control step, movement, area checks and flags (offline, each one is "us"
   in turn while it runs).
   File 1 only. */
#ifdef VERSION_F2
/* File 2's own: the area's table (0x40 bytes each; 0x19: which players (1 << kind) its entering touches), and the
   area functions and others it calls instead. */
typedef struct {
    u8 unk0[0x19];
    u8 who;             /* 0x19 */
    u8 unk1A[0x40 - 0x1A];
} AreaDef;

extern AreaDef gRoomObjects[];
void Player_Step(DrawObjFull *o);
void nudge_actor_by_surface_offset(DrawObjFull *p);

/* Once a frame: the players (offline, each one is "us" in turn while it runs).
   File 2 only. */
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
        Char_LinkFace(&p->person);
        copy_mapped_input_to_actor(p);
        p->flags &= 0xFA9DFFFF;
        if (is_session_submode_1_or_2() == 1 && p->kind != gGame.playerNo) {
            memset(&p->ctrl, 0, sizeof(Ctrl));
        }
        Player_StepHeldStill(p);
        Player_Step(p);
        if (func_00638990(p) != 0) {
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
        if (f2_func_0068B150(&area, p->pos) != 0) {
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
        gGame.playerNo = 0;
    }
}
#else
/* Once a frame: runs each active player's character (offline, a partner thinks first) and hides those that are not
   in our room.
   File 1 only. */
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
        gGame.playerNo = 0;
    }
}
#endif

/* Once a frame, after the players' update: their motions, and the play record.
   Both games. */
/* not matching: File 1: 99 instructions differ (original: 225), File 2: 193 instructions differ (original: 238)
   Both games. */
#ifdef NON_MATCHING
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
        gGame.playerNo = 0;
    }
}
#endif

/* Takes the room's start points from f and puts each player not yet placed (and not in one of
   the 0x5E0 states) on its own.
   File 1 only. */
void Players_PlaceAtStartPoints(s32 *f) {
    DrawObjFull *p;
    StartPoint *s;
    u8 i;
    u32 n;

    D_0023BE10 = f[0];
    flMemcpy(D_00489C10, f + 1, D_0023BE10 * sizeof(StartPoint));
    n = gCharacterCount;
    for (i = 0; i < n; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && gWorldState.players[i].placed == 0 && !(p->status & 0x5E0)) {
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
