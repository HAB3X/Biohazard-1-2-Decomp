// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > messages > message_load.c */
/* Getting a message ready: its actors cleared, its room, models, motions and textures loaded, and the pools of things
   and players it uses. A message is a cutscene that plays when the players change rooms (message.h). */

#include "common.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "game_game_flow_messages_decls.h"
#include "game_rooms_lights_decls.h"
#include "message_load_decls.h"

void load_demo_motions(s32 room, s32 a, s32 b, s32 who);
void load_cutscene_texture_list_key_3000(u8 i, u16 id);
void load_slot_small_model(void *t, u8 i, u16 id);
void load_demo_bg_motion(s32 room, s32 a, s32 b, s32 who);

/* Clears the message's work memory and its 8 actors.
   Both games. */
void Msg_ClearActors(void) {
    s32 i;
    DrawObjFull *o;

    memset((void *)(gOptions.workMemory + WORK(0x2FF000)), 0, 0x20000);
    gMsgWork.objs = (void *)(gOptions.workMemory + WORK(0x31F000));
    for (i = 0, o = gMsgWork.objs; i < 8; i++, o++) {
        memset(o, 0, sizeof(DrawObjFull));
        o->kind = i;
    }
    init_sixteen_model_work_records(o);
}

/* Loads the message's room, textures, motions and event file. Returns 1 when the event file cannot be loaded or is
   short; the caller then gives the message up.
   Both games. */
s32 Msg_LoadResources(void) {
    s32 i;
    MsgThing *t;
    s32 j;

    if (gMsgWork.kind == 1) {
        Msg_LoadShown(0);
        return 0;
    }
    if (Msg_LoadEventFile() != 0) {
        return 1;
    }
    RoomCamera_ClearOverrides();
    clear_light_pairs();
    CutWork_Clear();
    Backdrop_Init(0xFF000000);
    func_0064A670();
    gOptions.scenario = gMsgWork.room2[0];
    gOptions.room = gMsgWork.room2[1];
    gOptions.roomVariant = gMsgWork.room2[2];
    if (D_0023BB98 == 1) {
        Room_ReleaseSpecialModels();
    }
    Room_LoadResourcesIfChanged(gMsgWork.room2[0], gMsgWork.room2[1], gMsgWork.room2[2]);
    Msg_SetUpCast();
    load_room_lighting();
    Room_ClearWork();
    Scenario_StartRenderWorkers();
    load_demo_motions(gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who);
    for (i = 0, t = gMsgWork.things; i < gMsgWork.thingCount; i++, t++) {
        load_cutscene_texture_list_key_3000(i, t->id);
        load_slot_small_model(t, i, t->id);
        for (j = 0; j < 8; j++) {
            t->loaded[j] = 1;
        }
    }
    load_demo_bg_motion(gOptions.scenario, gMsgWork.a, gMsgWork.b, gMsgWork.who);
    for (j = 0; j < 16; j++) {
        for (i = 0; i < gMsgWork.sets[j].n; i++) {
            Char_LoadFaceMotion((DrawObjFull *)gMsgWork.sets[j].character, gMsgWork.a, gMsgWork.sets[j].a[i][0],
                                gMsgWork.sets[j].b[i][0]);
        }
    }
    load_effect_texture_list_2();
    Msg_LoadSceneEffects();
    load_scenario_dm_event_file(0);
    return 0;
}

/* Releases the model slots of players 0 to 3 and the first motion family.
   Both games. */
void Msg_ReleasePlayerModels(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        CharModel_ClearSlot(i, &gPlayers[i]);
    }
    release_motion_family0();
}

/* Takes the first free one of the message's 16 things: sets its type to 10 and marks it taken. Returns NULL when all
   are taken.
   Both games. */
void *Msg_ClaimActorSlot(void) {
    MsgThing *p = D_00360104[0];
    s32 i;

    if (p == NULL) {
        return NULL;
    }
    for (i = 0; i < 16; i++, p++) {
        if (p->on == 0 && p->taken == 0) {
            p->type = 10;
            p->taken = 1;
            return p;
        }
    }
    return NULL;
}

/* Reads a message's dm event file p: the room it plays in, then each table, as a count and the entries, pointing the
   message's table pointers at them. Returns 1 when the file stops after the actions (no light moves or later tables),
   else 0.
   Both games. */
s32 Msg_ReadEventFile(u8 *p) {
    s32 n;
    s32 i;
    s32 j;
    s32 k;

    gMsgWork.room2[0] = ((s32 *)p)[1];
    gMsgWork.room2[1] = ((s32 *)p)[2];
    gMsgWork.room2[2] = ((s32 *)p)[3];
    gMsgWork.count = ((s32 *)p)[8];
    n = ((s32 *)p)[9];
    gMsgWork.unk14 = n;
    p += 0x28;
    D_0023BD60 = (s32)p;
    p += (n * 0x10) & ~3;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            k = *(s32 *)p;
            p += 4;
            D_003613B0[i][j] = (MsgMove *)p;
            p += (k * 0x38) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    gNextMsgCue = (MsgCue *)p;
    p += (n * 0x18) & ~3;
    n = *(s32 *)p;
    gMsgWork.unk2E = n;
    p += 4;
    D_0023BD70 = (s32)p;
    p += (n * 0x24) & ~3;
    n = *(s32 *)p;
    p += 4;
    gMsgWork.unk16 = n;
    D_0023BD58 = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            k = *(s32 *)p;
            p += 4;
            D_00360E80[i][j] = (void *)p;
            p += (k * 0x24) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    gMsgWork.thingCount = n;
    D_0023BD54 = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            k = *(s32 *)p;
            p += 4;
            D_00360AE0[i][j] = (void *)p;
            p += (k * 0x24) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    D_0023BD6C = (MsgAction *)p;
    gMsgWork.n2 = n;
    p += (n * 0x28) & ~3;
    n = *(s32 *)p;
    p += 4;
    if (n == -1) {
        gMsgWork.unk1C = 0;
        D_0023BD5C = NULL;
        gMsgWork.n3 = 0;
        gMsgCallList = NULL;
        return 1;
    }
    gMsgWork.unk1C = n;
    D_0023BD5C = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            k = *(s32 *)p;
            p += 4;
            D_003612A0[i][j] = (void *)p;
            p += (k * 0x30) & ~3;
        }
    }
    n = *(s32 *)p;
    p += 4;
    gMsgWork.n3 = n;
    gMsgCallList = (MsgCall *)p;
    p += (n * 0x28) & ~3;
    n = *(s32 *)p;
    p += 4;
    gMsgWork.unk22 = n;
    D_0023BD64 = (s32)p;
    p += (n * 0x28) & ~3;
    n = *(s32 *)p;
    gMsgWork.unk20 = n;
    p += 4;
    D_0023BE8C = (void *)p;
    p += (n * 0x10) & ~3;
    D_0023BE88 = (s32 *)p;
    return 0;
}
