// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > sound > sebank.c */
/* Sound effect banks and playing their sounds. A sound bank is a .snd file (in partition 3 of the game's disc
   archive) holding a set of sounds: a header, the recorded sound data (waves) and a table saying how to play each
   sound. The sound driver (sdr.c, the code that talks to the PlayStation 2's sound chip) keeps a bank in a numbered
   slot; the game then plays sound `id` of bank `bank`. Which bank holds what: bank 0 the menu sounds, banks 1 and 2
   the game's own effects, 3 the footsteps, 4 + player each player's own sounds, 12 the voices, 13 the enemies'.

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
       (a draft that does not match yet) and stage_enemy_sound_bank_data; enemysnd.c picks the files.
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

/* Looks a file name up in a partition's name table (stored XORed with 0xFF). Leading ROM\, RDT\ or EDIT\ is dropped
   and \ / . - become _.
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

/* Returns the index of a sound archive member in the game's name table, or a negative number when it is not listed.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 lookup_sound_archive_name(const char *name) {
#ifdef VERSION_F2
    return find_archive_name_in_table(D_00219E10, 0x73D, name);
#else
    return find_archive_name_in_table(gSoundPartitionNames, 420, name);
#endif
}

/* Looks a sound archive member name up in partition 3's table of 420 names.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 find_sound_archive_member(const char *name) {
    return find_archive_name_in_table(gSoundPartitionNames, 420, name);
}

/* Queues loading sound bank name into slot (-1 if it can't now).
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
   queue is empty (the queue is then marked idle).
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
/* Clears sound port `slot`: it only calls SdrPortClr. The name is the PAL server's guess (a command ring is not
   visible here); the new name is in review-46-names-for-lead.tsv. match: the old-style (K&R) parameter list is what
   the original compiled from; a prototype form gives other code.
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: Both games.
   Versions: Japanese. */
void cmdring_push_byte(slot) u8 slot;
{
    SdrPortClr(slot);
}

/* Send a loaded .snd file to the driver as bank `slot`; keeps its sound table for the game.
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
    base = (s8 *)snd;
    h = (SndHead *)snd;
    src = (s8 *)(base + h->tblOff + 0x10);
    tbl = gBankSoundTable[slot];
    dst = tbl;
    memset(tbl, 0, sizeof(gBankSoundTable[0]));
    n = (u32)h->tblSize >> 4;
    i = 0;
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
    r = SdrDmaLoadReq(slot, (u32)(base + h->off0), h->n0, (u32)(base + h->off1), h->n1, (u32)(base + h->off2), h->n2);
    if (r < 0) {
        memset(tbl, 0xFF, sizeof(gBankSoundTable[0]));
        return r;
    }
    FlushCache(0);
    SdrSendReq(1);
    return n;
}

/* Once a frame, works on the bank queue: reads the next queued bank's file and sends it to the sound driver, a step
   at a time, so loading a bank never stops the game. File 2's is SoundBank_ServiceQueueF2.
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
        q->cur = pop_sound_bank_queue_slot(q);
        if (q->cur < 0) {
            return;
        }
        slot = q->slot[q->cur];
        if (slot < 15 && q->loaded[slot] != NULL && strcmp(q->name[q->cur], q->loaded[slot]) == 0) {
            return;
        }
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
    case 3:
        if (SdrChkSendReq(1) > 0) {
            return;
        }
        q->state++;
    case 4:
        if (SdrGetState(0x8000000C, 1) > 0) {
            return;
        }
        q->state++;
    case 5:
        q->slotState[q->slot[q->cur]] = 2;
        q->state = 1;
        break;
    }
}

#ifdef VERSION_F2
/* Once a frame, works on the bank queue: reads the next queued bank's file and sends it to the sound driver. As File
   1's SoundBank_ServiceQueue, but the file is looked up among the room part names in partition 0xB, and each slot
   keeps a copy of its bank's name.

   match: it returns nothing, but func_001AC9C0 passes on "its result", so it is declared with one.

   Games: File 2 only.
   Versions: Japanese. */
