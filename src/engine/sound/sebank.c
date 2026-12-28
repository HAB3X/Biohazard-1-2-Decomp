// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > sound > sebank.c */
/* Sound effect banks and playing their sounds. A sound bank is a .snd file (in partition 3 of the game's disc
   archive) holding a set of sounds: a header, the recorded sound data (waves) and a table saying how to play each
   sound. The sound driver (sdr.c, the code that talks to the PlayStation 2's sound chip) keeps a bank in a numbered
   slot; the game then plays sound `id` of bank `bank`. Which bank holds what: bank 0 the menu sounds, banks 1 and 2
   the game's own effects (2 the scenario's), 3 the footsteps, 4 + player each player's voice, 8 + player each
   player's weapon sounds (players 0 to 3), 12 the room's enemies (on a menu screen, that screen's own sounds), 13 the
   NPCs (people who are not players: the bank s01_npc00).

   In the order of the file:
     - loading: enqueue_sound_bank_load puts a bank's name in a queue of eight; the queue's service function, once a
       frame, reads the file and sends it to the driver; install_sound_bank_and_wait does the same at once;
     - playing: play_bank_sound starts a sound and the sounds chained to it; attenuate_spatial_sound_and_request plays
       one at a place, as loud and as far left or right as the listener would hear it;
     - the request_* functions are what the rest of the game calls (menu sounds, voices, the players' and enemies'
       sounds);
     - room sounds (a looping sound at a place, or following a character), footsteps and hits, and the scenario's own
       sound numbers (remap_sound_event_by_scenario);
     - the sounds of a room's enemies are put together into one bank: combine_sound_payloads, merge_sound_bank_metadata
       and stage_enemy_sound_bank_data; enemysnd.c picks the files.
   Games: Both games.
   Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define func_5445D0 func_005445D0
#endif
#include "cri.h"
#include "sce.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "enums/scenario.h"
#include "sound_bank_queue.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "gamedecl.h"
#include "libgraph.h"
#include "system.h"
#include "camera.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "cri/adx_ps2.h"
#include "game_setup.h"
#include "scenario_room_tasks.h"
#include "game_items_inventory_decls.h"
#include "engine_sound_types.h"
#include "afs_files_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"

typedef struct {
    f32 x, y, z;
} SeBankPos3;
typedef struct {
    s8 used;
    s8 unk1;
    s8 sound;
    u8 unk3;
    s8 state;
    u8 unk5[3];
    s16 timer;
    u8 unkA[0x24 - 0xA];
    s32 unk24;
    void (*fn)();
    SeBankPos3 pos;
    s16 unk38;
    u8 unk3A[2];
} SeSlot;
extern SeSlot gRoomSounds[];
s32 copy_sound_source_position(s32 id, f32 *pos);
typedef struct {
    s16 kind;
    s16 arg;
} SeBankRoomSound;
extern SeBankRoomSound D_557C00[];
void flSndAllStop(void);
void request_bank_twelve_sound_by_event(s32 id);

void request_bank1_sound_no_owner(f32 *pos, s32 id);



typedef struct {
    u8 unk0[8];
    s32 off0;           /* 0x08 */
    s32 n0;             /* 0x0C */
    s32 off1;           /* 0x10 */
    s32 n1;             /* 0x14 */
    s32 off2;           /* 0x18 */
    s32 n2;             /* 0x1C */
    s32 tblOff;         /* 0x20: the sound table (16-byte entries after a 16-byte header) */
    s32 tblSize;        /* 0x24 */
} SndHead;

s32 queue_sound_bank_transfers(u8 *snd, u32 slot);
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);
extern s32 *gSoundFalloffTables[];
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 n);
u16 func_5445D0(f32 *pos);

/* The enemy sound bank: pieces (sequences and waves) added one by one, then merged and sent as
   one bank. */

extern SeMerge hdpack;
s32 merge_sound_bank_metadata(u32 n, u8 **src, u8 *dst);
void adxm_lock_counted(void);
void adxm_unlock_counted(void);
s32 combine_sound_payloads(u8 *data, u8 *work, u32 slot);

/* Merging sound-driver sequence banks: each piece is a 16-byte header, a 0x28-byte header of chunk
   offsets (-1: none) and up to five chunks, each {4 words: the 3rd its size, the 4th its last
   index} then a table of entry offsets (-1: none) and the entries. The merge keeps piece 0's
   headers and concatenates the entries, renumbering what entries refer to in the chunk before. */

void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 se);

/* Finds a file's place in a disc partition's list of names. The name is made capitals first. Where ROM\, RDT\ or
   EDIT\ (or the same with /) turns up anywhere in it, that folder and everything before it is dropped. Then \ / . and -
   all become _. The list keeps its names scrambled (each letter's bits flipped), so each is unscrambled before the
   compare. Out: the name's place in the list (0 is the first), or -1 when it is not there. The game uses it to find
   a sound, movie or room file on the disc.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 find_archive_name_in_table(char **table, s32 n, const char *name) {
    s32 found;
    char *q;
    char up[256];
    s32 k;
    char *p;
    char key[256];
    s32 i;
    s32 len;
    char tmp[256];
    char *src;

    strcpy(up, name);
    strupr(up);
    p = up;
    len = strlen(p);
    i = 0;
    found = 0;
    while (*p != 0) {
        if ((s8)(s32)p[0] == 'R' && p[1] == 'O' && p[2] == 'M' && (p[3] == '\\' || p[3] == '/')) {
            found = 1;
            p += 4;
            break;
        }
        if ((s8)(s32)p[0] == 'R' && p[1] == 'D' && p[2] == 'T' && (p[3] == '\\' || p[3] == '/')) {
            found = 1;
            p += 4;
            break;
        }
        if ((s8)(s32)p[0] == 'E' && p[1] == 'D' && p[2] == 'I' && p[3] == 'T' && (p[4] == '\\' || p[4] == '/')) {
            found = 1;
            p += 5;
            break;
        }
        i++;
        p++;
        if (i + 3 >= len) {
            break;
        }
    }
    if (!found) {
        p = up;
    }
    strcpy(key, p);
    for (q = key; *q != 0; q++) {
        if ((s8)(s32)*q == '\\') {
            *q = '_';
        }
        if (*q == '/') {
            *q = '_';
        }
        if (*q == '.') {
            *q = '_';
        }
        if (*q == '-') {
            *q = '_';
        }
    }
    for (k = 0; k < n; table++, k++) {
        src = *table;
        len = strlen(src);
        for (i = 0; i < len; i++) {
            tmp[i] = *src++ ^ 0xFF;
        }
        tmp[i] = 0;
        if (strcmp(key, tmp) == 0) {
            return k;
        }
    }
    return -1;
}

#ifdef VERSION_F2_PAL
#define VOICE_FILES 1865
#else
#define VOICE_FILES 1853
#endif
#ifdef VERSION_F1_PAL
#define SOUND_PARTITION_FILES 430
#elif defined(VERSION_F1_US)
#define SOUND_PARTITION_FILES 422
#else
#define SOUND_PARTITION_FILES 420
#endif

/* Answers a sound or movie file's place in the disc's list of sound names, or -1 when it is not listed. The movie and
   scene-music code calls it before playing one.
   How the games differ: File 1's list has 420 names; File 2 uses its own list of 1,853 (0x73D) names.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 lookup_sound_archive_name(const char *name) {
#ifdef VERSION_F2
    return find_archive_name_in_table(D_00219E10, VOICE_FILES, name);
#else
    return find_archive_name_in_table(gSoundPartitionNames, SOUND_PARTITION_FILES, name);
#endif
}

/* Answers a sound bank file's place in disc partition 3's list of 420 names, or -1 when it is not there. Runs when a
   sound bank loads (SoundBank_ServiceQueue, read_snd_file_and_install_bank).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 find_sound_archive_member(const char *name) {
    return find_archive_name_in_table(gSoundPartitionNames, SOUND_PARTITION_FILES, name);
}

/* Adds a request to the queue of banks to load: load the sound bank file `name` into the driver's numbered place
   `slot`. Only the name's first 15 letters are kept. The queue's service function loads it over the next frames.
   Runs when a character's weapon sounds are needed. Out: 0 queued; -1 not now (no name given, a movie is using the
   graphics memory, or the queue already holds 8 requests).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A5BB0 GUESS (confidence: medium)
s32 enqueue_sound_bank_load(char *name, s32 slot) {
    SoundBankQueue *q;
    u8 next;

    if (name == NULL) {
        return -1;
    }
    if (gOptionsVramKind[0] == 2) {
        return -1;
    }
    q = &gSoundBankQueue;
    if (gSoundBankQueue.count >= 8) {
        return -1;
    }
    next = q->tail + 1;
    if (next >= 8) {
        next = 0;
    }
    q->result[q->tail] = 0;
    q->slot[q->tail] = slot;
    memcpy(q->name[q->tail], name, 0x10);
    q->name[q->tail][15] = 0;
    q->tail = next;
    q->count++;
    if (q->state == 0) {
        q->state = 1;
    }
    return 0;
}

/* Takes the next request off the bank queue (eight places, used round and round). Out: its place, or -1 when the
   queue is empty (the queue is then marked idle). The queue's service functions call it each time a load ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 pop_sound_bank_queue_slot(SoundBankQueue *q) {
    s32 h = -1;

    if (q->count == 0) {
        q->state = 0;
    } else {
        h = q->head++;
        if (q->head >= 8) {
            q->head = 0;
        }
        q->count--;
    }
    return h;
}

// src: PAL-SERVER 0x001A5440 GUESS (confidence: medium)
/* Empties the driver's numbered place `slot` (its "port") before a new bank goes in: it only calls SdrPortClr. Runs
   just before a bank loads into that place. The name ("push a byte on a command ring") does not fit what it does; a
   better one waits for the lead.
   Code note: the parameter is written the old way, outside the brackets; the normal way builds different code.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void cmdring_push_byte(slot) u8 slot;
{
    SdrPortClr(slot);
}

/* Sends a loaded .snd file to the sound driver as bank `slot`, and keeps the bank's table of sounds for the game to
   play from. Runs as each bank finishes loading. Only places 0 to 13 exist; 14 and up answer -1. Out: the table's
   entry count plus one (its 16-byte header counts as one), or below 0 when the driver's queue is full.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 queue_sound_bank_transfers(u8 *snd, u32 slot) {
    s32 r;
    s32 i;
    u32 n;
    s8 *base;
    SndHead *h;
    s8 *src;
    SeInfo *dst;
    SeInfo *tbl;

    if (slot >= 14) {
        return -1;
    }
    /* The file's header says where its table of sounds is and how big (16-byte header, then 16 bytes a sound). */
    base = (s8 *)snd;
    h = (SndHead *)snd;
    src = (s8 *)(base + h->tblOff + 0x10);
    tbl = gBankSoundTable[slot];
    dst = tbl;
    memset(tbl, 0, sizeof(gBankSoundTable[0]));
    n = (u32)h->tblSize >> 4;
    i = 0;
    /* Copy each sound's settings (at most 128) into the game's table; SeInfo in engine_sound_types.h says what each
       field is. */
    while (i < 128 && (u32)i < (u32)(h->tblSize - 0x10) >> 4) {
        i++;
        dst->b0 = src[0];
        dst->b5 = src[9];
        dst->b4 = src[8];
        dst->h2 = *(s16 *)(src + 0xA);
        dst->b6 = src[0xC];
        dst->b7 = src[0xD];
        dst->b8 = src[6] & 0x7F;
        dst->b9 = (src[6] & 0x80) != 0;
        dst->bB = src[0xF];
        src += 0x10;
        dst++;
    }
    /* Ask the driver to copy the file's three parts across; if it cannot, mark the whole table unusable (all 0xFF). */
    r = SdrDmaLoadReq(slot, (u32)(base + h->off0), h->n0, (u32)(base + h->off1), h->n1, (u32)(base + h->off2), h->n2);
    if (r < 0) {
        memset(tbl, 0xFF, sizeof(gBankSoundTable[0]));
        return r;
    }
    /* Write the file out of the processor's fast copy (its cache) into main memory, so the copy sends the real bytes,
       then send the request. */
    FlushCache(0);
    SdrSendReq(1);
    return n;
}

