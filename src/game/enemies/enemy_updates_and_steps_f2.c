// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_updates_and_steps_f2.c */
/* Per-frame updates and single steps of several of File 2's enemies. */

#include "common.h"
#include "enums/floor_kind.h"
#include "enemy_updates_and_steps_f2.h"

/* Whether event flag n is set.
   File 2 only. */
static inline s32 EvFlag_IsSet(s32 n) {
    u32 word = gEventFlags[n >> 5];

    return word & (1 << (n & 0x1F));
}

/* Updates enemies of types 11 and 14, which cannot be hurt: one motion runs on, a random one of eight is mixed in and
   out.
   Runs as entries 8 and 11 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy11_Update(ActorF2 *o) {
    StartFrames start = D_00249C78;
    IdleMotions idle = D_00249C80;
    MainMotions motion = D_00249C88;

    o->moveFlags = 0x17;
    o->noHitTimer = 0xFF;
    o->noFloor = 1;
    o->enemyFlags |= 0x309;
    if (o->timer0 > 0) {
        o->timer0--;
        o->moveScale = 3.0f;
    } else {
        o->moveScale = 1.0f;
    }
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        o->castsShadow = 0;
        if (o->unk4 == 3) {
            o->rot[2] = 0xE38;
        }
        Char_StartMotionOnTrack((DrawObjFull *)o, motion.byVariant[o->unk4], 0, 0, (f32)(u32)start.byVariant[o->unk4]);
        Char_StartMotionOnTrack((DrawObjFull *)o, idle.any[random_number(1) & 7], 0, 1, 0.0f);
        o->unkC5C = 0.001f;
        o->unkC58 = 1.0f - o->unkC5C;
        Actor_BlendTracks((DrawObjFull *)o, 0, o->moveScale, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        Actor_AdvanceTrackAndEvaluate((DrawObjFull *)o, 0, o->moveScale, 0);
        if (Actor_AdvanceTrackAndEvaluate((DrawObjFull *)o, 0, o->moveScale, 1)) {
            Char_StartMotionOnTrack((DrawObjFull *)o, idle.any[random_number(1) & 7], 0, 1, 0.0f);
            Actor_BlendTracks((DrawObjFull *)o, 0, o->unkC58, 1.0f - o->unkC58);
            break;
        }
        o->unkC58 -= o->unkC5C;
        if (o->unkC58 > 1.0f) {
            o->unkC5C *= -1.0f;
        }
        if (o->unkC58 < 0.0f) {
            o->unkC5C *= -1.0f;
        }
        Actor_BlendTracks((DrawObjFull *)o, 0, o->unkC58, 1.0f - o->unkC58);
        break;
    }
}

/* Updates Thanatos: his target, hits, step and parts, how he moves, and his breath every half second.
   Runs as entry 28 of the table that Placement_CreateRoomEnemies reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Thanatos_Update(ActorF2 *o) {
    BreathWait *w = (BreathWait *)o;

    if (o->def != 0) {
        Thanatos_UpdateScripted(o);
        return;
    }
    if (o->room != D_0071A052[o->set].v) {
        o->act[0] = 10;
    }
    D_0024B264 = o->target;
    count_frames_in_same_cell(o);
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(Turn4 *)o->prevRot = *(Turn4 *)o->rot;
    o->moveFlags = 0x10;
    o->unkC54 = 0;
    o->enemyFlags &= ~0x201;
    o->noHitTimer = 0;
    o->noFloor = 0;
    o->unkC9E = 0;
    D_0024B250 = 0;
    o->rootMove[0] = o->rootMove[1] = o->rootMove[2] = 0.0f;
    if ((D_0024B264 = o->target) != NULL) {
        o->targetDist = Enemy_GetPlayerDistance((Thing *)o, (s8)D_0024B264->kind);
    }
    if (o->act[0] != 3 && o->act[0] != 4 && o->act[0] != 10) {
        Enemy_UpdatePlayerInterest((Thing *)o, o->unkBE4, o->unkCA8, o->unkBE8, 0);
    }
    if (o->act[0] != 0 && o->act[0] != 4 && (u8)o->hitPending != 0) {
        Thanatos_TakeHit(o);
    }
    if (o->act[0] != 3) {
        Enemy_DecayKnockDown(o);
    }
    Thanatos_CountTargetApartFrames(o, o->targetIndex);
    if (o->act[0] != 0) {
        Enemy_SendScenarioMessageOnce(o, 0);
    }
    Enemy_DecayKnockDown(o);
    D_0074C830[o->act[0]](o);
    Thanatos_ShowModelParts(o);
    if (o->unkC9E == 0) {
        if (D_0024B250 != 0) {
            Actor_MoveByMotionStep(o);
        } else {
            Char_RotatedDisplacement(o);
        }
    } else {
        memset(o->velocity, 0, 12);
    }
    if (o->act[0] != 10) {
        if (--w->breath <= 0) {
            w->breath = 30;
            request_spatial_actor_sound_bank12(o, 6, 0);
        }
    }
    Thanatos_TurnHeadToTarget(o, 0);
    Enemy_AddToHittableList(o);
    if (o->act[0] != 0 && o->act[0] != 10 && Enemy_IsSetInOtherRoom(o) != 0) {
        Thanatos_Hide(o);
        return;
    }
    o->unkBCC = o->unkC54;
    Enemy_SendChangedMessage(o, (s8)o->unkC54);
}

/* Enemy type 48 comes to between 50 and 100 units above the floor and drifts ahead, spinning at one speed and then at
   another, until its flag is set.
   Runs as entry 0 of the table that Enemy_UpdateTouchSounds reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy48_StepSpinAndDrift(ActorF2 *o) {
    Vec3 way;

    switch (o->act[2]) {
    case 0:
        o->unk9A = 0x1000;
        o->timer0 = (u16)random_number(1) % 8;
        o->timer1 = 0;
        if (100.0f + o->floorY < o->pos[1]) {
            o->act[2]++;
            o->unkD0 = -8.0f;
        } else if (!(50.0f + o->floorY <= o->pos[1])) {
            o->act[2]++;
            o->unkD0 = 8.0f;
        } else {
            o->act[2] += 2;
        }
        Enemy_PlayOrContinueMotion(o, 0);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        Actor_AdvanceMotionTracks(o, 1.0f);
        o->pos[1] += o->unkD0;
        if (!(100.0f + o->floorY < o->pos[1]) && 50.0f + o->floorY <= o->pos[1]) {
            o->act[2]++;
        }
    case 2:
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->timer1 == 0) {
            o->rot[1] += o->unk9A;
            if (--o->timer0 <= 0) {
                o->timer1 = 1;
                o->timer0 = 8;
            }
        } else {
            o->rot[1] += 0x2000;
            if (--o->timer0 <= 0) {
                o->timer1 = 0;
                o->timer0 = (u16)random_number(1) % 8;
            }
        }
        way = D_0074E958;
        flvecRotY(&way, D_0024928C * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        o->pos[0] += way.x;
        o->pos[2] += way.z;
        if (gEventFlags[2] & 0x200000) {
            Enemy_SwitchAction(o, 1, 2);
        }
        break;
    }
}

/* Lunges at the nearer one of two spots, faces its target there as far as the place allows, and grabs whom it touches
   on the way.
   Runs as entry 3 of the table that func_0058C570 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy16_StepLungeToBank(ActorF2 *o) {
    TurnLimits lim;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    s16 turn;
    ActorF2 *who;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        x0 = 5342 - o->pos[0];
        z0 = 4238 - o->pos[2];
        x1 = 6460 - o->pos[0];
        z1 = 3726 - o->pos[2];
        if (Math_SafeSqrt(x0 * x0 + z0 * z0) < 400.0f) {
            o->unkD18 = x0;
            o->unkD20[0] = z0;
            o->act[3] = 0;
        } else if (Math_SafeSqrt(x1 * x1 + z1 * z1) < 400.0f) {
            o->unkD18 = x1;
            o->unkD20[0] = z1;
            o->act[3] = 1;
        } else {
            Enemy16_ChooseStep(o);
            break;
        }
        Char_StartMotionIfNew((DrawObjFull *)o, 10, 0.0f);
        o->unkB36 = 0;
        o->contactFlags &= ~1;
        Sound_StartFromBank(o, 0x3C, 1);
        ((u8 *)&o->unkBB8)[3] = 0;
        break;
    case 1:
        if (50.0f == o->motionTracks) {
            lim = D_002497B0;
            who = o->target;
            o->pos[0] += o->unkD18;
            o->pos[2] += o->unkD20[0];
            if (who != NULL) {
                turn = (s16)Geom_HeadingTo(o->pos, who->pos) - 0x400;
                if (turn < lim.of[o->act[3]].lo) {
                    turn = lim.of[o->act[3]].lo;
                } else if (turn > lim.of[o->act[3]].hi) {
                    turn = lim.of[o->act[3]].hi;
                }
                o->rot[1] = turn;
            } else {
                o->rot[1] = o->act[3] == 0 ? 0xCE3A : 0x6B61;
            }
        }
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->contactFlags |= 1;
            if (o->hp > 0) {
                func_0058D5F0(o, 1, 2);
            } else {
                func_0058D5F0(o, 3, 1);
            }
            break;
        }
        if (o->unkB36 == 1 && Enemy_TakeCachedTarget(o) != 0) {
            o->enemyFlags |= 0x2000;
            func_0058D5F0(o, 2, 4);
        }
        break;
    }
}

/* Sets how long the step that has just begun takes, by chance within limits of its own for each, and chooses which way
   to turn.
   Runs when Enemy18_Init, Enemy18_Update, Enemy_ChangeAction and 2 more call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy18_SetStepTimer(ActorF2 *o) {
    o->timer1 = 0;
    o->timer0 = 0;
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0:
            o->timer1 = ((u16)random_number(1) & 1) + 1;
            break;
        case 1:
            o->timer1 = ((u16)random_number(1) % 180 + 120) / gFrameStep;
            break;
        case 3:
            o->timer1 = ((u16)random_number(1) % 60 + 60) / gFrameStep;
            break;
        case 2:
        case 4:
        case 7:
            o->timer1 = (s16)((u16)random_number(1) % 50) + 150;
            break;
        case 5:
            o->timer1 = ((u16)random_number(1) % 300 + 300) / gFrameStep;
            break;
        case 6:
            o->timer1 = 60 / gFrameStep;
            break;
        case 8:
        case 9:
            o->timer1 = (u16)random_number(1) % 60 / gFrameStep;
            break;
        }
        break;
    case 2:
        if (o->act[1] == 0) {
            o->timer1 = (s16)((u16)random_number(1) % 50) + 150;
        } else if (o->act[1] == 2) {
            o->timer1 = 60 / gFrameStep;
        }
        break;
    case 4:
        if (o->act[1] == 2) {
            o->timer1 = ((u16)random_number(1) & 3) + 2;
        }
        break;
    case 5:
        if (o->act[1] == 4) {
            o->timer1 = (s16)((u16)random_number(1) % 50) + 150;
        }
        break;
    }
    Enemy_ChooseTurnSide(o);
}

/* Waits out of sight until its set is let out, then jumps in the way it faces, lands and goes on.
   Runs as entry 5 of the table that AlphaHunter_RunHiddenActionF2 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_StepJumpIn(ActorF2 *o) {
    o->moveFlags = 5;
    o->noFloor = 1;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x209;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        AlphaHunter_SetMotion((ActorD *)o, 4, 22.0f);
        break;
    case 1:
        o->unkC9E = 1;
        o->visible = 0;
        if (gEnemySetsReleased[o->set].v != 0) {
            o->act[2]++;
            o->timer1 = (s16)gEnemySetsStartDelay[o->set].v * 60 / gFrameStep;
            o->visible = 1;
        }
        Actor_AdvanceMotionTracks(o, 0.0f);
        break;
    case 2:
        o->unkC9E = 1;
        if (--o->timer1 <= 0) {
            o->act[2]++;
            *(Vec3 *)&o->unkCC = D_0071CE68;
            flvecRotY(&o->unkCC, D_002492E0 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            if (!EvFlag_IsSet(((u8 *)o)[0xC59])) {
                EvFlag_PutAsOurs(((u8 *)o)[0xBC9], 1);
            }
            AlphaHunter_SendHiddenStep(o, 1);
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0) {
            o->act[2]++;
        }
    case 4:
        Vec3_Add(o->pos, o->pos, &o->unkCC);
        o->unkD0 += D_002492E4;
        if (o->floorKind != FLOOR_KIND_NONE && !(o->floorY < o->pos[1])) {
            o->act[2]++;
            o->pos[1] = o->floorY;
            o->noFloor = 0;
            AlphaHunter_ChangeMotionNoBlendF2(o, 5);
        }
        break;
    case 5:
        o->noFloor = 0;
        if ((s8)Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            AlphaHunter_StartIdleOrRoam(o);
        }
        break;
    }
}

/* Rises towards its target and turns to it, comes down again, and strikes when a player is near. That it rises is a
   weak guess, so the name is weak.
   Runs as entry 3 of the table that Caterpillar_Attack reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Caterpillar_StepRise(ActorF2 *o) {
    o->moveFlags |= 4;
    switch (o->act[2]) {
    case 0xFF:
    case 0:
        o->unkD82 = 0;
        Caterpillar_SetMotion(o, 19, 0, 0.0f, 10.0f);
        if (o->act[2] == 0xFF) {
            o->unkC54 = 60;
        }
        o->act[2] = 1;
        o->contactFlags |= 1;
        o->timer0 = 105;
        break;
    case 1:
        o->noHitTimer = 0xFF;
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->motionTracks <= 120.0f) {
            o->rot[1] += Enemy_TurnTowardPosF2(o, gCaterpillarTarget->pos, (s16)(o->unkBF6 * 2), 0x8000, o->unkCA0);
        }
        if (--o->timer0 <= 0) {
            o->act[2]++;
            Caterpillar_SetMotion(o, 15, 0, 0.0f, 10.0f);
            Actor_ClearTrackRestartMarks(o);
        }
        break;
    case 2:
        o->noHitTimer = 0xFF;
        Actor_AdvanceMotionTracks(o, 1.0f);
        if (o->unk1F1 & 0x40) {
            o->unkD82 = 0;
            switch (o->unkD82) {
            case 3:
                o->act[0] = 3;
                o->act[1] = 2;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                Enemy_SwitchTargetToAttacker(o, o->unkC41);
                break;
            case 1:
                o->noHitTimer = 0xFF;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                o->unkC4C = 0;
                Player_CountHit(gCaterpillarAttacker);
                break;
            case 2:
                o->act[0] = 3;
                o->act[1] = 4;
                o->act[2] = 0xFF;
                o->act[3] = 0;
                o->noHitTimer = 0xFF;
                Enemy_SwitchTargetToAttacker(o, o->unkC41);
                break;
            default:
                o->act[2]++;
                Caterpillar_SetMotion(o, 16, 0, 0.0f, 0.0f);
                Actor_ClearTrackRestartMarks(o);
                break;
            }
        }
        break;
    case 3:
        o->noHitTimer = 0xFF;
        if (Actor_AdvanceMotionTracks(o, 1.0f) != 0 || Caterpillar_IsPlayerNearAfterFrame(o, 24.0f) != 0) {
            Caterpillar_ChooseNextF2(o, 0);
        }
        break;
    }
}

/* How fast the alpha hunter moves as it jumps in. */
Vec3 D_0071CE68 = { 0.0f, 0.0f, 20.0f };
