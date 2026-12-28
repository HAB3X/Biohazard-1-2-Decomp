// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > game flow > game setup > msg_place_cast_f1.c */
/* Getting the cast of a message (cutscene) ready in File 1. File 2's copy is messages/msg_place_cast_f2.c. */

#include "common.h"
#include "options.h"
#include "message.h"
#include "msg_place_cast_f1_decls.h"

/* Gets the cast of a message (cutscene) ready as it loads. Each cast member gets the room on screen, its model, its
   size (1, unless it keeps its own) and which of its model parts are drawn: a character or player the message took over
   (Msg_ReserveCharacters), a new NPC, or a new enemy. Characters and NPCs also list the face animations they need. Then
   each of the message's things claims a place and gets the file names of its texture and model.
   It does not place or turn anybody: the message's moves do that.
   Runs when a message loads (Msg_LoadResources calls it).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_PlaceCast(void) {
    s32 i;
    s32 j;
    s32 enemyType;
    s32 variant;
    s32 enemyCount;
    CastEntry *e;
    Character *o;
    MsgThing *thing;

    Msg_ReserveCharacters();
    Msg_ReleasePlayerModels();
    enemyCount = 0;
    for (i = 0; i < gMsgWork.castCount; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case CAST_CHARACTER:
            o = (Character *)gMsgWork.sets[i].id;
            if (o == NULL) {
                break;
            }
            o->room = gOptions.room;
            Char_SetFormAndCostume(o, o->character, o->form);
            CharModel_EnsureSlot(o->kind, o);
            o->keepsSize = e->keepsSize;
            if (o->keepsSize == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
                Char_SetupLegIk(o);
            }
            for (j = 0; j < 32; j++) {
                if (e->partsShown & (1 << j)) {
                    o->partShown[j] = 1;
                } else {
                    o->partShown[j] = 0;
                }
            }
            MsgSet_LoadMoves(i);
            break;
        case CAST_NPC:
            o = (Character *)Npc_NewWithOptionalAttachment(e->param, e->flag ^ 1);
            o->room = gOptions.room;
            for (j = 0; j < ((Slot1468 *)o->model)->nparts; j++) {
                o->partShown[j] = 1;
            }
            gMsgWork.sets[i].type = 1;
            gMsgWork.sets[i].id = (s32)o;
            o->keepsSize = e->keepsSize;
            if (o->keepsSize == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
                Char_SetupLegIk(o);
            }
            if (gOptions.useArchives == 0) {
                if (Character_LoadDataBlock(o, 0, o->npcModel) != 0) {
                    Char_DataLoadHook(o, o->npcModel);
                }
            }
            for (j = 0; j < 32; j++) {
                if (e->partsShown & (1 << j)) {
                    o->partShown[j] = 1;
                } else {
                    o->partShown[j] = 0;
                }
            }
            MsgSet_LoadMoves(i);
            break;
        case CAST_ENEMY:
            variant = e->param;
            enemyType = variant / 100;
            variant %= 100;
            o = (Character *)Enemy_AllocModelNode(enemyCount, enemyType, variant, e->flag ^ 1);
            gMsgWork.sets[i].type = 2;
            gMsgWork.sets[i].id = (s32)o;
            ((Enemy *)o)->forMessage = 1;
            o->keepsSize = e->keepsSize;
            enemyCount++;
            if (o->keepsSize == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
            }
            for (j = 0; j < 32; j++) {
                if (e->partsShown & (1 << j)) {
                    o->partShown[j] = 1;
                } else {
                    o->partShown[j] = 0;
                }
            }
            break;
        case CAST_PLAYER:
            o = (Character *)gMsgWork.sets[i].id;
            if (o == NULL) {
                break;
            }
            o->room = gOptions.room;
            if (o->character == 0xFF) {
                break;
            }
            Char_SetFormAndCostume(o, o->character, o->form);
            CharModel_EnsureSlot(o->kind, o);
            o->keepsSize = e->keepsSize;
            if (o->keepsSize == 0) {
                o->scale[0] = 1.0f;
                o->scale[1] = 1.0f;
                o->scale[2] = 1.0f;
                Char_SetupLegIk(o);
            }
            for (j = 0; j < 32; j++) {
                if (e->partsShown & (1 << j)) {
                    o->partShown[j] = 1;
                } else {
                    o->partShown[j] = 0;
                }
            }
            MsgSet_LoadMoves(i);
            break;
        }
    }
    gMsgWork.enemyCount = enemyCount;
    for (i = 0; i < gMsgWork.thingCount; i++) {
        e = (CastEntry *)D_00360AE0[i][2];
        if (e->time == 0xFFFF) {
            continue;
        }
        thing = Msg_ClaimActorSlot();
        if (thing == NULL) {
            continue;
        }
        thing->unk117C = e->thingWord;
        thing->fileNumber = e->fileNumber;
        thing->unk3[0] = 0;
        sprintf(D_00320F50[i], D_0070A270, gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who + 'a',
                e->fileNumber);
        sprintf(D_00320B50[i], D_0070A2B0, gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who + 'a',
                e->fileNumber);
    }
}