/* Once a frame, works on the bank queue: reads the next queued bank's file and sends it to the sound driver, a step
   at a time, so loading a bank never stops the game. Runs every frame from service_sound_bank_queue. File 2's is
   SoundBank_ServiceQueueF2.
   Steps: 0 nothing queued; 1 take the next request and start reading its file; 2 wait for the read, then send it to
   the driver; 3 wait for the send; 4 wait for the driver to take it in; 5 mark the bank loaded, back to step 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void SoundBank_ServiceQueue(void) {
    SoundBankQueue *q = &gSoundBankQueue;
    char path[256];
    s32 slot;
    s32 fid;

    switch (q->state) {
    case 0:
        break;
    case 1:
        /* Step 1: take the next request; none left stops here. */
        q->cur = pop_sound_bank_queue_slot(q);
        if (q->cur < 0) {
            return;
        }
        /* The same bank is already in that place: nothing to load. */
        slot = q->slot[q->cur];
        if (slot < 15 && q->loaded[slot] != NULL && strcmp(q->name[q->cur], q->loaded[slot]) == 0) {
            return;
        }
        /* Empty the place, find "<name>.snd" on the disc and start reading it without waiting. */
        cmdring_push_byte(slot);
        sprintf(path, gSndFileNameFmt, q->name[q->cur]);
        fid = find_sound_archive_member(path);
        if (fid < 0) {
            return;
        }
        q->adxf = ADXF_OpenAfs(3, fid);
        if (q->adxf == NULL) {
            return;
        }
        ADXF_ReadNw(q->adxf, ADXF_GetFsizeSct(q->adxf), q->buffer);
        q->state++;
        q->slotState[slot] = 1;
        q->slotUsed[slot] = 1;
        return;
    case 2:
        /* Step 2: wait until the read ends (CRI's file state 3), then send the bank; on failure free the place and go
           back to step 1. */
        if (ADXF_GetStat(q->adxf) != 3) {
            return;
        }
        ADXF_Close(q->adxf);
        q->adxf = NULL;
        slot = q->slot[q->cur];
        q->result[q->cur] = queue_sound_bank_transfers(q->buffer, slot);
        if (q->result[q->cur] < 0) {
            q->state = 1;
            q->slotState[slot] = 0;
            return;
        }
        if (slot < 16) {
            q->loaded[slot] = q->name[q->cur];
        }
        q->state++;
        /* Runs on into step 3. */
    case 3:
        /* Step 3: wait while the send is still going. */
        if (SdrChkSendReq(1) > 0) {
            return;
        }
        q->state++;
        /* Runs on into step 4. */
    case 4:
        /* Step 4: wait while the driver is still taking the bank in (it answers question 0x8000000C with more than 0
           while busy). */
        if (SdrGetState(0x8000000C, 1) > 0) {
            return;
        }
        q->state++;
        /* Runs on into step 5. */
    case 5:
        /* Step 5: the bank is ready to play; look at the queue again next frame. */
        q->slotState[q->slot[q->cur]] = 2;
        q->state = 1;
        break;
    }
}

#ifdef VERSION_F2
/* Once a frame, works on the bank queue: reads the next queued bank's file and sends it to the sound driver. Runs
   every frame from func_001AC9C0. The same six steps as File 1's SoundBank_ServiceQueue, with two differences: the
   file ("../data/rom/sound/ps2/snd/<name>.snd") is looked up among the room part names in partition 11 (0xB), and
   each place keeps its own copy of its bank's name.
   Name: worked out from what it does (File 2's copy of SoundBank_ServiceQueue).
   Code note: it gives back no answer, but its one caller passes on "its answer", so it is written as giving one.
   Games: File 2 only.
   Versions: Japanese. */
s32 SoundBank_ServiceQueueF2(void) {
    SoundBankQueue *q = &gSoundBankQueue;
    char path[256];
    s32 slot;
    s32 fid;

    switch (q->state) {
    case 0:
        break;
    case 1:
        /* Step 1: take the next request; none left stops here. */
        q->cur = pop_sound_bank_queue_slot(q);
        if (q->cur < 0) {
            return;
        }
        /* The same bank is already in that place: nothing to load. */
        slot = q->slot[q->cur];
        if (slot < 15 && q->loaded[slot] != NULL && strcmp(q->name[q->cur], q->loaded[slot]) == 0) {
            memcpy(q->loaded[slot], q->name[q->cur], sizeof(q->loaded[0]));
            return;
        }
        /* Empty the place, build the file's path (D_0023DB30 is the pattern), find it and start reading it. */
        cmdring_push_byte(slot);
        sprintf(path, D_0023DB30, q->name[q->cur]);
        fid = lookup_room_part_name(path);
        if (fid < 0) {
            return;
        }
        q->adxf = ADXF_OpenAfs(0xB, fid);
        if (q->adxf == NULL) {
            return;
        }
        ADXF_ReadNw(q->adxf, ADXF_GetFsizeSct(q->adxf), q->buffer);
        q->state++;
        q->slotState[slot] = 1;
        q->slotUsed[slot] = 1;
        return;
    case 2:
        /* Step 2: wait until the read ends (CRI's file state 3), then send the bank; on failure free the place and go
           back to step 1. */
        if (ADXF_GetStat(q->adxf) != 3) {
            return;
        }
        ADXF_Close(q->adxf);
        q->adxf = NULL;
        slot = q->slot[q->cur];
        q->result[q->cur] = queue_sound_bank_transfers(q->buffer, slot);
        if (q->result[q->cur] < 0) {
            q->state = 1;
            q->slotState[slot] = 0;
            return;
        }
        if (slot < 16) {
            memcpy(q->loaded[slot], q->name[q->cur], sizeof(q->loaded[0]));
        }
        q->state++;
        /* Runs on into step 3. */
    case 3:
        /* Step 3: wait while the send is still going. */
        if (SdrChkSendReq(1) > 0) {
            return;
        }
        q->state++;
        /* Runs on into step 4. */
    case 4:
        /* Step 4: wait while the driver is still taking the bank in (more than 0 to question 0x8000000C). */
        if (SdrGetState(0x8000000C, 1) > 0) {
            return;
        }
        q->state++;
        /* Runs on into step 5: the bank is ready to play. */
    case 5:
        q->slotState[q->slot[q->cur]] = 2;
        q->state = 1;
        break;
    }
}
#endif

/* While a movie plays, takes CRI's sound library lock (ADXM_Lock: while held, CRI's code that streams the movie and
   its sound waits), so a disc read or a sound bank load is not broken into. Calls inside calls are counted; only the
   first takes the lock. Does nothing when no movie plays. Runs around disc reads, memory card work and bank loads.
   The memory card code (taken from the Street Fighter III decomp) calls it by the name ADXM_Lock.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void adxm_lock_counted(void) {
    if (gDiscLockOn != 0) {
        if (gAdxmLockCount == 0) {
            ADXM_Lock();
            gAdxmLockCount++;
        } else {
            gAdxmLockCount++;
        }
    }
}

/* Undoes adxm_lock_counted: counts one call down and lets go of CRI's sound library lock on the last one (the count
   never goes below 0). Does nothing when no movie plays. The memory card code (taken from the Street Fighter III
   decomp) calls it by the name ADXM_Unlock.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void adxm_unlock_counted(void) {
    if (gDiscLockOn != 0) {
        if (gAdxmLockCount == 1) {
            ADXM_Unlock();
            gAdxmLockCount--;
            return;
        }
        gAdxmLockCount--;
        if (gAdxmLockCount < 0) {
            gAdxmLockCount = 0;
        }
    }
}

/* Sends a loaded bank to the sound driver as place `slot` and waits until the driver has it; the game stops for that
   time. Runs when a bank must be ready at once (read_snd_file_and_install_bank). Out: as queue_sound_bank_transfers.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A4CD0 GUESS (confidence: medium)
s32 install_sound_bank_and_wait(u8 *snd, u32 slot) {
    s32 r;

    /* Ask the driver its load state once (question 0x8000000C), then send the bank. */
    SdrGetState(0x8000000C, 1);
    if ((r = queue_sound_bank_transfers(snd, slot)) < 0) {
        return r;
    }
    /* Holding the movie lock, wait one TV picture (a 60th of a second) at a time until the send ends and the driver
       has taken the bank in. */
    adxm_lock_counted();
    while (SdrChkSendReq(1) > 0) {
        sceGsSyncV(0);
    }
    while (SdrGetState(0x8000000C, 1) > 0) {
        sceGsSyncV(0);
    }
    adxm_unlock_counted();
    return r;
}

#ifdef VERSION_F2

/* Reads a bank's .snd file into the work memory and installs it in the given place now, waiting for both. Runs when
   a room, scenario, character's voice or weapon needs its bank at once.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void read_snd_file_and_install_bank(const char *name, u32 slot) {
    char path[128];
    u8 *buf;

    /* The path is the sound folder (D_002479E0), the name, then the file ending (D_002479F8). */
    strcpy(path, D_002479E0);
    strcat(path, name);
    strcat(path, D_002479F8);
    buf = gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(path, buf, 1, 0) > 0) {
        install_sound_bank_and_wait(buf, slot);
    }
}
#else
/* Reads a bank's .snd file into the work memory and installs it in the given place now, waiting for both. Runs when
   a room, scenario, character's voice or weapon needs its bank at once.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void read_snd_file_and_install_bank(const char *name, u32 slot) {
    char path[128];
    s32 fid;
    u8 *buf;
    ADXF adxf;

    strcpy(path, name);
    strcat(path, gSndExtension);
    fid = find_sound_archive_member(path);
    if (fid < 0) {
        return;
    }
    buf = gOptionsWorkMemory[0];
    adxf = ADXF_OpenAfs(3, fid);
    if (adxf == NULL) {
        return;
    }
    /* Start the read, then wait here until it ends (CRI's file state 3). */
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    install_sound_bank_and_wait(buf, slot);
}
#endif

