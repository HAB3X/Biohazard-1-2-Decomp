/* BOTH GAMES | game > enemies > thanatos > thanatos_jump_in_room_step.c */
/* A jump step (act[2] 0xFF, 0 to 5): starts motion 0xE, and in room 0x50 or 0x56 leaps forward (15 or 8 units a
   frame, 24 or 20 up, slowed by 4 or 3 a frame) until it lands on its floor, plays motion 0xF and puts effect 0x81
   on its matrix, then hands over to Thanatos_ChooseNext when the motion says so. */

#include "thanatos_jump_in_room_step_decls.h"

/* Action 7, step 1: Thanatos jumps to another level of the room to reach its target.

   What the player sees: it crouches (motion 0xE), leaps off at frame 36 of that motion (just over a second in),
   flies across and lands (motion 0xF) with a burst of dust or debris (effect 0x81, at its feet), then picks what to
   do next. In room 80 (0x50) it leaps 15 game units a frame forward and 24 up, gravity taking 4 a frame; in room 86
   (0x56) 8 forward and 20 up, gravity 3.
   Runs every frame it is in action 7, step 1: entry 1 of the table D_0023B290 (Thanatos_RunTargetAction) points at
   it; func_006C0840 starts it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_JumpInRoomStep(Thing *t) {
    Mat44 m;
    Vec3 out;
    Vec3 in;

    switch (t->act[2]) {
    /* Piece 0xFF: started by its pickers: tell the other machines (event 0x40), then run on into piece 0. */
    case 0xFF:
        t->tellOthers = 0x40;
        /* fall through */
    /* Piece 0: crouch (motion 0xE, unless it already plays the motion in D_00707EE8) and work out the leap: its
       forward speed turned to the way it faces, its upward speed, and gravity in accel. */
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
    /* Piece 1: wait for frame 36 of the crouch, when it leaves the ground. */
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 36.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    /* Piece 2: rising: move by the leap each frame (walls do not stop it) while gravity slows the climb; once it
       starts to come down, go on. */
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
    /* Piece 3: falling (now only up-and-down and forward); below its floor, stand on it and start landing
       (motion 0xF). */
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
    /* Piece 4: the landing's effect (number 0x81), placed where it stands; then on into piece 5. */
    case 4:
        t->act[2]++; /* on to the next piece */
        Effect_SpawnWithCounter(0x81, t->mtx, NULL, 0);
        /* fall through */
    /* Piece 5: at the landing's 0x40 event mark (where the motion may end), choose what to do next. */
    case 5:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            Thanatos_ChooseNext(t);
        }
        break;
    }
}

/* As Thanatos_JumpInRoomStep with a higher jump: 45 or 55 up at first (45 when its route point is 0x16), falling 3 a
   frame, and it holds its pose as it lands.
   Runs every frame it is in action 7, step 0: entry 0 of the table D_0023B290 (Thanatos_RunTargetAction) points at it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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
#ifdef VERSION_F2
        case 4: /* File 2: room 4 as room 0x50 */
#endif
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
