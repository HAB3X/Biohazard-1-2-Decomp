/* FILE 2 ONLY | game > game flow > messages > message_actors_f2.c */
/* The characters of a message (cutscene) in File 2: choosing the character each of its sets gets (a draft, under
   NON_MATCHING) and doing one command to a character. The character record (CueActor) is in message_cue.h; File 1's
   code is in message_actors_f1.c. The last function, Msg_LoadAckFlags, keeps an online value that is cleared when a
   message ends.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "message_cue.h"
#include "game_setup.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"
#include "game_game_flow_decls.h"
#include "shared_decls.h"

extern s8 D_00755BA0[];
s32 Msg_FindDemoStreamIndex(s32 unused, char *key);
extern f32 D_00724148[][5];
extern char D_00751EE0[];

/* The ids of gMsgWork's message sets, one every 0x8C bytes. */
typedef struct SetId {
    s32 id; /* 0x00 */
    u8 rest[0x8C - 4];
} SetId;
/* The message's character sets as numbers (D_0036010C: gMsgWork.sets).
   Code note: match: the build finds this function's table of case jumps by the data names its code uses, so this
   one keeps its address name. */
extern SetId D_0036010C[];

/* Does one command of a message (cutscene) to one of its characters, at the command's time (Msg_RunSetMoves): 0
   places and turns it (angles in degrees, turned into 0x10000 a full turn); 1 sets its animation and size; 2 what it
   aims at; 3 starts its voice file (VOsssaabb_c.adx; the code reads the scenario number from gOptions.scenario by its
   File 2 address, 0x3137BA) and ties the matching face animation to it, so its lips move with the words; 4 whether it
   casts a shadow; 5 and 6 set two more timed values (not known yet). The character is taken over by the scene
   (action 6). You see and hear the character act out the cutscene.
   Name: worked out from what it does.
   Games: File 2 only.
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
        o->pos[0] = c->w[0].f;
        o->pos[1] = c->w[1].f;
        o->pos[2] = c->w[2].f;
        o->angleX = 0.5f + 65536.0f * c->w[3].h.lo / 360.0f;
        o->angleY = 0.5f + 65536.0f * c->w[3].h.hi / 360.0f;
        o->angleZ = 0.5f + 65536.0f * c->w[4].h.lo / 360.0f;
        o->placed = 1;
        break;
    case 1:
        if (c->w[0].i != 0) {
            o->unkB58 = 1;
            o->unkB5B = c->w[1].i;
            o->unkB5C = c->w[5].i;
            if (c->w[4].i != 0 && o->unkBB1 != 0) {
                o->unkB5B += 0x64;
            }
        } else {
            o->unkB58 = 0;
            o->unkB5B = o->character + c->w[1].i * 8;
            o->unkB59 = c->w[2].i;
            o->unkB5A = c->w[3].i;
            o->unkB5C = c->w[5].i;
        }
        o->unkBA3 = c->w[6].i;
        if (o->unkBA3 == 0) {
            o->scale[0] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[2] = 1.0f;
            Char_SetupLegIk(o);
        } else {
            if (o->variant == 0) {
                *(Vec3 *)o->scale = *(Vec3 *)gCharacterScales[o->character];
            } else {
                if (o->variant == 1) {
                    size = D_00724148[o->unkBC8][0];
                    o->scale[2] = size;
                    o->scale[1] = size;
                    o->scale[0] = size;
                } else {
                    size = gThingKinds[o->unk3].defs[o->unkBD2].scale;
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
        o->unkB60 = c->w[0].h.lo;
        o->unkB68 = c->w[1].i;
        *(Vec3 *)&o->unkB6C = *(Vec3 *)&c->w[2];
        o->unkB78 = c->w[5].i;
        o->unkB64 = D_0036010C[c->w[0].h.hi].id;
        break;
    case 3:
        sprintf(name, D_00751EE0, *(u16 *)0x3137BA, D_00361810[0], c->w[0].h.hi, (s8)(o->variant == 0 ? o->character
                + 1 : 0));
        start_named_AFS_member(1, name);
        Char_BindFaceMotionSlot(o, c->w[1].h.lo, D_00361810[0], c->w[0].h.hi);
        break;
    case 4:
        o->castsShadow = c->w[4].i;
        break;
    case 5:
        o->unkB7C = c->w[0].h.lo;
        o->unkB7E = c->w[0].h.hi;
        o->unkB80 = c->w[1].h.lo;
        o->unkC60 = o->unkB7C;
        break;
    case 6:
        o->unkB88 = c->w[0].f;
        o->unkB84 = c->w[2].f;
        o->unkB86 = c->w[1].f;
        o->unkB8C = c->w[4].i;
        o->unkB90 = c->w[5].i;
        break;
    default:
        o->cueState = 0;
        break;
    }
}


/* Online only: picks up which players have answered ("acknowledged") the message now playing. It makes the
   message's name of two numbers ("AA_BB" from gMsgWork.a and .b), finds that message among the messages of its kind
   (gMsgWork.kind), and copies its answer marks from File 2's table of answers (D_00755BA0) into our "answered" byte
   in the game record (gGame.unk3D[1]); Msg_TestLocalAck reads the first mark, our own. The code reads the three
   gMsgWork values by their File 2 addresses (0x361810, 0x361811, 0x36180F). Only parts of the game still kept as
   the original machine code call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Msg_LoadAckFlags(void) {
    char buf[128];
    s32 n;

    if (is_session_offline() == 0) {
        sprintf(buf, D_00751F90, (*(u8 *)0x361810), (*(u8 *)0x361811));
        n = Msg_FindDemoStreamIndex((*(u8 *)0x36180F), buf);
        if (n >= 0) {
            gGame.unk3D[1] = D_00755BA0[n];
        }
    }
}
