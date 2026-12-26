// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > messages > msg_place_cast_f2.c */
/* How File 2 puts the characters of a scene in their places. */

#include "common.h"
#include "msg_place_cast_f2.h"

/* Puts each character of a scene where it belongs: its model, place, turn and size, and which of its parts show.
   File 2 only. */
void Msg_PlaceCast(void) {
    s32 i;
    s32 n;
    s32 j;
    s32 type;
    s32 def;
    CastCue *e;
    MsgThingMove *t;
    CastCharacter *o;
    CastSlot *s;

    Msg_ReserveCharacters();
    Msg_ReleasePlayerModels();
    n = 0;
    for (i = 0; i < gMsgWork.unk16; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->u.m.kind) {
        case 0:
            o = (CastCharacter *)gMsgWork.sets[i].id;
            if (o != NULL) {
                o->room = D_3137BC[0];
                Char_SetFormAndCostume(o, o->chr, o->costume);
                CharModel_EnsureSlot(o->kind, o);
                o->hidden = e->hidden;
                if (o->hidden == 0) {
                    o->sx = 1.0f;
                    o->sy = 1.0f;
                    o->sz = 1.0f;
                    Char_SetupLegIk(o);
                }
                for (j = 0; j < 32; j++) {
                    if (e->partsOn & (1 << j)) {
                        o->parts[j] = 1;
                    } else {
                        o->parts[j] = 0;
                    }
                }
                MsgSet_LoadMoves(i);
            }
            break;
        case 1:
            o = (CastCharacter *)Npc_NewWithOptionalAttachment(e->u.m.param, e->v.m.flag ^ 1);
            o->room = D_3137BC[0];
            for (j = 0; j < o->model->nparts; j++) {
                o->parts[j] = 1;
            }
            gMsgWork.sets[i].type = 1;
            gMsgWork.sets[i].id = (s32)o;
            o->hidden = e->hidden;
            if (o->hidden == 0) {
                o->sx = 1.0f;
                o->sy = 1.0f;
                o->sz = 1.0f;
                Char_SetupLegIk(o);
            }
            if (D_3137B7[0] == 0) {
                if (Character_LoadDataBlock(o, 0, o->data) != 0) {
                    Char_DataLoadHook(o, o->data);
                }
            }
            for (j = 0; j < 32; j++) {
                if (e->partsOn & (1 << j)) {
                    o->parts[j] = 1;
                } else {
                    o->parts[j] = 0;
                }
            }
            MsgSet_LoadMoves(i);
            break;
        case 2:
            type = e->u.m.param;
            def = type / 100;
            type %= 100;
            o = (CastCharacter *)Enemy_AllocModelNode(n, def, type, e->v.m.flag ^ 1);
            gMsgWork.sets[i].type = 2;
            gMsgWork.sets[i].id = (s32)o;
            o->unkBBE = 1;
            n++;
            o->hidden = e->hidden;
            if (o->hidden == 0) {
                o->sx = 1.0f;
                o->sy = 1.0f;
                o->sz = 1.0f;
            }
            for (j = 0; j < 32; j++) {
                if (e->partsOn & (1 << j)) {
                    o->parts[j] = 1;
                } else {
                    o->parts[j] = 0;
                }
            }
            break;
        case 3:
            o = (CastCharacter *)gMsgWork.sets[i].id;
            if (o != NULL) {
                o->room = D_3137BC[0];
                if (o->chr != 0xFF) {
                    Char_SetFormAndCostume(o, o->chr, o->costume);
                    CharModel_EnsureSlot(o->kind, o);
                    o->hidden = e->hidden;
                    if (o->hidden == 0) {
                        o->sx = 1.0f;
                        o->sy = 1.0f;
                        o->sz = 1.0f;
                        Char_SetupLegIk(o);
                    }
                    for (j = 0; j < 32; j++) {
                        if (e->partsOn & (1 << j)) {
                            o->parts[j] = 1;
                        } else {
                            o->parts[j] = 0;
                        }
                    }
                    MsgSet_LoadMoves(i);
                }
            }
            break;
        }
    }
    *(s32 *)gMsgWork.unk38 = n;
    for (i = 0; i < gMsgWork.unk18; i++) {
        e = (CastCue *)D_00360AE0[i][2];
        if (e->time != 0xFFFF) {
            s = Msg_ClaimActorSlot();
            if (s != NULL) {
                s->a = e->u.a;
                s->b = e->v.b;
                s->on = 0;
                sprintf(D_00320F50[i], D_0070A270, D_3137BA[0], gMsgWork.a, gMsgWork.b, gMsgWork.who + 'a', e->v.b);
                sprintf(D_00320B50[i], D_0070A2B0, D_3137BA[0], gMsgWork.a, gMsgWork.b, gMsgWork.who + 'a', e->v.b);
            }
        }
    }
}
