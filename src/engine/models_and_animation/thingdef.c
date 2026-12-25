/* BOTH GAMES | engine > models and animation > thingdef.c */
/* Two small readers of a thing's entry in its kind's table (its thing definition: the fixed details of one kind of
   enemy or object), then most of the file: the room's own sounds (up to four, such as a machine's hum, a fire or an
   alarm) and the room's reverb (the echo that makes a hall sound big). The sounds are set up from the room's data when
   it loads, run once a frame, and ended when the player leaves the room. The file's name covers only the two readers;
   the sound code sits here because it follows them in the program.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "engine_sound_decls.h"

/* The room's sounds (up to 4, from the room data) and its reverb. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1;            /* 0x01 */
    u16 unk2;           /* 0x02: 0x8000 loops */
    u16 unk4;           /* 0x04: & 0xF its kind */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u8 unk14[0x1C - 0x14];
} RoomSoundDef;         /* 0x1C */

typedef struct RoomSound {
    s8 active;          /* 0x00 */
    s8 loop;            /* 0x01 */
    s8 unk2;            /* 0x02 */
    s8 kind;            /* 0x03 */
    s8 unk4[4];         /* 0x04 */
    u8 unk8[0x24 - 8];
    RoomSoundDef *def;  /* 0x24 */
    void (*fn)(struct RoomSound *s); /* 0x28: per kind */
    f32 pos[3];         /* 0x2C */
    s16 unk38;          /* 0x38 */
    u8 unk3A[2];
} RoomSound;            /* 0x3C */

extern RoomSound gRoomSounds[4];

/* The sound work (Work3941A0): the room's sounds and reverb. */
typedef struct {
    u8 unk0[0xD00];
    RoomSoundDef amb[4];    /* 0xD00 */
    u8 unkD70[3];
    u8 reverbDelay;         /* 0xD73 */
    s32 reverbDepth;        /* 0xD74: 0: 0x300 */
    u8 reverbFeedback;      /* 0xD78 */
} SoundWork;

extern SoundWork D_003941A0;
#ifdef VERSION_F2   /* File 2's names: the sound work is inside D_395890 */
#define D_003941A0 (*(SoundWork *)D_395890)
#define init_room_sound_records_and_cue func_001B8E30
#define D_002170D0 D_0021C9A0
extern u8 D_395890[];
#endif
extern void (*D_002170D0[])(RoomSound *s);
s32 copy_sound_source_position(void *obj, f32 *pos);

/* Answers 1 when byte 6 of the thing's definition is set, else 0. Runs when a room's enemies are put in place
   (Placement_CreateRoomEnemies): for zombies and the two crowd types, the answer picks which run of group numbers the
   enemy joins (0: the run from 2 up; 1: the run from 33 up). What the two runs change in play is not known yet.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 test_thing_def_flag_nonzero(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].unk6 != 0;
}

/* Answers the variant byte of the thing's definition (which look or kind of that enemy it is). The code that puts a
   room's enemies in place (Placement_CreateRoomEnemies) reads it.
   Runs when a room's enemies are put in place.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 read_thing_variant_signed(Thing *t) {
    return gThingKinds[t->kind].defs[t->def].variant;
}

/* Sets up the room's sounds (up to four, from the room's data) and its reverb, as the room finishes loading
   (Room_FinishLoading); you then hear the room's hum, fire or alarm. Each sound in use gets its kind (a number from 0
   to 15 kept in the definition's unk4) and the function that runs that kind each frame. The game stops dead (it waits
   for ever) when a kind has no function, which points to bad room data. Answers 0.
   Name: worked out from what it does (first given by a fan's label list).

   How the games differ: File 2 leaves out the sounds marked to loop (the 0x8000 switch in the sound number).

   Games: Both games.
   Versions: Japanese. */
