/* FILE 2 ONLY | include > enemy_type_44_answer_and_glow_f2.h */
#ifndef ENEMY_TYPE_44_ANSWER_AND_GLOW_F2_H
#define ENEMY_TYPE_44_ANSWER_AND_GLOW_F2_H

#include "enemy_type_44_spot_and_turn_f2.h"
#include "game.h"
#include "enemy_type_44_work_f2.h"

/* The model of an enemy of type 44, as far as its materials and the bone that swells. */
typedef struct {
    u8 unk0[0x10];
    u16 materials[4];   /* 0x10 */
    u8 unk18[0x8E4 - 0x18];
    Mat44 *bone;        /* 0x8E4 */
} Enemy44Model;

extern Vec3 D_00750860;
extern Vec3 D_00750870;
extern u32 gCharacterCount;
extern PlayerPlace D_00476E08[];
extern void (*gEnemy44AttackSteps[])();
extern Material gMaterials[];
extern EnemyRowByte D_00760670[];
extern FourFloats *D_0024A608[];

s32 get_first_room_owner();
u16 random_number(s32 n);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Enemy44_WakeThrownPart(ActorF2 *a, u8 id);
void Enemy44_SendPart(ActorF2 *o, u8 n);
void Enemy44_ChooseStep();
void Effect_SpawnSpill(ActorF2 *o, Vec3 *at, s32 kind);
void flvecRotY(void *v, f32 angle);
void flvecApplyMat33(void *out, void *v, void *m);
void Vec3_Add();
u8 Char_IsOutOfGame();
f32 Enemy_GetPlayerDistance();
void Attack_StartFromList();
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
f32 Enemy44_HurtFirstPart();
void flmatScale33(void *m, f32 s);
f32 flSin(f32 a);

s8 Enemy44_AnswerNearestPlayer(ActorF2 *o);
void Enemy44_StepSendParts(ActorF2 *o);
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void Enemy44_RunAttackAction(ActorF2 *o);
void Enemy44_StepStrike(ActorF2 *o);
void Enemy44_StartGlowChange(ActorF2 *o);
void Enemy44_UpdateGlow(ActorF2 *o);

#endif
