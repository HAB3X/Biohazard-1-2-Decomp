/* FILE 2 ONLY | include > actor_f2.h */
#ifndef ACTOR_F2_H
#define ACTOR_F2_H

#include "common.h"
#include "actor.h"
#include "reloc_record.h"

/* An actor (DrawObjFull) as File 2 lays it out: the members File 2-only code reads, named by offset until what
   they hold is known. */
typedef struct ActorF2 {
    union {
        Actor actor;                 /* the members every actor has, as one type */
        struct {
    s8 active; /* 0x000 */
    s8 visible; /* 0x001 */
    u8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 unk5; /* 0x005 */
    u8 pad006[0x8 - 0x6];
    u8 act[4]; /* 0x008: action, its step and sub-steps */
    s16 timer0; /* 0x00C */
    s16 timer1; /* 0x00E */
    s16 timer2; /* 0x010 */
    s16 timer3; /* 0x012 */
    void *update; /* 0x014: the function that runs it each frame */
    void *draw; /* 0x018 */
    void *next; /* 0x01C */
    u8 pad020[0x24 - 0x20];
    void *target; /* 0x024: the player or enemy it goes for */
    void *owner; /* 0x028: what an effect or shot belongs to */
    u8 pad02C[0x32 - 0x2C];
    u8 noHitTimer; /* 0x032 */
    u8 variant; /* 0x033 */
    void *model; /* 0x034 */
    f32 pos[3]; /* 0x038: position */
    f32 prevPos[3]; /* 0x044: position when the frame began */
    f32 mtx[16]; /* 0x050: matrix */
    s16 rot[3]; /* 0x090: rotation */
    s16 unk96; /* 0x096 */
    union { s16 unk98; s16 pitchStep; }; /* 0x098: the turn up or down added each frame */
    union { s16 unk9A; s16 turnStep; }; /* 0x09A: the turn added to its heading each frame (Enemy.turnStep) */
    s16 unk9C; /* 0x09C */
    s16 unk9E; /* 0x09E */
    s16 prevRot[4]; /* 0x0A0: rotation when the frame began */
    u8 pad0A8[0xAC - 0xA8];
    f32 unkAC; /* 0x0AC */
    u8 pad0B0[0xB4 - 0xB0];
    f32 scaleX; /* 0x0B4: how big it is, 1 for its own size */
    f32 scaleY; /* 0x0B8 */
    f32 scaleZ; /* 0x0BC */
    f32 velocity[3]; /* 0x0C0 */
    union {
        struct {
            s32 unkCC; /* 0x0CC */
            f32 unkD0; /* 0x0D0 */
            s32 unkD4; /* 0x0D4 */
        };
        f32 accel[3]; /* 0x0CC: what its speed gains a frame (Enemy.accel) */
    };
    u8 pad0D8[0xF0 - 0xD8];
    f32 moveScale; /* 0x0F0 */
    u8 pad0F4[0x115 - 0xF4];
    u8 contactFlags; /* 0x115 */
    u8 touched; /* 0x116 */
    u8 touch1Type; /* 0x117: who touched it: the first one's type and number, 0xFF none */
    u8 touch1Index; /* 0x118 */
    u8 touch2Type; /* 0x119: the second one's */
    u8 touch2Index; /* 0x11A */
    u8 unk11B; /* 0x11B: cleared each frame with touched (Enemy.unk11B) */
    union { s32 unk11C; void *partner; }; /* 0x11C: who did the last thing to it, such as a hit (Enemy.partner) */
    u8 pad120[0x12C - 0x120];
    f32 hitDir[3]; /* 0x12C: where it was hit from */
    s32 damage; /* 0x138 */
    u8 pad13C[0x13E - 0x13C];
    u8 hitMotion; /* 0x13E */
    s8 hitPending; /* 0x13F */
    u8 hitStrength; /* 0x140 */
    u8 hitKind; /* 0x141 */
    u8 hitWeapon; /* 0x142: row of gWeapons that hit it (0xFA, 0xFB: no weapon) */
    u8 hitFlags; /* 0x143 */
    u8 pad144[0x148 - 0x144];
    u8 hitterType; /* 0x148 */
    u8 hitterIndex; /* 0x149 */
    u8 hitterOwnerType; /* 0x14A */
    u8 hitterOwnerIndex; /* 0x14B */
    u8 pad14C[0x154 - 0x14C];
    f32 wallNormal[3]; /* 0x154 */
    u8 pad160[0x16C - 0x160];
    u8 wallFlags; /* 0x16C */
    u8 pad16D[0x170 - 0x16D];
    f32 floorY; /* 0x170 */
    u8 floorKind; /* 0x174 */
    u8 floorSubKind; /* 0x175 */
    u8 pad176[0x184 - 0x176];
    f32 waterY; /* 0x184: the height of the water it is in */
    u8 inWater; /* 0x188 */
    u8 pad189[0x190 - 0x189];
    s32 collMask; /* 0x190: what it bumps into */
    s32 collMask2; /* 0x194 */
    u8 drawn; /* 0x198 */
    u8 weight; /* 0x199 */
    u8 pad19A[0x1A8 - 0x19A];
    s32 shadowDef; /* 0x1A8 */
    f32 sphere[4]; /* 0x1AC */
    f32 prevSphere[4]; /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 hitShape; /* 0x1D8 */
    u8 pad1DC[0x1E2 - 0x1DC];
    u16 room; /* 0x1E2 */
    /* 0x1E4: the main motion it plays (MotionTrack, actor.h) */
    f32 motionFrame;  /* 0x1E4: the frame it is on */
    union { f32 unk1E8; f32 motionEndFrame; }; /* 0x1E8: its last frame */
    union { f32 unk1EC; f32 motionLoopFrame; }; /* 0x1EC: the frame it loops back to */
    s8 unk1F0; /* 0x1F0 */
    union { s8 unk1F1; s8 motionEvent; }; /* 0x1F1: the event its frame carries */
    union { u16 unk1F2; u16 motionId; }; /* 0x1F2: which motion it is, in the list all enemies share */
    u8 pad1F4[0x20C - 0x1F4];
    f32 unk20C; /* 0x20C */
    u8 pad210[0x211 - 0x210];
    s8 unk211; /* 0x211 */
    union { u16 unk212; u16 secondMotionId; }; /* 0x212: which motion the second layer plays */
    f32 unk214; /* 0x214 */
    u8 pad218[0x4E4 - 0x218];
    f32 rootMove[3]; /* 0x4E4 */
    u8 pad4F0[0x518 - 0x4F0];
    s32 unk518; /* 0x518 */
    void *anims; /* 0x51C */
    s16 motion; /* 0x520 */
    u8 pad522[0x540 - 0x522];
    s16 hp; /* 0x540 */
    s16 maxHp; /* 0x542 */
    s16 unk544; /* 0x544 */
    u16 moveFlags; /* 0x546 */
    u8 pad548[0x549 - 0x548];
    u8 form; /* 0x549 */
    u8 pad54A[0x54B - 0x54A];
    u8 motionKind; /* 0x54B */
    u8 pad54C;
    u8 unk54D; /* 0x54D */
    u8 lookBone; /* 0x54E */
    u8 castsShadow; /* 0x54F */
    u8 unk550; /* 0x550 */
    u8 pad551[0xAB8 - 0x551];
    u8 doorPending; /* 0xAB8 */
    u8 doorAction; /* 0xAB9 */
    u8 atDoor; /* 0xABA */
    u8 padABB[0xABC - 0xABB];
    f32 standPos[3]; /* 0xABC */
    s32 standHeading; /* 0xAC8 */
    f32 walkOn; /* 0xACC */
    u8 doorId; /* 0xAD0 */
    u8 padAD1[0xAD4 - 0xAD1];
    u8 reactionPending; /* 0xAD4 */
    u8 padAD5[0xAEA - 0xAD5];
    union { s16 unkAEA; s16 spotWait; }; /* 0xAEA: frames to wait at standPos */
    u8 padAEC[0xB36 - 0xAEC];
    /* 0xB36: how the grab goes: 1 it holds someone, 4 they got free, 0x63 it lets go (Enemy.grabAnswer) */
    union { u8 unkB36; u8 grabAnswer; };
    union { u8 unkB37; u8 hitWhere; }; /* 0xB37: where the hit came from (Enemy.hitWhere) */
    u8 padB38[0xB3C - 0xB38];
    void *held; /* 0xB3C: the character it holds */
    u8 padB40[0xBA8 - 0xB40];
    s32 unkBA8; /* 0xBA8 */
    u8 unkBAC; /* 0xBAC */
    u8 padBAD[0xBB0 - 0xBAD];
    u8 set; /* 0xBB0: its row of gEnemySets */
    u8 unkBB1; /* 0xBB1 */
    union { u8 unkBB2; u8 always; }; /* 0xBB2: Enemy.always */
    u8 unkBB3; /* 0xBB3 */
    union { u8 unkBB4; u8 scripted; }; /* 0xBB4: 1: a script runs it (Enemy.scripted) */
    union { s8 unkBB5; s8 routeGroup; }; /* 0xBB5: which routes it walks (Enemy.routeGroup) */
    u8 deathStep; /* 0xBB6: the step of action 4 it died with */
    u8 padBB7;
    union {
        u32 unkBB8; /* 0xBB8 */
        u32 status; /* 0xBB8: (characters) 0x800 cannot be hurt, the rest as Character.status */
        struct {
            union {
                u8 unkBB8_bytes[3];
                struct {
                    u8 nextStep; /* 0xBB8 (enemies) */
                    u8 speedRow; /* 0xBB9 (enemies): row of its speeds (gEnemySpeeds) */
                    u8 unkBBA;
                };
            };
            /* 0xBBB: how it is lined up (Enemy.posture); (type 18) how many items it has eaten */
            union { u8 unkBBB; u8 posture; u8 itemsEaten; };
        };
    };
    u8 padBBC[0xBBD - 0xBBC];
    u8 noFloor; /* 0xBBD */
    u8 padBBE[0xBBF - 0xBBE];
    u8 unkBBF; /* 0xBBF */
    f32 unkBC0; /* 0xBC0 */
    union {
        struct {
            union { u8 unkBC4; u8 itemsToGrow; }; /* 0xBC4: (type 18) it grows after eating one more than this */
            union { u8 unkBC5; u8 growStarted; }; /* 0xBC5: (type 18) its growing has begun */
            u8 unkBC6; /* 0xBC6 */
            u8 unkBC7; /* 0xBC7 */
            union {
                u16 unkBC8; /* 0xBC8 */
                u8 layerBusy[2]; /* 0xBC8: a motion runs on layer 4, on layer 5 */
            };
            u8 unkBCA; /* 0xBCA */
            u8 padBCB;
            u8 unkBCC; /* 0xBCC */
            u8 unkBCD; /* 0xBCD */
        };
        u8 params[10]; /* 0xBC4: (enemies) from its set: each type uses them its own way (Enemy.params) */
    };
    u8 unkBCE[4]; /* 0xBCE: players, by how much it wants them */
    u16 def; /* 0xBD2: its variant: its gThingKinds[kind].defs entry (Enemy.def) */
    f32 chaseRange; /* 0xBD4: Enemy.chaseRange; some types use it as their reach */
    f32 unkBD8; /* 0xBD8 */
    u8 padBDC[0xBE0 - 0xBDC];
    s16 unkBE0; /* 0xBE0 */
    u8 padBE2[0xBE4 - 0xBE2];
    union { f32 unkBE4; f32 sightRange; }; /* 0xBE4: how far it sees (Enemy.sightRange) */
    /* 0xBE8: how near someone must be to be sensed outside its view (Enemy_UpdatePlayerInterest) */
    union { f32 unkBE8; f32 senseRange; };
    f32 targetDist; /* 0xBEC: how far its target is (Enemy.targetDist) */
    u8 padBF0[0xBF4 - 0xBF0];
    s16 targetAngle; /* 0xBF4: its target's direction from its heading (Enemy.targetAngle) */
    union { s16 unkBF6; s16 turnSpeed; }; /* 0xBF6: the most it turns in a frame (Enemy.turnSpeed) */
    /* 0xBF8: the same while it runs away or follows a route (Enemy.turnSpeed2) */
    union { s16 unkBF8; s16 turnSpeed2; };
    u8 padBFA[0xBFC - 0xBFA];
    union {
        struct {
            u8 unkBFC; /* 0xBFC */
            u8 unkBFD; /* 0xBFD */
        };
        u8 prevAct[4]; /* 0xBFC: act before this action (Enemy.prevAct) */
    };
    union {
        s16 unkC00[4]; /* 0xC00 */
        s16 interest[2][10]; /* 0xC00: how much it wants each player ([0]) and NPC ([1]) (Enemy.interest) */
    };
    s16 unkC28; /* 0xC28 */
    u8 padC2A[0xC41 - 0xC2A];
    u8 unkC41; /* 0xC41 */
    union { u8 unkC42; u8 targetIsNpc; }; /* 0xC42: Enemy.targetIsNpc */
    u8 targetIndex; /* 0xC43 */
    u8 padC44[0xC46 - 0xC44];
    u8 unkC46; /* 0xC46 */
    u8 unkC47; /* 0xC47 */
    union { u8 unkC48; u8 hiddenStep; }; /* 0xC48: 0 not hidden, else its step of action 5 plus 1 (Enemy.hiddenStep) */
    u8 padC49[0xC4A - 0xC49];
    union { u8 unkC4A; u8 toldOthers; }; /* 0xC4A: Enemy.toldOthers */
    u8 padC4B[0xC4C - 0xC4B];
    union { s16 unkC4C; s16 knockDown; }; /* 0xC4C: builds up with hits until it is knocked down (Enemy.knockDown) */
    u8 padC4E[0xC54 - 0xC4E];
    union { u8 unkC54; u8 tellOthers; }; /* 0xC54: (online) the message to send the other players (Enemy.tellOthers) */
    u8 unkC55; /* 0xC55 */
    union { u8 unkC56; u8 pickup; }; /* 0xC56: the item it is heading for or eats (Enemy.pickup) */
    union { u8 unkC57; u8 hasGoal; }; /* 0xC57: goalPos is set (Enemy.hasGoal) */
    union { f32 unkC58; f32 prevTargetDist; }; /* 0xC58: targetDist last frame (Enemy.prevTargetDist) */
    f32 unkC5C; /* 0xC5C */
    union { f32 unkC60[3]; f32 goalPos[3]; }; /* 0xC60: where its route leads next (Enemy.goalPos) */
    u8 padC6C[0xC74 - 0xC6C];
    s8 unkC74; /* 0xC74 */
    u8 padC75[0xC8C - 0xC75];
    /* 0xC8C: its normal body sphere: place and radius, copied into sphere */
    union { f32 unkC8C[4]; f32 bodySphere[4]; };
    s8 unkC9C; /* 0xC9C */
    u8 padC9D[0xC9E - 0xC9D];
    union { u8 unkC9E; u8 skipRootMotion; }; /* 0xC9E: 1: its animation does not move it this frame */
    union { s8 unkC9F; s8 targetHidden; }; /* 0xC9F: its target is out of view (Enemy.targetHidden) */
    s8 unkCA0; /* 0xCA0 */
    u8 padCA1[0xCA2 - 0xCA1];
    union { u8 unkCA2; u8 waitRow; }; /* 0xCA2: row of its random waits (Enemy.waitRow) */
    u8 unkCA3; /* 0xCA3 */
    u8 unkCA4; /* 0xCA4 */
    u8 padCA5;
    u8 unkCA6; /* 0xCA6 */
    u8 padCA7;
    union { s32 unkCA8; s32 sightAngle; }; /* 0xCA8: half the angle it sees (Enemy.sightAngle) */
    u8 padCAC[0xCB0 - 0xCAC];
    u32 enemyFlags; /* 0xCB0 */
    u8 padCB4[0xCB6 - 0xCB4];
    union { u8 unkCB6; u8 node; }; /* 0xCB6: the route node it is at (Enemy.node) */
    union { u8 unkCB7; u8 nextNode; }; /* 0xCB7: the route point it goes to next (Enemy.nextNode) */
    u8 padCB8[0xCB9 - 0xCB8];
    union { u8 unkCB9; u8 lookTimer; }; /* 0xCB9: frames to the next look at its target (Enemy.lookTimer) */
    u8 padCBA[0xCBC - 0xCBA];
    /* 0xCBC to 0xCE2: the glide to the pose another player's machine sent (Enemy's slide members). The old names
       stay beside them for the files not yet moved over. */
    union { f32 unkCBC[3]; f32 slideEnd[3]; };   /* 0xCBC: the place it ends at */
    union { f32 unkCC8[3]; f32 slideStep[3]; };  /* 0xCC8: the whole move, then the move per frame */
    union { s16 unkCD4; s16 slideTime; };        /* 0xCD4: frames left */
    union { s16 unkCD6; s16 slideHeading; };     /* 0xCD6: the heading it ends at */
    union { s16 unkCD8; s16 slideTurn; };        /* 0xCD8: the whole turn, then the turn per frame */
    union { u8 unkCDA[4]; u8 slideAct[4]; };     /* 0xCDA: the act[0..3] it takes at the end */
    union { s16 unkCDE; s16 slideTimer0; };      /* 0xCDE: the timer0 it takes at the end */
    union { s16 unkCE0; s16 slideTimer1; };      /* 0xCE0: the timer1 it takes at the end */
    union { u8 unkCE2; u8 slideRun; };           /* 0xCE2: 1 when the glide is long (over 200 away) */
    u8 unkCE3;                       /* 0xCE3 / 0xCE3 */
    union {
        struct {
            u8 unkCE4; /* 0xCE4 */
            u8 unkCE5; /* 0xCE5 */
            u8 unkCE6; /* 0xCE6 */
            u8 unkCE7; /* 0xCE7 */
        };
        u8 color[4]; /* 0xCE4: r, g, b, opacity (Enemy.color) */
    };
    u8 unkCE8; /* 0xCE8 */
    u8 unkCE9; /* 0xCE9 */
    u8 unkCEA; /* 0xCEA */
    u8 padCEB[0xCF0 - 0xCEB];
    /* 0xCF0: (the types that use them) where its two Knock slots start (Enemy.knockSlots) */
    union { s32 unkCF0; s32 knockSlots; };
    s32 unkCF4; /* 0xCF4 */
    s32 unkCF8; /* 0xCF8 */
    s16 unkCFC; /* 0xCFC */
    u8 padCFE[0xCFF - 0xCFE];
    u8 unkCFF; /* 0xCFF */
    u8 unkD00; /* 0xD00 */
    u8 padD01[0xD05 - 0xD01];
    u8 unkD05; /* 0xD05 */
    u8 padD06[0xD0A - 0xD06];
    u8 unkD0A; /* 0xD0A */
    u8 padD0B[0xD14 - 0xD0B];
    u8 unkD14; /* 0xD14 */
    u8 padD15[0xD18 - 0xD15];
    union {
        struct {
            f32 unkD18; /* 0xD18 */
            f32 unkD1C; /* 0xD1C */
            union {
                f32 unkD20[3]; /* 0xD20 */
                f32 savedPoint[3]; /* 0xD20: (type 41) the place it goes to, such as the front of a door */
                struct {
                    u8 unkD20_bytes[4];
                    u8 unkD24; /* 0xD24: the low halves of these two bytes choose a step */
                    u8 unkD25; /* 0xD25 */
                    s16 unkD26; /* 0xD26 */
                    s16 unkD28; /* 0xD28 */
                };
            };
            s16 unkD2C; /* 0xD2C */
            u8 padD2E[0xD30 - 0xD2E];
        };
        f32 fallVel[3]; /* 0xD18: (types 18 and 63, crows) its speed in a jump, a fall or a dive */
        f32 spot[3]; /* 0xD18: (types 32 and 44) the place it goes to or aims at */
        struct {
            u8 padD18[0xC];
            f32 recoilVel[3]; /* 0xD24: (dogs) its speed when it is knocked away or drops in */
        };
    };
    union {
        f32 unkD30; /* 0xD30 */
        struct {
            u8 unkD30_bytes[2];
            u8 unkD32; /* 0xD32 */
            u8 unkD33;
        };
    };
    u8 padD34[0xD36 - 0xD34];
    s8 unkD36; /* 0xD36 */
    u8 padD37[0xD39 - 0xD37];
    u8 unkD39; /* 0xD39 */
    u8 unkD3A; /* 0xD3A */
    u8 unkD3B; /* 0xD3B */
    u8 unkD3C; /* 0xD3C */
    u8 unkD3D; /* 0xD3D */
    s16 unkD3E; /* 0xD3E */
    f32 unkD40; /* 0xD40 */
    u8 padD44[0xD4F - 0xD44];
    u8 unkD4F; /* 0xD4F */
    u8 padD50[0xD51 - 0xD50];
    s8 unkD51; /* 0xD51 */
    u8 padD52[0xD54 - 0xD52];
    f32 unkD54[3]; /* 0xD54 */
    f32 unkD60; /* 0xD60 */
    s16 unkD64; /* 0xD64 */
    union { s16 unkD66; s16 sendTimer; }; /* 0xD66: (type 41) frames since it last sent its once-a-second message */
    union {
        s16 unkD68; /* 0xD68 */
        struct {
            u8 unkD68_byte;
            s8 unkD69; /* 0xD69 */
        };
    };
    u8 padD6A[0xD6B - 0xD6A];
    union { u8 unkD6B; u8 pickWait; }; /* 0xD6B: (type 41) not 0: it may not pick another move yet */
    u8 padD6C[0xD6D - 0xD6C];
    u8 unkD6D; /* 0xD6D */
    u8 unkD6E; /* 0xD6E */
    u8 padD6F;
    s16 unkD70; /* 0xD70 */
    u8 padD72[0xD76 - 0xD72];
    s16 unkD76; /* 0xD76 */
    s16 unkD78; /* 0xD78 */
    s16 unkD7A; /* 0xD7A */
    s16 unkD7C; /* 0xD7C */
    s16 unkD7E; /* 0xD7E */
    u8 padD80[0xD81 - 0xD80];
    u8 unkD81; /* 0xD81 */
    u8 unkD82; /* 0xD82 */
    u8 unkD83; /* 0xD83 */
    u8 unkD84; /* 0xD84 */
    u8 unkD85; /* 0xD85 */
    s8 unkD86; /* 0xD86 */
    s8 unkD87; /* 0xD87 */
    u8 unkD88; /* 0xD88 */
    u8 unkD89; /* 0xD89 */
    u8 padD8A[0xD8B - 0xD8A];
    u8 unkD8B; /* 0xD8B */
    u8 padD8C[0xD92 - 0xD8C];
    u8 unkD92; /* 0xD92 */
    u8 unkD93; /* 0xD93 */
    u8 unkD94; /* 0xD94 */
    u8 padD95[0xDAC - 0xD95];
    s8 unkDAC; /* 0xDAC */
    s8 unkDAD; /* 0xDAD */
    s16 unkDAE; /* 0xDAE */
    u8 padDB0[0xDC0 - 0xDB0];
    s32 unkDC0; /* 0xDC0 */
    u8 padDC4[0xDD0 - 0xDC4];
    s8 unkDD0; /* 0xDD0 */
    u8 padDD1[0xDE4 - 0xDD1];
    s32 unkDE4; /* 0xDE4 */
    u8 padDE8[0xF90 - 0xDE8];
    u32 unkF90; /* 0xF90 */
    u8 padF94[0xFD1 - 0xF94];
    u8 unkFD1; /* 0xFD1 */
    u8 padFD2[0xFD3 - 0xFD2];
    union { u8 unkFD3; u8 way; }; /* 0xFD3: (NPCs) how it moves (Npc.way) */
    union { u8 unkFD4; s8 wayStep; }; /* 0xFD4: (NPCs) its step (Npc.wayStep) */
    u8 padFD5[0xFE8 - 0xFD5];
    union { s8 unkFE8; s8 scriptKind; }; /* 0xFE8: (NPCs) 0 once its scripted motion or turn is over (Npc.scriptKind) */
    u8 unkFE9; /* 0xFE9 */
    u8 padFEA[0xFEB - 0xFEA];
    union { u8 unkFEB; u8 state; }; /* 0xFEB: (NPCs) Npc.state */
    union {
        struct {
            u8 unkFEC; /* 0xFEC */
            u8 unkFED; /* 0xFED */
            u8 unkFEE; /* 0xFEE */
            u8 unkFEF; /* 0xFEF */
        };
        u8 scriptStep[4]; /* 0xFEC: (NPCs) where its scripted action is (Npc.scriptStep) */
    };
    union { s16 unkFF0; s16 scriptRequest; }; /* 0xFF0: (NPCs) the scripted motion to play (Npc.scriptRequest) */
    s16 unkFF2; /* 0xFF2 */
    u8 padFF4[0xFF8 - 0xFF4];
    f32 unkFF8; /* 0xFF8 */
    f32 unkFFC[3]; /* 0xFFC */
    u8 pad1008[0x1014 - 0x1008];
    union { s16 unk1014; s16 walkHeading; }; /* 0x1014: (NPCs) the heading to end on (Npc.walkHeading) */
    u8 pad1016[0x103E - 0x1016];
    u8 unk103E; /* 0x103E */
    u8 pad103F[0x1040 - 0x103F];
    struct ActorF2 *unk1040; /* 0x1040 */
    u8 pad1044[0x1050 - 0x1044];
    s32 unk1050; /* 0x1050 */
    u8 pad1054[0x105C - 0x1054];
    s32 unk105C; /* 0x105C */
    u8 pad1060[0x10C4 - 0x1060];
    s32 unk10C4; /* 0x10C4 */
    s32 unk10C8; /* 0x10C8 */
    u8 pad10CC[0x10D0 - 0x10CC];
    u8 unk10D0; /* 0x10D0 */
    u8 pad10D1[0x113C - 0x10D1];
    union { f32 unk113C[3]; f32 scriptGoal[3]; }; /* 0x113C: (NPCs) where it is going (Npc.scriptGoal) */
    u8 pad1148[0x1154 - 0x1148];
    s8 unk1154; /* 0x1154 */
    u8 pad1155[0x1167 - 0x1155];
    s8 unk1167; /* 0x1167 */
    s32 scriptPhase; /* 0x1168: how far the room script of an NPC is */
    u8 pad116C[0x1178 - 0x116C];
    s32 unk1178; /* 0x1178 */
        };
    };
} ActorF2;

