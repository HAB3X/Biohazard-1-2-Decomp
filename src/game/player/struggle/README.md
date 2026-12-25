# Struggle

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [player](..) > **struggle**

**This folder:** Breaking free of a grab (button mashing).

## How it works

- **In the game:** breaking free of a grab by mashing buttons.
- **How:** a character held by an enemy is in action 5. Each held step has a control check that loads, lowers and tests the character's mash count: how many button presses are still needed to break free. Each hold's table gives one count for each of the eight characters.
- **Numbers:** a character with only 1 health left when the hold began cannot break free. Which enemy holds in each step: 0 the licker, 1 the zombie, 3 Neptune, 8 the dog, 11 the Leech Man, 19 and 20 the gamma hunter.
- **Not worked out yet:** which enemy holds in the other steps.
- **Also here:** the control checks of action 3 (being hurt).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_three_default_and_step_two_flag.c](action_three_default_and_step_two_flag.c)

| Function | What it does |
|---|---|
| `actor_action_three_default_zero_stub` | The empty control check (the test run each frame beside a step) of most steps of action 3, being hurt: it does nothing and answers 0 ("no new action"), so the ... |
| `Char_RunAction3Step` | The control checks of a hurt character (action 3: being hit, knocked down, getting up): beside each step of action 3 it runs that step's check |
| `actor_action_three_step_two_flag` | Lets a character that is getting up act again: in piece 2, once its animation has passed the frame where it may be cut short (motionPassed, the animation's ... |

### [motion_events_by_kind_f2.c](motion_events_by_kind_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00567840` | The control checks of a hurt character (action 3: being hit, knocked down, getting up): beside each step of action 3 it runs that step's check |

### [struggle.c](struggle.c)

| Function | What it does |
|---|---|
| `Player_StepStruggle` | File 1's control check for action 5 (being held), from File 1's table of control checks (game_ptr_tables_f1.c): runs once a frame while the character is held |
| `Char_TransformHeldItem` | The control check of action 3, step 0x46 (thrown forwards): on the first frame of the step, turns the special item in hand into what it becomes ... |
| `service_struggle_table_006E7840` | Action 5, step 0's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count (struggle) for the character from D_006E7840, and ... |
| `service_struggle_table_006E7868` | Action 5, step 6's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count (struggle) for the character from D_006E7868, and ... |
| `service_struggle_table_006E7870` | Action 5, step 4's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count (struggle) for the character from D_006E7870, and ... |
| `init_action_five_metric_71b9c8` | Action 5, step 13's control check (Player_StepStruggle): only sets the hold up |
| `init_action_five_metric_71b9d0` | Action 5, step 14's control check (Player_StepStruggle): only sets the hold up |
| `service_struggle_table_006E78A0` | Action 5, step 15's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count (struggle) for the character from D_006E78A0, and ... |
| `init_action_five_metric_71b9f8` | Action 5, step 18's control check (Player_StepStruggle): only sets the hold up |
| `service_struggle_table_006E78B0` | Action 5, step 19's control check (the Gamma Hunter from the front, held_by_gamma_hunter.c) (Player_StepStruggle): the held step's piece 0 loads the ... |
| `service_struggle_table_006E78B8` | Action 5, step 20's control check (the Gamma Hunter after its leap) (Player_StepStruggle): the held step's piece 0 loads the button-mash count (struggle) for ... |
| `service_struggle_table_006E78C8` | Action 5, step 5's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count (struggle) for the character from D_006E78C8, and ... |
| `service_struggle_table_006E78D8` | Action 5, step 17's control check (Player_StepStruggle): the held step's piece 0 loads the button-mash count (struggle) for the character from D_006E78D8, and ... |

### [struggle_f2.c](struggle_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00567830` | File 2's empty control check (the test run each frame beside a step): does nothing and answers 0 ("no new action"), so the controls do nothing in those steps |
| `func_00568030` | File 2's empty control check of hurt step 0x14 (20) of action 3 (being hurt; func_00567840 runs it every frame of that step): does nothing and answers 0 ("no ... |
| `func_00568080` | Action 5, step 0's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 0 |
| `func_00568830` | Action 5, step 6's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 6 |
| `func_005689B0` | Action 5, step 4's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 4 |
| `func_00568B30` | Action 5, step 13's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 13 |
| `func_00568C40` | Action 5, step 14's control check (Struggle_RunStepF2): the same as step 13's (func_00568B30), with the count from D_00729010 |
| `func_00568D50` | Action 5, step 15's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 15 |
| `func_00568E70` | Action 5, step 18's control check (Struggle_RunStepF2): on the held step's first piece it loads the button-mash count for the character from D_00729020 and ... |
| `func_00568EF0` | Action 5, step 19's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 19 |
| `func_00569010` | Action 5, step 20's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 20 |
| `func_00569130` | Action 5, step 5's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 5 |
| `func_00569450` | Action 5, step 22's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 22 |
| `func_00569530` | Action 5, step 17's control check (Struggle_RunStepF2): runs once a frame while the character is held in step 17 |

### [struggle_first_two_grabs.c](struggle_first_two_grabs.c)

| Function | What it does |
|---|---|
| `Struggle_RunStepF2` | File 2's control check for action 5 (being held): runs the check of the held step |
| `Struggle_StepGrab1And2` | Action 5, steps 1 and 2's control check (Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2; step 1 is the zombie's hold, held_by_zombie.c; which ... |

### [struggle_mash_steps.c](struggle_mash_steps.c)

| Function | What it does |
|---|---|
| `actor_action_three_step20_zero_stub` | The empty control check of action 3 (being hurt), step 0x14 (20): does nothing and answers 0 ("no new action"), so the controls do nothing during that hurt step |
| `service_struggle_table_006E7858` | Action 5, step 11's control check (the Leechman's hold; Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2): runs once a frame while the Leechman ... |
| `service_struggle_table_006E7860` | Action 5, step 7's control check (Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2): runs once a frame while the character is held in step 7 |
| `service_struggle_table_006E7888` | Action 5, step 3's control check (Neptune's hold; Player_StepStruggle): runs once a frame while Neptune holds the character |
| `service_struggle_table_006E7890` | Action 5, step 9's control check (Player_StepStruggle): runs once a frame while the character is held in step 9 |
| `service_struggle_table_006E7898` | Action 5, step 10's control check (Player_StepStruggle): runs once a frame while the character is held in step 10 |
| `func_00564DC0` | The empty control check of action 5, step 21 (Player_StepStruggle): does nothing and answers 0 |
| `service_struggle_table_006E78C0` | Action 5, step 16's control check (the bite pattern's hold; Player_StepStruggle): runs once a frame while the character is held in step 16 |
| `service_struggle_table_006E78D0` | Action 5, step 8's control check (the dog's hold; Player_StepStruggle in File 1, Struggle_RunStepF2 in File 2): runs once a frame while a dog holds the ... |
| `service_struggle_table_006E78E0` | Action 5, step 12's control check (Player_StepStruggle): runs once a frame while the character is held in step 12 |

Made by `tools/signs.py`.
