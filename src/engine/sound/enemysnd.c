/* BOTH GAMES | engine > sound > enemysnd.c */
/* The enemy sound bank. Entering a room loads enemy.tq and enemy.tsb (the common enemy sounds), then the sound file
   of each of the room's (up to four) enemy types, one step a call: load_enemy_sounds_step does one step, and
   clear_enemy_sound_state starts over. The files are staged for the sound driver by stage_enemy_sound_bank_data
   (sebank.c). The file tables below are by enemy type. The types list uses 0 for "none", so its numbers
   are not known to be include/enums/enemy_type.h's (where 0 is the Licker); the case numbers stay as plain numbers.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "enemy_sound_files.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "engine_sound_decls.h"

void flSndJointSet(u8 *snd);

/* Where the files are read to, as byte counts from the start of the work memory (the game's big shared area for
   loading, gOptions.workMemory); each is rounded up to 64 bytes: the files at 16 KB, the sound headers at 512 KB,
   the waves at 768 KB. */
#define ENEMY_SOUND_FILE_AREA 0x4000
#define ENEMY_SOUND_SEQUENCE_AREA 0x80000
#define ENEMY_SOUND_WAVE_AREA 0xC0000
#define ALIGN_64(address) (((u32)(address) + 0x3F) & ~0x3F)

/* clear_enemy_sound_state: starts the loading of enemy sounds over from its first step. Runs each time a room's enemy
   sounds start loading (load_enemy_type_sounds).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void clear_enemy_sound_state(void) {
    memset(gEnemySoundLoadStep, 0, sizeof(gEnemySoundLoadStep));
}

/* load_enemy_sounds_step: loads the sounds of the enemies in the room being entered, one step a call.

   What the player hears: the growls, steps and cries of this room's kinds of enemy. When the game runs it: again and
   again while a room loads, until it answers 1. In: types, the room's enemy kinds, four at most, 0 for none. Step 0
   loads the two files of sounds all enemies share (enemy.tq and enemy.tsb). Steps 1 to 4 each load the sound file of
   one of the kinds; kinds 2, 3 and 4 (the dog and the rat among them) pick one of two files at random, so they do
   not always sound the same; kinds 58 (0x3A) and up take their file from a second list (gEnemySoundFilesHigh).
   Out: 0 more to do; 1 finished; -1 a file is missing or the room has no enemies.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 load_enemy_sounds_step(u8 *types) {
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
    char name[256];
    char *p;
    s32 r = 0;
    u32 type;
    s32 tsbSize;
    u8 *file;
    s32 tqSize;
    u8 *buf;
#else
    char name[256];
    s32 tsbSize;
    u32 type;
    s32 r = 0;
    char *p;
    s32 tqSize;
    u8 *buf;
#define file buf    /* match: Japan uses one variable for both */
#endif

    switch (gEnemySoundLoadStep[0]) {
    /* Step 0: no enemies at all: stop. Else tell the sound code where the merged headers (512 KB into the work
       memory) and waves (768 KB in) go, then load the shared files enemy.tq and enemy.tsb one after the other and
       stage them (stage_enemy_sound_bank_data). */
    case 0:
        if (types[0] == 0) {
            return -1;
        }
        flSndJointInit((u8 *)ALIGN_64((u8 *)gOptions.workMemory + ENEMY_SOUND_SEQUENCE_AREA),
                       (u8 *)ALIGN_64((u8 *)gOptions.workMemory + ENEMY_SOUND_WAVE_AREA));
        sprintf(name, gEnemyTqFileFmt, gSoundDirectory);
        buf = (u8 *)ALIGN_64((u8 *)gOptions.workMemory + ENEMY_SOUND_FILE_AREA);
        p = name;
        tqSize = gfx_decode_image_dispatch(p, buf, 1, 0);
        if (tqSize <= 0) {
            return -1;
        }
        sprintf(p, gEnemyTsbFileFmt, gSoundDirectory);
        tsbSize = gfx_decode_image_dispatch(p, buf + tqSize, 1, 0);
        if (tsbSize <= 0) {
            return -1;
        }
        stage_enemy_sound_bank_data(buf, tqSize, tsbSize);
        gEnemySoundLoadStep[0]++;
        break;
    case 1:
    case 2:
    case 3:
    /* Steps 1 to 4: step 1 loads the file of the first kind in the list, step 2 the second, and so on (nothing for an
       empty place). */
    case 4:
        type = types[gEnemySoundLoadStep[0] - 1];
        if (type == 0) {
            gEnemySoundLoadStep[0]++;
            break;
        }
        /* Choose the file's name: the second list for kinds 58 and up, one of two at random for kinds 2 to 4, else
           the kind's own file. */
        if (type >= 0x3A) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gEnemySoundFilesHigh[type]);
        } else if (type == 2) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gDogSoundFiles[random_number(1) & 1]);
        } else if (type == 3) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gEnemyType3SoundFiles[random_number(1) & 1]);
        } else if (type == 4) {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gRatSoundFiles[random_number(1) & 1]);
        } else {
            sprintf(name, gDirAndNameFmt, gSoundDirectory, gEnemySoundFiles[type].name);
        }
        /* Load it into the work memory, 16 KB (0x4000 bytes) in, and hand it to the sound player. */
        file = (u8 *)gOptions.workMemory + 0x4000;
        if (gfx_decode_image_dispatch(name, file, 1, 0) <= 0) {
            return -1;
        }
        flSndJointSet(file);
        gEnemySoundLoadStep[0]++;
        break;
    default:
        r = 1;
        break;
    }
    return r;
}
