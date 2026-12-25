/* BOTH GAMES | menus > in game > message_demo_streams.c */
/* The demo streams of messages: the audio that plays with a message, found by scenario and message key. File 1 starts
   with prepare_message_demo_stream (one message) or select_demo_streams_for_messages (a list of messages); both build
   the key and ask find_demo_stream_name, the table lookup both games use. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "ctrl.h"
#include "message.h"
#include "gamedecl.h"
#include "map_state.h"
#include "demo_streams.h"
#include "collection_f2.h"
#include "room_change_decls.h"
#include "engine_starting_up_decls.h"
#include "sce.h"
#include "menus_in_game_decls.h"

/* Per scenario, its demo streams by message key. */
typedef struct {
    char *key;
    char *name;
} DemoName;

typedef struct {
    s32 room;           /* the scenario number; negative ends the list */
    DemoName *names;    /* NULL key ends it */
} DemoRoom;
extern DemoRoom D_006FE340[];
char *find_demo_stream_name(char *key);

/* Starts the demo stream of the message that plays: builds its key from the message numbers and speaker, finds the
   stream's file name and prepares channel 1 to play demo\<name>.adx.
   File 1 only. */
void prepare_message_demo_stream(void) {
    char file[128];
    char key[128];
    char *name;

    sprintf(key, D_0070D868, gMsgWork.a, gMsgWork.b, gMsgWork.who);
    if ((name = find_demo_stream_name(key)) != NULL) {
        sprintf(file, D_0070D878, D_0070D888, name);
        prepare_stream_channel_afs_start(1, 0, (s32)file, 0);
    }
}

/* Returns the file name of the demo stream for a message key in the current scenario (NULL when there is none).
   Both games. */
char *find_demo_stream_name(char *key) {
    DemoRoom *r;
    DemoName *n;
    u16 room;

    room = gOptions.scenario;
    if (room == 0) {
        return NULL;
    }
    for (r = D_006FE340, n = NULL; r->room >= 0; r++) {
        if (r->room == (room & 0xFFFF)) {
            n = r->names;
            break;
        }
    }
    if (n == NULL) {
        return NULL;
    }
    for (; n->key != NULL; n++) {
        if (strcmp(n->key, key) == 0) {
            return n->name;
        }
    }
    return NULL;
}

/* Selects the demo stream of every message in the game's message list on one stream channel (1 in File 1, 0 in
   File 2), then restarts the channel and pauses it so all the streams are ready to start together.
   Both games. */
void select_demo_streams_for_messages(void) {
    char buf2[128];
    char buf1[128];
    char *name;
    s32 i;

    for (i = 0; i < gGame.msgCount; i++) {
        sprintf(buf1, D_0070D868, gGame.msgs[i][0], gGame.msgs[i][1], gGame.msgs[i][2]);
        name = find_demo_stream_name(buf1);
        if (name != NULL) {
            sprintf(buf2, D_0070D878, D_0070D888, name);
            select_stream_backend_afs_entry_by_name(VER(1, 0), buf2);
        }
    }
    restart_stream_backend(VER(1, 0));
    pause_ADXT_channel(VER(1, 0));
}
#ifdef VERSION_F2

/* Which demo stream of this scenario belongs to a message key (its first five letters count): its place in the list, or
   -1 when there is none. The first argument is not used.
   File 2 only. */
s32 Msg_FindDemoStreamIndex(s32 unused, char *key) {
    char name[8];
    DemoRoom *r;
    DemoName *n;
    u16 room;
    s32 i;

    room = gOptions.scenario;
    if (room == 0) {
        return -1;
    }
    for (r = D_006FE340, n = NULL; r->room >= 0; r++) {
        if (r->room == (room & 0xFFFF)) {
            n = r->names;
            break;
        }
    }
    if (n == NULL) {
        return -1;
    }
    for (i = 0; n->key != NULL; n++, i++) {
        memset(name, 0, 8);
        strncpy(name, n->key, 5);
        if (strcmp(name, key) == 0) {
            return i;
        }
    }
    return -1;
}
#endif
