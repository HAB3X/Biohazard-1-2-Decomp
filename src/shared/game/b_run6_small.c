/* GAME.BIN: a table slot allocator and a four-phase hold */

#include "common.h"
#include "ver.h"
#include "thing.h"

void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    u8 pad0[1];
    s8 mode;
    u8 pad2[8];
    u8 step;
    u8 padB[0xCCC - 0xB];
    u8 phase;
    u8 phaseB;
    u8 phaseC;
    u8 phaseD;
} FourPhaseView;

/* Steps the actor's phase counters, clearing its target selection when a phase wraps, and holds the animation at
   its start. */
void func_0066F290(Thing *t) {
    FourPhaseView *v = (FourPhaseView *)t;
    u8 n;

    n = v->phase;
    if (n < 8) {
        v->phase = 0;
        v->step++;
        v->mode = 0;
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
    } else {
        v->phase = n - 8;
    }
    n = v->phase;
    v->phaseC = n;
    v->phaseB = n;
    v->phaseD = n;
    tick_actor_animation_tracks_candidate(t, 0.0f);
}
