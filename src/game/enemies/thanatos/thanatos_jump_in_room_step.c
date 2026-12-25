/* BOTH GAMES | game > enemies > thanatos > thanatos_jump_in_room_step.c */
/* A jump step (act[2] 0xFF, 0 to 5): starts motion 0xE, and in room 0x50 or 0x56 leaps forward (15 or 8 units a
   frame, 24 or 20 up, slowed by 4 or 3 a frame) until it lands on its floor, plays motion 0xF and puts effect 0x81
   on its matrix, then hands over to Thanatos_ChooseNext when the motion says so. */

#include "thanatos_jump_in_room_step_decls.h"

/* A jump step (act[2] 0xFF, 0 to 5): starts motion 0xE, and in room 0x50 or 0x56 leaps forward (15 or 8 game units a
   frame, 24 or 20 up, slowed by 4 or 3 a frame) until it lands on its floor, plays motion 0xF and puts effect 0x81
   on its matrix, then hands over to Thanatos_ChooseNext when the motion says so. Nothing in the game points at it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_JumpInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_00707EE8[0] != (u16)t->layers[0].motion) {
            Thanatos_SetMotion(t, 0xE, 0, 0.0f, 20.0f);
        }
        in.x = 0.0f;
        in.y = 0.0f;
        switch (t->room) {
#ifdef VERSION_F2
        case 4:
#endif
        case 0x50:
            in.z = 15.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 24.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -4.0f;
            t->accel[2] = -0.0f;
            break;
        case 0x56:
            in.z = 8.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 20.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -3.0f;
            t->accel[2] = -0.0f;
            break;
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[0] += JUMP_RAW(t)[1];
        JUMP(t)[0] += t->accel[0];
        t->pos[2] += JUMP_RAW(t)[3];
        JUMP(t)[2] += t->accel[2];
        if (JUMP(t)[1] < 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->noFloor = 1; /* it is not put on the floor */
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[2] += JUMP_RAW(t)[3];
        if (t->pos[1] < t->floorY) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = t->floorY;
            Thanatos_SetMotion(t, 0xF, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
        }
        break;
    case 4:
        t->act[2]++; /* on to the next piece */
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

#ifdef VERSION_F2
/* As Thanatos_JumpInRoomStep with a higher jump: 45 or 55 up at first (by the step of its route, 0xD88), falling 3 a
   frame, and it holds its pose as it lands.
   File 2 only. */
void Thanatos_JumpHigherInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    case 0:
        t->act[2] = 1;
        if (D_00707EE8[0] != (u16)t->layers[0].motion) {
            Thanatos_SetMotion(t, 0xE, 0, 0.0f, 20.0f);
        }
        in.x = 0.0f;
        in.y = 0.0f;
        switch (t->room) {
        case 4:
        case 0x50:
            in.z = 15.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            if (((ThanatosJumpView *)t)->routeNode == 0x16) {
                *(Vec3 *)JUMP(t) = out;
                JUMP(t)[1] = 45.0f;
                t->accel[0] = -0.0f;
                t->accel[1] = -3.0f;
                t->accel[2] = -0.0f;
            } else {
                *(Vec3 *)JUMP(t) = out;
                JUMP(t)[1] = 55.0f;
                t->accel[0] = -0.0f;
                t->accel[1] = -3.0f;
                t->accel[2] = -0.0f;
            }
            break;
        case 0x56:
            in.z = 7.0f;
            Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], &m);
            flvecApplyMat33(&out, &in, &m);
            *(Vec3 *)JUMP(t) = out;
            JUMP(t)[1] = 55.0f;
            t->accel[0] = -0.0f;
            t->accel[1] = -3.0f;
            t->accel[2] = -0.0f;
            break;
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f);
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[0] += JUMP_RAW(t)[1];
        JUMP(t)[0] += t->accel[0];
        t->pos[2] += JUMP_RAW(t)[3];
        JUMP(t)[2] += t->accel[2];
        if (JUMP(t)[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 3:
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += JUMP_RAW(t)[2];
        JUMP(t)[1] += t->accel[1];
        t->pos[2] += JUMP_RAW(t)[3];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            Thanatos_SetMotion(t, 0xF, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(t);
        }
        break;
    case 4:
        t->act[2]++;
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
}
#endif
