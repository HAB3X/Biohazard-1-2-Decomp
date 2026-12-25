/* BOTH GAMES | online > game session > keeping players in step > online.c */
/* Parts of the online game that keep the players' consoles in step: the licker's check of a pose another console sent
   (a licker is the crawling, long-tongued enemy), its slide step, the request that starts an action between two
   characters, and (still a draft) picking a player to help.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"
#include "vu0.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "game_player_decls.h"
#include "online_externs.h"
#include "enums/condition.h"
#include "enums/actor_type.h"


#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0

/* NOT USED BY FILE 2: its own is in online/game_session/keeping_players_in_step/online_f2.c. */
/* Answers 1 when a licker can slide to the pose another console sent: it has one saved, of one of the listed kinds (0
   to 13 and 18 to 20), and the place is more than 10 and less than 500 game units away; else 0. It also keeps the way
   there, how far it must turn and whether the place is more than 200 units away. Runs from the enemies' pose check
   table (gEnemyPoseChecks, slot 0 for the licker).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Licker_CheckSavedPose(SavedTargetThing *t) {
    f32 d;
    s32 r = 0;

    /* Only when two of its bytes are clear (not named yet: at 0xBA3 and 0xCCB in File 1, 0xBBB and 0xCE3 in File 2's
       layout) and it has a saved pose. */
    if (FIELD(t, u8, VER(0xBA3, 0xBBB)) == 0) {
        if (FIELD(t, u8, VER(0xCCB, 0xCE3)) == 0) {
            if (t->hasSaved == 1) {
                switch (t->savedKind) {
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
                case 12:
                case 13:
                case 18:
                case 19:
                case 20:
                    /* The way to the saved place, its length and the turn still to make. */
                    Vec3_Sub(t->toTarget, t->savedPos, t->pos);
                    d = flvecCalcLength(t->toTarget);
                    t->turnError = t->savedYaw - t->yaw;
                    /* Too near or too far: no slide. */
                    if (d <= 10.0f || d >= 500.0f) {
                        return 0;
                    }
                    if (d <= 200.0f) {
                        t->farBand = 0;
                    } else {
                        t->farBand = 1;
                    }
                    r = 1;
                    break;
                }
            }
        }
    }
    return r;
}

/* Puts the licker in step 21 (0x15) of action 1 (its slide to the saved pose). Unlike Char_StartJointAction it does not
   note where the action starts (Char_SaveStart); why is not known. Runs from the enemies' slide table
   (gEnemySlideStarts, slot 0 for the licker) when Licker_CheckSavedPose has said yes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Licker_EnterStep15(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x15);
}

/* Starts an action between two characters, from the action button (Char_CheckActionButton): character o goes into step
   161 (0xA1) of action 1 (sub-step 2 when p is a partner, an NPC), and the other consoles are told. What the action is
   in play is not known yet. The request marks (unkC64 2, unkC65 1, unkC66 the other's network number; not named yet)
   are set on o only so the update sent to the others (Char_SendUpdate, kind 8) carries them, then o's first two are
   cleared again; at the end only the other character keeps them (2, 1 and o's number, with unkC68 cleared). Does
   nothing when p is neither a player nor a partner.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Char_StartJointAction(DrawObjFull *o, DrawObjFull *p) {
    switch (p->type) {
    case ACTOR_TYPE_PLAYER:
        /* Another player: step 161, mark the request on o, tell the others, mark it on p and clear o's marks. */
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        Char_SendUpdate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    case ACTOR_TYPE_NPC:
        /* A partner: the same, from sub-step 2. */
        o->act[0] = 1;
        o->act[1] = 0xA1;
        o->act[2] = 2;
        o->act[3] = 0;
        Char_SaveStart(o);
        o->unkC64 = 2;
        o->unkC65 = 1;
        o->unkC66 = Char_GetNetId(p);
        Char_SendUpdate(o, 8);
        p->unkC64 = 2;
        p->unkC65 = 1;
        p->unkC68[0] = 0;
        p->unkC66 = o->kind;
        o->unkC64 = 0;
        o->unkC65 = 0;
        o->unkC66 = Char_GetNetId(p);
        break;
    }
}

#ifdef NON_MATCHING /* 88 of 105 instructions differ: the original sets v0 to 0 in the delay slot of the type,
                       motion kind and unkBD0 tests (b52 and b38 put it in the branch's), which shifts
                       everything after; every other early-return layout tried is further off */
#include "online_externs.h"
/* Picks a player within 100 game units that this character can help: one standing, walking or in motion kind 3 who is
   in danger or dying. This character must be a player character, not hurt or busy, and not in motion kind 0x16. In a
   game played alone, a partner does not pick player 0 unless player 0 is dying. Nothing is picked while D_0048BF88 (a
   mark not known yet) is set, or when the other's unkBD0 is set. When this character is played on this console and the
   other is dying, it adds one to a count kept in the save (D_0038968A) and, when the one helped is a player character,
   logs event 9 with the helped player's character. Answers the player, or 0. The action button code runs it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 Char_PickPlayerToHelp(DrawObjFull *o) {
    DrawObjFull *p;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (o->type != ACTOR_TYPE_PLAYER) {
        return 0;
    }
    if (o->motionKind == 0x16) {
        return 0;
    }
    if (o->status & 0x1E8) {
        return 0;
    }
    p = (DrawObjFull *)pick_related_actor(o, 4, 100.0f);
    if (p == NULL) {
        return 0;
    }
    if (p->unkBD0 != 0) {
        return 0;
    }
    if (is_session_offline() == 1 && o->isNpc != 0 && p->kind == 0 && !(p->status & 8)) {
        return 0;
    }
    switch (p->motionKind) {
    case 3:
    case 1:
    case 0:
        break;
    default:
        return 0;
    }
    if (p->condition == CONDITION_DANGER || (p->status & 8)) {
        if (is_locally_controlled_actor(o) == 1 && (p->status & 8)) {
            D_0038968A[0]++;
            if (p->type == ACTOR_TYPE_PLAYER) {
                Log_EventRecordWithValues(9, p->character, 0);
            }
        }
        return (s32)p;
    }
    return 0;
}
#endif
