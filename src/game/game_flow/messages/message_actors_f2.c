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
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the jump table is found by
   the addresses the C does not name, so this one is named. */
extern SetId D_0036010C[];

/* Does one command of a message (cutscene) to one of its characters, at the command's time (Msg_RunSetMoves): 0
   places and turns it (angles in degrees, turned into 0x10000 a full turn); 1 sets its animation and size; 2 what it
   aims at; 3 starts its voice file (VOsssaabb_c.adx) and binds the face motion that goes with it; 4 whether it casts
   a shadow; 5 and 6 set two more timed values (not known yet). The character is taken over by the scene (action 6).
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
#ifdef NON_MATCHING
#include "message.h"

extern CastEntry *D_00360E80[16][8];
extern s16 D_003617F6; /* how many cast entries the message has */
extern s32 D_0036181C; /* the listed player that owns the item, plus 1 */
extern s32 D_0036190C; /* how many players the message lists */
DrawObjFull *Players_FindFreeSlot(void);
void configure_scene_actor(DrawObjFull *actor, MsgSet *set, s8 flag);

/* Gives set i of a message (cutscene) its character chr: takes a free player slot, marks chr as taken and sets the
   slot up from the set. Msg_ReserveCharacters and ReserveFirstFreeCharacter use it. Part of the
   Msg_ReserveCharacters draft.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    ActorM *actor = (ActorM *)Players_FindFreeSlot();

    actor->unkBB0 = chr;
    Msg_AddReservedCharacter(actor->unkBB0);
    configure_scene_actor((DrawObjFull *)actor, &gMsgWork.sets[i], e->flag ^ 1);
}

/* Gives set i of a message the first of the game's players' characters that is not taken yet. Returns 1 when one was
   given, 0 when all are taken. Part of the Msg_ReserveCharacters draft.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < D_0036190C; k++) {
        if (Msg_IsCharacterReserved(gMsgWork.chr[k]) == 0) {
            ReserveListedCharacter(e, i, gMsgWork.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* Chooses the characters of a message (cutscene) as it starts (the function at 0x005BF950, still in assembly, calls
   it in File 1): each set entry of kind 0 gets the character it names; each of kind 3 gets a player's character, the
   item holder's first when it is free, else the first one nobody has taken. The player sees the right people in the
   scene.
   Not finished: a draft that behaves the same but does not rebuild the original (the original writes the
   free-character search out four times, 308 instructions against this draft's 185), so the game uses the original's
   code. It also marks a character taken before setting it up in one branch, where the original does it after.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Msg_ReserveCharacters(void) {
    s8 ids[32];
    s32 i;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    ActorM *actor;

    /* Which kinds of set entry the message has: 0 (a named character) and 3 (a player's character). */
    for (i = 0; i < D_003617F6; i++) {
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
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    /* Start the lists with the named characters, then give each set its character. */
    Msg_SetCharacterLists(ids, nIds);
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = (ActorM *)Players_FindFreeSlot();
            actor->unkBB0 = e->param;
            configure_scene_actor((DrawObjFull *)actor, &gMsgWork.sets[i], e->flag ^ 1);
            Msg_AddReservedCharacter(actor->unkBB0);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (D_0036181C != 0 && Msg_IsCharacterReserved(gMsgWork.chr[D_0036181C - 1]) == 0) {
                    ReserveListedCharacter(e, i, gMsgWork.chr[D_0036181C - 1]);
                    placed = 1;
                    used++;
                } else if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            } else if (D_0036190C - (used + 1) >= 0 && placed != 0) {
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

/* Online only: makes the name "AA_BB" from the bytes at 0x361810 and 0x361811, finds it in the group the byte at
   0x36180F names, and keeps that entry's D_00755BA0 value in gGame.unk3D[1] (Msg_TestLocalAck reads its lowest bit).
   Nothing in the C calls it by name.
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
