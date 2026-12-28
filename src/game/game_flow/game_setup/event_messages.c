// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game setup > event_messages.c */
/* Event messages (scenes and text boxes the scripts ask for): the queue they wait in, starting the next one, and
   loading their files' cue, action and vibration tables for event_message_cues.c to play. Start at Msg_ShowNext.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"
#include "effect.h"
#include "src/game/game_flow/game_setup/event_messages.h"
#include "collection_f2.h"
#include "menus_inventory_map_and_files_decls.h"
#include "event_messages_decls.h"

/* A message file's tables, found by MsgFile_GetTables. */
typedef struct {
    s32 unk0;           /* the file's word 0x20 */
    s32 n1;             /* 0x04: entries in t1 (0x18 bytes each) */
    s32 n2;             /* 0x08: in t2 (0x28 bytes) */
    s32 n3;             /* 0x0C: in t3 (0x28 bytes) */
    u8 *t1;             /* 0x10 */
    u8 *t2;             /* 0x14 */
    u8 *t3;             /* 0x18 */
    s32 unk1C;
} MsgFile;

/* past a table: a count, then count entries of size bytes (rounded down to words) */
#define MSG_SKIP(p, size)                \
    {                                    \
        c = *(s32 *)(p);                 \
        (p) += 4;                        \
        (p) += (c * (size)) & ~3;        \
    }

extern char D_0070A1E0[];       /* "data/edit/eve/r%03d/dm%02d%02d%c.bin" */
extern char D_0070A210[];       /* "dm%02d%02d%c.bin" */
extern s32 gBackdropColourKey;
extern u8 *gMsgData;          /* the loaded messages' data */
extern s32 D_0023BD60;
extern s32 D_0023BD64;
extern s32 D_0023BD70;
void LoadingText_Show(u8 a, u8 b, s32 c, s32 d);
void Msg_ShowNext(s16 unused);
void flMemcpy(void *dst, const void *src, s32 n);
s32 MsgFile_GetTables(u8 *file, MsgFile *out);

