# Cocoon

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **cocoon**

**This folder:** Moth cocoon holding a victim (type 38).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cocoon_f1.c](cocoon_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Cocoon_Update` | The cocoon's frame: runs its action from D_006D57B0 (0 set-up, 1 its event, 3 fading out, 4 hidden) |
| `Cocoon_Init` | Sets the cocoon up in action 1, waiting for its event; hidden and in action 4 when its enemy set says the event has already run (or event flag 0x10000000 is ... |
| `Cocoon_RunEventAction` | Action 1: in step 0 follows the actor of its event (follow_linked_sequence_actor); in step 1 opens after a wait and fades out |
| `Cocoon_OpenAfterDelay` | Plays and fades the cocoon and, when its wait runs out, swaps in the opened cocoon's parts |
| `Cocoon_PlayAndFade` | Plays the cocoon's motion and moves it to action 3 when it ends; past the frame in timer1 the colour fades out evenly and the cocoon hides once its alpha runs ... |
| `Cocoon_FadeOut` | Action 3: lowers the cocoon's colour by a fixed step each call and, once it is dark, hides it (action 4) |
| `Cocoon_Hide` | Hides the actor |
| `start_motion_tracks_with_zero_blend` | Starts a motion on all layers without a blend |
| `Cocoon_ShowOpenedParts` | Shows parts 3 to 5 of the model and hides 0, 1, 2 and 6: the cocoon as its event opens it |

Made by `tools/signs.py`.
