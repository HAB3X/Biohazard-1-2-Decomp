# Cocoon

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **cocoon**

**This folder:** The moth cocoon that holds a victim (enemy type 38): it hangs there, an event opens it, and it fades away.

## How it works

- **In the game:** the moth cocoon that holds a victim: scenery that takes part in one event. It hangs there, the event opens it, and it fades away (File 1 only).
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its actions: 0 set up, 1 its event, 3 fading out, 4 hidden.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cocoon_f1.c](cocoon_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Cocoon_Update` | Runs the cocoon for one frame: calls the function for its action |
| `Cocoon_Init` | Action 0: sets the cocoon up when the room loads |
| `Cocoon_RunEventAction` | Action 1, the cocoon's event: in step 0 the cocoon waits while the event's scripted scene runs (follow_linked_sequence_actor plays its part of the scene; what ... |
| `Cocoon_OpenAfterDelay` | The cocoon opens: its motion plays and it fades, and after a wait its opened parts are swapped in |
| `Cocoon_PlayAndFade` | Plays the cocoon's motion and fades it out |
| `Cocoon_FadeOut` | Action 3: the cocoon goes on fading after its motion has ended, by the same step each frame, and is hidden (action 4) when nothing is left |
| `Cocoon_Hide` | Action 4: the cocoon is hidden |
| `Enemy_StartMotionAtOnce` | Starts a motion (an animation) from its first frame, straight into the new pose with no fade from the old one |
| `Cocoon_ShowOpenedParts` | Swaps in the opened cocoon: of the model's seven parts, parts 3, 4 and 5 are shown and parts 0, 1, 2 and 6 are hidden |

Made by `tools/signs.py`.