/* match: it returns nothing, but func_001AC9C0 passes on "its result", so it is declared with one. */
s32 SoundBank_ServiceQueueF2(void) {
    SoundBankQueue *q = &gSoundBankQueue;
    char path[256];
    s32 slot;
    s32 fid;

    switch (q->state) {
    case 0:
        break;
    case 1:
        q->cur = pop_sound_bank_queue_slot(q);
        if (q->cur < 0) {
            return;
        }
        slot = q->slot[q->cur];
        if (slot < 15 && q->loaded[slot] != NULL && strcmp(q->name[q->cur], q->loaded[slot]) == 0) {
            memcpy(q->loaded[slot], q->name[q->cur], sizeof(q->loaded[0]));
            return;
        }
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
    case 3:
        if (SdrChkSendReq(1) > 0) {
            return;
        }
        q->state++;
    case 4:
        if (SdrGetState(0x8000000C, 1) > 0) {
            return;
        }
        q->state++;
    case 5:
        q->slotState[q->slot[q->cur]] = 2;
        q->state = 1;
        break;
    }
}
#endif

/* Takes the ADXM lock on the first call and counts each nested call. The mc code compiled from the Street Fighter
   III decomp calls it as ADXM_Lock.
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

/* Counts one nested lock down and releases the ADXM lock on the last one. The Street Fighter III decomp's mc code
   calls it as ADXM_Unlock.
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

/* Sends a loaded bank to the sound driver as slot `slot` and waits until the driver has it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: PAL-SERVER 0x001A4CD0 GUESS (confidence: medium)
s32 install_sound_bank_and_wait(u8 *snd, u32 slot) {
    s32 r;

    SdrGetState(0x8000000C, 1);
    if ((r = queue_sound_bank_transfers(snd, slot)) < 0) {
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

/* Load a .snd file into bank `slot` now. */
#ifdef VERSION_F2

/* Reads a bank's .snd file into the load buffer and installs it in the given sound slot.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void read_snd_file_and_install_bank(const char *name, u32 slot) {
    char path[128];
    u8 *buf;

    strcpy(path, D_002479E0);
    strcat(path, name);
    strcat(path, D_002479F8);
    buf = gOptionsWorkMemory[0];
    if (gfx_decode_image_dispatch(path, buf, 1, 0) > 0) {
        install_sound_bank_and_wait(buf, slot);
    }
}
#else
/* Reads a bank's .snd file into the load buffer and installs it in the given sound slot.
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
    ADXF_ReadNw(adxf, ADXF_GetFsizeSct(adxf), buf);
    while (ADXF_GetStat(adxf) != 3) {
    }
    ADXF_Close(adxf);
    install_sound_bank_and_wait(buf, slot);
}
#endif

/* Installs the common sound bank, in slot 0.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void load_common_sound_bank(void) {
    read_snd_file_and_install_bank(gCommonBankName, 0);
}

/* Sets the reverb mode, depth, delay and feedback of one sound core.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00216030
s32 flSndSetRev(u32 core, u32 mode, s32 depth, s32 delay, s32 feedback) {
    return SdrSetRev(core, mode, depth, delay, feedback);
}

/* The sound bank and reverb of a front-end screen.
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

/* Loads front-end sound bank 0.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_start_sound_bank(void) {
    load_front_end_sound_bank(0);
}

/* Plays sound `id` of sound effect bank `bank`, then the sounds chained after it. vol (scaled from the table's, -1:
   as is) and pan (-1: the table's) apply to all of them; pitch and volume get the table's random spread.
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

    st = (u8 *)&gSoundBankQueue;
    if (gSoundBankSlotUsed[bank] == 0) {
        goto start;
    }
    if (((u8 *)(bank + (s32)st))[SOUND_BANK_SLOT_STATE_OFFSET] == 2) {
        goto start;
    }
    return -1;
loop:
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
            if (vol == (u32)-1) {
                vol = v;
            } else {
                vol = (f32)v * ((f32)vol / 128.0f);
            }
            if (SdrSeReq((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F)), vol, pan, pitch,
                              flag) < 0) {
                goto out;
            }
        } else if (e->b0 == 1) {
            if (SdrSeCancel((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F))) < 0) {
                goto out;
            }
        } else {
            return 0;
        }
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
    /* match: two steps, which gives key the first saved register. */
    key = bank & 0x7F;
    key <<= 16;
    goto loop;
}

