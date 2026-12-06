#ifndef VER_H
#define VER_H

/* A value that differs between the two games in code both build: the first for File 1, the second for File 2 (a struct
   offset past 0xB98 in the actors, a motion id, ...). */
#ifdef VERSION_F2
#define VER(f1, f2) (f2)
#else
#define VER(f1, f2) (f1)
#endif

#endif
