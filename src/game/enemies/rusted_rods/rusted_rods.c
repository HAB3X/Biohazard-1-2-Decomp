/* BOTH GAMES | game > enemies > rusted rods > rusted_rods.c */
/* Cluster of rusted steel rods (type 56): rods that another thing (the one named by D_0023BE58) spawns.
   RustedRods_Update runs
   them each frame; the step tables are run by RustedRods_RunFirstStepTable and the second step table. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zone.h"
#include "effect.h"
#include "options.h"
#include "camera.h"
#include "talkcond.h"
#include "rusted_rods.h"

/* The two variant numbers of an actor. */
typedef struct {
    u8 pad0[VER(0xCE6, 0xCFE)];
    u8 variantA;
    u8 variantB;
} VariantView;

/* match: s32 avoids sign shifts on RustedRods_FallAndStrike */
s32 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* When the thing that spawned the rods is a thing of the right kind, sets the rods' flags, runs the handler for
   their current action and passes the event on to the other players.
   Both games. */
void RustedRods_Update(Thing *t) {
    DrawObjFull *p;

    if ((D_0023BE58 = D_0023BF98) != NULL) {
        p = D_0023BE58;
        if (p->type == 2 && p->kind == 0x13) {
            if (t->unk4 == 0) {
                t->enemyFlags |= 4;
            }
            t->enemyFlags |= 0x100;
            t->moveFlags = 0x17;
            t->noFloor = 1;
            t->tellOthers = 0;
            t->enemyFlags |= 0x201;
            D_006D5B70[t->act[0]](t);
            RustedRods_SendActionOnline(t);
        }
    }
}

/* Sets up a rod spawned from another thing: it is shown with the shared motion setup, or hidden, turned to its own
   angles, given random variant numbers and the parent's flags.
   Both games. */
void RustedRods_SetUpFromParent(DrawObjFull *o) {
    if (o->unk4[0] == 0) {
        o->act[0] = 1;
        o->visible = 1;
        o->unk1D8 = D_0023A7F4[0];
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 0, 0, 0.0f);
        activate_actor_animation_track_banks(o);
    } else {
        func_00340310(o->unk90, o->unk92, o->unk94, (Mat44 *)o->unk50);
        o->act[0] = 3;
        o->visible = 0;
        o->unk90 = -0x2000;
        o->unk1D8 = D_0023A7F4[0];
        ((VariantView *)o)->variantA = random_number(2) & 3;
        ((VariantView *)o)->variantB = random_number(0) & 7;
        initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 1, 0, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unk554[0] = D_0023BE58->unk554[0];
        o->unk31[2] = D_0023BE58->unk31[2];
    }
    *((u8 *)&o->status + 1) = *((u8 *)&D_0023BE58->status + 1);
}

/* Runs the step of the first step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 1 only. */
void RustedRods_RunFirstStepTable(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A808[o->act[1]](o);
    }
}

/* Enters action 4 when Queen Leech does, or switches to and advances the rod motion matching Queen Leech's frame.
   Both games. */
void RustedRods_SyncMotion(DrawObjFull *o) {
    Thing *t = (Thing *)o;

    if (D_0023BE58->act[0] == 4) {
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
    }
    switch ((u8)func_0055F500(o)) {
    case 0:
        if (o->motionTracks[0].motion != 0x64) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 0, 10, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 2:
        if (o->motionTracks[0].motion != 0x71) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 2, 10, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 3:
        if (o->motionTracks[0].motion != 0x6F) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 3, 10, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 4:
        if (o->motionTracks[0].motion != 0x70) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 4, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    case 5:
        if (o->motionTracks[0].motion != 0x72) {
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 5, 0, 0.0f);
            activate_actor_animation_track_banks(o);
            return;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(o, gEnemySpeeds[t->speedRow].speed);
}

/* Hides the rods.
   File 1 only. */
void RustedRods_Hide(DrawObjFull *o) {
    o->visible = 0;
}

/* Runs the step of the second step table while the thing that spawned the rods is shown; otherwise hides the rods
   and starts action 5.
   File 1 only. */
void func_0055EF20(DrawObjFull *o) {
    if (D_0023BE58->visible == 0) {
        o->act[0] = 5;
        o->visible = 0;
    } else {
        D_0023A80C[o->act[1]](o);
    }
}

/* Counts down, drops a visible rod cluster with hit collision 0x48 and landing sound while Queen Leech stays in phase
   1, then hides it again in action 3.
   Both games. */
void RustedRods_FallAndStrike(DrawObjFull *o) {
    RodsCluster *v = (RodsCluster *)o;
    RodsCluster *owner = (RodsCluster *)D_0023BE58;

    if (owner->step3Phase != 1 || D_0023BE58->act[0] == 4) {
        o->act[0] = 3;
        o->visible = 0;
        o->contactFlags |= 1;
        return;
    }
    switch (o->act[2]) {
    case 0xFF:
        o->act[2] = 0;
        /* fall through */
    case 0:
        o->act[2] = 1;
        o->timer0 = 60 / gFrameStep;
        v->step = 0;
        break;
    case 1:
        if (--o->timer0 <= 0) {
            o->act[2]++;
            o->visible = 1;
            initialize_unmarked_bank_tracks_from_slot_selected_six_byte_motion_record_candidate(o, 1, 0, 0.0f);
            v->step = 1;
            v->timer = 10 / gFrameStep;
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (crossing_gated_collision_flag_and_descriptor_update_candidate(2, o, 0, 0x48, 1.0f) != 0) {
            o->act[2]++;
        }
        break;
    case 3:
        Enemy_PlayVariedSoundAtFrame(4, o, 0, 1, 1.0f);
        if (tick_actor_animation_tracks_candidate(o, 1.0f) != 0) {
            o->act[0] = 3;
            o->visible = 0;
            o->contactFlags |= 1;
        }
        break;
    }
    RustedRods_SpawnLandingEffect((LandingFx *)o);
}
