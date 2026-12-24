# Cocoon

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **cocoon**

**This folder:** Moth cocoon holding a victim (type 38).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cocoon_f1.c](cocoon_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Cocoon_Update` | Runs the cocoon for one frame: calls the function for its action |
| `Cocoon_Init` | Action 0: sets the cocoon up when the room loads |
| `Cocoon_RunEventAction` | Action 1, the cocoon's event: step 0 follows the actor the event is about; step 1 opens the cocoon and fades it |
| `Cocoon_OpenAfterDelay` | The cocoon opens: its motion plays and it fades, and after a wait its opened parts are swapped in |
| `Cocoon_PlayAndFade` | Plays the cocoon's motion and fades it out |
| `Cocoon_FadeOut` | Action 3: the cocoon goes on fading after its motion has ended, by the same step each frame, and is hidden (action 4) when nothing is left |
| `Cocoon_Hide` | Action 4: the cocoon is hidden |
| `start_motion_tracks_with_zero_blend` | Starts a motion (an animation) from its first frame with no blend (straight into the new pose) |
| `Cocoon_ShowOpenedParts` | Swaps in the opened cocoon: of the model's seven parts, parts 3, 4 and 5 are shown and parts 0, 1, 2 and 6 are hidden |

Made by `tools/signs.py`.