/* Changes sound `id` of bank `bank` (and those chained after it) as it plays: volume (scaled from the table's) and
   pan (-1: the table's), with the table's random spread.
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

    st = (u8 *)&gSoundBankQueue;
    if (gSoundBankSlotUsed[bank] == 0) {
        goto start;
    }
    if (((u8 *)(bank + (s32)st))[SOUND_BANK_SLOT_STATE_OFFSET] == 2) {
        goto start;
    }
    return -1;
loop:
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
            vol = (f32)v * ((f32)vol / 128.0f);
            if (SdrSeChg((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F)), vol, pan, pitch) <
                0) {
                goto out;
            }
        } else if (e->b0 == 1) {
            if (SdrSeCancel((key | ((id & 0x7F) << 8)) | (((e->b9 & 1) << 7) | (e->b8 & 0x7F))) < 0) {
                goto out;
            }
        } else {
            return 0;
        }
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
    /* match: two steps, which gives key the first saved register. */
    key = bank & 0x7F;
    key <<= 16;
    goto loop;
}

/* Plays a sound effect with the volume and pan (left-right place) its table gives.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 request_sound_default_params(s32 bank, s32 id, s32 unused) {
    return play_bank_sound(bank, id, unused, -1, -1, -1, 0);
}

/* Plays a sound effect at place pos: as loud and as far left or right as the listener hears it from there (falloff
   table k), once, or (once 0) with flag.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void attenuate_spatial_sound_and_request(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag) {
    s32 pan;
    s32 vol;

    if (k == 1) {
        k = 1;
    }
    if (compute_placed_sound_volume_pan(pos, gSoundFalloffTables[k], &vol, &pan)) {
        if (once == 0) {
            play_bank_sound(bank, id, unused, vol, pan, -1, flag);
        } else {
            change_bank_sound(bank, id, unused, vol, pan, 0x2000);
        }
    }
}

/* Plays a sound from bank 12 at an actor's position.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void request_bank12_actor_sound(DrawObjFull *o, s32 id) {
    attenuate_spatial_sound_and_request(12, id, o->kind, o->pos, 1, 0, 0);
}

/* Plays at o one of two sounds of bank 12, picked at random from the pair of o's character.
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

/* Plays a nearby player's sound se (0: the one their held item asks for) when it isn't ours and is within 2000 of
   us.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void play_other_room_character_sound(DrawObjFull *o, s32 se) {
    s32 pan;
    s32 vol;
    s32 i;
    s8 k;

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
    i = gGamePlayerNo[0];
    if (o->room != gPlayers[i].room) {
        if (!(2000.0f < func_634380(&gPlayers[i], o->pos))) {
            if (compute_placed_sound_volume_pan(o->pos, gSoundFalloffTables[6], &vol, &pan)) {
                play_bank_sound(1, se + 4, 0, vol, pan, -1, 0);
            }
        }
    }
}

/* Takes a free one of the four sound slots for bank 2's sound id at pos; a non-zero low byte of a sets unk3 to 3.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void reserve_room_sound_record(s32 id, s32 a, s16 b, f32 *pos) {
    SeSlot *s;
    s32 i;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        if (s->used == 0) {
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

/* A slot's bank 2 sound: starts it at the position copy_sound_source_position gives for unk24, then keeps its volume
   and pan up to date every fifth frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void service_room_sound_following_actor(SeSlot *s) {
    s32 vol;
    s32 pan;
    f32 pos[3];
    s32 k = D_00239F91;
    s32 found = copy_sound_source_position(s->unk24, pos);

    switch (s->state) {
    case 0:
        s->state++;
        if (found) {
            attenuate_spatial_sound_and_request(2, s->sound, 0, pos, 1, 0, 0);
        } else {
            attenuate_spatial_sound_and_request(2, s->sound, 0, NULL, 1, 0, 0);
            s->state = 2;
        }
        s->timer = 4;
    case 1:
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

/* Plays a sound from bank 8 plus the given bank number at a position.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank8_sound_at_pos(s32 bank, f32 *pos, s32 id) {
    attenuate_spatial_sound_and_request(bank + 8, id, bank, pos, 1, 0, 0);
}

/* Plays a bank 13 sound at a type-1 actor's position; other actors make no sound.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void request_class1_actor_sound(Actor *o, s32 id, s32 flag) {
    if (o->type == ACTOR_TYPE_NPC) {
        attenuate_spatial_sound_and_request(13, id, 9 - o->kind, o->pos, 1, 0, flag);
    }
}

/* Plays sound id of bank 2, at pos when there is one.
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

/* Plays a bank 1 sound at a position, or at default settings when no position is given.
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

/* Tells whether the floor sound under the actor (the low byte of func_5445D0's answer) is anything but 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_actor_sound_selector_not_one(Actor *o) {
    return (u8)func_5445D0(o->pos) != 1;
}

/* Sound se of bank 12 at o's position, when o has a voice (unk554) or a flag (unk31[2], byte 0x33).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 se, s32 unused) {
    if (o->unk554[0] != 0 || o->unk31[2] != 0) {
        attenuate_spatial_sound_and_request(12, se, o->unk554[0], o->pos, 1, 0, o->unk31[2]);
    }
}

/* Plays a sound from the given bank with default settings. The name is Monster Hunter's: its symbols give a 20-byte
   function of this name, called with the same ids from its village code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void play_bank_sound_default(s32 id, s32 bank) {
    request_sound_default_params(bank, id, 0);
}

/* Plays sound 0 of bank 0 (a menu sound) with default settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_zero(void) {
    request_sound_default_params(0, 0, 0);
}

/* Plays sound 1 of bank 0 with default settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_one(void) {
    request_sound_default_params(0, 1, 0);
}

/* Plays sound 2 of bank 0 with default settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_two(void) {
    request_sound_default_params(0, 2, 0);
}

/* Plays sound 3 of bank 0 with default settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_three(void) {
    request_sound_default_params(0, 3, 0);
}

/* Plays sound 4 of bank 0 with default settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_zero_sound_event_four(void) {
    request_sound_default_params(0, 4, 0);
}

/* Plays sound id of bank 12 (a voice) with default settings.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank_twelve_sound_by_event(s32 id) {
    request_sound_default_params(12, id, 0);
}

/* Plays sound id of bank 12 with default settings; the same as request_bank_twelve_sound_by_event.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank12_sound_by_event(s32 id) {
    request_sound_default_params(12, id, 0);
}

/* Bank 2's sound as the scenario has it. File 1 remaps the sounds of Outbreak, Hellfire, The Hive, Below Freezing
   Point and Decisions, Decisions; File 2 those of eleven scenarios (the cases below). */
