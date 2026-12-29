# Roadmap

State on 29 December 2026. Current numbers are in [PROGRESS.md](../PROGRESS.md).

## Done

- Both Japanese versions rebuild byte for byte, all 19 programs.
- Every function in the Japanese function lists matches. Nearly everything outside DNAS is C. About 165 routines a game
  were assembly originally, and about 25 library functions a game are pasted assembly.
- The programs changed by the English patch rebuild too ([TRANSLATION.md](TRANSLATION.md)).
- USA and Europe build from the same tree, 91% to 98% matched without DNAS.

## Now

- Match what is left on the USA and Europe discs ([DECOMPILING.md](DECOMPILING.md)).

## Next

1. DNAS, Sony's online check. C covers 61% of the code bytes of File 1's `NETDNAS`, 70% of File 2's and 29% of
   `INSDNAS`, mostly RSA's library. Most of Sony's own code is assembly.
2. Names. About 900 functions are still called `func_XXXXXXXX`, and many struct members and globals have no name.
3. The prototypes: File 1's Japanese preview (November 2003) and USA beta (December 2003), and File 2's USA review
   build (January 2005).

The PC port is a separate project: [OpenOutbreak](https://github.com/HAB3X/OpenOutbreak).
