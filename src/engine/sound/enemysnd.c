/* BOTH GAMES | engine > sound > enemysnd.c */
/* The enemy sound bank. Entering a room loads enemy.tq and enemy.tsb (the common enemy sounds), then the sound file
   of each of the room's (up to four) enemy types, one step a call: load_enemy_sounds_step does one step, and
   clear_enemy_sound_state starts over. The files are staged for the sound driver by stage_enemy_sound_bank_data
   (sebank.c). The file tables below are by enemy type. The types list uses 0 for "none", so its numbers
   are not known to be include/enums/enemy_type.h's (where 0 is the Licker); the case numbers stay as plain numbers. */
#include "common.h"
#include "options.h"
#include "enemy_sound_files.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "engine_sound_decls.h"

void flSndJointSet(u8 *snd);

/* Where the files are read to, as byte counts from the start of the work memory; each is rounded up to 64 bytes. */
#define ENEMY_SOUND_FILE_AREA 0x4000
#define ENEMY_SOUND_SEQUENCE_AREA 0x80000
#define ENEMY_SOUND_WAVE_AREA 0xC0000
#define ALIGN_64(address) (((u32)(address) + 0x3F) & ~0x3F)

/* Clears the enemy sound state table.
   Both games. */
void clear_enemy_sound_state(void) {
    memset(gEnemySoundLoadStep, 0, sizeof(gEnemySoundLoadStep));
}

/* Loads the sounds of the enemy types in types (four at most, 0 for none), one step a call: the common bank first.
   Returns 0 while there is more to do, 1 when done, -1 when a file is missing or there are no types.
   Both games. */
s32 load_enemy_sounds_step(u8 *types) {
    char name[256];
    s32 tsbSize;
    u32 type;
    s32 r = 0;
    char *p;
    s32 tqSize;
    u8 *buf;

    switch (gEnemySoundLoadStep[0]) {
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
    case 4:
        type = types[gEnemySoundLoadStep[0] - 1];
        if (type == 0) {
            gEnemySoundLoadStep[0]++;
            break;
        }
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
        buf = (u8 *)gOptions.workMemory + 0x4000;
        if (gfx_decode_image_dispatch(name, buf, 1, 0) <= 0) {
            return -1;
        }
        flSndJointSet(buf);
        gEnemySoundLoadStep[0]++;
        break;
    default:
        r = 1;
        break;
    }
    return r;
}
