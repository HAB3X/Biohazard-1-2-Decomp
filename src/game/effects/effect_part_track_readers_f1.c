/* FILE 1 ONLY | game > effects > effect_part_track_readers_f1.c */
/* Effects (File 1): reading a part's size, angles and position from its animation tracks.
   Games: File 1 only.
   Versions: Japanese. */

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

/* Reads where an effect's part is at the effect's frame: for each channel of track index of group, its size or
   position (the key's value over 16, game units for the position) or its angle (0x10000 a full turn). The part
   placers (Effect_SamplePartPose, Eff_SampleChildTrack) call it each frame.
   Not finished: a draft that behaves the same but does not rebuild the original yet, so the game uses the original's
   code.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
#ifdef NON_MATCHING   /* 72 words: the original converts each of the three angles with its own unsigned conversion */
void Effect_SampleTrackPose(JointProgram *p, PieceChannels *out,
    u16 group, s32 index) {
    u8 *base = (u8 *)p->tracks[28 / 4];
    u8 *track = base + *(s32 *)(base + group * 20) + index * 8;
    TrackChannel *ch = (TrackChannel *)(base + *(s32 *)track);
    s32 i;

    for (i = 0; i < track[7]; i++, ch++) {
        f32 v;
        s32 angle;

        if ((u16)ch->kind > 8) {
            continue;
        }
        v = Key_Interpolate((LightKey *)(base + ch->keys), p->frame, ch->count);
        switch (ch->kind) {
        case 0:
            out->scale[0] = v / 16.0f;
            break;
        case 1:
            out->scale[1] = v / 16.0f;
            break;
        case 2:
            out->scale[2] = v / 16.0f;
            break;
        case 3:
            out->angle[0] = (u32)(0.5f + 65536.0f * (0.02197265625f * v) / 360.0f);
            break;
        case 4:
            out->angle[1] = (u32)(0.5f + 65536.0f * (0.02197265625f * v) / 360.0f);
            break;
        case 5:
            out->angle[2] = (u32)(0.5f + 65536.0f * (0.02197265625f * v) / 360.0f);
            break;
        case 6:
            out->translation[0] = v / 16.0f;
            break;
        case 7:
            out->translation[1] = v / 16.0f;
            break;
        case 8:
            out->translation[2] = v / 16.0f;
            break;
        }
    }
}
#endif
