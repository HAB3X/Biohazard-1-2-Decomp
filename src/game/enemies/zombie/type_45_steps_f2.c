/* FILE 2 ONLY | game > enemies > zombie > type_45_steps_f2.c */
/* The first table selects an action. The following tables select a step within that action.

   Games: File 2 only.
   Versions: Japanese. */
#include "type_45_steps.h"

/* Actions. */
EnemyStep D_0071CC50[12] = {
    Enemy45_Start,
    Enemy45_Move,
    (EnemyStep)dispatch_step_5E5ED0,
    (EnemyStep)dispatch_step_5E6640,
    (EnemyStep)dispatch_step_5E68A0,
    Zombie_RunSpecialStep,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)dispatch_step_5E7790,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)Enemy_PlayLoopingMotion,
    (EnemyStep)dispatch_step_5E8AB0,
    (EnemyStep)Enemy_PlayLoopingMotion,
};

/* Movement. */
EnemyStep D_0071CC80[9] = {
    (EnemyStep)Enemy45_Idle,
    (EnemyStep)Enemy45_WalkRoute,
    (EnemyStep)Enemy45_StandAndWatch,
    (EnemyStep)Enemy45_WalkAfterTarget,
    (EnemyStep)Enemy45_HurryAfterTarget,
    Enemy45_StepWalkToDoor,
    Enemy45_StepGoToTargetNode,
    (EnemyStep)Enemy45_WalkAfterTargetBriefly,
    (EnemyStep)glide_actor_to_stored_point,
};

/* Attacking. */
ActorDStep jtbl_0071CCB0[6] = {
    turn_to_target_then_play_motion,
    Enemy45_AttackFirst,
    (ActorDStep)Zombie_PlayHalfTurn,
    (ActorDStep)Zombie_PlayShortMotion7,
    Enemy45_AttackSecond,
    Enemy45_StepAttackFromAhead,
};

/* After a hit. */
ActorDStep jtbl_0071CCC8[3] = {
    Zombie_TurnAndRecoil,
    (ActorDStep)Enemy45_Hurt,
    (ActorDStep)Enemy45_HurtSecondSlot,
};

/* Down. */
ActorDStep jtbl_0071CCE0[6] = {
    Enemy45_StepWalkToSpot,
    (ActorDStep)Zombie_RunUnhittablePhase,
    Enemy45_StepWalkUpToDoor,
    Enemy45_StepLieAtSpot,
    Enemy45_StepComeBack,
    (ActorDStep)Enemy45_StayDownHidden,
};

/* Hidden. */
EnemyStep gZombieHiddenSteps[4] = {
    (EnemyStep)Enemy45_StayHidden,
    (EnemyStep)Enemy45_StayHidden,
    (EnemyStep)Zombie_WaitToComeOutOfDoor,
    (EnemyStep)Zombie_WaitThenAppearB,
};

/* Entering a room. */
ActorDStep jtbl_0071CD10[4] = {
    dispatch_step_5E77B0,
    Enemy45_GoThroughDoor,
    Enemy45_ComeThroughDoor,
    Enemy45_ComeOutOfDoor,
};

/* Returning to the room. */
ActorDStep jtbl_0071CD20[3] = {
    Zombie_ReturnThroughDoor,
    (ActorDStep)Enemy45_ReturnWalking,
    (ActorDStep)Enemy45_ReturnByMotion,
};

/* Door sequence while down. */
EnemyStep D_0071CDE0[13] = {
    (EnemyStep)advance_substep_and_start_tracks,
    Enemy45_TurnToDoor,
    (EnemyStep)Enemy45_StepAtDoor,
    Enemy45_OpenDoorStart,
    (EnemyStep)Zombie_DownedWait,
    Enemy45_DoorWaitStart,
    Zombie_WaitForDoor,
    Zombie_StartDoorScript,
    Zombie_CountdownToPhase3,
    func_005E7E20,
    Enemy45_DoorRecheck,
    Enemy45_WalkToDoorStart,
    (EnemyStep)Enemy45_WalkToDoor,
};

/* Door sequence on entry. */
ActorDStep jtbl_0071CE20[13] = {
    advance_substep_and_start_tracks,
    (ActorDStep)Enemy45_TurnToDoor,
    Enemy45_StepAtDoor,
    (ActorDStep)Enemy45_OpenDoorStart,
    (ActorDStep)Enemy45_LeaveByDoor,
    (ActorDStep)Enemy45_DoorWaitStart,
    (ActorDStep)Zombie_WaitForDoor,
    (ActorDStep)Zombie_StartDoorScript,
    (ActorDStep)Zombie_CountdownToPhase3,
    (ActorDStep)func_005E7E20,
    (ActorDStep)Enemy45_DoorRecheck,
    (ActorDStep)Enemy45_WalkToDoorStart,
    Enemy45_WalkToDoor,
};