/* Installs the bank "common" (the menu sounds) in place 0. Runs at power-on (init_boot_task) and when the menus
   start again (reset_front_end_graphics).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_common_sound_bank(void) {
    read_snd_file_and_install_bank(gCommonBankName, 0);
}

/* Sets the echo (reverb) of one of the sound chip's cores: its kind, depth (how loud the echo is), delay and feedback
   (how long it rings on), in the driver's own units (SdrSetRev). Runs when a menu screen, the lobby or a room sets
   its echo.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00216030
s32 flSndSetRev(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback) {
    return SdrSetRev(core, mode, depth, delay, feedback);
}

/* Loads a menu screen's own sounds into place 12 and sets the echo (reverb kind 4 on core 1) for it. screen: 0 the
   start screens ("start", echo depth 0x2000), 1 the download screen ("download"), 2 the results ("result"), 3 the
   shop ("shop"); the last three get the deeper echo 0x2500 (driver units). Runs as each of those screens opens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_front_end_sound_bank(s32 screen) {
    char name[128];
    s32 depth;

    switch (screen) {
    case 0:
        sprintf(name, gStartBankName);
        depth = 0x2000;
        break;
    case 1:
        sprintf(name, gDownloadBankName);
        depth = 0x2500;
        break;
    case 2:
        sprintf(name, gResultBankName);
        depth = 0x2500;
        break;
    case 3:
        sprintf(name, gShopBankName);
        depth = 0x2500;
        break;
    }
    read_snd_file_and_install_bank(name, 0xC);
    flSndSetRev(1, 4, depth, 0, 0);
}

/* Loads the start screens' sounds (bank "start"). Runs when the title screen, character select or the HDD install
   screen opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_start_sound_bank(void) {
    load_front_end_sound_bank(0);
}

/* Plays sound `id` of sound effect bank `bank`, then each sound chained after it in the bank's table. Every sound
   the game plays comes through here. In: vol, 0 to 128 as a share of the table's volume (-1: the table's as it is);
   pan, used only for sounds whose table gives none (0xFF); flag, passed on to the driver. Each sound's pitch and
   volume get the table's random spread, so a sound repeated does not sound the same. Out: -1 when the bank was
   queued and is still loading, else 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 play_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag) {
    s32 pitch;
    SeInfo *e = &gBankSoundTable[bank][id];
    s32 sign;
    u32 key;
    s32 v;
    u8 *st;

    /* A bank queued for loading plays only once it has loaded (state 2); else answer -1. The code goes on at
       "start" below. */
    st = (u8 *)&gSoundBankQueue;
    if (gSoundBankSlotUsed[bank] == 0) {
        goto start;
    }
    if (((u8 *)(bank + (s32)st))[SOUND_BANK_SLOT_STATE_OFFSET] == 2) {
        goto start;
    }
    return -1;
loop:
    /* One sound of the chain (a bank has 128, 0 to 127). */
    if ((u32)id < 0x80) {
        if (e->b0 == 0) {
            /* A sound to play: the table's pan, unless it has none. */
            if (e->b5 != 0xFF || pan == -1) {
                pan = e->b5;
            }
            /* Pitch: the table's, from the middle (0x2000), moved up or down at random by up to its spread (in steps
               of 32), and kept within the driver's range 0 to 0x3FFF. */
            if (e->b7 != 0) {
                sign = (random_number(1) & 1) ? 1 : -1;
                pitch = ((u16)e->h2 + 0x2000 + (random_number(1) % e->b7) * sign * 32) & 0x3FFF;
            } else {
                pitch = ((u16)e->h2 + 0x2000) & 0x3FFF;
            }
            /* Volume: the table's, moved at random by up to its spread, kept within 0 to 127. */
            sign = (random_number(1) & 1) ? 1 : -1;
            if (e->b6 != 0) {
                v = e->b4 + (random_number(1) % e->b6) * sign;
            } else {
                v = e->b4;
            }
            if (v < 0) {
                v = 0;
            } else if (v > 0x7F) {
                v = 0x7F;
            }
            /* The caller's volume is a share of that, out of 128. */
            if (vol == (u32)-1) {
                vol = v;
            } else {
                vol = (f32)v * ((f32)vol / 128.0f);
            }
            /* Ask the driver to play it (bank, place in the table and the driver's sound number packed in one
               number); stop at the first refusal. */
            if (SdrSeReq((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F)), vol, pan, pitch,
                              flag) < 0) {
                goto out;
            }
        } else if (e->b0 == 1) {
            /* An entry that stops the sound instead. */
            if (SdrSeCancel((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F))) < 0) {
                goto out;
            }
        } else {
            return 0;
        }
        /* Go on to the next sound of the chain, if any (0xFF, or the sound itself, ends it). */
        if (e->bB == 0xFF || e->bB == id) {
            goto out;
        }
        id = e->bB;
        e = &gBankSoundTable[bank][id];
        goto loop;
    }
out:
    return 0;
start:
    /* The bank's number goes into the third byte of the driver's sound number. Code note: written in two steps, as
       the original was built. */
    key = bank & 0x7F;
    key <<= 16;
    goto loop;
}

/* Changes sound `id` of bank `bank` (and those chained after it) while it plays: used for sounds that move, such as
   a room sound as the camera turns. As play_bank_sound, with two differences: vol is always a share of the table's
   volume (out of 128; there is no "-1: as it is"), and the chain ends only at 0xFF. Out: -1 while the bank is still
   loading, else 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 change_bank_sound(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2) {
    s32 pitch;
    SeInfo *e = &gBankSoundTable[bank][id];
    s32 sign;
    u32 key;
    s32 v;
    u8 *st;

    /* A bank queued for loading changes only once it has loaded (state 2); else answer -1. */
    st = (u8 *)&gSoundBankQueue;
    if (gSoundBankSlotUsed[bank] == 0) {
        goto start;
    }
    if (((u8 *)(bank + (s32)st))[SOUND_BANK_SLOT_STATE_OFFSET] == 2) {
        goto start;
    }
    return -1;
loop:
    /* One sound of the chain: pan, pitch and volume worked out as in play_bank_sound. */
    if ((u32)id < 0x80) {
        if (e->b0 == 0) {
            if (e->b5 != 0xFF || pan == -1) {
                pan = e->b5;
            }
            if (e->b7 != 0) {
                sign = (random_number(1) & 1) ? 1 : -1;
                pitch = ((u16)e->h2 + 0x2000 + (random_number(1) % e->b7) * sign * 32) & 0x3FFF;
            } else {
                pitch = ((u16)e->h2 + 0x2000) & 0x3FFF;
            }
            sign = (random_number(1) & 1) ? 1 : -1;
            if (e->b6 != 0) {
                v = e->b4 + (random_number(1) % e->b6) * sign;
            } else {
                v = e->b4;
            }
            if (v < 0) {
                v = 0;
            } else if (v > 0x7F) {
                v = 0x7F;
            }
            /* Always a share of the table's volume, out of 128. */
            vol = (f32)v * ((f32)vol / 128.0f);
            /* Ask the driver to change the playing sound. */
            if (SdrSeChg((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F)), vol, pan, pitch) <
                0) {
                goto out;
            }
        } else if (e->b0 == 1) {
            /* An entry that stops the sound instead. */
            if (SdrSeCancel((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F))) < 0) {
                goto out;
            }
        } else {
            return 0;
        }
        /* The next sound of the chain; 0xFF ends it. */
        id = e->bB;
        if (id == 0xFF) {
            goto out;
        }
        e = &gBankSoundTable[bank][id];
        goto loop;
    }
out:
    return 0;
start:
    /* The bank's number goes into the third byte of the driver's sound number. Code note: written in two steps, as
       the original was built. */
    key = bank & 0x7F;
    key <<= 16;
    goto loop;
}

/* Plays a sound effect with the volume and pan (left-right place) its table gives. Runs for sounds with no place in
   the room: menu sounds and the bank helpers below.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 request_sound_default_params(s32 bank, s32 id, s32 unused) {
    return play_bank_sound(bank, id, unused, -1, -1, -1, 0);
}

/* Plays a sound effect at place pos, as loud and as far left or right as the listener hears it from there. k picks
   the fall-off table (how fast the sound fades with distance). once 0: start the sound, passing flag on; once not 0:
   change a sound already playing (change_bank_sound) to the new loudness and pan instead. Nothing plays when the
   place is too far to be heard. Runs for every sound with a place in the room (enemies, effects, room sounds).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag) {
    s32 pan;
    s32 vol;

    /* This step does nothing (k stays the same); it is in the original. */
    if (k == 1) {
        k = 1;
    }
    /* Loudness and pan from the distance and side; 0 when out of hearing. */
    if (compute_placed_sound_volume_pan(pos, gSoundFalloffTables[k], &vol, &pan)) {
        if (once == 0) {
            play_bank_sound(bank, id, unused, vol, pan, -1, flag);
        } else {
            /* The last value (0x2000, the middle pitch) is not used by change_bank_sound. */
            change_bank_sound(bank, id, unused, vol, pan, 0x2000);
        }
    }
}

/* Plays sound id of bank 12 (on a menu screen, that screen's sounds) at a character's place. Runs on the online menu
   screens (play_actor_sound_unless_dialog).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void request_bank12_actor_sound(DrawObjFull *o, s32 id) {
    attenuate_spatial_sound_and_request(12, id, o->kind, o->pos, 1, 0, 0);
}

/* Plays at character o's place one of the two bank 12 sounds of that character, picked at random: sounds 10 and 11
   for Kevin, Mark, George and David, 12 and 13 for Jim and Yoko, 14 and 15 for Alyssa and Cindy. Runs on an online
   menu screen at a set frame of a character's animation (play_random_sound_at_frame).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void request_bank12_random_actor_sound(DrawObjFull *o) {
    SeBankPos3 pos;
    u16 r = random_number(1) & 1;
    u16 id;

    switch (o->character) {
    case CHARACTER_KEVIN:
    case CHARACTER_MARK:
    case CHARACTER_GEORGE:
    case CHARACTER_DAVID:
        id = r + 10;
        break;
    case CHARACTER_JIM:
    case CHARACTER_YOKO:
        id = r + 12;
        break;
    case CHARACTER_ALYSSA:
    case CHARACTER_CINDY:
        id = r + 14;
        break;
    }
    pos = *(SeBankPos3 *)o->pos;
    attenuate_spatial_sound_and_request(12, id, o->kind, &pos.x, 1, 0, 0);
}

/* Lets you hear another player who is in a different room from yours but no more than 2000 game units away. se 0
   plays bank 1's sound 4; any other se plays the sound of the kind of weapon they hold instead (bank 1's sounds 5 to
   7, from the weapon's sound kind 1 to 3); nothing plays when they hold nothing or a weapon with no such sound. Runs
   when an online update about that player arrives (Player_PlayOffRoomSound).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void play_other_room_character_sound(DrawObjFull *o, s32 se) {
    s32 pan;
    s32 vol;
    s32 i;
    s8 k;

    /* se not 0: swap in the held weapon's sound kind (func_00584790 gives the weapon's sound set, D_002170A0 its
       kind); stop when nothing is held or the kind is 4 or more. */
    if (se != 0) {
        if (o->handItem == 0xFF) {
            return;
        }
        k = func_00584790((u8)(s32)o->handItem);
        if (k == -1) {
            return;
        }
        se = D_002170A0[k];
        if (se >= 4) {
            return;
        }
    }
    /* Only for a player in another room from ours, at most 2000 game units away (func_634380 gives the distance),
       as loud and as far left or right as we would hear it. */
    i = gGamePlayerNo[0];
    if (o->room != gPlayers[i].room) {
        if (!(2000.0f < func_634380(&gPlayers[i], o->pos))) {
            if (compute_placed_sound_volume_pan(o->pos, gSoundFalloffTables[6], &vol, &pan)) {
                play_bank_sound(1, se + 4, 0, vol, pan, -1, 0);
            }
        }
    }
}