#ifdef VERSION_F2

/* File 2's scenarios and tables.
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
/* Swaps a sound id for the one the current scenario uses; five scenarios have their own tables (File 1).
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

/* Plays a sound effect of bank 2 (remap_sound_event_by_scenario picks it; 0xFF: none), at pos if given.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_bank2_sound_remapped(f32 *pos, s32 id) {
    id = remap_sound_event_by_scenario(id);

    if (id != 0xFF) {
        if (pos == NULL) {
            request_sound_default_params(2, id, 0);
        } else {
            attenuate_spatial_sound_and_request(2, id, 0, pos, 1, 0, 0);
        }
        gLastRemappedSound = id;
    }
}

/* One of two sounds at random: a player's own (1 or 2), or an enemy's (request_class1_actor_sound_bank13, 0 or 1).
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

/* A player's own sound se (their bank, 4 + player) at their position.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void request_class0_actor_sound(DrawObjFull *o, s32 se) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        attenuate_spatial_sound_and_request(o->kind + 4, se, o->kind, o->pos, 1, 0, 0);
    }
}

/* The footstep sound's offset for a character (NPCs by model, players by character and costume).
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

/* A character's footstep (kind 0/1 left and right foot, 2, 3, 4): bank 3's sound for it (players add their floor's,
   get_footstep_sound_offset) at its feet, plus the floor's (func_5445D0: low byte, high byte a second sound).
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

/* Merges the pieces into work and sends them as bank slot (waiting until the driver has it).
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

/* Builds a bank's sound info table from two payloads and prepares the combined bank for the sound driver; returns -1
   for a slot above 15.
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
    memset(work, 0, 0x40000);
    n = merge_sound_bank_metadata(hdpack.count, hdpack.seqs, work);
    if (*(s32 *)(snd + 0x1C) + (n + hdpack.waveSize) > 0xBFFE0) {
        cScriptBase_sm_printf(gSndDataOverMsg, n, hdpack.waveSize, *(s32 *)(snd + 0x1C));
    }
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

/* Gets the enemy sound bank ready to send: the bank's table and its first piece's waves, at the places its header
   gives (the table at 0x18, its size at 0x1C, the info at 0x20).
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

/* Starts a merged sound bank by recording where the sequence and wave data go and clearing the counts.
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

/* Loads the sound bank s01_npc00 (from its name, the voices of the people who are not players) into slot 13.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void load_s01_npc00_sound_bank_slot13(s32 unused) {
    read_snd_file_and_install_bank(gNpcBankName, 0xD);
}

/* Stops every sound on the sound driver.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flSndAllStop(void) {
    SdrAllStop();
}

#pragma push
/* match: built at optimization level 4 while the rest of the file is at level 3 (209 words differ at level 3). Each
   chunk has its own counters, table pointer, record pointer and write pointer; their declaration order sets the
   registers (within a chunk: base, table, record, write pointer), and the sample sets walk their sets with k and
   each set's entries with their own counter. The programs' write pointer starts from an integer sum
   (`(u32)table + count * 4`): as a pointer sum the compiler adds the table's 0x10 last. */