/* Members that sit inside members of ActorF2: the kinds that reuse that memory read them through this view (File 2
   layout; same actor). */
typedef struct ActorAltF2 {
    u8 pad000[0xCC - 0x0];
    f32 accel[3]; /* 0x0CC: the speed vector, read as floats */
    u8 pad0D8[0x1E2 - 0xD8];
    u8 unk1E2; /* 0x1E2: byte view of the u16 at 0x1E2 */
    u8 pad1E3[0x1F1 - 0x1E3];
    s8 unk1F1; /* 0x1F1 */
    u8 pad1F2[0xAC8 - 0x1F2];
    s16 unkAC8; /* 0xAC8: half view of the word at 0xAC8 */
    u8 padACA[0xBA8 - 0xACA];
    f32 tilt; /* 0xBA8 */
    f32 tiltStep; /* 0xBAC */
    u8 padBB0[0xBB8 - 0xBB0];
    u8 unkBB8; /* 0xBB8: the low byte of the flag word at 0xBB8 */
    u8 unkBB9; /* 0xBB9: a byte of the flag word at 0xBB8 */
    u8 padBBA[0xBBB - 0xBBA];
    u8 unkBBB; /* 0xBBB: a byte of the flag word at 0xBB8 */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xBC9 - 0xBC0];
    u8 unkBC9; /* 0xBC9 */
    u8 padBCA[0xBE5 - 0xBCA];
    s8 unkBE5; /* 0xBE5 */
    u8 padBE6[0xBE8 - 0xBE6];
    s8 unkBE8; /* 0xBE8 */
    u8 padBE9[0xC00 - 0xBE9];
    s16 unkC00[3][10]; /* 0xC00: rows of 10 halfwords */
    u8 padC3C[0xC93 - 0xC3C];
    u8 unkC93; /* 0xC93 */
    u8 unkC94[4]; /* 0xC94 */
    u8 unkC98[32]; /* 0xC98 */
    u16 unkCB8; /* 0xCB8 */
    u8 padCBA[0xCC0 - 0xCBA];
    u8 unkCC0; /* 0xCC0 */
    u8 padCC1[0xCF0 - 0xCC1];
    s16 headTurnWait; /* 0xCF0: frames until the head follows */
    u8 padCF2[0xCFE - 0xCF2];
    s16 headTurn[3]; /* 0xCFE: the turn the head goes to */
    u8 headTurnOn; /* 0xD04 */
    u8 padD05[0xD24 - 0xD05];
    s16 unkD24; /* 0xD24: inside the vector at 0xD20 */
    s16 unkD26; /* 0xD26: inside the vector at 0xD20 */
    s16 unkD28; /* 0xD28: inside the vector at 0xD20 */
    u8 padD2A[0xD2E - 0xD2A];
    s16 unkD2E; /* 0xD2E */
    f32 unkD30[3]; /* 0xD30: inside the members at 0xD39 and 0xD3D */
    u8 padD3C[0xD3F - 0xD3C];
    u8 unkD3F; /* 0xD3F: the low byte of the pair at 0xD3E */
    u8 padD40[0xD5D - 0xD40];
    s8 unkD5D; /* 0xD5D: a byte inside the vector at 0xD54 */
    u8 padD5E[0xD60 - 0xD5E];
    union {
        f32 unkD60[3]; /* 0xD60 */
        s16 unkD60_half; /* 0xD60: a halfword in some kinds */
    };
    s16 unkD6C; /* 0xD6C: the halfword over bytes 0xD6C and 0xD6D */
    s16 unkD6E; /* 0xD6E: the halfword at 0xD6E */
    u8 padD70[0xD80 - 0xD70];
    s16 unkD80; /* 0xD80: the halfword over bytes 0xD80 and 0xD81 */
} ActorAltF2;

