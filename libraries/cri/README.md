# Cri

**You are in:** [start](../README.md) > [libraries](..) > **cri**

**This folder:** CRI: sound and video playback.

## How it works

- CRI Middleware's libraries for sound and video: ADX for music, voices and sound streams, Sofdec for the movies, and the parts they share.
- Data goes from the disc (CRI's file reading) through pipes (stream joints) into a decoder, which gives plain sound or pictures.
- The game's side is in src/engine/movies and src/engine/sound. The words CRI uses (pipe, unpacker, decoder, player) are in the word list in libraries/README.md.

Built into the main executable, NETHTTP.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [adx/](adx) | CRI ADX: music and sound streams | 815 |
| [files/](files) | CRI's file system, and its disc and host file reading | 174 |
| [mpeg_video/](mpeg_video) | CRI's MPEG video decoder | 179 |
| [not_identified/](not_identified) | CRI code whose part of CRI's libraries nobody has worked out | 181 |
| [sofdec/](sofdec) | CRI Sofdec: the movie player | 1,508 |
| [stream_joint/](stream_joint) | CRI's stream joints: the buffers that pass data between its parts | 88 |
| [system/](system) | CRI's shared helpers | 142 |

Made by `tools/signs.py`.
