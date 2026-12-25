/* FILE 1 ONLY | game > effects > effect_part_track_readers_f1.c */
/* Effects (File 1): reading a part's size, angles and position from its animation tracks.
   Games: File 1 only.
   Versions: Japanese.
   Includes enemy code matched by zm2283145. */

#include "common.h"
#include "game_effects_types.h"
#include "game_types.h"
#include "effect_parts.h"

/* What a part's tracks give: where it is, how big it is and how it is turned. */
typedef struct {
    f32 translation[3];
    f32 scale[3];
    s16 angle[4];
} PieceChannels;

/* An effect, as the function that builds its parts reads it. */


/* One animation channel of a track: where its keys are, how many and which quantity it drives. */

/* Reads where an effect's part is at the effect's frame. A part's animation is stored as tracks: group picks a set of
   tracks in the effect's animation file and index one track in it. A track has up to nine channels, each a list of
   key frames for one number: 0-2 the size along each of the three directions, 3-5 the three angles, 6-8 the place.
   For each channel it reads the value at this frame. Size and place are the value over 16 (game units for the place).
   An angle is stored in 16384ths of a turn: times 0.02197265625 (360/16384) turns it into degrees, and then into the
   game's angle units (65536 a full turn). The part placers (Effect_SamplePartPose, Eff_SampleChildTrack) call it each
   frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SampleTrackPose(JointProgram *p, PieceChannels *out, u16 group, s32 index) {
    u8 *base = (u8 *)p->tracks[28 / 4];
    u8 *track = base + *(s32 *)(base + group * 20);
    TrackChannel *ch;
    u8 *keys;
    s32 i;

    track += index * 8;
    ch = (TrackChannel *)(base + *(s32 *)track);
    for (i = 0; i < track[7]; i++, ch++) {
        keys = base + ch->keys;
        switch (ch->kind) {
        case 0:
            out->scale[0] = Key_Interpolate((LightKey *)keys, p->frame, ch->count) / 16.0f;
            break;
        case 1:
            out->scale[1] = Key_Interpolate((LightKey *)keys, p->frame, ch->count) / 16.0f;
            break;
        case 2:
            out->scale[2] = Key_Interpolate((LightKey *)keys, p->frame, ch->count) / 16.0f;
            break;
        case 3:
            out->angle[0] =
                (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate((LightKey *)keys, p->frame,
                                                                                ch->count)) / 360.0f);
            break;
        case 4:
            out->angle[1] =
                (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate((LightKey *)keys, p->frame,
                                                                                ch->count)) / 360.0f);
            break;
        case 5:
            out->angle[2] =
                (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate((LightKey *)keys, p->frame,
                                                                                ch->count)) / 360.0f);
            break;
        case 6:
            out->translation[0] = Key_Interpolate((LightKey *)keys, p->frame, ch->count) / 16.0f;
            break;
        case 7:
            out->translation[1] = Key_Interpolate((LightKey *)keys, p->frame, ch->count) / 16.0f;
            break;
        case 8:
            out->translation[2] = Key_Interpolate((LightKey *)keys, p->frame, ch->count) / 16.0f;
            break;
        }
    }
}
