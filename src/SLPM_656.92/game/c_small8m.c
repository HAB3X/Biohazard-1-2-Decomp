/* GAME.BIN (File 2): the two face flags a motion sets. */

#include "common.h"

/* The members of a character that the face flags use. */
typedef struct {
    u8 pad0[0xF4];
    u8 faceA;           /* 0xF4 */
    u8 faceB;           /* 0xF5 */
    u8 padF6[0x1E4 - 0xF6];
    f32 frame;          /* 0x1E4: the motion's frame */
    u8 pad1E8[0x1F2 - 0x1E8];
    u16 motion;         /* 0x1F2: the second motion's id */
} FaceView;

/* Sets the two face flags from the second motion: motions 0x64 to 0x6A turn A off and B on; so do 0x12C and 0x12D before
   frame 1 and 0x96 before frame 10, and they swap once past that frame; every other motion turns A on and B off. */
void func_005BA0A0(FaceView *o) {
    switch (o->motion) {
    case 0x96:
        if (o->frame < 10.0f) {
            o->faceA = 0;
            o->faceB = 1;
        } else {
            o->faceA = 1;
            o->faceB = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (o->frame < 1.0f) {
            o->faceA = 0;
            o->faceB = 1;
        } else {
            o->faceA = 1;
            o->faceB = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        o->faceA = 0;
        o->faceB = 1;
        break;
    default:
        o->faceA = 1;
        o->faceB = 0;
        break;
    }
}
