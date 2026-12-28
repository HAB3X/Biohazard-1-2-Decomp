/* BOTH GAMES | game > game flow > messages > message_data.c */
/* The files and tables of a message that are not playing code: releasing the last message's models, loading its event
   file, finding its camera chunks and telling when every player has seen it to the end. */

#include "common.h"
#include "message.h"
#include "game_setup.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "shot.h"
#include "savedtarget.h"
#include "motion.h"
#include "model.h"
#include "relation.h"
#include "room.h"
#include "collection_f2.h"
#include "game_game_flow_decls.h"
#include "shared_decls.h"
#include "game_game_flow_messages_decls.h"
#include "message_data_decls.h"
#include "enums/scenario.h"

/* Releases the NPC and thing models and motions of the last message and clears the pools and effects before the next
   one loads.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the motion handle is held in
   an s32 local so the call argument is masked as in the original.
   Games: Both games.
   Versions: Japanese. */
void Msg_ReleaseForNext(void) {
    s32 i;
    MsgThing *p;
    s32 h;

    Npcs_ReleaseModels(0);
    release_asset_key_range_from_pair_table(0x10);
    p = D_00360104[0];
    for (i = 0; i < 16; i++, p++) {
        if (p->modelLoaded != 0) {
            release_model_and_node_ownership(p->model);
            h = p->motionHandle;
            if (h != 0) {
                flReleaseMotionSetHandle((u16)h);
            }
        }
    }
    release_all_char_motion_families();
    release_all_motion_handles(D_0048D994);
    D_0048D990[0] = 0;
    D_0048D990[1] = 0;
    release_all_motion_handles(D_0048CD04);
    D_0048CD00[0] = 0;
    D_0048CD00[1] = 0;
    release_all_motion_handles(D_0048C074);
    D_0048C070[0] = 0;
    D_0048C070[1] = 0;
    NpcPool_Clear();
    Enemy_EmptyPool();
    Shot_ResetPool();
    SoundSlot_ResetPool();
    Zone_ResetPool();
    Room_ClearWork();
    init_in_game_menu();
    Effect_ResetPool();
    Task_ResetPool();
    Job_ClearLargeRecords();
    Char_ClearRequestsAndPushWalls();
    trim_model_part_arena_tail();
    flCompact();
}