/* Adds an event message (a scene or a text box a script asks for) to the queue of 16 that Msg_ShowNext reads; the
   queue wraps round. The script commands Scr_Message (File 1) and Scr_MessageF2 call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_Queue(EventMsg *m) {
    gMsgQueue[gMsgQueueWritePos].v[0] = m->v[0];
    gMsgQueue[gMsgQueueWritePos].v[1] = m->v[1];
    gMsgQueue[gMsgQueueWritePos].v[2] = m->v[2];
    gMsgQueue[gMsgQueueWritePos].v[3] = m->v[3];
    gMsgQueue[gMsgQueueWritePos].v[4] = m->v[4];
    gMsgQueue[gMsgQueueWritePos].v[5] = m->v[5];
    gMsgQueue[gMsgQueueWritePos].v[6] = m->v[6];
    gMsgQueue[gMsgQueueWritePos].v[7] = m->v[7];
    gMsgQueueWritePos++;
    gMsgQueueWritePos &= 0xF;
}

/* Turns a message's speaker code into the character the message is played for: 2 is our own character, 3 the
   character who holds the message's item (ours when nobody does). 1 and 5 give 1 when the item's holder is in the
   game (that player's motionGroup is not 0), else 0. Any other code (4 and up) gives 0. Msg_ShowNext uses it to pick
   each message's file.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static s32 Msg_GetSpeaker(s32 kind) {
    u32 n;
    s32 r = 0;

    switch (kind) {
    case 1:
    case 5:
        if (gMsgWork.item < 0) {
            return 0;
        }
        n = gWorldState.flagOwner[gMsgWork.item];
        if (n == 0) {
            return 0;
        }
        if ((u8)(gPlayers - 1)[(u8)n].motionGroup == 0) {
            return 0;
        }
        r = 1;
        break;
    case 2:
        r = gPlayers[gGame.playerNo].character;
        break;
    case 3:
        n = gWorldState.flagOwner[gMsgWork.item];
        if (n == 0) {
            r = gPlayers[gGame.playerNo].character;
        } else {
            r = (gPlayers - 1)[(u8)n].character;
        }
        break;
    }
    return r;
}

/* Starts the next event message from the queue, with the ones queued right after it (up to the first of kind 0) so
   they play as one scene. Kind 1 (kind 3 is made 1) opens the message screen (a text box); any other kind starts the
   in-game drawing and LoadingText_Show (not named yet; it gets the message's two numbers, a and b), which starts the
   scene in the room. It marks a message as up (gGame.unk39 = 1). Runs when a queued message is due (Msg_BeginNext,
   Msg_PlayQueued) and as a scenario starts (GamePhase_ScenarioIntro); you see a text box or a cutscene.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_ShowNext(s16 unused) {
    s16 r = gMsgQueueReadPos;
    s32 i;
    s32 k;

    gMsgWork.kind = gMsgQueue[r].v[0];
    gMsgWork.a = gMsgQueue[r].v[1];
    gMsgWork.b = gMsgQueue[r].v[2];
    gMsgWork.who = gMsgQueue[r].v[3];
    gMsgWork.who2 = gMsgWork.who;
    gMsgWork.item = gMsgQueue[r].v[4];
    gMsgQueueReadPos = r + 1;
    gMsgQueueReadPos &= 0xF;
    /* Whom the message is played for; kind 3 is shown as kind 1. */
    gMsgWork.who = Msg_GetSpeaker(gMsgWork.who);
    if (gMsgWork.kind == 3) {
        gMsgWork.kind = 1;
    }
    gGame.msgCount = 0;
    /* Gather this message and the ones queued right after it (until a kind 0 or the end) into gGame.msgs. */
    if (gMsgWork.kind != 0) {
        gGame.unk39 = 1;
        gGame.msgCount++;
        gGame.msgs[0][0] = gMsgWork.a;
        gGame.msgs[0][1] = gMsgWork.b;
        gGame.msgs[0][2] = gMsgWork.who;
        k = gMsgQueueReadPos;
        for (i = 0; i < 16; i++) {
            if (k == gMsgQueueWritePos) {
                break;
            }
            if (gMsgQueue[k].v[0] == 0) {
                break;
            }
            gGame.msgs[gGame.msgCount][0] = gMsgQueue[k].v[1];
            gGame.msgs[gGame.msgCount][1] = gMsgQueue[k].v[2];
            gGame.msgs[gGame.msgCount][2] = Msg_GetSpeaker(gMsgQueue[k].v[3]);
            /* Code note: match: the step on and the wrap at 16 are two statements, as in the original. */
            k++;
            k &= 0xF;
            gGame.msgCount++;
        }
        gMsgQueueReadPos = k;
    }
    /* Kind 1: the text box. Others: the in-game scene. */
    if (gMsgWork.kind == 3 || gMsgWork.kind == 1) {
        MessageScreen_StartForMessage();
        clear_text_window();
    } else {
        Ingame_StartDrawing();
        LoadingText_Show(gMsgWork.a, gMsgWork.b, 0, 0);
    }
}

/* Gets the scenario-start message ready to play, right after Msg_ShowNext (GamePhase_ScenarioIntro): clears the
   message's working record (gMsgWork) and two marks of the game record (gGame.unk3A, the "timed line is up" mark,
   and gGame.unk1E[0], not known yet), loads its tables into the scenario's memory (Msg_LoadShown mode 1) and starts
   on a black screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Msg_StartCuePlayback(void) {
    gGame.unk3A = 0;
    gGame.unk1E[0] = 0;
    memset(&gMsgWork, 0, sizeof(gMsgWork));
    Msg_LoadShown(1);
    Backdrop_Init(0xFF000000);
    LevelFade_FromColour(1, 0xFF000000);
}

/* Finds the three tables Msg_LoadShown needs in a message file (cues, actions, vibrations) by stepping over the
   other parts of the file before them (their contents are not read here), and gives their counts and places in f.
   It also keeps the file's word at byte 0x20 (unk0), which MsgFile_Append adds to the next message's times: the
   message's length on the message clock. Always returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 MsgFile_GetTables(u8 *file, MsgFile *f) {
    s32 n;
    s32 i;
    s32 j;
    s32 c;

    f->unk0 = *(s32 *)(file + 0x20);
    n = *(s32 *)(file + 0x24);
    file += 0x28;
    file += (n * 16) & ~3;
    /* Step over the sections before the cue table; MSG_SKIP passes a count and its entries. */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x38);
        }
    }
    n = *(s32 *)file;
    /* The cue table (0x18 bytes an entry). */
    f->n1 = n;
    file += 4;
    f->t1 = file;
    file += (n * 0x18) & ~3;
    MSG_SKIP(file, 0x24);
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    /* The action table (0x28 bytes an entry). */
    f->n2 = n;
    file += 4;
    f->t2 = file;
    file += (n * 0x28) & ~3;
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x30);
        }
    }
    /* The vibration table (0x28 bytes an entry). */
    f->n3 = *(s32 *)file;
    f->t3 = file + 4;
    return 0;
}

