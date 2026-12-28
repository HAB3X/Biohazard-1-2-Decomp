// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > player_step_paired_action_f1.c */
/* Walking with a hurt partner's arm over your shoulder, in File 1: what the character who carries does. */

#include "common.h"
#include "player_step_paired_action_f1_decls.h"
#include "enums/actor_type.h"

/* Walks with a partner on the shoulder: plays both characters' motions together, by the way the pair walks. Runs once
   a frame while the one who carries is in steps 0x98 to 0xA0 of action 1.
   The pair breaks, and the character stands again, when there is no partner; when a player partner does anything but
   its own shoulder steps (0xA3 to 0xAC); when an NPC partner is dead; and, on our own machine, when an NPC partner's
   state is not 1 or 2. When a player partner reaches step 0xAD the character lets go of it (step 0xA2); an NPC partner
   that is standing or in step 0xAD is put back on the shoulder (0xA3) instead.
   Name: worked out from what it does.
   How the games differ: File 2's copy (shoulder_partner_steps_f2.c) also breaks the pair when the two are in different
   rooms.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StepSupportPartner(DrawObjFull *o) {
    u16 selfRow;
    u16 partnerRow;
    DrawObjFull *partner;
    f32 speed;

    partner = Char_GetLinked(o);
    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (partner == NULL) {
        o->status &= ~STATUS_PAIRED;
        stand_again(o, 0.0f);
        return;
    }
    switch (partner->type) {
    case ACTOR_TYPE_PLAYER:
    default:
        if (partner->act[0] != 1) {
            stand_again(o, 10.0f);
            return;
        }
        switch (partner->act[1]) {
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
            break;
        case 0xAD:
            start_step(o, 1, 0xA2);
            return;
        default:
            stand_again(o, 10.0f);
            return;
        }
        break;
    case ACTOR_TYPE_NPC:
        if (o->kind == gGame.playerNo && (u32)(((Npc *)partner)->state - 1) > 1) {
            o->status &= ~STATUS_PAIRED;
            partner->status &= ~STATUS_PAIRED;
            start_step(o, 1, 0);
            Char_SendUpdate(o, 1);
            stand_again(o, 10.0f);
            return;
        }
        if (partner->hp == 0) {
            o->status &= ~STATUS_PAIRED;
            partner->status &= ~STATUS_PAIRED;
            stand_again(o, 10.0f);
            return;
        }
        if (partner->act[0] == 1) {
            switch (partner->act[1]) {
            case 0:
            case 0xAD:
                partner->act[1] = 0xA3;
                partner->act[2] = 0;
                partner->act[3] = 0;
                break;
            }
        }
    }
    o->status |= STATUS_PAIRED;
    partner->status |= STATUS_PAIRED;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16;
        partner->motionKind = 0x3B;
        o->startingMotion = 1;
        Char_ClearStart(o);
        o->act[2]++;
        /* fallthrough */
    case 1:
        o->act[2]++;
        /* match: a case of its own for each step, here and below. Joined, the code is 32 instructions shorter. */
        switch (o->act[1]) {
        case 0x98:
            selfRow = 0;
            partnerRow = 0;
            break;
        case 0x99:
            partnerRow = selfRow = 4;
            break;
        case 0x9A:
            partnerRow = selfRow = 5;
            break;
        case 0x9B:
            partnerRow = selfRow = 2;
            break;
        case 0x9C:
            partnerRow = selfRow = 2;
            break;
        case 0x9D:
            partnerRow = selfRow = 2;
            break;
        case 0x9E:
            partnerRow = selfRow = 3;
            break;
        case 0x9F:
            partnerRow = selfRow = 3;
            break;
        case 0xA0:
            partnerRow = selfRow = 3;
            break;
        }
        Actor_AdvanceMotionTracks(o, 0.0f);
        Actor_AdvanceMotionTracks(partner, 0.0f);
        or_primary_motion_track_flags_82(o);
        or_primary_motion_track_flags_82(partner);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gShoulderCarrierMotions[selfRow]);
        Char_StartMotionRef(partner, 0.0f, 10.0f, &gShoulderPartnerMotions[partnerRow]);
        Actor_SetTrackRestartMarks(o);
        Actor_SetTrackRestartMarks(partner);
        break;
    case 2:
        switch (o->act[1]) {
        case 0x98:
            speed = 1.0f;
            break;
        case 0x99:
            speed = 1.0f;
            break;
        case 0x9A:
            speed = 1.0f;
            break;
        case 0x9B:
            speed = D_00239DDC;
            break;
        case 0x9C:
            speed = D_00239DDC;
            break;
        case 0x9D:
            speed = D_00239DDC;
            break;
        case 0x9E:
            speed = 1.0f;
            break;
        case 0x9F:
            speed = 1.0f;
            break;
        case 0xA0:
            speed = 1.0f;
            break;
        }
        Actor_AdvanceMotionTracks(partner, speed);
        Actor_AdvanceMotionTracks(o, speed);
        break;
    }
    /* In these two steps neither is moved by its motion. */
    switch (o->act[1]) {
    case 0x99:
    case 0x9A:
        stop_root(o);
        stop_root(partner);
        break;
    }
    Char_TurnLinkedPush(o);
    Pair_TurnBoneByTimer(o);
}
