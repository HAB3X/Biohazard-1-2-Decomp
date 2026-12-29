# PC port

The PC port is [OpenOutbreak](https://github.com/HAB3X/OpenOutbreak).

Rules that keep the C here usable on PC:

- Use a symbol for game data (`extern char gDiscPrefix[];`), not a fixed address.
- Keep structs as the game lays them out. Pointers are 4 bytes.
- Put code for one side only under `#ifdef PLATFORM_PC`.