#ifdef VERSION_F1
/* Empties the room for a message (cutscene) and lists who takes part. It frees the file list's model, the effects and
   the last message's things and motions, and hides every player. The players still in play are then written into the
   message's list: all of them, or, for a message of kind 4, 5 or 6 (who2), only those in the room of the player who has
   the item. owner is changed from a player's number to a place in that list.
   Runs before a message's own files load (Msg_PlayQueued) and when a message ends (MsgPlay_End).
   Name: worked out from what it does.
   How the games differ: File 2's copy is message_room_release_f2.c; its "out of play" status bits are 0x1F0.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_ReleaseRoomAndListChars(void) {
    s32 i;
    s32 j;
    Slot1468 *listModel;
    MsgThing *t;
    s32 n;
    s32 cnt;
    s32 st;
    s32 room;
    s32 h;
    DrawObjFull *o;

    release_asset_key_range_from_pair_table(0xC);
    listModel = (Slot1468 *)(gOptions.workMemory + WORK(ROOM_LIST_MODEL_AT));
    release_model_parts_and_motion(listModel);
    if (listModel->buf != NULL) {
        clear_model_part_span(listModel->buf);
        listModel->buf = NULL;
    }
    Effect_FreeAllInList(0);
    D_0023BDBC = 256; /* all the effect parts are free again */
    memset(gOptions.unk84, 0, 0x10000);
    t = gMsgWork.things;
    if (t != NULL) {
        for (i = 0; i < gMsgWork.thingCount; i++, t++) {
            destroy_model_nodes_and_parts(t->model);
        }
    }
    cnt = gCharacterCount;
    gMsgWork.n = 0;
    for (i = 0, n = 0; i < cnt; i++) {
        o = &gPlayers[i];
        o->visible = 0;
        st = o->status;
        if (st & 0x5E0) { /* out of play: dead, down or gone */
            continue;
        }
        if (gMsgWork.who2 == 4 || gMsgWork.who2 == 5) {
            if (gMsgWork.owner == 0) {
                continue;
            }
            room = gPlayers[gMsgWork.owner - 1].room;
            if (room != o->room) {
                continue;
            }
        } else if (gMsgWork.who2 == 6) {
            if (gMsgWork.owner - 1 != i && gWorldState.players[gMsgWork.owner - 1].room != o->room) {
                continue;
            }
        }
        gMsgWork.chr[n] = o->character;
        gMsgWork.status[n] = st;
        gMsgWork.pl[n] = o->kind;
        n++;
        gMsgWork.n++;
    }
    if (gOptions.scenario == SCENARIO_BELOW_FREEZING_POINT && gMsgWork.who2 == 6 && gMsgWork.n == 1) {
        /* Nobody else is in the owner's room: take somebody from room 19. */
        for (i = 0; i < cnt; i++) {
            if (gPlayers[i].room == 19) {
                gMsgWork.chr[1] = gPlayers[i].character;
                gMsgWork.status[1] = gPlayers[i].status;
                gMsgWork.pl[1] = gPlayers[i].kind;
                gMsgWork.n++;
                break;
            }
        }
    }
    if (gMsgWork.owner != 0) {
        for (i = 0; i < gMsgWork.n; i++) {
            if (gMsgWork.pl[i] == gMsgWork.owner - 1) {
                gMsgWork.owner = i + 1;
                break;
            }
        }
    }
    release_asset_key_range_from_pair_table(0x10);
    t = gMsgWork.things;
    if (t != NULL) {
        for (j = 0; j < 16; j++, t++) {
            if (t->modelLoaded != 0) {
                release_model_and_node_ownership(t->model);
            }
            h = t->motionHandle;
            if (h != 0) {
                flReleaseMotionSetHandle((u16)h);
            }
        }
    }
    release_all_char_motion_families();
    release_all_motion_handles(D_004B9AF4);
    D_004B9AF0[0] = 0;
    D_004B9AF0[1] = 0;
    release_all_motion_handles(D_0048D994);
    D_0048D990[0] = 0;
    D_0048D990[1] = 0;
    release_all_motion_handles(D_0048CD04);
    D_0048CD00[0] = 0;
    D_0048CD00[1] = 0;
    release_all_motion_handles(D_0048C074);
    D_0048C070[0] = 0;
    D_0048C070[1] = 0;
    Msg_ClearActors();
    Npcs_ReleaseModels(0);
    if (D_0023BB98 == 1) {
        Room_ReleaseModelsForChange(0);
    }
    trim_model_part_arena_tail();
    func_0064A670();
}
#endif

/* Loads the message's dm event file for its part (loose or from the archive), ends it with -1 and reads it. Returns 1
   when it cannot be loaded.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: one local holds both the
   file size and the load result (kept in s0 across the calls).
   Games: Both games.
   Versions: Japanese. */
s32 Msg_LoadEventFile(void) {
    char name[128];
    s32 n;

    if (D_0023BB98 != 1) {
        gMsgData = gOptions.unk68 + 0x40000;
        memset(name, 0, 0x80);
        if (gOptions.useArchives == 0) {
            sprintf(name, D_0070A1E0, gOptions.scenario, D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = flFileLength(name);
            if (gfx_decode_image_dispatch(name, gMsgData, 1, n) == 0) {
                return 1;
            }
        } else {
            sprintf(name, D_0070A210, D_00360000[0], D_00360001[0], D_00360002[0] + 0x61);
            n = read_room_file(name, gMsgData);
            if (n == 0) {
                return 1;
            }
        }
        *(s32 *)(gMsgData + n) = -1;
    }
    return Msg_ReadEventFile(gMsgData);
}

/* Returns the address of record idx in the table D_0023BE88 of 32 length-prefixed records, or 0.
   Both games. */
s32 *Msg_FindCameraChunk(s32 idx) {
    s32 *p = D_0023BE88;
    s32 i;

    for (i = 0; i < 32; i++) {
        s32 n = *p++;

        if (i == idx) {
            return p;
        }
        if (n != 0) {
            p += n / 4;
        }
    }
    return 0;
}

/* Returns 1 when every player has seen the message to its end (offline: when we have).
   Both games. */
s32 Msg_AllSeenToEnd(void) {
    s32 i;
    s32 cnt;
    s32 mask;
    s32 n;

    if (is_session_offline() == 1) {
        if (gMsgPlayerAcks[0] != 0) {
            return 1;
        }
    } else {
        mask = gMsgPlayerAcks[0];
        n = D_0048BFC2[0];
        cnt = 0;
        for (i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                cnt++;
            }
        }
        if (cnt == n) {
            return 1;
        }
    }
    return 0;
}

/* Does nothing; called when a message ends in a split-screen or network session.
   File 1 only. */
void Msg_RunNothing(void) {
}
