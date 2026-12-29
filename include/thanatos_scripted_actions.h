/* BOTH GAMES | include > thanatos_scripted_actions.h */
#ifndef THANATOS_SCRIPTED_ACTIONS_H
#define THANATOS_SCRIPTED_ACTIONS_H

/* The actions (act[0]) of a Thanatos that a room script drives, where they differ from THANATOS_ACT_*: the rows of
   D_00709210 (File 1) and D_0074DA60 (File 2). */
enum ScriptedThanatosAction {
    SCRIPTED_THANATOS_SET_UP = 0, /* func_006D0150 */
    SCRIPTED_THANATOS_HURT = 3,   /* func_006D3320 */
    SCRIPTED_THANATOS_DIE = 4     /* func_006D3510 in File 1, Thanatos_StepDieB in File 2 */
};

#endif
