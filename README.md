# Biohazard Outbreak & Outbreak File 2

Decompilation of Biohazard Outbreak and Biohazard Outbreak File 2 (PS2). One source tree builds both games.

No assets or game code are included. You need your own discs.

# OpenOutbreak

**[Download for Windows, macOS and Linux](https://github.com/HAB3X/Biohazard-1-2-Decomp/releases/latest)** · [How to play](openoutbreak/docs/PLAYING.md) · [Controls](openoutbreak/docs/CONTROLS.md) · [Source](openoutbreak)

> **Raccoon City, 1998. The dead are walking, and nobody is coming to save you.**

Eight ordinary people. Ten scenarios. One way out, if you can find it in time. Biohazard Outbreak File 1 and File 2 are back, rebuilt from the ground up for PC, Mac and Linux. Fight your way through a burning city on your own, or bring three friends and hope they don't leave you behind.

![Surviving the streets at 30, 60 and 120 fps](https://raw.githubusercontent.com/HAB3X/OpenOutbreak/main/docs/images/frame-rate.webp)

## The nightmare, clearer than ever

See every stitch, every shadow and every face in the crowd. Outbreak now runs in up to 8K at 60 or 120 fps, in full widescreen, with soft shadows and gunfire that lights up the dark. Want it exactly as you remember it? Original Mode is one switch away.

![Kevin in J's Bar, then and now](openoutbreak/docs/images/file1-close-up.jpg)
![The zoo at night, then and now](openoutbreak/docs/images/file2-close-up.jpg)
![J's Bar in widescreen](openoutbreak/docs/images/file1-comparison.jpg)
![Raccoon Zoo in widescreen](openoutbreak/docs/images/file2-comparison.jpg)

## Face it your way

Keep the classic camera angles that made Outbreak so tense, step in close behind your survivor, or look the horror straight in the eye in first person. Switch whenever you like. In 5.1 and 7.1 surround, you'll hear what's behind you before you see it.

![Classic, third person and first person](openoutbreak/docs/images/cameras.jpg)

## Survive together

Play online with up to four survivors. Open a room, share the code, and go. Talk with voice chat that fades with distance, so when a friend's voice goes quiet, you'll know you've lost them. Set your own rules, vote to skip scenes, and see who makes it out.

![A room of survivors, ready to go](openoutbreak/docs/images/online.jpg)

## Break the rules

Build your own nightmare with custom difficulty. Shuffle every item and enemy, then challenge a friend with the same code. Take on the Daily Challenge. Or throw the rules away completely and let Thanatos loose in J's Bar.

![Thanatos where he was never meant to be](openoutbreak/docs/images/cheats.jpg)

## Every screen belongs in Outbreak

Every menu looks, sounds and feels like it was always part of the game. No pop-ups. No overlays. Nothing to pull you out of Raccoon City.

![Pause and options, in Outbreak's own style](openoutbreak/docs/images/menus.jpg)
![A new view of Raccoon City every time you start](openoutbreak/docs/images/launcher.jpg)

## Key features

- **Two complete games.** Every scenario in File 1 and File 2, in English
- **Online for up to four,** with room codes, passwords and voice chat
- **Three cameras:** classic, third person and first person
- **Smart partners** who follow your orders. Bring up to seven in File 1
- **Custom difficulty,** a randomizer and a Daily Challenge
- **Cheats** that spawn enemies, give any item and take you to any room
- **Unlock Everything,** including survivors you could never play before
- **Up to 8K, widescreen and ultrawide,** at 60 or 120 fps
- **HD texture packs.** Drop one in and play
- **5.1 and 7.1 surround sound,** and a jukebox with the music of both games
- **Full controller, keyboard and mouse support.** Every key and button can be changed
- **Photo mode,** save profiles, PCSX2 save import and updates in the launcher

## Why OpenOutbreak

| | OpenOutbreak | A typical recompiled version |
|---|---|---|
| **First start** | Add your disc and press Play | Builds the game on your PC first |
| **Made from** | Source code, matched to both games | The PS2 program, translated by machine |
| **Settings** | In the game's own menus | In a launcher or a separate window |
| **Online** | Host and join inside the game | Set up outside the game |
| **Available for** | Windows, macOS and Linux | Windows |

## System requirements

| | Windows | macOS | Linux |
|---|---|---|---|
| **System** | Windows 10 or 11, 64-bit | macOS 13 or later | glibc 2.35 or later, such as Ubuntu 22.04 |
| **Processor** | 64-bit Intel or AMD | Apple or Intel | 64-bit Intel, AMD or ARM |
| **Graphics** | Any card with Vulkan | Any Mac that runs macOS 13 | Any card with Vulkan |

**You need your own Japanese discs:** File 1 (SLPM-65428), File 2 (SLPM-65692), or both. No game data is included.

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
