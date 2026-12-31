# Biohazard Outbreak & Outbreak File 2

Decompilation of Biohazard Outbreak and Biohazard Outbreak File 2 (PS2). One source tree builds both games.

No assets or game code are included. You need your own discs.

# OpenOutbreak

**The PC port made from this decompilation. Both games, in English, on Windows, macOS and Linux.**

**[Download](https://github.com/HAB3X/Biohazard-1-2-Decomp/releases/latest)** · [How to play](openoutbreak/docs/PLAYING.md) · [Controls](openoutbreak/docs/CONTROLS.md) · [Its source](openoutbreak)

You need your own Japanese discs: File 1 (SLPM-65428), File 2 (SLPM-65692), or both.

## Smoother

![The same scene at 30, 60 and 120 fps, slowed down](https://raw.githubusercontent.com/HAB3X/OpenOutbreak/main/docs/images/frame-rate.webp)

The PS2 ran at 30. Slowed down here so you can see the difference.

## Sharper

![File 1 up close at PS2 resolution and at 4K](openoutbreak/docs/images/file1-close-up.jpg)
![File 2 up close at PS2 resolution and at 4K](openoutbreak/docs/images/file2-close-up.jpg)

## Widescreen, light and shadow

![File 1 on a TV and in widescreen](openoutbreak/docs/images/file1-comparison.jpg)
![File 2 on a TV and in widescreen](openoutbreak/docs/images/file2-comparison.jpg)

## Three cameras

![Original, third person and first person](openoutbreak/docs/images/cameras.jpg)

## Surround sound

5.1 and 7.1, with every sound coming from where it is in the room. A zombie behind you sounds behind you, whichever camera you use.

## Menus that belong in the game

![Pause, display, graphics and controls](openoutbreak/docs/images/menus.jpg)

**Cheats**

![The cheats menu, and enemies that don't belong in J's Bar](openoutbreak/docs/images/cheats.jpg)

**The launcher,** with the game's own art, read from your disc

![The launcher with different backgrounds](openoutbreak/docs/images/launcher.jpg)

## Online

![Network Play, hosting, joining and the waiting room](openoutbreak/docs/images/online.jpg)

- Host or join from inside the game, with up to four players
- Share a room code, set a password, or keep it to your home network
- Voice chat: hold a key to talk, and hear friends from where they stand
- Type in the waiting room, and see everyone get ready
- Set your own rules, and everyone plays by them
- Vote to skip a scene, and see the count

## Why choose OpenOutbreak

| | OpenOutbreak | A typical recompiled version |
|---|---|---|
| **First start** | Add your disc and press Play | Builds the game on your PC first |
| **Made from** | Source code, matched to both games | The PS2 program, translated by machine |
| **Settings** | In the game's own menus | In a launcher or a separate window |
| **Online** | Host and join inside the game | Set up outside the game |
| **Downloads for** | Windows, macOS and Linux | Windows |

- **Made for Outbreak.** Everything new looks and sounds like Capcom put it there.
- **More to play with.** Partners who take orders, your own difficulty, spawned enemies and photo mode, all in one place.
- **True to the original.** Every scenario was played to the end against the PS2 game's own code.
- **Open all the way down.** Made from the source in this repository, with no emulator inside.

## Features

**Play**
- Every scenario in File 1 and File 2, plus the training, Elimination and Showdown
- Original, third person and first person cameras
- Custom difficulty, offline and online
- Randomizer with codes to share, and a Daily Challenge
- Smart partners who take orders, and a choice of who comes with you: up to seven in File 1
- Cheats: spawn enemies from other scenarios, take any item, go to any room
- Photo mode
- Unlock Everything, with the hidden characters. Your save stays as it is
- Online play for up to four, with voice chat, room codes and passwords
- English text, menus and subtitles

**Picture**
- Up to 8K, widescreen and ultrawide, 60 and 120 fps
- Soft shadows, and gunfire that lights the room
- HD texture packs: drop one on the launcher
- Runs on graphics cards back to Vulkan 1.0
- Original Mode, just as it was on the disc

**Controls**
- Mouse aiming, drag-and-drop inventory, weapons on the wheel
- Xbox, PlayStation and other controllers
- Every key and button can be changed
- Auto aim and quick shot

**Sound**
- Separate volumes for music, effects, voices, movies and menus
- Surround sound in 5.1 and 7.1, and a jukebox

**Launcher**
- Checks your disc, backs up your saves, and imports them from PCSX2
- Profiles, each with its own saves, settings and controls
- Updates from inside the launcher
- The game's own artwork behind it, read from your disc

# The decompilation

## Versions

| Version | Serial | SHA-1 | Matching |
| --- | --- | --- | --- |
| Outbreak, Japan | SLPM_654.28 | `0211217647e5ad47aec97073feb8b8f9265d361b` | OK |
| Outbreak, USA 1.01 | SLUS_207.65 | `dcbbcbf936fa3acb48ce1e8861f315d702e929b3` | 96.7% |
| Outbreak, USA 2.00 | SLUS_207.65 | `db2b4916e6979b14b202dff529d4b8de85e95a90` | 96.7% |
| Outbreak, Europe | SLES_515.89 | `a4bfdcf7a8a0c453d8f40f014475618aa60f0fa4` | 97.6% |
| File 2, Japan | SLPM_656.92 | `5c82ff5cabe85ddea2a92fbd4e70cbe630dcaa9e` | OK |
| File 2, USA | SLUS_209.84 | `9fff052fd75db07fbef93425cd43e437508f06af` | 95.2% |
| File 2, Europe | SLES_533.19 | `a8b7399770877ee0e0606d5cb775ac424a2c926d` | 91.4% |

## Status

- Both Japanese versions build byte-identical. Nearly everything outside DNAS is C.
- USA and Europe are in the same tree and still being matched.
- DNAS (Sony's online check) is still part assembly and isn't counted in the USA/Europe numbers.
- About 900 functions still have no real name, and some names are guesses.

Full tables are in [PROGRESS.md](PROGRESS.md).

## Building

Linux, macOS or WSL2. Needs Python 3.12+ and MIPS binutils.

Put your disc images in `orig/SLPM_654.28/` and `orig/SLPM_656.92/`, then:

```sh
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
python3 configure.py f1 f2
python3 configure.py --tools-only
python3 -I tools/build.py f1 f2
```

macOS needs a small VM for ee-gcc, see [docs/COMPILER.md](docs/COMPILER.md).

## Contributing

Run `python3 -I tools/firewall.py --install` first, it stops game data getting committed. Open an issue to say what you're working on. [docs/HELP_WANTED.md](docs/HELP_WANTED.md) has a list of things to do.

## Credits

- [zm2283145](https://github.com/zm2283145/Biohazard-1-2-Decomp): enemy code, most of the USA and Europe code
- rashidmoviestar: matched code
- [mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp): shared Capcom framework code

Third party code is listed in [THIRD_PARTY.md](THIRD_PARTY.md). The port in [openoutbreak](openoutbreak) is MIT. Everything else is CC0.
