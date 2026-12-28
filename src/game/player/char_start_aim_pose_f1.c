// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > player > char_start_aim_pose_f1.c */
/* How File 1 starts the pose of the aim. */

#include "common.h"
#include "object.h"
#include "char_start_aim_pose_f1_decls.h"
#include "enums/condition.h"

/* Starts the pose of a character aiming (mode 0) or firing (mode 1) the weapon in hand: the level pose from the
   weapon's hold style, then on both layers the pose for the highest or the lowest aim, blended in by how far up or
   down the character aims. Two hold styles fire with one of three motions, at random.
   Runs when a character raises the weapon, aims or fires (aiming_and_firing.c).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Char_StartAimPose(DrawObjFull *o, u8 mode) {
    u16 hold;
    u16 idx;
    u8 cond;
    s32 pick;
    u8 down;
    MotionTrack *track;
    u16 i;
    u16 m;
    MotRefRaw *ref;
    s8 setNo;
    void *set;
    s16 frame1;
    s16 frame0;

    cond = o->condition;
    pick = random_number(1) % 3;
    if (o->status & 0x18) {
        cond = 3;
    }
    if (o->status & 0xA0) {
        cond = CONDITION_FINE;
    }
    hold = gWeapons[(u16)o->weaponKind].group;
    switch (mode) {
    case 0:
        Char_StartMotion(o, D_006F17B0[hold][2], 0.0f, 0.0f);
        break;
    case 1:
        switch (hold) {
        case 8:
            Char_StartMotion(o, D_006F1950[pick * 3 + 1], 0.0f, 0.0f);
            break;
        case 9:
            Char_StartMotion(o, D_006F1962[pick * 3 + 1], 0.0f, 0.0f);
            break;
        default:
            Char_StartMotion(o, D_006F17B0[hold][6], 0.0f, 0.0f);
            break;
        }
        break;
    }
    down = 0;
    for (i = 0; i < (u8)o->layerCount; i++) {
        track = &o->motionTracks[i];
        *(Vec3 *)&o->unk4F0[0xC] = *(Vec3 *)o->rootMove;
        track->event |= 8;
        track->unk18 = 2;
        *(f32 *)&track->unk10 = 0.0f;
        track->weight = (f32)(o->aimPitchAdd + o->aimPitch) / 8192.0f;
        if (track->weight < 0.0f) {
            track->weight *= -1.0f;
            down = 1;
        }
        track->weight = 1.0f - (track->weight > 1.0f ? 1.0f : track->weight);
    }
    switch (mode) {
    case 0:
        idx = D_006F17B0[hold][down ? 3 : 1];
        break;
    case 1:
        switch (hold) {
        case 8:
            idx = D_006F1950[pick * 3 + (down ? 2 : 0)];
            break;
        case 9:
            idx = D_006F1962[pick * 3 + (down ? 2 : 0)];
            break;
        default:
            idx = D_006F17B0[hold][down ? 7 : 5];
            break;
        }
        break;
    }
    m = D_006F2250[idx & 0xFFF][cond];
    ref = &D_006F2780[m];
    setNo = (ref->setByte & 0xF0) >> 4;
    if (setNo == 15) {
        ref = &D_006F2780[ref->frame0 + o->character];
        setNo = (ref->setByte & 0xF0) >> 4;
    }
    frame1 = ref->frame1 & 0xFFF;
    frame0 = ref->frame0 & 0xFFF;
    set = Char_GetMotionSet(o, setNo);
    Actor_StartTrackOfBank(0.0f, o, set, frame1, 1, 1);
    Actor_StartTrackOfBank(0.0f, o, set, frame0, 0, 1);
    Actor_BlendTracks(o, 1, o->motionTracks[1].weight, 1.0f - o->motionTracks[1].weight);
    Actor_BlendTracks(o, 0, o->motionTracks[0].weight, 1.0f - o->motionTracks[0].weight);
}
