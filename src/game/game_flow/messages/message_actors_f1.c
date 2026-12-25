/* FILE 1 ONLY | game > game flow > messages > message_actors_f1.c */
/* The characters of a message (cutscene) in File 1: choosing the character each of its sets gets (a draft, under
   NON_MATCHING) and doing one command to a character. The character record (CueActor) is in message_cue.h; File 2's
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

void configure_scene_actor(DrawObjFull *actor, MsgSet *set, s32 flag);
#ifdef NON_MATCHING
/* Gives character set i of a message (cutscene) its character chr. A message's characters come in sets: one record
   per character the cutscene uses (gMsgWork.sets). It takes a free one of the message's 8 character places, marks chr
   as taken and sets the place up from the set. Msg_ReserveCharacters and ReserveFirstFreeCharacter use it. Part of
   the Msg_ReserveCharacters draft.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    DrawObjFull *actor = Players_FindFreeSlot();

    actor->character = chr;
    Msg_AddReservedCharacter(actor->character);
    configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
}

/* Gives character set i of a message the first of the game's players' characters that is not taken yet. Returns 1
   when one was given, 0 when all are taken. Part of the Msg_ReserveCharacters draft.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < gMsgWork.n; k++) {
        if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {
            ReserveListedCharacter(e, i, gMsgWork.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* Chooses the characters of a message (cutscene) as it starts (func_005BF950, not named yet and still in the
   original machine code, calls it): each set entry of kind 0 (a fixed character) gets the character it names; each
   of kind 3 (any player) gets a player's character, the item holder's first when it is free, else the first one
   nobody has taken. The player sees the right people in the scene.
   Code note: an unfinished draft that plays the same but does not yet rebuild the original exactly (the original
   writes the free-character search out four times over), so the game uses the original's code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_ReserveCharacters(void) {
    s8 ids[32];
    s32 i;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    DrawObjFull *actor;

    /* Which kinds of set entry the message has: 0 (a named character) and 3 (a player's character). */
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                kinds |= 1;
                break;
            case 3:
                kinds |= 2;
                break;
            }
        }
    }
    if (kinds == 0) {
        return;
    }
    placed = 1;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    /* Start the lists with the named characters, then give each set its character. */
    Msg_SetCharacterLists(ids, nIds);
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = Players_FindFreeSlot();
            actor->character = e->param;
            configure_scene_actor(actor, &gMsgWork.sets[i], e->flag ^ 1);
            Msg_AddReservedCharacter(actor->character);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (gMsgWork.owner != 0 && Msg_IsCharacterReserved(gMsgWork.chr[gMsgWork.owner - 1]) == 0) {
                    ReserveListedCharacter(e, i, gMsgWork.chr[gMsgWork.owner - 1]);
                    placed = 1;
                    used++;
                } else if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            } else if (gMsgWork.n - (used + 1) >= 0 && placed != 0) {
                if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            }
            break;
        }
    }
}
#endif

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