#pragma optimization_level 4
/* Combines the headers of several sound banks into the single header of the merged bank: the waves, samples, sample
   sets and programs of each bank after the ones before, renumbered; each chunk padded with 0xFF to 16 bytes. Returns
   the header's size, or -4 when two banks use one program number. Capcom's name is HdMerge (Monster Hunter's).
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

    /* wave info */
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
        if ((s32)SrcHd[i].vagi != -1) {
            for (j = 0; j < vcnt[i]; j++) {
                s32 o = SrcHd[i].vagi->offset[j];
                if (o != -1) {
                    HDVAGI *v = (HDVAGI *)(o + (s32)SrcHd[i].vagi);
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
            body += SrcHd[i].head->body_size;
        }
    }
    vagiPad = 0x10 - ((vagiOut - (u8 *)DstHd.vagi) & 0xF);
    if (vagiPad != 0x10) {
        for (k = 0; k < vagiPad; k++) {
            *vagiOut++ = 0xFF;
        }
    }
    DstHd.vagi->size = vagiOut - (u8 *)DstHd.vagi;

    /* samples */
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

    /* sample sets */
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

    /* programs */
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

/* Sends a bank into slot 3 (the room's).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 install_room_sound_bank_3(u8 *snd) {
    return install_sound_bank_and_wait(snd, 3);
}

/* Sends a bank into slot 2.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 install_room_sound_bank_2(u8 *snd) {
    return install_sound_bank_and_wait(snd, 2);
}

/* Plays sound id of bank 1: at pos when one is given, else with default settings.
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

/* Sound se of bank 13 at an enemy's (type 1) position, its kind giving 9 - kind as the third value. File 2 leaves
   out enemies with byte 0x1177 set and passes its model's flag (D_00724131, 0x14 bytes each). */
#ifdef VERSION_F2

/* Plays a bank 13 sound at a type-1 actor's position.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se) {
    if (o->type == ACTOR_TYPE_NPC && ((u8 *)o)[0x1177] == 0) {
        attenuate_spatial_sound_and_request(13, se, 9 - o->kind, o->pos, 1, 0, D_00724131[o->npcModel][0]);
    }
}
#else
/* Plays a bank 13 sound at a type-1 actor's position.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void request_class1_actor_sound_bank13(DrawObjFull *o, s32 se) {
    if (o->type == ACTOR_TYPE_NPC) {
        attenuate_spatial_sound_and_request(13, se, 9 - o->kind, o->pos, 1, 0, 0);
    }
}
#endif

/* A hit's sound se: an enemy's own (se 0, 6, 0x19: its sounds 6, 8, 9), or for a player the item in hand's (bank 8 +
   kind) when func_00584790 knows the item.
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

/* A character's sound se at its position: a player's from its bank (8 + player; with rnd 1, se or the one after it
   at random), an NPC's or enemy's (types 2 and 3) from bank 12 with its voice. None for type 1 or se 0.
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

/* Plays the sound a motion event asks for: bit 0x40 a player's own (request_class0_actor_sound), else
   request_actor_sound_by_type with bit 0x80 as its random flag; the low six bits are the sound.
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

/* Plays the sound of picture i of the collection's record viewer (entry i of D_557C00): stops every sound, then by
   the entry's kind plays a bank 12 sound (1), an archive member on stream channel 0 (3), or a voice archive's member
   on channel 2 (4 to 11).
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

/* Motion event ev for o, or for the thing it carries when o is a kind 9.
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

/* Plays sound 0 (a = 0) or 1 of bank 1, or sound 2 or 3 when our character's health is under 40 % of its maximum.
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

/* Loads front-end sound bank 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_download_sound_bank(void) {
    load_front_end_sound_bank(1);
}

/* Loads front-end sound bank 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void FrontEnd_LoadSoundBank2(void) {
    load_front_end_sound_bank(2);
}

/* Loads front-end sound bank 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void load_shop_sound_bank(void) {
    load_front_end_sound_bank(3);
}

/* A positioned looping sound: a start sound (or a stream), then calls every 60 frames and the loop every 4. */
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

/* Runs one looping room sound: plays it, then replays it at fixed intervals until it is cleared.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void service_room_sound_retrigger(SoundLoop *s) {
    s32 vol;
    s32 pan;
    s32 k = D_00239F90[s->kind];

    switch (s->state) {
    case 0:
        s->state++;
        if (s->stream == 0) {
            attenuate_spatial_sound_and_request(2, s->id, 0, s->pos, 1, 0, 0);
            s->loopWait = 4;
            s->callWait = 60;
        } else {
            clear_one_room_sound_work_record(s);
        }
    case 1:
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

/* An object's owner references: (type, number) pairs looked up with func_631920. */
typedef struct {
    u8 unk0[0x117];
    u8 type2;           /* 0x117: 0xFF none */
    u8 num2;
    u8 type;            /* 0x119: 0xFF none, else used first */
    u8 num;
} OwnerRef;

/* Returns 1 when the actor the reference names exists and is not hidden or disabled: 0 when it is missing, has
   status bit 8 set (types 0 and 1), or has enemyFlags bit 0x400 set (type 2, a thing).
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
/* Looks a file name up in the table of 1397 names at gRoomPartNames (the movie player's lookup).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 lookup_room_part_name(const char *name) {
    return find_archive_name_in_table(gRoomPartNames, 1397, name);
}
#endif
