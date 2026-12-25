/* FILE 1 ONLY | game > rooms > objects > place_shapes_f1.c */
/* The shapes of File 1's room objects: how many grid squares (50 units each) each takes up, as one rectangle for
   each of its four quarter turns. The object's own square stays the same as it turns.

   Each SHAPE(width, height, depth) row is one shape; gRoomObjTypes names a shape by its place in this table.

   Games: File 1 only.
   Versions: Japanese. */
#include "roomslot.h"

#define SHAPE(w, h, d) \
    { {{0, 0, w, d}, {0, 1 - w, d, 1}, {1 - w, 1 - d, 1, 1}, {1 - d, 0, 1, w}}, w, h, d }

PlaceShape D_006EF480[] = {
    SHAPE(1, 1, 1),
    SHAPE(2, 2, 2),
    SHAPE(3, 2, 2),
    SHAPE(4, 2, 2),
    SHAPE(10, 3, 4),
    SHAPE(4, 4, 4),
    SHAPE(1, 2, 1),
    SHAPE(1, 1, 3),
    SHAPE(1, 3, 1),
    SHAPE(2, 5, 1),
};

#undef SHAPE
