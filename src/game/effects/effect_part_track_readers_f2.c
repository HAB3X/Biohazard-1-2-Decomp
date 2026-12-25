/* FILE 2 ONLY | game > effects > effect_part_track_readers_f2.c */
/* Effects (File 2): reading a part's size, angles and position from its animation tracks.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "effect_parts.h"

#ifdef NON_MATCHING   /* 96 words: the original writes out the angle conversion and the division in each case */
/* One animation channel of a track: where its keys are, how many and which quantity it drives. */
typedef struct SceneTrack {
    s32 keys; /* 0x00: where its keys start, counted in bytes from the start of the animation file */
    s16 count; /* 0x04 */
    s16 channel; /* 0x06: 0 to 2 scale, 3 to 5 angles, 6 to 8 position */
} SceneTrack;

/* A part's tracks: where their channels start (counted in bytes from the start of the animation file) and how many
   there are. */
typedef struct SceneTrackSet {
    s32 tracks; /* 0x00 */
    u8 pad04[3];
    u8 count; /* 0x07 */
} SceneTrackSet;

/* What a part's tracks give: where it is, how big it is and how it is turned. */
typedef struct PieceChannels {
    f32 unk0[3]; /* 0x00: position (channels 6 to 8) */
    f32 unkC[3]; /* 0x0C: scale (channels 0 to 2) */
    s16 angle[3]; /* 0x18: channels 3 to 5, in 1/65536 of a turn */
} PieceChannels;

/* An effect, as the function that builds its parts reads it. */
typedef struct SceneObject {
    u8 pad000[0x10];
    s16 frame; /* 0x010 */
    u8 pad012[0x1F4 - 0x12];
    u8 *animation; /* 0x1F4: its animation block; the animation file starts at the pointer at 0x1C */
} SceneObject;


/* Reads where an effect's part is at the effect's frame. A part's animation is stored as tracks: group picks a set of
   tracks in the effect's animation file and sub one track in it. A track has up to nine channels, each a list of key
   frames for one number: 0-2 the size along each of the three directions, 3-5 the three angles, 6-8 the place. For
   each channel it reads the value at this frame. Size and place are the value over 16 (game units for the place). An
   angle is stored in 16384ths of a turn: times 0.021972656 (360/16384) turns it into degrees, and then into the game's
   angle units (65536 a full turn). The part placers (Effect_SamplePartPose, Eff_SampleChildTrack) call it each frame.
   Not finished: a draft that behaves the same but does not rebuild the original yet, so the game uses the original's
   code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Effect_SampleTrackPose(SceneObject *obj, PieceChannels *out,
    u32 group, s32 sub) {
    u8 *file = *(u8 **)(obj->animation + 0x1C);
    SceneTrackSet *set = (SceneTrackSet *)(file + *(s32 *)(file + (group & 0xFFFF) * 0x14) + sub * 8);
    SceneTrack *track = (SceneTrack *)(file + set->tracks);
    s32 i;

    for (i = 0; i < set->count; i++, track++) {
        LightKey *keys = (LightKey *)(file + track->keys);

        switch (track->channel) {
        case 0:
            out->unkC[0] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 1:
            out->unkC[1] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 2:
            out->unkC[2] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 3:
            out->angle[0] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 4:
            out->angle[1] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 5:
            out->angle[2] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 6:
            out->unk0[0] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 7:
            out->unk0[1] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 8:
            out->unk0[2] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        }
    }
}
#endif