/* Starts a sound placed in the room: takes the first free one of the four room sound records for sound id at pos.
   The id first goes through the scenario's own sound numbers (remap_sound_event_by_scenario). a: 0 a sound effect on
   bank 2, else music; music also gets placing kind 3 (unk3, else 0). b picks how fast it fades with distance.
   service_room_sound_spatial then plays it and keeps its loudness right each frame. Nothing happens when all four are
   taken. Runs in the Below Freezing Point scenario for its room sounds.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos) {
    SeSlot *s;
    s32 i;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        if (s->used == 0) {
            /* unk1 is the kind (0 a sound effect, else music), unk38 the fall-off choice, unk24 the object it
               follows (0: none). */
            s->used = 1;
            s->unk1 = a;
            if ((s8)a) {
                s->unk3 = 3;
            } else {
                s->unk3 = 0;
            }
            s->sound = remap_sound_event_by_scenario(id);
            s->fn = service_room_sound_spatial;
            s->pos = *(SeBankPos3 *)pos;
            s->unk38 = b;
            s->unk24 = 0;
            break;
        }
    }
}

/* Runs one room sound that follows an object: starts the record's bank 2 sound at the object's place (the object is
   in unk24; copy_sound_source_position gives its place), then every fifth frame (6 times a second) changes its
   loudness and pan to the object's new place. With no object found it plays once, unplaced, and stops following.
   It is room sound kind 2: thingdef.c's table D_002170D0 gives it to a room's sound record, which runs it each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void service_room_sound_following_actor(SeSlot *s) {
    s32 vol;
    s32 pan;
    f32 pos[3];
    s32 k = D_00239F91; /* the fall-off table for this kind of room sound (entry 1 of the table D_00239F90) */
    s32 found = copy_sound_source_position(s->unk24, pos);

    switch (s->state) {
    case 0:
        /* State 0: start the sound; then runs on into state 1. */
        s->state++;
        if (found) {
            attenuate_spatial_sound_and_request(2, s->sound, 0, pos, 1, 0, 0);
        } else {
            attenuate_spatial_sound_and_request(2, s->sound, 0, NULL, 1, 0, 0);
            s->state = 2;
        }
        s->timer = 4;
    case 1:
        /* State 1: every fifth frame, follow the object. State 2: nothing more. */
        if (--s->timer < 0) {
            s->timer = 4;
            if (compute_placed_sound_volume_pan(pos, gSoundFalloffTables[k], &vol, &pan)) {
                change_bank_sound(2, s->sound, 0, vol, pan, 0x2000);
            }
        }
        break;
    case 2:
        break;
    }
}

/* Plays sound id of player `bank`'s weapon sounds (bank 8 + player) at pos. Runs when a hit's effect shows
   (Effect_SpawnTableHitWithSound).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank8_sound_at_pos(s32 bank, f32 *pos, s32 id) {
    attenuate_spatial_sound_and_request(bank + 8, id, bank, pos, 1, 0, 0);
}

/* Plays sound id of bank 13 (the NPCs' sounds) at an NPC's place; for anyone else nothing plays. The value passed as
   the third number is 9 minus the NPC's kind (that number is not used by the sound code). Runs when an NPC repeats a
   sound (repeat_npc_sound).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void request_class1_actor_sound(Actor *o, s32 id, s32 flag) {
    if (o->type == ACTOR_TYPE_NPC) {
        attenuate_spatial_sound_and_request(13, id, 9 - o->kind, o->pos, 1, 0, flag);
    }
}

/* Plays sound id of bank 2 at pos, or unplaced when pos is none, without the scenario's own sound numbers. Runs when
   a character pushes a box or pushes against someone.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank2_sound_unremapped(f32 *pos, s32 id, s32 flag) {
    if (pos == NULL) {
        request_sound_default_params(2, id, 0);
    } else {
        attenuate_spatial_sound_and_request(2, id, 0, pos, 1, 0, flag);
    }
}

/* Plays a bank 1 sound at a position (with fall-off table 2), or with its table's settings when no position is
   given. Runs when a scenario plays a sound at a place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank1_sound_at_pos(f32 *pos, s32 id) {
    if (pos == NULL) {
        request_sound_default_params(1, id, 0);
    } else {
        attenuate_spatial_sound_and_request(1, id, 0, pos, 2, 0, 0);
    }
}

/* Answers 1 when the kind of floor under the actor is anything but kind 1, else 0. func_5445D0 (main's code calls it
   RoomSound_FindAtPoint) gives the floor kinds at a point, the first in its low 8 bits. Runs when an enemy picks one
   of two sounds at a frame of its animation (Enemy_PlayEitherSoundAtFrame).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_actor_sound_selector_not_one(Actor *o) {
    return (u8)func_5445D0(o->pos) != 1;
}

/* Plays sound se of bank 12 (the room's enemies' sounds) at o's place, when either of two numbers in o is set: its
   first unk554 byte (passed on as the sound's third number) or its unk31[2] byte (passed on to the driver). Runs
   when an enemy is hit, falls or bursts (68 callers, Zombie_HoldSetOffset and Dog_TakeHit among them).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused) {
    if (o->unk554[0] != 0 || o->unk31[2] != 0) {
        attenuate_spatial_sound_and_request(12, se, o->unk554[0], o->pos, 1, 0, o->unk31[2]);
    }
}

/* Plays sound id of the given bank with the settings its table gives. Runs for menu sounds (cursor and confirm sounds
   through camq0.c) and item screen sounds.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void play_bank_sound_default(s32 id, s32 bank) {
    request_sound_default_params(bank, id, 0);
}

/* Plays the menu's "chosen" sound (sound 0 of bank 0, the menu sounds). Runs when a menu choice is accepted.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_zero(void) {
    request_sound_default_params(0, 0, 0);
}

/* Plays the menu's "back" sound (sound 1 of bank 0). Runs when the player cancels or closes a menu.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_one(void) {
    request_sound_default_params(0, 1, 0);
}

/* Plays the menu's "cursor moved" sound (sound 2 of bank 0). Runs when the menu cursor moves.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_two(void) {
    request_sound_default_params(0, 2, 0);
}

/* Plays the menu's "not allowed" sound (sound 3 of bank 0). Runs when a choice is refused, such as picking an empty
   item cell.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_three(void) {
    request_sound_default_params(0, 3, 0);
}

/* Plays sound 4 of bank 0, the item menu's sound for its swap and store choices.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_four(void) {
    request_sound_default_params(0, 4, 0);
}

/* Plays sound id of bank 12 (on a menu screen, that screen's own sounds) with its table's settings. Runs on File
   1's character select and COLLECTION screens and other menus.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_twelve_sound_by_event(s32 id) {
    request_sound_default_params(12, id, 0);
}

/* Plays sound id of bank 12 with its table's settings: a second copy of request_bank_twelve_sound_by_event, built
   from the same code (the original program has both). Runs on the online screens (account, mail and chat).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank12_sound_by_event(s32 id) {
    request_sound_default_params(12, id, 0);
}

#ifdef VERSION_F2

/* Swaps a bank 2 sound number for the one the current scenario uses: each scenario has its own table (D_73D0D0 and
   the others), giving for each sound number the sound that scenario's bank holds. File 2's twelve scenarios: Wild
   Things, End of the Road, Underbelly, Desperate Times, Showdown 1 to 3 (one table), Flashback, Elimination 1 to 3
   (one table) and Training Ground. Any other scenario answers 0. Runs before a room sound or scenario sound plays.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 remap_sound_event_by_scenario(s32 sound) {
    switch (gOptionsScenario[0]) {
    case SCENARIO_WILD_THINGS:
        sound = D_73D0D0[sound];
        break;
    case SCENARIO_END_OF_THE_ROAD:
        sound = D_73D290[sound];
        break;
    case SCENARIO_UNDERBELLY:
        sound = D_73D450[sound];
        break;
    case SCENARIO_DESPERATE_TIMES:
        sound = D_73D610[sound];
        break;
    case SCENARIO_SHOWDOWN_1:
    case SCENARIO_SHOWDOWN_2:
    case SCENARIO_SHOWDOWN_3:
        sound = D_73D990[sound];
        break;
    case SCENARIO_FLASHBACK:
        sound = D_73D7D0[sound];
        break;
    case SCENARIO_ELIMINATION_3:
    case SCENARIO_ELIMINATION_1:
    case SCENARIO_ELIMINATION_2:
        sound = D_73DB50[sound];
        break;
    case SCENARIO_TRAINING_GROUND:
        sound = D_73DD10[sound];
        break;
    default:
        sound = 0;
        break;
    }
    return sound;
}
#else
/* Swaps a bank 2 sound number for the one the current scenario uses: each scenario has its own table (D_006FC730 and
   the others), giving for each sound number the sound that scenario's bank holds. File 1's five scenarios: Outbreak,
   Hellfire, The Hive, Below Freezing Point and Decisions, Decisions. Any other scenario keeps the number as it is.
   Runs before a room sound or scenario sound plays.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 remap_sound_event_by_scenario(s32 sound) {
    switch (gOptionsScenario[0]) {
    case SCENARIO_OUTBREAK:
        sound = D_006FC730[sound];
        break;
    case SCENARIO_HELLFIRE:
        sound = D_006FC8D0[sound];
        break;
    case SCENARIO_THE_HIVE:
        sound = D_006FCA70[sound];
        break;
    case SCENARIO_BELOW_FREEZING_POINT:
        sound = D_006FCC10[sound];
        break;
    case SCENARIO_DECISIONS_DECISIONS:
        sound = D_006FCDB0[sound];
        break;
    }
    return sound;
}
#endif

/* Plays scenario sound id: bank 2's sound for it in this scenario (remap_sound_event_by_scenario; 0xFF: none, so
   nothing plays), at pos if given, else unplaced. Keeps the sound it played in gLastRemappedSound. Runs for doors,
   lifts, code locks and other room objects.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank2_sound_remapped(f32 *pos, s32 id) {
    id = remap_sound_event_by_scenario(id);

    if (id != 0xFF) {
        if (pos == NULL) {
            request_sound_default_params(2, id, 0);
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            gLastRemappedSound = id;
#endif
        } else {
            attenuate_spatial_sound_and_request(2, id, 0, pos, 1, 0, 0);
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
            gLastRemappedSound = id;
#endif
        }
#if !defined(VERSION_F1_US) && !defined(VERSION_F1_PAL) && !defined(VERSION_F2_US) && !defined(VERSION_F2_PAL)
        gLastRemappedSound = id;
#endif
    }
}

/* Plays one of two sounds at random at a character: for a player, sound 1 or 2 of their own bank (4 + player); for
   an NPC, sound 0 or 1 of the NPC bank 13 (request_class1_actor_sound_bank13). Anyone else makes no sound. Runs when
   a character is hurt, knocked down, shoved or grabbed (the cry you hear).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_random_actor_sound_variant(DrawObjFull *o) {
    s32 n = (random_number(1) & 0xFFFF & 1) + 1;

    if (o->type == ACTOR_TYPE_PLAYER) {
        attenuate_spatial_sound_and_request(o->kind + 4, n, o->kind, o->pos, 1, 0, 0);
    } else if (o->type == ACTOR_TYPE_NPC) {
        request_class1_actor_sound_bank13(o, n - 1);
    }
}

/* Plays a player's own sound se (from their bank, 4 + player) at their place; for anyone else nothing plays ("class
   0" in the name is the player type). Runs for player actions such as firing or collapsing.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_class0_actor_sound(DrawObjFull *o, s32 se) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        attenuate_spatial_sound_and_request(o->kind + 4, se, o->kind, o->pos, 1, 0, 0);
    }
}

/* Answers where a character's own footstep sounds start in bank 3: the step's sound number is added to it. NPCs go
   by their model (table D_006FCF50), players by character and costume (table D_006FD080, three costumes each). Runs
   for each footstep (play_footstep_sound).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s8 get_footstep_sound_offset(DrawObjFull *o) {
    if (o->npcModel != 0) {
        s32 i = (o->npcModel & 0xFFFF) - 1;

        return D_006FCF50[i][1];
    }
    return *(&D_006FD080[0][o->costume] + o->character * 3);
}

/* Plays a character's footstep from bank 3 at its feet. kind picks the sound: 0 one of sounds 0 and 1 at random, 1
   one of 2 and 3, 2 sound 4, 3 sound 5, 4 one of 6 and 7. A player's own sounds start further on (by character and
   costume, get_footstep_sound_offset). The floor under the feet (func_5445D0) can give two floor kinds, one in each
   half of its answer; the sound plays once with the first passed to the driver, and once more with the second when
   there is one. Runs at the frame of an animation where a foot lands.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void play_footstep_sound(DrawObjFull *o, s8 kind) {
    u16 id;
    u16 se;
    u16 floor;
    u16 at;
    Mat44 m;
    Vec3 pos;

    switch (kind) {
    case 0:
    case 1:
        id = kind * 2 + (random_number(1) & 1);
        break;
    case 2:
        id = 4;
        break;
    case 3:
        id = 5;
        break;
    case 4:
        id = (random_number(1) & 1) + 6;
        break;
    }
    /* A player in one special animation (motion 0x2B during action 0x6D) is heard at the camera, not at the feet. */
    at = 0;
    if (o->type == ACTOR_TYPE_PLAYER) {
        se = id + get_footstep_sound_offset(o);
        if (o->motionKind == 0x2B && o->act[1] == 0x6D) {
            at = 1;
        }
    } else {
        se = id;
    }
    floor = func_5445D0(o->pos);
    /* The camera's place is the last row of the inverted view (the camera's own position). */
    if (at) {
        flmatInvert(&m, &gViewMatrix);
        pos.x = m.m[3][0];
        pos.y = m.m[3][1];
        pos.z = m.m[3][2];
    } else {
        pos = *(Vec3 *)o->pos;
    }
    attenuate_spatial_sound_and_request(3, se, o->kind, &pos.x, 1, 0, floor & 0xFF);
    if ((u16)(floor >> 8)) {
        attenuate_spatial_sound_and_request(3, se, o->kind, &pos.x, 1, 0, (u16)(floor >> 8));
    }
}