/* One entry of the non-player character table gNpcRecords (stride 0x78): its flag halfword at 0x22. */
typedef struct {
    u8 used; /* 0x00 */
    u8 unk1; /* 0x01 */
    u8 pad2;
    union { u8 unk3; u8 modelVariant; }; /* 0x03: which of the records with one model (Npc_PlaceModelVariant) */
    union { u16 unk4; u16 model; }; /* 0x04: its NPC model */
    u8 pad6;
    union { u8 unk7; u8 placeFlags; }; /* 0x07: 1 placed */
    u8 pad8[0x22 - 0x8];
    u16 flags; /* 0x22 */
    u8 pad24[0x4C - 0x24];
    u8 unk4C[4]; /* 0x4C */
    u8 unk50; /* 0x50 */
    u8 pad51[0x78 - 0x51];
} NpcRecord;

/* Sets how an NPC moves (its way) and shows it, unless it is frozen (flag 0x8000000). A change of way starts its
   action steps again. */

/* File 2 only. */
static inline void ActorF2_SetWay(ActorF2 *a, u8 way) {
    if (!(a->unkBB8 & 0x08000000)) {
        if (a->way != way) {
            a->act[0] = 0;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            a->wayStep = 0;
        }
        a->way = way;
        a->visible = 1;
    }
}

