// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

extern DrawObjFull D_00476DD0[];
void publish_actor_pending_interaction_code_candidate(DrawObjFull *o, s32 a);

/* 0x00, and the unused opcodes */
s32 set_callback_cancel_phase_when_selected_player_control_gate_matches_candidate(u8 *j, u8 v, s32 mode) {
    DrawObjFull *p = &D_00476DD0[D_0048BF60.unk1D];

    if ((p->unkBA0 & 0x4000000) || func_0058EBD0()) {
        j[4] = v;
        if (mode == 1) {
            publish_actor_pending_interaction_code_candidate(p, 0);
        }
        return 1;
    }
    return 0;
}
