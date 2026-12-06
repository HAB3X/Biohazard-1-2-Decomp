#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"

extern u8 D_004A8180[][0x1F48];
void release_and_clear_character_motion_resource_record_candidate(u8 *p);

void release_character_resource_record_tail_adapter_candidate(s32 kind) {
    release_and_clear_character_motion_resource_record_candidate(D_004A8180[kind]);
}
