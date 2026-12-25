/* FILE 2 ONLY | game > rooms > lights > lights_second_copies_f2.c */
/* GAME.BIN, File 2 only: functions that File 1 has once, and File 2 has again at other
   addresses (same code, other data addresses).

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "actor_step.h"
#include "gamedecl.h"
#include "game_rooms_lights_f2_decls.h"

typedef struct {
    f32 color[4];
    f32 unk10[4];
    f32 pos[3];
    f32 range;
    f32 reach;
} LightDef;
extern LightDef D_0072D9C0;
s32 allocate_lighting_primary_record(LightDef *def, u8 group, u8 kind);
s32 allocate_lighting_auxiliary_record(LightDef *def, u8 group);

/* Lights a short white flash at pos (File 2's copy of File 1's Light_SpawnWhiteAt): the preset D_0072D9C0 (a light's
   colours, falloff and reach kept in the game's data) placed there becomes both a light of the second set (which
   lights characters and items) and one of the room's lights (which light the scenery), in the group of the floor
   under pos, and a light task (a small job the game runs once a frame: the code at 0x005A8F20, not in C yet) keeps
   the two for a moment and then frees them. Nothing happens while File 2's game feature 0xAE is switched off.
   What the player sees: a white flash lights the characters and the room around that point.
   When the game runs it: when a time bomb goes off (TimeBomb_GoOff).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
void Light_SpawnWhiteAt(f32 *pos) {
    LightDef l = D_0072D9C0;
    u8 *task;
    u8 sub;

    if (disabled_feature_query_zero(0xAE) != 0) {
        return;
    }
    *(Vec3 *)l.pos = *(Vec3 *)pos;
    if ((task = create_callback_task(0, Light_StepTwoFrameFlash)) != NULL) {
        /* the group: the floor's sub-kind under pos; the task keeps the two lights at bytes 0x28 and 0x24 */
        Coll_GetFloorSubKind(pos, &sub, 0xFF);
        *(s32 *)(task + 0x28) = allocate_lighting_primary_record(&l, sub, 0);
        *(s32 *)(task + 0x24) = allocate_lighting_auxiliary_record(&l, sub);
    }
}
