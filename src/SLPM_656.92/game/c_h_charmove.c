// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_003065A8[];
extern void (*D_006DDA80[])(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o);
void Player_UpdateDyingInfection(DrawObjFull *o);
void Char_StartReaction(DrawObjFull *o);
void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o);

void Player_UpdateDyingInfection(DrawObjFull *o) {
    if ((o->unkBA4 & 0x1000) && o->act[0] != 4) {
        o->unkBAC = 0;
        if (o->unkBA0 & 0x8) {
            if (o->unkC62 != 0) {
                if (--o->unkC62 == 0) {
                    o->unkBA0 |= 0x10000;
                    Char_DropHeldItems(o, 0);
                    o->unk54F = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
            } else {
                o->unkC62 = D_00306590.unkC ? 10800 : 21600;
            }
        }
    }
}

void Char_StartReaction(DrawObjFull *o) {
    if (o->unkAD4) {
        o->unkAD4 = 0;
        if (!(o->unkBA0 & 0x20)) {
            clear_actor_transient_command_and_restore_saved_word_candidate(o);
            o->unkBA0 &= ~0x8000000;
            D_006DDA80[o->unkAD5](o);
        }
    }
}

void set_actor_flag_10000_and_local_status_byte_on_authority_candidate(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->unkBA0 |= 0x2000000;
    if (is_locally_controlled_actor_candidate(o) == 1) {
        D_003065A8[0] = 1;
    }
}
