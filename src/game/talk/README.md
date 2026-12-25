# Talk

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **talk**

**This folder:** The lines characters say out loud, and what decides when each one is said.

## How it works

- **In the game:** the lines characters say out loud during play (the ad-libs), and what decides when each one is said.
- **How:** each frame the game asks who wants to talk; a line (talk entry) is said only when its conditions pass (`conditions/`), then the speech is shown (`speech/`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [conditions/](conditions) | Conditions that decide which line or event is allowed | 89 |
| [speech/](speech) | Choosing, saying and showing spoken lines | 59 |

Made by `tools/signs.py`.
