// cc: mwcps2-3.0.3-020716 -O3 -str readonly
/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_paired_f1.c */
/* File 1's step for two characters moving as a pair: one has taken the other, who was down, with an arm over its
   shoulder (Char_ShoulderPartner, shoulder_partner.c, leads into it). The function is a draft: its C does not rebuild
   the original yet (NON_MATCHING), so the game still uses the original code.

   Games: File 1 only.
   Versions: Japanese. */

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

/* A computer partner's state byte at 0xFCF (npc.h names it state; what each value is has not been worked out). */
typedef struct {
    u8 pad00[0xFCF];
    s8 unkFCF;
} PartnerView;

#ifdef NON_MATCHING
/* Steps 0x98 to 0xA0 of action 1 (File 1): two characters move as a pair, the partner's arm over this character's
   shoulder. Each step plays one pair of animations, one for each of the two, from gShoulderCarrierMotions and
   gShoulderPartnerMotions.

   When the game runs it: once a frame while the character is in one of these steps (File 1's step table D_006DED10).
   In: o, the character who carries. Out: nothing.
   What the player sees: the two move together. The pair breaks, and the character stands, when the partner is gone,
   has started something else, or (a computer partner) has died. When the partner reaches step 0xAD the character lets
   go (step 0xA2).
   Name: worked out from what it does.

   Steps and the animation row each plays (the same row for both characters): 0x98 row 0, 0x99 row 4, 0x9A row 5, 0x9B
   to 0x9D row 2, 0x9E to 0xA0 row 3. Steps 0x9B to 0x9D play at a fixed speed kept in the game's data (D_00239DDC; its
   value is not read yet), the rest at 1 (one animation frame a game frame). In steps 0x99 and 0x9A neither character is
   moved by its animation.

   Pieces (act[2]):
     0  start: set both motion kinds (runs on into 1)
     1  start the two animations
     2  play them

   Code note: not yet rebuilt exactly. The original works out the number 1 afresh for each of the first two tests,
   which this C does not do yet, so the compiled code differs from there on.

   Games: File 1 only.
   Versions: Japanese. */
void Player_StepPairedAction(DrawObjFull *o) {
    DrawObjFull *partner;
    u16 selfRow;
    u16 partnerRow;
    f32 speed;

    partner = Char_GetLinked(o);
    /* for this frame: nothing can hit it, it moves as far as its animation does, flag 0x10 (not known yet) */
    o->moveFlags |= 0x1C;
    /* If it was just told to change its animation, start this step from its beginning. */
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    /* the partner is gone: stop being a pair (status bit 0x80000, STATUS_PAIRED) and stand at once */
    if (partner == NULL) {
        o->status &= ~0x80000;
        o->motionKind = 0; /* what others see it doing: nothing special */
        o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
        /* Back to action 1 (moving about normally), standing. */
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o); /* remember where it stands as this begins */
        Char_StartMotion(o, 0x2050, 0.0f, 0.0f); /* the standing animation, at once */
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        return;
    }
    switch (partner->type) {
    default:
        /* a player partner: it must still be in action 1, in one of the being-helped-up steps 0xA3 to 0xAC */
        switch (partner->act[0]) {
        default:
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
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
        case 0xAD: /* the partner lets go: this character goes to step 0xA2 (letting go) */
            o->act[0] = 1;
            o->act[1] = 0xA2;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            return;
        default:
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        break;
    case ACTOR_TYPE_NPC:
        /* a computer partner whose state (unkFCF, byte 0xFCF) is not 1 or 2: player 1's machine ends the pair and
           tells the others */
        if (o->kind == gGamePlayerNo[0] && (u32)(((PartnerView *)partner)->unkFCF - 1) > 1) {
            o->status &= ~0x80000;
            partner->status &= ~0x80000;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        /* the computer partner died: end the pair */
        if (partner->hp == 0) {
            o->status &= ~0x80000;
            partner->status &= ~0x80000;
            o->motionKind = 0; /* what others see it doing: nothing special */
            o->actionFlags &= ~1; /* flag 1 off: it is no longer tilting to the ground */
            /* Back to action 1 (moving about normally), standing. */
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            return;
        }
        /* a computer partner standing (step 0) or letting go (0xAD) is put back in step 0xA3 (being helped up) */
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
    /* both are a pair this frame */
    o->status |= 0x80000;
    partner->status |= 0x80000;
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x16; /* what others see it doing: number 0x16 (not named yet) */
        partner->motionKind = 0x3B; /* what others see it doing: number 0x3B (not named yet) */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_ClearStart(o);
        o->act[2]++; /* on to the next piece */
        /* fall through */
    case 1:
        o->act[2]++; /* on to the next piece */
        /* the step picks the animation row for both characters */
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
        Actor_AdvanceMotionTracks(o, 0.0f); /* speed 0: hold the animation on its frame */
        Actor_AdvanceMotionTracks(partner, 0.0f); /* speed 0: hold the animation on its frame */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(partner);
        Char_StartMotionRef(o, 0.0f, 10.0f, gShoulderCarrierMotions + selfRow * 8);
        Char_StartMotionRef(partner, 0.0f, 10.0f, gShoulderPartnerMotions + partnerRow * 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        Actor_SetTrackRestartMarks(partner); /* mark every animation layer to start over */
        break;
    case 2:
        /* the step picks the speed: D_00239DDC for 0x9B to 0x9D, else one animation frame a game frame */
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
        Actor_AdvanceMotionTracks(partner, speed); /* move the partner's animation on */
        Actor_AdvanceMotionTracks(o, speed); /* and this character's */
        break;
    }
    /* steps 0x99 and 0x9A: neither animation moves its character (unk4E4 is the animation's own movement) */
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
    /* two helpers still only in the original's machine code (the code at 0x00601530, and one with a long raw label
       that guesses it corrects the pair's pose from a timer); what they do is not worked out yet. Char_ShoulderPartner
       runs the second too. */
    func_00601530(o);
    compose_related_actor_pair_node0d_pose_correction_from_timer_candidate(o);
}
#endif
