/* NETWK.BIN: constants that differ between the two games (command ids, offsets into works that File 2 made bigger),
   written once with both values. */
#ifndef NETWK_VER_H
#define NETWK_VER_H

#ifdef VERSION_F2
#define BY_GAME(file1, file2) (file2)
#else
#define BY_GAME(file1, file2) (file1)
#endif

#endif
