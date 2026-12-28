/* FILE 1 ONLY | game > game flow > messages > message_actors_f1.c */
/* The characters of a message (cutscene) in File 1: doing one command to a character (choosing the character each set
   gets is in msg_reserve_characters_f1.c). The character record (CueActor) is in message_cue.h; File 2's
   code is in message_actors_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "message_cue.h"
#include "game_setup.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
#include "game_game_flow_messages_f1_decls.h"

typedef struct {
    f32 v[3];
} CueScale;

typedef struct {
    u8 pad0[0x8];
    f32 scale;              /* 0x8 */
    u8 padC[0x4];
} CueDef;

typedef struct {
    CueDef *defs;
    u32 unk4;
} CueKind;

extern CueKind gThingKinds[];

/* Does one command of a message (cutscene) to one of its characters, at the command's time (Msg_RunSetMoves): 0
   places and turns it (angles in degrees, turned into 0x10000 a full turn); 1 sets its animation and size (the values
   go in its unkB40 to unkB44 fields, not named yet); 2 what it aims at; 3 starts its voice file (VOsssaabb_c.adx) and
   ties the matching face animation to it (Char_BindFaceMotionSlot), so its lips move with the words; 4 whether it
   casts a shadow; 5 and 6 set two more timed values (not known yet). The character is taken over by the scene
   (action 6). You see and hear the character act out the cutscene.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_ApplyActorCommand(CueActor *o, CueCommand *c) {
    char name[128];
    f32 size;

    if (o == NULL) {
        return;
    }
    o->active = 1;
    o->act[0] = 6;
    o->cueState = 2;
    o->cueKinds |= 1 << c->kind;
    switch (c->kind) {
    case 0:
        o->pos.x = c->w[0].f;
        o->pos.y = c->w[1].f;
        o->pos.z = c->w[2].f;
        o->angleX = 0.5f + 65536.0f * c->w[3].h.lo / 360.0f;
        o->angleY = 0.5f + 65536.0f * c->w[3].h.hi / 360.0f;
        o->angleZ = 0.5f + 65536.0f * c->w[4].h.lo / 360.0f;
        o->placed = 1;
        break;
    case 1:
        if (c->w[0].i != 0) {
            o->unkB40 = 1;
            o->unkB43 = c->w[1].i;
            o->unkB44 = c->w[5].i;
            if (c->w[4].i != 0 && o->unkB99 != 0) {
                o->unkB43 += 0x64;
            }
        } else {
            o->unkB40 = 0;
            o->unkB43 = o->character + c->w[1].i * 8;
            o->unkB41 = c->w[2].i;
            o->unkB42 = c->w[3].i;
            o->unkB44 = c->w[5].i;
        }
        o->unkB8B = c->w[6].i;
        if (o->unkB8B == 0) {
            o->scale[0] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[2] = 1.0f;
            Char_SetupLegIk(o);
        } else {
            if (o->variant == 0) {
                *(CueScale *)o->scale = *(CueScale *)gCharacterScales[o->character];
            } else {
                if (o->variant == 1) {
                    size = D_006E2498[o->unkBB4][0];
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                } else {
                    size = gThingKinds[o->unk3].defs[o->unk54D].scale;
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                }
            }
            Char_SetupLegIk(o);
        }
        o->cueState = 1;
        break;
    case 2:
        o->unkB48 = c->w[0].h.lo;
        o->unkB50 = c->w[1].i;
        *(CueScale *)o->aim = *(CueScale *)&c->w[2];
        o->unkB60 = c->w[5].i;
        o->unkB4C = gMsgWork.sets[c->w[0].h.hi].id;
        break;
    case 3:
        sprintf(name, D_0070A230, gOptionsScenario[0], gMsgWork.a, c->w[0].h.hi,
                (s8)(o->variant == 0 ? o->character + 1 : 0));
        start_named_AFS_member(2, name);
        Char_BindFaceMotionSlot(o, c->w[1].h.lo, gMsgWork.a, c->w[0].h.hi);
        break;
    case 4:
        o->castsShadow = c->w[4].i;
        break;
    case 5:
        o->unkB64 = c->w[0].h.lo;
        o->unkB66 = c->w[0].h.hi;
        o->unkB68 = c->w[1].h.lo;
        o->unkC50 = o->unkB64;
        break;
    case 6:
        o->unkB70 = c->w[0].f;
        o->unkB6C = c->w[2].f;
        o->unkB6E = c->w[1].f;
        o->unkB74 = c->w[4].i;
        o->unkB78 = c->w[5].i;
        break;
    default:
        o->cueState = 0;
        break;
    }
}
