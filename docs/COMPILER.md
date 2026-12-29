# Compilers

`python configure.py --tools-only` downloads them into `tools/compilers/`. `config/versions.json` holds the default.
A file that needs another compiler or other flags names it on its first line: `// cc: <compiler> <flags>`.

| Code | Compiler | Flags |
|---|---|---|
| Games, default | `mwcps2-3.0b52-030722` | `-O3 -str readonly` |
| Games, about 560 files | `mwcps2-3.0b38-030307` | mostly `-O4` or `-O3`, with `-str readonly` |
| Games, about 20 files | `mwcps2-3.0.3-020716`, `mwcps2-3.0.1-020123`, `mwcps2-3.0-011126` | mostly `-O3` |
| CRI, the C library, part of Sony's and RSA's libraries | `ee-gcc2.96` | `-O2 -G0` |
| The rest of Sony's and RSA's libraries | `ee-gcc2.9-991111`, `ee-gcc2.9-991111-01` | `-O2 -G0` |

`+as210` after an ee-gcc 2.9 name uses 2.96's assembler.

## How the game compiler was found

- 2.3 and 2.4 write MMI register moves (`padduw`) where the games use `daddu`.
- The `.comment` `MW MIPS C Compiler (2.4.1.01)` in the main ELF is not from the game code.
- Of the builds tried, only 3.0b38, b50 and b52 compile `get_file_length` correctly.
- Where a `switch` starts above 0, b38 and older index the jump table with `addi`. b50 and b52 use `addiu`. The games
  have both, so some files are b38.
- Devil May Cry 3 was built with b52 too.

The overlays are in Metrowerks' `MWo3` format, so the Metrowerks linker built them.

`memcpy` and `memmove` come from an ee-gcc build nobody has ([KNOWN_GAPS.md](KNOWN_GAPS.md)).

## Running them

The Metrowerks compilers run through `wibo`, which `configure.py` downloads. The ee-gcc builds are 32-bit x86 Linux
programs.

- Linux x86-64: `sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install libc6:i386`
- Linux arm64: also `qemu-user` and the binfmt entry below.
- macOS: a [Lima](https://lima-vm.io) VM with Ubuntu arm64 that mounts this folder at the same path. It is called
  `bh-linux`, or whatever `$EEGCC_VM` says, and `build.py` starts it. Rosetta can't run 32-bit programs. Set it up once,
  inside the VM:

```sh
sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install -y libc6:i386 qemu-user
echo ':qemu-i386:M::\x7fELF\x01\x01\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x03\x00:\xff\xff\xff\xff\xff\xfe\xfe\x00\xff\xff\xff\xff\xff\xff\xff\xff\xfe\xff\xff\xff:/usr/bin/qemu-i386:F' \
    | sudo tee /etc/binfmt.d/qemu-i386.conf && sudo systemctl restart systemd-binfmt
```
