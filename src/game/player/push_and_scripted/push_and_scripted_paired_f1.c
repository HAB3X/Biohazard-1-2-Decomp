// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_paired_f1.c */
/* GAME.BIN: action states of two characters acting together (the paired states), built with the older compiler. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "game_player_push_and_scripted_decls.h"
#include "player_push_and_scripted_f1_decls.h"
#include "push_and_scripted_paired_f1_decls.h"
#include "enums/actor_type.h"

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);

typedef struct {
    u8 pad00[0xFCF];
    s8 unkFCF;
} PartnerView;

/* the original loads the constant 1 separately for each of the first two tests (registers differ from there on) */
#ifdef NON_MATCHING
/* Keeps two characters in a paired action together: ends it when the partner leaves, otherwise plays both motions.
   File 1 only. */
void Player_StepPairedAction(DrawObjFull *o) {
    DrawObjFull *partner;
    u16 selfRow;
    u16 partnerRow;
    f32 speed;

    partner = Char_GetLinked(o);
    o->moveFlags |= 0x1C;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (partner == NULL) {
        o->status &= ~0x80000;
        o->motionKind = 0;
        o->actionFlags &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        return;
    }
    switch (partner->type) {
    default:
        switch (partner->act[0]) {
        default:
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        case 1:
            break;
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
            o->act[0] = 1;
            o->act[1] = 0xA2;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return;
        default:
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        break;
    case ACTOR_TYPE_NPC:
        if (o->kind == gGamePlayerNo[0] && (u32)(((PartnerView *)partner)->unkFCF - 1) > 1) {
            o->status &= ~0x80000;
            partner->status &= ~0x80000;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_SendUpdate(o, 1);
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
            return;
        }
        if (partner->hp == 0) {
            o->status &= ~0x80000;
            partner->status &= ~0x80000;
            o->motionKind = 0;
            o->actionFlags &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            Actor_SetTrackRestartMarks(o);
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
    o->status |= 0x80000;
    partner->status |= 0x80000;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16;
        partner->motionKind = 0x3B;
        o->unk_D10 = 1;
        Char_ClearStart(o);
        o->act[2]++;
        /* fall through */
    case 1:
        o->act[2]++;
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
        Char_StartMotionRef(o, 0.0f, 10.0f, gShoulderCarrierMotions + selfRow * 8);
        Char_StartMotionRef(partner, 0.0f, 10.0f, gShoulderPartnerMotions + partnerRow * 8);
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
    switch (o->act[1]) {
    case 0x99:
    case 0x9A:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        partner->unk4E4[0] = 0;
        partner->unk4E4[1] = 0;
        partner->unk4E4[2] = 0;
        break;
    }
    func_00601530(o);
    compose_related_actor_pair_node0d_pose_correction_from_timer_candidate(o);
}
#endif
