// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | engine > sound > sound_p.c */
/* Sound banks: Sound_StageBank copies a loaded .snd file's header and sample data into the staging areas that
   sebank.c's merge reads. The file's layout is described there.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/sound.c.
   Games: Both games.
   Versions: Japanese. */
/* The donor's names for symbols the game's lists name otherwise. */
#define gSndStageCount hdpack
#define Sound_StageBank flSndJointSet

#include "capcom/cse.h"
#include "capcom/syssettings.h"
#include "capcom/bgm.h"
#include "capcom/sound.h"
#include "capcom/display.h"
#include "capcom/engine_math.h"
#include "capcom/rand.h"
#include "collection_f2.h"
#include "engine_sound_decls.h"

typedef struct SndFile {
    u32 unk0[2];
    u32 headOffset;     /* 0x08: bank header (Head/Prog/Smpl/Vagi) */
    u32 headSize;       /* 0x0C */
    u32 bodyOffset;     /* 0x10: sample data */
    u32 bodySize;       /* 0x14 */
    u32 seOffset;       /* 0x18: SE table */
    u32 seSize;         /* 0x1C */
} SndFile;

extern s32 gSndStageCount;




/* Sound_StageBank: sets a loaded sound file aside to be joined with the others.

   A sound file (.snd) has a front part that describes its sounds and a body with the recorded sound itself. The game
   loads several and later merges them into one set (sebank.c). This copies the file's front part and body to the end
   of two holding areas, notes where the front part went, and counts one more file. In: file, the loaded sound file.

   In plain words: the sizes are given to the copy in a 64-bit form, because only that gives the game's own
   machine code.
   match: the sizes are passed as unsigned long (64 bits on this compiler), as if the original's memcpy took an
   unsigned long size (a size_t of that type); with the plain u32 the game's early read of headSize (through a0,
   before the parameter is copied to s0) comes one instruction late. Found by the permuter.
   Name: from Monster Hunter 2's decomp.

   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0018FAC0
// src: MH1 0x002162F0
void Sound_StageBank(SndFile *file) {
    u8 *head = gSndStageHeadBase + gSndStageHeadUsed;

    memcpy(head, (u8 *)file + file->headOffset, (unsigned long)file->headSize);
    gSndStageHeads[gSndStageCount] = head;
    memcpy(gSndStageBodyBase + gSndStageBodyUsed, (u8 *)file + file->bodyOffset, (unsigned long)file->bodySize);
    gSndStageHeadUsed += file->headSize;
    gSndStageBodyUsed += file->bodySize;
    gSndStageCount++;
}