/* Puts the room's enemy sound pieces together into one bank in work (combine_sound_payloads) and sends it to the
   driver as place `slot`, waiting until the driver has it (as install_sound_bank_and_wait). Runs while a room loads
   (load_enemy_type_sounds, place 12). Out: below 0 when the bank could not be sent, else 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A56F0 GUESS (confidence: medium)
s32 install_merged_sound_bank_and_wait(u8 *data, u8 *work, u32 slot) {
    s32 r;

    SdrGetState(0x8000000C, 1);
    if ((r = combine_sound_payloads(data, work, slot)) < 0) {
        return r;
    }
    adxm_lock_counted();
    while (SdrChkSendReq(1) > 0) {
        sceGsSyncV(0);
    }
    while (SdrGetState(0x8000000C, 1) > 0) {
        sceGsSyncV(0);
    }
    adxm_unlock_counted();
    return r;
}

/* Builds the room's enemy sound bank and sends it to the driver as place `slot`. The staged file in the work memory
   (stage_enemy_sound_bank_data) gives the sound table (enemy.tsb) and the shared part (enemy.tq); the pieces added
   with flSndJointSet give each enemy kind's sound headers and waves. Runs from install_merged_sound_bank_and_wait.
   Out: -1 for a place above 15, below 0 when the driver's queue is full, else 0. (data is not used.)
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 combine_sound_payloads(u8 *data, u8 *work, u32 slot) {
    u8 *snd;
    s8 *src;
    SeInfo *dst;
    SeInfo *d0;
    s32 i;
    s32 n;
    s32 r;

    if (slot >= 0x10) {
        return -1;
    }
    /* The staged file's header: at byte 0x18 where the shared part is, 0x1C its size, 0x20 where the sound table
       is, 0x24 its size (as SndHead's off2, n2, tblOff, tblSize). Copy the table (16-byte header, then 16 bytes a
       sound, at most 128) into the game's table, as queue_sound_bank_transfers does. */
    snd = gOptionsWorkMemory[0];
    d0 = gBankSoundTable[slot];
    dst = d0;
    src = (s8 *)(snd + *(s32 *)(snd + 0x20) + 0x10);
    memset(dst, 0, sizeof(gBankSoundTable[0]));
    for (i = 0; i < 128 && (u32)i < (*(u32 *)(snd + 0x24) - 0x10) >> 4; i++) {
        dst->b0 = src[0];
        dst->b5 = src[9];
        dst->b8 = src[6] & 0x7F;
        dst->b9 = (src[6] & 0x80) != 0;
        dst->b4 = src[8];
        dst->b6 = src[0xC];
        dst->b7 = src[0xD];
        dst->bB = src[0xF];
        src += 0x10;
        dst++;
    }
    /* Clear 256 KB (0x40000 bytes) of work and merge every piece's header into it; n is the merged header's size. */
    memset(work, 0, 0x40000);
    n = merge_sound_bank_metadata(hdpack.count, hdpack.seqs, work);
    /* The sound chip's room for this bank is 786,400 bytes (0xBFFE0, about 768 KB): when the three parts are bigger,
       print "SND DATA OVER!" with the three sizes (a debug message; the bank is still sent). */
    if (*(s32 *)(snd + 0x1C) + (n + hdpack.waveSize) > 0xBFFE0) {
        cScriptBase_sm_printf(gSndDataOverMsg, n, hdpack.waveSize, *(s32 *)(snd + 0x1C));
    }
    /* Send the merged header, all the waves and the shared part; if the driver refuses, empty the table. */
    r = SdrDmaLoadReq(slot, (u32)work, n, (u32)hdpack.waveBase, hdpack.waveSize, (u32)(snd + *(s32 *)(snd + 0x18)),
                      *(s32 *)(snd + 0x1C));
    if (r < 0) {
        memset(d0, 0, sizeof(gBankSoundTable[0]));
        return r;
    }
    FlushCache(0);
    SdrSendReq(1);
    return 0;
}

/* Sets up the staged enemy sound file in the work memory from the two shared files just read (src holds both): first
   a 64-byte header, then enemy.tq (size bytes) at byte 64, then enemy.tsb (size2 bytes, the sound table) at the next
   64-byte boundary. The header says where each is: byte 0x18 enemy.tq's place, 0x1C its size, 0x20 enemy.tsb's
   place, 0x24 its size. combine_sound_payloads reads it later. Runs in step 0 of load_enemy_sounds_step.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void stage_enemy_sound_bank_data(u8 *src, s32 size, s32 size2) {
    u8 *snd = gOptionsWorkMemory[0];
    u8 *p;

    memset(snd, 0, 0x40);
    *(s32 *)(snd + 0x18) = 0x40;
    *(s32 *)(snd + 0x1C) = size;
    memcpy(snd + 0x40, src, size);
    p = (u8 *)((u32)(snd + 0x40) + size + 0x3F & ~0x3F);
    *(s32 *)(snd + 0x20) = p - snd;
    *(s32 *)(snd + 0x24) = size2;
    memcpy(p, src + size, size2);
}

/* Starts a merged sound bank (the room's enemy sounds) by recording where the sound headers and the waves go and
   clearing the counts. Runs in step 0 of load_enemy_sounds_step, as a room loads.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002162C0
void flSndJointInit(u8 *seqs, u8 *waves) {
    hdpack.seqBase = seqs;
    hdpack.waveBase = waves;
    hdpack.count = 0;
    hdpack.seqSize = 0;
    hdpack.waveSize = 0;
}

/* Loads the NPC sound bank s01_npc00 (the sounds of the people who are not players) into place 13, waiting for it.
   Runs when a scenario places its NPCs (Npc_PlaceFromScenario).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_s01_npc00_sound_bank_slot13(s32 unused) {
    read_snd_file_and_install_bank(gNpcBankName, 0xD);
}

/* Stops every sound on the sound driver. Runs when a room changes, a game phase ends, or a menu needs silence.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flSndAllStop(void) {
    SdrAllStop();
}

#pragma push
/* match: built at a higher optimisation setting (4) than the rest of the file (3), as the original was; the
   order the working values are written in keeps the original's layout. */