/* Adds a message file's three tables (src) to the ones gathered so far (acc), so several messages play as one. Each
   entry's time is its word at byte 2 (MsgCue.time). A table's closing entry (time 0xFFFF) is dropped first, and the
   new entries' times are moved on by the length gathered so far (acc's unk0), so the new message plays after the
   others; a time of 0xFFFF is left as it is. Always returns 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 MsgFile_Append(MsgFile *src, MsgFile *acc) {
    s32 base = acc->unk0;
    u8 *q;
    s32 i;
    s32 j;
    u8 *p;

    acc->unk0 = base + src->unk0;
    /* The cues, then the actions, then the vibrations, each the same way. */
    p = acc->t1 + acc->n1 * 0x18;
    if (acc->n1 != 0 && *(u16 *)(p - 0x16) == 0xFFFF) {
        p -= 0x18;
        acc->n1--;
    }
    for (i = 0; i < src->n1; i++, p += 0x18) {
        flMemcpy(p, src->t1 + i * 0x18, 0x18);
        if (*(u16 *)(p + 2) != 0xFFFF) {
            *(u16 *)(p + 2) += base;
        }
    }
    acc->n1 += src->n1;
    q = acc->t2 + acc->n2 * 0x28;
    if (acc->n2 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n2--;
    }
    for (j = 0; j < src->n2; j++, q += 0x28) {
        flMemcpy(q, src->t2 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n2 += src->n2;
    q = acc->t3 + acc->n3 * 0x28;
    if (acc->n3 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n3--;
    }
    for (j = 0; j < src->n3; j++, q += 0x28) {
        flMemcpy(q, src->t3 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n3 += src->n3;
    return 0;
}

/* The length Msg_LoadShown gives the loader for a message file: File 2 passes none. */
#ifdef VERSION_F2
#define MSG_FILE_LENGTH(name) 0
#else
#define MSG_FILE_LENGTH(name) flFileLength(name)
#endif

/* Loads the file of each message being shown (gGame.msgs; data/edit/eve/rSSS/dmAABBc.bin: SSS the scenario, c the
   speaker's letter), merges their tables and copies them to the message data, ready for event_message_cues.c to
   play. Mode 0 (a message in a room) gathers them in the game's spare working memory; mode 1 (the scenario-start
   message) in the scenario's memory. Always returns 0.
   Name: worked out from what it does.
   How the games differ: File 1 passes the file's length to the loader; File 2 passes 0.
   Games: Both games.
   Versions: Japanese. */
s32 Msg_LoadShown(s32 mode) {
    s32 i;
    char name[128];
    u8 *p;
    MsgFile f;
    MsgFile acc;
    u8 *buf;
    u8 *q;

    acc.unk0 = 0;
    acc.n1 = 0;
    acc.n2 = 0;
    acc.n3 = 0;
    /* Where the tables are gathered: three areas of 16 KB each (0x4000 bytes, mode 0) or 4 KB each (mode 1). */
    if (mode == 0) {
        p = (u8 *)gOptions.workMemory;
        acc.t1 = p;
        acc.t2 = p + 0x4000;
        acc.t3 = p + 0x8000;
        memset(p, 0, 0x3000);
    } else {
        q = gOptions.unk6C;
        acc.t1 = p = q + 0x18000;
        acc.t2 = q + 0x19000;
        acc.t3 = q + 0x1A000;
        memset(p, 0, 0x3000);
    }
    /* Load each message's file (from single files or the room archive) and add its tables. */
    for (i = 0; i < gGame.msgCount; i++) {
        if (mode != 0) {
            buf = gOptions.unk6C;
        } else {
            buf = (u8 *)gOptions.workMemory + 0x40000;
        }
        memset(name, 0, sizeof(name));
        if (gOptions.useArchives == 0) {
            sprintf(name, D_0070A1E0, gOptions.scenario, gGame.msgs[i][0], gGame.msgs[i][1],
                    gGame.msgs[i][2] + 'a');
            if (gfx_decode_image_dispatch(name, buf, 1, MSG_FILE_LENGTH(name)) == 0) {
                continue;
            }
        } else {
            sprintf(name, D_0070A210, gGame.msgs[i][0], gGame.msgs[i][1], gGame.msgs[i][2] + 'a');
            if (read_room_file(name, buf) == 0) {
                continue;
            }
        }
        if (MsgFile_GetTables(buf, &f) == 0) {
            MsgFile_Append(&f, &acc);
        }
    }
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* SLES_515.89 clears the seven words first and then the counts. */
    D_0023BD70 = 0;
    D_0023BD64 = 0;
    D_0023BD60 = 0;
    D_0023BD5C = 0;
    D_0023BD58 = 0;
    D_0023BD54 = 0;
    gBackdropColourKey = 0;
    gMsgWork.unk14 = 0;
    gMsgWork.unk16 = 0;
    gMsgWork.thingCount = 0;
    gMsgWork.unk1C = 0;
    gMsgWork.unk20 = 0;
    gMsgWork.unk22 = 0;
    gMsgWork.unk2E = 0;
#else
    /* Clear the message's other lists (sections, room lights, effects and the rest); this loader fills only the
       three tables. */
    D_0023BD70 = 0;
    gMsgWork.unk14 = 0;
    D_0023BD64 = 0;
    gMsgWork.unk16 = 0;
    D_0023BD60 = 0;
    gMsgWork.thingCount = 0;
    D_0023BD5C = 0;
    gMsgWork.unk1C = 0;
    D_0023BD58 = 0;
    gMsgWork.unk20 = 0;
    D_0023BD54 = 0;
    gMsgWork.unk22 = 0;
    gBackdropColourKey = 0;
    gMsgWork.unk2E = 0;
#endif
    gMsgWork.n2 = acc.n2;
    gMsgWork.n3 = acc.n3;
    gMsgWork.count = acc.unk0;
    if (mode == 0) {
        gMsgData = p = gOptions.unk68 + 0x40000;
        memset(p, 0, 0x18000);
    } else {
        gMsgData = p = gOptions.unk6C;
        memset(p, 0, 0x18000);
    }
    /* Copy the cues, then the actions and vibrations each after room for four times their entries. */
    flMemcpy(p, acc.t1, acc.n1 * 0x18);
    if (acc.n1 != 0) {
        gNextMsgCue = (MsgCue *)p;
    } else {
        gNextMsgCue = NULL;
    }
    D_0023BD6C = (MsgAction *)(q = (u8 *)(((u32)p + acc.n1 * 0x60 + 3) & ~3));
    flMemcpy(q, acc.t2, acc.n2 * 0x28);
    p = (u8 *)(((u32)q + acc.n2 * 0xA0 + 3) & ~3);
    flMemcpy(p, acc.t3, acc.n3 * 0x28);
    if (acc.n3 != 0) {
        gMsgCallList = (MsgCall *)p;
    } else {
        gMsgCallList = NULL;
    }
    load_scenario_dm_event_file(mode);
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/game_flow/game_setup/event_messages_f2.c. */
/* Empties the event message queue and clears the message work when a game is set up (Game_ClearAllSubsystems).
   Name: worked out from what it does.
   How the games differ: File 2 uses its own copy in event_messages_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
void Msg_ClearQueue(void) {
    gMsgQueueWritePos = 0;
    gMsgQueueReadPos = 0;
    memset(gMsgQueue, 0, sizeof(gMsgQueue));
    memset(&gMsgWork, 0, sizeof(gMsgWork));
}