s32 init_room_sound_records_and_cue(void) {
    RoomSound *s;
    RoomSoundDef *d;
    s32 depth;
    s32 i;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        d = &D_003941A0.amb[i];
        /* Start each place empty (unk4: four values, their use not known yet), then take the room's sound when it
           has one. */
        s->active = 0;
        s->unk4[3] = 0;
        s->unk4[2] = 0;
        s->unk4[1] = 0;
        s->unk4[0] = 0;
#ifdef VERSION_F2   /* File 2 leaves out the sounds whose 0x8000 bit is set */
        if (!(d->unk2 & 0x8000) && d->used != 0) {
#else
        if (d->used != 0) {
#endif
            s->active = 1;
            s->loop = (d->unk2 & 0x8000) != 0;
            s->unk2 = d->unk2;
            s->kind = d->unk4 & 0xF; /* the kind, 0 to 15, kept in part of unk4 */
            s->def = d;
            /* The function for this kind of sound; the place it sounds from is copied from the room's data. */
            s->fn = D_002170D0[s->kind];
            s->unk38 = d->unk1;
            *(Vec3 *)s->pos = *(Vec3 *)d->pos;
            /* No function for this kind: stop here for good (bad room data). */
            if (s->fn == NULL) {
                for (;;) {
                }
            }
        }
    }
    /* The room's reverb on the second sound core (core 1), reverb kind 4 of the sound chip's built-in kinds: its depth
       (768, 0x300, on the chip's own scale, when the room gives none), delay and feedback (how long and how strong the
       echo is). */
    depth = D_003941A0.reverbDepth;
    if (depth == 0) {
        depth = 0x300;
    }
    flSndSetRev(1, 4, depth, D_003941A0.reverbDelay, D_003941A0.reverbFeedback);
    return 0;
}

/* Each frame while the game plays (Game_UpdateFrame): runs the function of each of the room's sounds that is going.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void service_active_room_sounds(void) {
    RoomSound *s;
    s32 i;

    for (s = gRoomSounds, i = 0; i < 4; i++, s++) {
        if (s->active != 0) {
            s->fn(s);
        }
    }
}

/* Clears one room sound's record (60 bytes). The sound code (service_room_sound_retrigger) uses it when a sound ends.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void clear_one_room_sound_work_record(void *p) {
    memset(p, 0, sizeof(RoomSound));
}

/* As the player leaves a room (a room change or a message scene, GamePhase_ChangeRoom and GamePhase_PlayMessage):
   each of the room's sounds that is going and does not loop gets its ending played, from where it is; then all four
   are forgotten, so the next room starts silent.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void RoomSounds_EndAndClear(void) {
    f32 pos[4];     /* where a moving sound source is right now */
    s32 i;
    RoomSound *s;
    s32 k;

    for (i = 0; i < 4; i++) {
        s = &gRoomSounds[i];
        /* Only sounds that are going and are not loops have an ending to play. */
        if (s->active != 0 && s->loop == 0) {
            /* Ask for the ending (the sound after the room sound's own number, in sound bank 2), heard from where the
               sound is. Kind 0 is a sound with a fixed place: the place in its definition if it has one, else its
               own. Kind 2 is tied
               to a thing that can move: use where that thing is now, or no place if it cannot be found. Other
               kinds have no ending. */
            k = s->kind;
            if (k == 0) {
                if (s->def != NULL) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, s->def->pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, s->pos, 1, 0, 0);
                }
            } else if ((s8)k == 2) {
                if (copy_sound_source_position(s->def, pos) != 0) {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, pos, 1, 0, 0);
                } else {
                    attenuate_spatial_sound_and_request(2, s->unk2 + 1, 0, NULL, 1, 0, 0);
                }
            }
        }
    }
    /* Forget all four. */
    memset(gRoomSounds, 0, sizeof(gRoomSounds));
}

/* Copies where an object is into pos, for a sound that follows it: the position of a player (type 0), NPC (1), enemy
   (2), type 3 or type 9 (the thing of an item), and for type 5 a place kept 112 bytes (0x70) into it, inside its world
   matrix. Types 3 and 5 are not identified yet. Answers 1, or 0 for any other type (pos is then all zeros). The room
   sound code uses it every frame to play a sound from a moving thing, and when the room's sounds end.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 copy_sound_source_position(void *obj, f32 *pos) {
    DrawObjFull *o = obj;
    s32 found = 1;

    switch (o->type) {
    case 0:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 1:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 2:
    case 3:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 5:
        *(Vec3 *)pos = *(Vec3 *)((u8 *)o + 0x70);
        break;
    case 9:
        *(Vec3 *)pos = *(Vec3 *)o->pos;
        break;
    case 4:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    default:
        pos[2] = 0.0f;
        pos[1] = 0.0f;
        pos[0] = 0.0f;
        found = 0;
        break;
    }
    return found;
}