#pragma optimization_level 4
#ifdef VERSION_F2_PAL
#define WAVE_BANK (*in)
#define WAVE_COUNT (*cnt)
#else
#define WAVE_BANK SrcHd[i]
#define WAVE_COUNT vcnt[i]
#endif
/* Combines the headers of several sound banks (one per enemy kind in the room) into the single header of the merged
   bank. Each header is Sony's .hd layout: a version part, a main part saying where each list is, then four lists:
     - wave info (VAGI): where each recorded wave starts among the waves, and its rate;
     - samples (SMPL): how a wave plays (pitch, volume, the rise and fade of the sound);
     - sample sets (SSET): groups of samples played together;
     - programs (PROG): an "instrument", which sample sets play for which notes.
   Steps: 1 find each bank's lists; 2 copy bank 0's version and main parts, marking every list "none" for now; 3-6
   each list in turn: the entries of every bank one after the other, each renumbered to point past the earlier banks'
   entries (a wave's place moves past their waves, a sample's wave number past their waves, and so on), the list
   padded with 0xFF to a whole 16 bytes; 7 fill in where the lists are. Runs while a room loads
   (combine_sound_payloads). Out: the merged header's size in bytes, or -4 when two banks use one program number.
   Capcom's name for it is HdMerge (Monster Hunter's).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0021E310
s32 merge_sound_bank_metadata(u32 n, u8 **src, u8 *dst) {
    u16 vcnt[16];
    u16 scnt[16];
    u16 sscnt[16];
    u32 i;
    u32 j;
    u32 vagiPad;
    u32 k;
    u32 entry;
    u32 m;
    u32 pad;
    s32 *vagiTbl;
    u8 *fill;
    u8 *vagiOut;
#ifdef VERSION_F2_PAL
    HDINFO *in;
    u16 *cnt;
#endif
    u32 body;
    u16 vagiBase;
    s32 *smplTbl;
    s32 off;
    HDSMPL *smplIn;
    u8 *smplOut;
    u16 smplBase;
    s32 *ssetTbl;
    HDSSET *ssetIn;
    u8 *ssetOut;
    u16 *ids;
    u16 ssetBase;
    HDPROG *progIn;
    u8 *progOut;
    HDSPLIT *splitIn;
    s32 *srcOff;
    s32 *dstOff;

    /* Step 1: clear the counts (16 banks at most) and find where each bank's lists are (-1: none). */
    flMemset(vcnt, 0, 0x20);
    flMemset(scnt, 0, 0x20);
    flMemset(sscnt, 0, 0x20);
    flMemset(&DstHd, 0, 0x20);
    flMemset(SrcHd, 0, 0x200);
    for (i = 0; i < n; i++) {
        SrcHd[i].top = src[i];
        SrcHd[i].vers = (HDVERS *)SrcHd[i].top;
        SrcHd[i].head = (HDHEAD *)(SrcHd[i].top + 0x10);
        SrcHd[i].setb = (SrcHd[i].head->setb == -1) ? -1
                                                   : (s32)(SrcHd[i].top + SrcHd[i].head->setb);
        SrcHd[i].prog = (HDLIST *)((SrcHd[i].head->prog == -1) ? -1
                                                          : (s32)(SrcHd[i].top + SrcHd[i].head->prog));
        SrcHd[i].sset = (HDLIST *)((SrcHd[i].head->sset == -1) ? -1
                                                          : (s32)(SrcHd[i].top + SrcHd[i].head->sset));
        SrcHd[i].smpl = (HDLIST *)((SrcHd[i].head->smpl == -1) ? -1
                                                          : (s32)(SrcHd[i].top + SrcHd[i].head->smpl));
        SrcHd[i].vagi = (HDLIST *)((SrcHd[i].head->vagi == -1) ? -1
                                                          : (s32)(SrcHd[i].top + SrcHd[i].head->vagi));
    }

    /* Step 2: the merged header starts with bank 0's 16-byte version part and its main part; the main part's sizes
       and list places are -1 until step 7, and its last 24 bytes are filled with 0xFF. */
    DstHd.top = dst;
    DstHd.vers = (HDVERS *)DstHd.top;
    {
        HDVERS *d = DstHd.vers;
        HDVERS *s = SrcHd[0].vers;

        d->creator = s->creator;
        d->type = s->type;
        d->size = s->size;
        d->reserved = s->reserved;
        d->major = s->major;
        d->minor = s->minor;
    }
    DstHd.vers->size = 0x10;
    DstHd.head = (HDHEAD *)(DstHd.top + 0x10);
    {
        HDHEAD *d = DstHd.head;
        HDHEAD *s = SrcHd[0].head;

        d->creator = s->creator;
        d->type = s->type;
        d->size = s->size;
        d->header_size = s->header_size;
        d->body_size = s->body_size;
        d->prog = s->prog;
        d->sset = s->sset;
        d->smpl = s->smpl;
        d->vagi = s->vagi;
        d->setb = s->setb;
    }
    DstHd.head->header_size = -1;
    DstHd.head->body_size = -1;
    DstHd.head->prog = -1;
    DstHd.head->sset = -1;
    DstHd.head->smpl = -1;
    DstHd.head->vagi = -1;
    DstHd.head->setb = -1;
    fill = (u8 *)DstHd.head + 0x28;
    for (i = 0; i < 24; i++) {
        *fill++ = 0xFF;
    }

    /* Step 3, wave info: count every bank's waves, then copy each wave's 8-byte record, moving its place past the
       earlier banks' waves (body counts their bytes). */
    DstHd.vagi = (HDLIST *)fill;
    {
        HDLIST *d;
        HDLIST *s;

        s = SrcHd[0].vagi;
        d = DstHd.vagi;

        d->creator = s->creator;
        d->type = s->type;
        d->size = s->size;
        d->max = s->max;
    }
    DstHd.vagi->size = -1;
    DstHd.vagi->max = 0;
    for (i = 0; i < n; i++) {
        if ((s32)SrcHd[i].vagi != -1) {
            vcnt[i] = SrcHd[i].vagi->max + 1;
            DstHd.vagi->max += vcnt[i];
        }
    }
    DstHd.vagi->max--;
    vagiTbl = DstHd.vagi->offset;
    vagiOut = (u8 *)(vagiTbl + (DstHd.vagi->max + 1));
    body = 0;
    for (i = 0; i < n; i++) {
#ifdef VERSION_F2_PAL
        in = &SrcHd[i];
#endif
        if ((s32)WAVE_BANK.vagi != -1) {
#ifdef VERSION_F2_PAL
            cnt = &vcnt[i];
#endif
            for (j = 0; j < WAVE_COUNT; j++) {
                s32 o = WAVE_BANK.vagi->offset[j];
                if (o != -1) {
                    HDVAGI *v = (HDVAGI *)(o + (s32)WAVE_BANK.vagi);
                    *vagiTbl++ = vagiOut - (u8 *)DstHd.vagi;
                    ((HDVAGI *)vagiOut)->offset = v->offset;
                    ((HDVAGI *)vagiOut)->rate = v->rate;
                    ((HDVAGI *)vagiOut)->loop = v->loop;
                    ((HDVAGI *)vagiOut)->reserved = v->reserved;
                    ((HDVAGI *)vagiOut)->offset += body;
                    vagiOut += 8;
                } else {
                    *vagiTbl++ = o;
                }
            }
            body += WAVE_BANK.head->body_size;
        }
    }
    vagiPad = 0x10 - ((vagiOut - (u8 *)DstHd.vagi) & 0xF);
    if (vagiPad != 0x10) {
        for (k = 0; k < vagiPad; k++) {
            *vagiOut++ = 0xFF;
        }
    }
    DstHd.vagi->size = vagiOut - (u8 *)DstHd.vagi;

    /* Step 4, samples: copy each 42-byte (0x2A) sample, moving its wave number past the earlier banks' waves. */
    DstHd.smpl = (HDLIST *)vagiOut;
    {
        HDLIST *d;
        HDLIST *s;

        s = SrcHd[0].smpl;
        d = DstHd.smpl;

        d->creator = s->creator;
        d->type = s->type;
        d->size = s->size;
        d->max = s->max;
    }
    DstHd.smpl->size = -1;
    DstHd.smpl->max = 0;
    for (i = 0; i < n; i++) {
        if ((s32)SrcHd[i].smpl != -1) {
            scnt[i] = SrcHd[i].smpl->max + 1;
            DstHd.smpl->max += scnt[i];
        }
    }
    DstHd.smpl->max--;
    smplTbl = DstHd.smpl->offset;
    smplOut = (u8 *)(smplTbl + (DstHd.smpl->max + 1));
    vagiBase = 0;
    for (i = 0; i < n; i++) {
        if ((s32)SrcHd[i].smpl != -1) {
            for (j = 0; j < scnt[i]; j++) {
                off = SrcHd[i].smpl->offset[j];
                if (off != -1) {
                    smplIn = (HDSMPL *)(off + (s32)SrcHd[i].smpl);
                    *smplTbl++ = smplOut - (u8 *)DstHd.smpl;
                    ((HDSMPL *)smplOut)->vag = smplIn->vag;
                    ((HDSMPL *)smplOut)->vel_low = smplIn->vel_low;
                    ((HDSMPL *)smplOut)->vel_fade = smplIn->vel_fade;
                    ((HDSMPL *)smplOut)->vel_high = smplIn->vel_high;
                    ((HDSMPL *)smplOut)->vel_pitch = smplIn->vel_pitch;
                    ((HDSMPL *)smplOut)->vel_pitch_center = smplIn->vel_pitch_center;
                    ((HDSMPL *)smplOut)->vel_pitch_curve = smplIn->vel_pitch_curve;
                    ((HDSMPL *)smplOut)->vel_amp = smplIn->vel_amp;
                    ((HDSMPL *)smplOut)->vel_amp_center = smplIn->vel_amp_center;
                    ((HDSMPL *)smplOut)->vel_amp_curve = smplIn->vel_amp_curve;
                    ((HDSMPL *)smplOut)->base_note = smplIn->base_note;
                    ((HDSMPL *)smplOut)->detune = smplIn->detune;
                    ((HDSMPL *)smplOut)->panpot = smplIn->panpot;
                    ((HDSMPL *)smplOut)->group = smplIn->group;
                    ((HDSMPL *)smplOut)->priority = smplIn->priority;
                    ((HDSMPL *)smplOut)->volume = smplIn->volume;
                    ((HDSMPL *)smplOut)->reserved = smplIn->reserved;
                    ((HDSMPL *)smplOut)->adsr1 = smplIn->adsr1;
                    ((HDSMPL *)smplOut)->adsr2 = smplIn->adsr2;
                    ((HDSMPL *)smplOut)->key_ar = smplIn->key_ar;
                    ((HDSMPL *)smplOut)->key_ar_center = smplIn->key_ar_center;
                    ((HDSMPL *)smplOut)->key_dr = smplIn->key_dr;
                    ((HDSMPL *)smplOut)->key_dr_center = smplIn->key_dr_center;
                    ((HDSMPL *)smplOut)->key_sr = smplIn->key_sr;
                    ((HDSMPL *)smplOut)->key_sr_center = smplIn->key_sr_center;
                    ((HDSMPL *)smplOut)->key_rr = smplIn->key_rr;
                    ((HDSMPL *)smplOut)->key_rr_center = smplIn->key_rr_center;
                    ((HDSMPL *)smplOut)->key_sl = smplIn->key_sl;
                    ((HDSMPL *)smplOut)->key_sl_center = smplIn->key_sl_center;
                    ((HDSMPL *)smplOut)->pitch_lfo_delay = smplIn->pitch_lfo_delay;
                    ((HDSMPL *)smplOut)->pitch_lfo_fade = smplIn->pitch_lfo_fade;
                    ((HDSMPL *)smplOut)->amp_lfo_delay = smplIn->amp_lfo_delay;
                    ((HDSMPL *)smplOut)->amp_lfo_fade = smplIn->amp_lfo_fade;
                    ((HDSMPL *)smplOut)->pitch_lfo_depth = smplIn->pitch_lfo_depth;
                    ((HDSMPL *)smplOut)->amp_lfo_depth = smplIn->amp_lfo_depth;
                    ((HDSMPL *)smplOut)->vag += vagiBase;
                    smplOut += 0x2A;
                } else {
                    *smplTbl++ = off;
                }
            }
            vagiBase += vcnt[i];
        }
    }
    pad = 0x10 - ((smplOut - (u8 *)DstHd.smpl) & 0xF);
    if (pad != 0x10) {
        for (m = 0; m < pad; m++) {
            *smplOut++ = 0xFF;
        }
    }
    DstHd.smpl->size = smplOut - (u8 *)DstHd.smpl;

    /* Step 5, sample sets: copy each set's 4-byte head and its list of sample numbers, each moved past the earlier
       banks' samples. */
    DstHd.sset = (HDLIST *)smplOut;
    {
        HDLIST *d;
        HDLIST *s;

        s = SrcHd[0].sset;
        d = DstHd.sset;

        d->creator = s->creator;
        d->type = s->type;
        d->size = s->size;
        d->max = s->max;
    }
    DstHd.sset->size = -1;
    DstHd.sset->max = 0;
    for (i = 0; i < n; i++) {
        if ((s32)SrcHd[i].sset != -1) {
            sscnt[i] = SrcHd[i].sset->max + 1;
            DstHd.sset->max += sscnt[i];
        }
    }
    DstHd.sset->max--;
    ssetTbl = DstHd.sset->offset;
    ssetOut = (u8 *)(ssetTbl + (DstHd.sset->max + 1));
    smplBase = 0;
    for (i = 0; i < n; i++) {
        if ((s32)SrcHd[i].sset != -1) {
            for (k = 0; k < sscnt[i]; k++) {
                off = SrcHd[i].sset->offset[k];
                if (off != -1) {
                    ssetIn = (HDSSET *)(off + (s32)SrcHd[i].sset);
                    ids = ssetIn->smpl;
                    *ssetTbl = ssetOut - (u8 *)DstHd.sset;
                    ((HDSSET *)ssetOut)->vel_curve = ssetIn->vel_curve;
                    ((HDSSET *)ssetOut)->vel_low = ssetIn->vel_low;
                    ((HDSSET *)ssetOut)->vel_high = ssetIn->vel_high;
                    ((HDSSET *)ssetOut)->n = ssetIn->n;
                    ssetOut += 4;
                    for (entry = 0; entry < ssetIn->n; entry++) {
                        *(u16 *)ssetOut = *ids++ + smplBase;
                        ssetOut += 2;
                    }
                    ssetTbl++;
                } else {
                    *ssetTbl++ = off;
                }
            }
            smplBase += scnt[i];
        }
    }
    pad = 0x10 - ((ssetOut - (u8 *)DstHd.sset) & 0xF);
    if (pad != 0x10) {
        for (k = 0; k < pad; k++) {
            *ssetOut++ = 0xFF;
        }
    }
    DstHd.sset->size = ssetOut - (u8 *)DstHd.sset;

    /* Step 6, programs: programs keep their own numbers (the highest number of any bank sizes the list); each
       36-byte (0x24) program and its 20-byte (0x14) note ranges are copied, the ranges' sample set numbers moved past
       the earlier banks' sets. A number two banks both use stops the merge with -4. */
    DstHd.prog = (HDLIST *)ssetOut;
    {
        HDLIST *d;
        HDLIST *s;

        s = SrcHd[0].prog;
        d = DstHd.prog;

        d->creator = s->creator;
        d->type = s->type;
        d->size = s->size;
        d->max = s->max;
    }
    DstHd.prog->size = -1;
    DstHd.prog->max = 0;
    for (i = 0; i < n; i++) {
        if ((s32)SrcHd[i].prog != -1) {
            if (DstHd.prog->max < SrcHd[i].prog->max) {
                DstHd.prog->max = SrcHd[i].prog->max;
            }
        }
    }
    for (i = 0; i <= DstHd.prog->max; i++) {
        DstHd.prog->offset[i] = -1;
    }
    progOut = (u8 *)((u32)DstHd.prog->offset + (DstHd.prog->max + 1) * 4);
    ssetBase = 0;
    for (i = 0; i < n; i++) {
        if ((s32)SrcHd[i].prog != -1) {
            for (j = 0; j <= SrcHd[i].prog->max; j++) {
                srcOff = &SrcHd[i].prog->offset[j];
                dstOff = &DstHd.prog->offset[j];
                if (*srcOff != -1) {
                    if (*dstOff != -1) {
                        return -4;
                    }
                    *dstOff = progOut - (u8 *)DstHd.prog;
                    progIn = (HDPROG *)(*srcOff + (s32)SrcHd[i].prog);
                    splitIn = (HDSPLIT *)(progIn + 1);
                    ((HDPROG *)progOut)->split = progIn->split;
                    ((HDPROG *)progOut)->n = progIn->n;
                    ((HDPROG *)progOut)->split_size = progIn->split_size;
                    ((HDPROG *)progOut)->volume = progIn->volume;
                    ((HDPROG *)progOut)->panpot = progIn->panpot;
                    ((HDPROG *)progOut)->transpose = progIn->transpose;
                    ((HDPROG *)progOut)->detune = progIn->detune;
                    ((HDPROG *)progOut)->key_pan = progIn->key_pan;
                    ((HDPROG *)progOut)->key_pan_center = progIn->key_pan_center;
                    ((HDPROG *)progOut)->attr = progIn->attr;
                    ((HDPROG *)progOut)->reserved = progIn->reserved;
                    ((HDPROG *)progOut)->lfo_wave = progIn->lfo_wave;
                    ((HDPROG *)progOut)->lfo_wave2 = progIn->lfo_wave2;
                    ((HDPROG *)progOut)->lfo_phase = progIn->lfo_phase;
                    ((HDPROG *)progOut)->lfo_phase2 = progIn->lfo_phase2;
                    ((HDPROG *)progOut)->lfo_random = progIn->lfo_random;
                    ((HDPROG *)progOut)->lfo_random2 = progIn->lfo_random2;
                    ((HDPROG *)progOut)->lfo_freq = progIn->lfo_freq;
                    ((HDPROG *)progOut)->lfo_freq2 = progIn->lfo_freq2;
                    ((HDPROG *)progOut)->lfo_pitch = progIn->lfo_pitch;
                    ((HDPROG *)progOut)->lfo_pitch2 = progIn->lfo_pitch2;
                    ((HDPROG *)progOut)->lfo_amp = progIn->lfo_amp;
                    ((HDPROG *)progOut)->lfo_amp2 = progIn->lfo_amp2;
                    ((HDPROG *)progOut)->x20 = progIn->x20;
                    ((HDPROG *)progOut)->x21 = progIn->x21;
                    ((HDPROG *)progOut)->x22 = progIn->x22;
                    ((HDPROG *)progOut)->x23 = progIn->x23;
                    progOut += 0x24;
                    for (k = 0; k < progIn->n; k++) {
                        ((HDSPLIT *)progOut)->sset = splitIn->sset;
                        ((HDSPLIT *)progOut)->range_low = splitIn->range_low;
                        ((HDSPLIT *)progOut)->fade = splitIn->fade;
                        ((HDSPLIT *)progOut)->range_high = splitIn->range_high;
                        ((HDSPLIT *)progOut)->number = splitIn->number;
                        ((HDSPLIT *)progOut)->bend_low = splitIn->bend_low;
                        ((HDSPLIT *)progOut)->bend_high = splitIn->bend_high;
                        ((HDSPLIT *)progOut)->key_pitch = splitIn->key_pitch;
                        ((HDSPLIT *)progOut)->key_pitch_center = splitIn->key_pitch_center;
                        ((HDSPLIT *)progOut)->key_amp = splitIn->key_amp;
                        ((HDSPLIT *)progOut)->key_amp_center = splitIn->key_amp_center;
                        ((HDSPLIT *)progOut)->key_pan = splitIn->key_pan;
                        ((HDSPLIT *)progOut)->key_pan_center = splitIn->key_pan_center;
                        ((HDSPLIT *)progOut)->volume = splitIn->volume;
                        ((HDSPLIT *)progOut)->panpot = splitIn->panpot;
                        ((HDSPLIT *)progOut)->transpose = splitIn->transpose;
                        ((HDSPLIT *)progOut)->detune = splitIn->detune;
                        splitIn++;
                        ((HDSPLIT *)progOut)->sset += ssetBase;
                        progOut += 0x14;
                    }
                }
            }
            ssetBase += sscnt[i];
        }
    }
    pad = 0x10 - ((progOut - (u8 *)DstHd.prog) & 0xF);
    if (pad != 0x10) {
        for (k = 0; k < pad; k++) {
            *progOut++ = 0xFF;
        }
    }
    DstHd.prog->size = progOut - (u8 *)DstHd.prog;

    /* Step 7: the merged header's size, all the waves' size, and where each list is. */
    DstHd.head->header_size = progOut - DstHd.top;
    DstHd.head->body_size = body;
    DstHd.head->prog = (u8 *)DstHd.prog - DstHd.top;
    DstHd.head->sset = (u8 *)DstHd.sset - DstHd.top;
    DstHd.head->smpl = (u8 *)DstHd.smpl - DstHd.top;
    DstHd.head->vagi = (u8 *)DstHd.vagi - DstHd.top;
    DstHd.head->setb = -1;
    return DstHd.head->header_size;
}
#pragma pop

