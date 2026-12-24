/* BOTH GAMES | game > player > char_load_face_motion.c */
/* Loads the face motion of a message scene's character: its face matrix file (hpNN.mat by character for a player,
   hnNN.mat by its model for anyone else) into the next 0xC00-byte bank when no loaded one has this owner and kind
   (the test sets the flag when any entry differs), then the lip file of this scenario, room, cut and face into the
   next of the 32 motion banks, the next bank starting where this one ends. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "enemy_splash.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "actor_motion_step.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"
#include "ctrl.h"
#include "message.h"
#include "map_state.h"
#include "enemy.h"
#include "job.h"
#include "savedtarget.h"
#include "char_load_face_motion_decls.h"
#include "enums/actor_type.h"


/* Loads the face motion of a message scene's character: its face matrix file (hpNN.mat by character for a player,
   hnNN.mat by its model for anyone else) into the next 0xC00-byte bank when no loaded one has this owner and kind
   (the test sets the flag when any entry differs), then the lip file of this scenario, room, cut and face into the
   next of the 32 motion banks, the next bank starting where this one ends. Only for characters with byte 0x54D set.
   File 2 reads the three fields at its own offsets.
   Both games. */
void Char_LoadFaceMotion(DrawObjFull *o, u16 room, u16 cut, u16 kind) {
    s32 face;
    u8 add = 0;
    s32 i;
    s32 size;
    s32 p;

    if (D_0023BF1C != 0) {
        for (i = 0; i < D_0023BF1C; i++) {
            if (D_0070F770[i].owner != o) {
                add = 1;
            } else if (kind != D_0070F770[i].kind) {
                add = 1;
            }
        }
    } else {
        add = 1;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        if (o->form != 1) {
            return;
        }
        face = o->character + 1;
        sprintf(D_0070F570, D_0070B910, o->character);
        break;
    case ACTOR_TYPE_NPC:
        if (o->form != 1) {
            return;
        }
        face = 0;
        sprintf(D_0070F570, D_0070B930, o->npcModel);
        break;
    default:
        return;
    }
    if (add) {
        gfx_decode_image_dispatch(D_0070F570, (u8 *)(D_0023BF1C * 0xC00 + (s32)D_00306604[0]), 0x20001, 0);
        D_0070F770[D_0023BF1C].owner = o;
        D_0070F770[D_0023BF1C].kind = kind;
        D_0023BF1C++;
    }
    if (D_0023BF18 >= 32) {
        cScriptBase_sm_printf(D_0070B950);
    }
    sprintf(D_0070F570, D_0070B970, gOptionsScenario[0], room, cut, face);
    size = gfx_decode_image_dispatch(D_0070F570, D_0070F670[D_0023BF18].offsets, 0x20001, 0);
    D_0070F670[D_0023BF18].group = room;
    D_0070F670[D_0023BF18].id = cut;
    p = (s32)D_0070F670[D_0023BF18].offsets + size;
    D_0023BF18++;
    if (D_0023BF18 < 32) {
        D_0070F670[D_0023BF18].offsets = (s32 *)p;
    }
}
