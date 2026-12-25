/* BOTH GAMES | game > player > char_load_face_motion.c */
/* Talking scenes: loading a character's face animation (the mouth moving with the speech).

   Games: Both games.
   Versions: Japanese. */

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


/* Loads the face animation of one character for one line of a talking scene.

   When the game runs it: when a scene with speech is set up.
   In: o, the character; room and cut, which scene; kind, which face set. Out: nothing. Only for characters drawn with
   the detailed model (form 1). Msg_LoadResources calls it while it loads a talking scene; you then see the mouth
   move with the words. Two files are read:
        the face's own file (data\rom\motion\face\hp%02d.mat by character number for a player, hn%02d.mat by model
        number for anyone else), into the next free 3,072-byte space (0xC00) of the face area, unless this
        character and kind are loaded already
        the lip file for this scenario, room, cut and face (r%03d\lip%02d_%02d_%01d.bin in the same folder), into
        the next of 32 lip places; each place starts where the one before ends
   The game's data used here: D_0023BF1C counts the face files loaded and D_0070F770 lists them (whose, which
   kind); D_0023BF18 counts the lip files and D_0070F670 lists them (room, cut, where it lies); D_0070F570 holds the
   file name being made; D_0070B910, D_0070B930 and D_0070B970 are the three file name patterns above; D_00306604[0]
   is where the face area starts; D_0070B950 is the warning "FACE MOT NUM OVER".
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void Char_LoadFaceMotion(DrawObjFull *o, u16 room, u16 cut, u16 kind) {
    s32 face;
    u8 add = 0;
    s32 i;
    s32 size;
    s32 p;

    /* Is this character's face (of this kind) loaded already? (As written, any other entry in the list also counts as
       "not loaded".) */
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
    /* All 32 lip slots are in use: print a warning (the load below goes ahead all the same). */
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