/* Sends a loaded bank into place 3 (the footsteps' bank) and waits until the driver has it. No code calls it that
   we have found.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 install_room_sound_bank_3(u8 *snd) {
    return install_sound_bank_and_wait(snd, 3);
}

/* Sends a loaded bank into place 2 (the scenario's sound effects) and waits until the driver has it. No code calls it
   that we have found.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 install_room_sound_bank_2(u8 *snd) {
    return install_sound_bank_and_wait(snd, 2);
}

/* Plays sound id of bank 1 (the game's own effects) at pos when one is given, else with its table's settings; "no
   owner" because no character is passed. Runs for doors, shutters, chat and other sounds that belong to no one.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank1_sound_no_owner(f32 *pos, s32 id) {
    if (pos == NULL) {
        request_sound_default_params(1, id, 0);
    } else {
        attenuate_spatial_sound_and_request(1, id, 0, pos, 1, 0, 0);
    }
}

#ifdef VERSION_F2

/* Plays sound se of bank 13 (the NPC sounds) at an NPC's place; anyone else makes no sound. The third number passed
   on is 9 minus the NPC's kind. Runs when an NPC's animation or an effect on it plays a sound.
   How the games differ: File 2 also stays silent for an NPC whose byte 0x1177 is set (what that byte marks is not
   known yet), and passes the driver a number from the NPC's model (byte 0 of its 20-byte entry in D_00724131).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se) {
    if (o->type == ACTOR_TYPE_NPC && ((u8 *)o)[0x1177] == 0) {
        attenuate_spatial_sound_and_request(13, se, 9 - o->kind, o->pos, 1, 0, D_00724131[o->npcModel][0]);
    }
}
#else
/* Plays sound se of bank 13 (the NPC sounds) at an NPC's place; anyone else makes no sound. The third number passed
   on is 9 minus the NPC's kind. Runs when an NPC's animation or an effect on it plays a sound. File 2's copy is
   above.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se) {
    if (o->type == ACTOR_TYPE_NPC) {
        attenuate_spatial_sound_and_request(13, se, 9 - o->kind, o->pos, 1, 0, 0);
    }
}
#endif

/* Plays the sound se of a character's weapon. For a player: sound se of their weapon bank (8 + player), when the
   item in hand has a sound set (func_00584790 finds one). For anyone else it goes to the NPC bank
   (request_class1_actor_sound_bank13, which plays only for NPCs): se 0 plays its sound 6, se 6 its sound 8, se 25
   (0x19) its sound 9, any other nothing. Runs when a character aims, fires or swaps weapons.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 se) {
    u8 item = o->handItem;

    if (o->type != ACTOR_TYPE_PLAYER) {
        if (se == 0) {
            request_class1_actor_sound_bank13(o, 6);
        } else if (se == 6) {
            request_class1_actor_sound_bank13(o, 8);
        } else if (se == 0x19) {
            request_class1_actor_sound_bank13(o, 9);
        }
        return;
    }
    if (func_00584790(item) != -1) {
        attenuate_spatial_sound_and_request(o->kind + 8, se, o->kind, o->pos, 1, 0, 0);
    }
}

/* Plays a character's sound se at its place. A player: from their weapon bank (8 + player); with rnd 1, se or the
   one after it at random. An enemy (type 2) or type 3: from bank 12 (the room's enemies), passing on its first
   unk554 byte and its unk31[2] byte as the sound's numbers. An NPC (type 1), or se 0: nothing. Runs for the sound
   numbers in attacks and shots (dispatch_packed_actor_sound, route_packed_sound_byte).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void request_actor_sound_by_type(DrawObjFull *o, s32 se, s32 rnd) {
    s32 bank;
    s32 voice;
    s32 flag;

    if (se != 0) {
        flag = 0;
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            voice = o->kind;
            bank = voice + 8;
            if (rnd == 1) {
                se += random_number(1) & 0xFFFF & 1;
            }
            break;
        case ACTOR_TYPE_NPC:
            return;
        case ACTOR_TYPE_ENEMY:
        case 3:
            voice = o->unk554[0];
            bank = 12;
            flag = o->unk31[2];
            break;
        }
        attenuate_spatial_sound_and_request(bank, se, voice, o->pos, 1, 0, flag);
    }
}

/* Plays the sound a packed sound number ev asks for. ev holds three things: its lowest 6 bits (0 to 63) the sound;
   the next bit (64, 0x40) set: a player's own voice (request_class0_actor_sound), clear: the weapon or enemy sound
   (request_actor_sound_by_type); the top bit (128, 0x80) set: pick the sound or the one after it at random. Runs from
   route_packed_sound_byte for a player.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void dispatch_packed_actor_sound(DrawObjFull *o, u8 ev) {
    switch (ev & 0x40) {
    case 0:
        request_actor_sound_by_type(o, ev & 0x3F, (ev & 0x80) != 0);
        break;
    case 0x40:
        request_class0_actor_sound(o, ev & 0x3F);
        break;
    }
}

/* Plays track i of the COLLECTION's soundtrack window (the tracks you have bought). Each track's entry in D_557C00
   gives a kind and a number. Every sound stops first, then by kind: 1 the menu's bank 12 sound; 3 a piece of music
   streamed from the disc on stream channel 0 (played as it is read, not loaded first); 4 to 11 a voice from voice
   archive kind - 4, loaded first when it is not the one already loaded, on stream channel 2. Runs when you press O
   in that window (run_collection_purchased_soundtrack). Always answers 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 play_collection_picture_sound(s32 i) {
    SeBankRoomSound *s = &D_557C00[i];

    flSndAllStop();
    stop_three_stream_channels();
    switch (s->kind) {
    case 1:
        request_bank_twelve_sound_by_event(s->arg);
        break;
    case 3:
        start_ADXT_archive_member(0, s->arg, 0);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (D_48C001[0] == 0 || D_48C001[0] != s->kind - 3) {
            load_voice_archive_slot(0, s->kind - 4);
        }
        start_ADXT_archive_member(2, s->arg, 5);
        break;
    }
    return 0;
}

/* Plays packed sound number ev (as dispatch_packed_actor_sound reads it) for o. A player goes to
   dispatch_packed_actor_sound. Type 9 (the type a shot's work has, actor_shots.c) plays it for the character its
   unk28 names, the one who fired it. Anyone else plays it as a weapon or enemy sound, the top bit picking at random.
   Runs while an attack or a shot is in progress.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void route_packed_sound_byte(DrawObjFull *o, u8 ev) {
    DrawObjFull *held;

    if (o != NULL) {
        switch (o->type) {
        case ACTOR_TYPE_PLAYER:
            dispatch_packed_actor_sound(o, ev);
            break;
        case 9:
            held = *(DrawObjFull **)o->unk28;
            if (held != NULL) {
                switch (held->type) {
                case ACTOR_TYPE_PLAYER:
                    dispatch_packed_actor_sound(held, ev);
                    break;
                default:
                    request_actor_sound_by_type(held, ev & 0x7F, (ev & 0x80) != 0);
                    break;
                }
            }
            break;
        default:
            request_actor_sound_by_type(o, ev & 0x7F, (ev & 0x80) != 0);
            break;
        }
    }
}

/* Plays a bank 1 sound that depends on how hurt our character is: a 0 plays sound 0, any other a sound 1; when health
   is under 40% of its most, sound 2 and 3 play instead. Runs when you change rooms (GamePhase_ChangeRoom).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void play_health_state_sound(s32 a) {
    s32 low;
    s32 n = gGamePlayerNo[0];

    if (100.0f * ((f32)gPlayers[n].hp / (f32)gPlayers[n].maxHp) < 40.0f) {
        low = 2;
    } else {
        low = 0;
    }
    if (a == 0) {
        request_bank1_sound_no_owner(NULL, low);
    } else {
        request_bank1_sound_no_owner(NULL, low + 1);
    }
}

/* Loads the download screen's sounds (bank "download"). Runs when the HDD install screen opens.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_download_sound_bank(void) {
    load_front_end_sound_bank(1);
}

/* Loads the results screen's sounds (bank "result"). Runs when a one-text screen opens (init_single_text_screen).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void FrontEnd_LoadSoundBank2(void) {
    load_front_end_sound_bank(2);
}

/* Loads the shop's sounds (bank "shop"). Runs when the shop opens from the main menu (run_menu_entry_2).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_shop_sound_bank(void) {
    load_front_end_sound_bank(3);
}

/* A room sound that repeats (room sound kind 1): every 61 frames one of three sounds, and its loudness kept right
   every 5 frames. */
