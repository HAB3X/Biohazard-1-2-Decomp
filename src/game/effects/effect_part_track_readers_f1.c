/* FILE 1 ONLY | game > effects > effect_part_track_readers_f1.c */
/* Effects (File 1): reading a part's size, angles and position from its animation tracks.
   Games: File 1 only.
   Versions: Japanese.
   Includes enemy code matched by zm2283145. */

#include "common.h"
#include "effect_child_pose.h"
#include "effect_table.h"
#include "game_effects_types.h"

/* Reads where an effect's part is at the effect's frame. A part's animation is stored as tracks: group picks a set of
   tracks in the effect's animation file and index one track in it. A track has up to nine channels, each a list of
   key frames for one number: the size along each of the three directions, the three angles, and the place. For each
   channel it reads the value at this frame. Size and place are the value over 16 (game units for the place). An angle
   is stored in 16384ths of a turn: times 0.02197265625 (360/16384) turns it into degrees, and then into the game's
   angle units (65536 a full turn). The part placers (Effect_SamplePartPose, Eff_SampleChildTrack) call it each frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Effect_SampleTrackPose(Obj250L *e, SampledXform *out, u16 group, s32 index) {
    u8 *data = (u8 *)((EffectBank *)e->unk1F4)->definitions;
    EffectPartTrack *track = (EffectPartTrack *)(data + ((EffectDefinition *)data)[group].parts);
    TrackChannel *channel;
    LightKey *keys;
    s32 i;

    track += index;
    channel = (TrackChannel *)(data + track->channels);
    for (i = 0; i < track->channelCount; i++, channel++) {
        keys = (LightKey *)(data + channel->keys);
        switch (channel->kind) {
        case EFFECT_CHANNEL_SIZE_X:
            out->scale.x = Key_Interpolate(keys, e->timer2, channel->count) / 16.0f;
            break;
        case EFFECT_CHANNEL_SIZE_Y:
            out->scale.y = Key_Interpolate(keys, e->timer2, channel->count) / 16.0f;
            break;
        case EFFECT_CHANNEL_SIZE_Z:
            out->scale.z = Key_Interpolate(keys, e->timer2, channel->count) / 16.0f;
            break;
        case EFFECT_CHANNEL_ANGLE_X:
            out->rot.x = (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate(keys, e->timer2,
                                                                               channel->count)) / 360.0f);
            break;
        case EFFECT_CHANNEL_ANGLE_Y:
            out->rot.y = (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate(keys, e->timer2,
                                                                               channel->count)) / 360.0f);
            break;
        case EFFECT_CHANNEL_ANGLE_Z:
            out->rot.z = (u32)(0.5f + 65536.0f * (0.02197265625f * Key_Interpolate(keys, e->timer2,
                                                                               channel->count)) / 360.0f);
            break;
        case EFFECT_CHANNEL_PLACE_X:
            out->trans.x = Key_Interpolate(keys, e->timer2, channel->count) / 16.0f;
            break;
        case EFFECT_CHANNEL_PLACE_Y:
            out->trans.y = Key_Interpolate(keys, e->timer2, channel->count) / 16.0f;
            break;
        case EFFECT_CHANNEL_PLACE_Z:
            out->trans.z = Key_Interpolate(keys, e->timer2, channel->count) / 16.0f;
            break;
        }
    }
}
