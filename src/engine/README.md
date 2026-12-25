# Engine

**You are in:** [start](../README.md) > [src](..) > **engine**

**This folder:** The engine: drawing, sound, files, memory, controllers, movies.

## How it works

- The engine is the base every other part stands on: reading the disc, memory, controllers, drawing, sound, movies, text and saving.
- The game runs at 30 frames a second. Each frame it reads the controllers, runs the game, builds the lists of things to draw and sends them to the graphics chip.
- Most of it is shared by File 1 and File 2 and sits in SUBMAIN.BIN, the main program.
- Each folder below has its own "How it works". Words used here are explained in libraries/README.md and docs/GLOSSARY.md.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [controllers_and_keyboard/](controllers_and_keyboard) | Controllers, vibration and USB keyboards | 56 |
| [drawing/](drawing) | Setting up the screen and sending things to be drawn, the in-game scene among them | 183 |
| [files_and_disc/](files_and_disc) | Reading files from the disc and the hard drive | 83 |
| [maths/](maths) | Angles, vectors and matrices | 116 |
| [memory/](memory) | Handing out memory | 50 |
| [memory_cards/](memory_cards) | Saving to and loading from memory cards | 83 |
| [models_and_animation/](models_and_animation) | 3D models and how they move | 285 |
| [movies/](movies) | Playing the movies (CRI Sofdec) | 52 |
| [not_sorted_yet/](not_sorted_yet) | Code whose place nobody has worked out yet | 197 |
| [pictures_and_textures/](pictures_and_textures) | Pictures, textures and video memory | 80 |
| [sound/](sound) | Sound effects and music | 109 |
| [starting_up/](starting_up) | Starting the game, the options and running each frame | 321 |
| [text/](text) | Fonts and writing text on the screen | 109 |

Made by `tools/signs.py`.