typedef struct {
    u8 unk0;
    s8 stream;          /* 0x01: 0 sound effects of bank 2, else the stream table's volume */
#ifdef VERSION_F2
    u8 id;              /* 0x02: unsigned in File 2 */
#else
    s8 id;              /* 0x02 */
#endif
    u8 unk3;
    s8 state;           /* 0x04 */
    u8 unk5[3];
    s16 loopWait;       /* 0x08 */
    s16 callWait;       /* 0x0A */
    u8 unkC[0x20];
    f32 pos[3];         /* 0x2C */
    s16 kind;           /* 0x38: of D_00239F90 */
} SoundLoop;

#ifdef VERSION_F2   /* the stream that positioned sounds play on, and File 2's names */
#define ROOM_SOUND_STREAM 0
#define service_room_sound_retrigger func_001B9520
#define D_00239F90 D_00249428
#else
#define ROOM_SOUND_STREAM 1
#endif
extern s8 D_00239F90[8];

/* Runs one repeating room sound, such as a call heard now and then (room sound kind 1: thingdef.c's table
   D_002170D0 gives it to a record, which runs it every frame). A sound effect record (stream 0) plays sound id at
   its place, then every 61 frames (about 2 seconds at 30 a second) plays one of id, id + 1 and id + 2 at random, and
   every 5 frames (6 times a second) sets its loudness and pan for where the listener is. A stream record is cleared
   at once in state 0 instead. Nothing calls it directly.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void service_room_sound_retrigger(SoundLoop *s) {
    s32 vol;
    s32 pan;
    s32 k = D_00239F90[s->kind];

    switch (s->state) {
    case 0:
        /* State 0: start it (a stream record is cleared instead); then runs on into state 1. */
        s->state++;
        if (s->stream == 0) {
            attenuate_spatial_sound_and_request(2, s->id, 0, s->pos, 1, 0, 0);
            s->loopWait = 4;
            s->callWait = 60;
        } else {
            clear_one_room_sound_work_record(s);
        }
    case 1:
        /* State 1: the counts run down past 0, so 60 gives 61 frames and 4 gives 5. */
        if (--s->callWait < 0) {
            s->callWait = 60;
            attenuate_spatial_sound_and_request(2, s->id + random_number(1) % 3, 0, s->pos, 1, 0, 0);
        }
        if (--s->loopWait < 0) {
            s->loopWait = 4;
            if (s->stream == 0) {
                if (compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &vol, &pan)) {
                    change_bank_sound(2, s->id, 0, vol, pan, 0x2000);
                }
            } else {
                if (compute_placed_sound_volume_pan(s->pos, gSoundFalloffTables[k], &vol, &pan)) {
                    set_stream_channel_level(ROOM_SOUND_STREAM, vol);
                }
            }
        }
        break;
    }
}

/* An object's owner references: (type, number) pairs; func_631920 finds the actor of a type and number. */
typedef struct {
    u8 unk0[0x117];
    u8 type2;           /* 0x117: 0xFF none */
    u8 num2;
    u8 type;            /* 0x119: 0xFF none, else used first */
    u8 num;
} OwnerRef;

/* Answers 1 when the actor an attack's owner reference names (the first pair, else the second) is still there and
   active; 0 when it is missing, when a player or NPC has its status value 8 set, when an enemy has its enemyFlags
   value 0x400 set, or when it is any other type. Runs while an attack is in progress (Attacks_UpdateInProgress).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 is_owner_active(OwnerRef *r) {
    void *o = NULL;

    if (r->type != 0xFF) {
        o = func_631920(r->type, r->num);
    } else if (r->type2 != 0xFF) {
        o = func_631920(r->type2, r->num2);
    }
    if (o == NULL) {
        return 0;
    }
    switch (((DrawObjFull *)o)->type) {
    case ACTOR_TYPE_PLAYER:
    case ACTOR_TYPE_NPC:
        if (((DrawObjFull *)o)->status & 8) {
            return 0;
        }
        break;
    case ACTOR_TYPE_ENEMY:
        if (((Thing *)o)->enemyFlags & 0x400) {
            return 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

#ifdef VERSION_F2

#if defined(VERSION_F2_US)
#define ROOM_PART_FILES 1087
#elif defined(VERSION_F2_PAL)
#define ROOM_PART_FILES 1122
#else
#define ROOM_PART_FILES 1397
#endif
/* Answers a file's place in the list of 1,397 room part names (gRoomPartNames), or -1. File 2 finds its sound bank
   files with it (SoundBank_ServiceQueueF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 lookup_room_part_name(const char *name) {
    return find_archive_name_in_table(gRoomPartNames, ROOM_PART_FILES, name);
}
#endif