/* The actors of another kind link to two other actors at 0xD38 and 0xD3C (File 2 layout). */
typedef struct ActorLinksF2 {
    u8 pad000[0x520 - 0x0];
    s16 motion; /* 0x520 */
    u8 pad522[0xD38 - 0x522];
    union { void *unkD38; void *partA; }; /* 0xD38: (type 44) the first monster it works with, type 15 */
    union { void *unkD3C; void *partB; }; /* 0xD3C: the second, type 42 */
} ActorLinksF2;

/* The actor list entries of the per-frame update loop: its flag words at 0xBB8 and 0xBBC and the byte at 0xFBB (File 2
   layout; another view of the same memory as ActorF2). */
typedef struct ActorFlagsF2 {
    s8 active; /* 0x000 */
    u8 pad001[0x1C - 0x1];
    void *next; /* 0x01C */
    u8 pad020[0x1E2 - 0x20];
    union { u16 unk1E2; u16 room; }; /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    union { u32 unkBB8; u32 status; }; /* 0xBB8 */
    union { u32 unkBBC; u32 flags; }; /* 0xBBC */
    u8 padBC0[0xFBB - 0xBC0];
    u8 unkFBB; /* 0xFBB */
} ActorFlagsF2;

/* A record of one actor in the network exchange (File 2 layout), named by offset. */
typedef struct NetRecord {
    u8 unk0; /* 0x000 */
    u8 pad001[0x2 - 0x1];
    u8 type; /* 0x002 */
    u8 pad003[0x7 - 0x3];
    u8 unk7; /* 0x007 */
    u8 pad008[0xC - 0x8];
    s32 heading; /* 0x00C */
    s32 posX; /* 0x010 */
    s32 posY; /* 0x014 */
    s32 posZ; /* 0x018 */
    s16 unk1C; /* 0x01C */
    u8 pad01E[0x20 - 0x1E];
    u8 unk20; /* 0x020 */
    u8 pad021[0x22 - 0x21];
    u8 unk22; /* 0x022 */
    u8 pad023[0x24 - 0x23];
    u8 unk24; /* 0x024 */
    u8 pad025[0x2A - 0x25];
    u8 unk2A; /* 0x02A */
    u8 pad02B[0x39 - 0x2B];
    u8 unk39; /* 0x039 */
    u8 pad03A[0x3E - 0x3A];
    s16 unk3E; /* 0x03E */
    u8 unk40; /* 0x040 */
    u8 pad041[0x43 - 0x41];
    u8 unk43; /* 0x043 */
    u8 pad044[0x45 - 0x44];
    u8 unk45; /* 0x045 */
    u8 unk46; /* 0x046 */
} NetRecord;

/* A point of a room where an enemy comes back. */
typedef struct {
    u8 step;            /* 0x00: the sub-step it starts in */
    u8 variant;         /* 0x01 */
    u16 yaw;            /* 0x02 */
    s32 pos[3];         /* 0x04 */
} RespawnPoint;

/* A body sphere: place and radius. */
typedef struct {
    f32 v[4];
} BodySphere;

/* A row of the animation speed table at gEnemySpeeds, 12 bytes per entry. */
typedef struct {
    f32 speed; /* 0x00 */
    u8 pad4[8];
} SpeedRow;


/* A 0x40 byte record of the room object table at gRoomObjects. */
typedef struct {
    s8 used; /* 0x00 */
    u8 room; /* 0x01 */
    u8 unk2; /* 0x02 */
    u8 index; /* 0x03: the record's own position in the table */
    u8 pad4[4];
    Vec3 at; /* 0x08: where it is as it is pushed */
    u8 pad14[2];
    s8 unk16; /* 0x16 */
    s8 unk17; /* 0x17 */
    u8 unk18; /* 0x18 */
    u8 unk19; /* 0x19 */
    u8 pad1A;
    u8 unk1B; /* 0x1B */
    u8 unk1C; /* 0x1C */
    s8 unk1D; /* 0x1D */
    s8 value; /* 0x1E */
    s8 unk1F; /* 0x1F */
    u32 flags; /* 0x20 */
    s8 unk24; /* 0x24 */
    s8 unk25; /* 0x25 */
    s8 unk26; /* 0x26 */
    u8 unk27; /* 0x27 */
    u8 unk28; /* 0x28 */
    u8 pad29[0x2C - 0x29];
    s32 unk2C; /* 0x2C */
    s32 unk30; /* 0x30 */
    s32 unk34; /* 0x34 */
    s32 unk38; /* 0x38 */
    s32 unk3C; /* 0x3C */
} RoomObjRec;
#endif
