# Collision

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **collision**

**This folder:** Floor heights, walls and triangles of the room.

## How it works

- **In the game:** what stops characters walking through walls and keeps their feet on the floor.
- **How:** the room's walls are triangles; each frame a character's move is tested against them and its height set from the floor below.
- **Data:** in the room's wall file each wall is a triangle with a direction and flags: bit 0 blocks players, bit 1 blocks attacks, bit 5 blocks enemies, plus an action code such as climbing steps or water (from caprado's notes, not checked against our code). A wall triangle can belong to a door, whose lock state the game reads (`collision_f2.c`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [coll_find_ball_hit.c](coll_find_ball_hit.c)

| Function | What it does |
|---|---|
| `Coll_FindBallHit` | Finds the first wall a ball of radius r hits on its way from prev to cur: tries the walls of the grid squares on the way, then those of four squares, two by ... |

### [coll_sweep_crosses_plane_f2.c](coll_sweep_crosses_plane_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Coll_SweepCrossesPlane` | Whether the way from one point to another goes through a plane, and where |

### [coll_triangle_counts_f1.c](coll_triangle_counts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Coll_TriangleCounts` | Whether triangle t counts: its kind (low byte) is one of the bits of want's low half, its flags (high half) meet want's, it isn't one of skip's kinds or flags ... |

### [coll_triangle_counts_f2.c](coll_triangle_counts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Coll_TriangleCounts` | Tells whether a triangle of the room counts: it is of a kind and flag that is wanted and of none to skip, and a door is shut |

### [collision.c](collision.c)

| Function | What it does |
|---|---|
| `Coll_IsOverGrid1` | Whether point p lies over the floor grid (grid 1), seen from above: 1 yes, 0 no (outside the room's floor plan) |
| `Coll_GetGrid0Triangles` | The list of wall triangles in the wall grid's square under point p (the list ends with -1, a mark that is not a triangle) |
| `Coll_GetGrid1Triangles` | The list of floor triangles in the floor grid's square under point p (the list ends with -1, a mark that is not a triangle) |
| `Coll_IsPointInTriangle` | Whether point p, lying on the flat of triangle t, is inside the triangle: 1 yes, 0 no |
| `Coll_InfoAsWantBits` | Turns a triangle's info word (its packed description: the kind in the lowest bits, the flags in the high half, the top 16 of its 32 bits) into the form the ... |
| `Coll_FindFloor` | Finds the floor under point p: the game runs it whenever a character, item or effect needs to stand on the floor (through Char_FindFloor, Coll_GetFloorHeight, ... |
| `Char_FindFloor` | Finds the floor under point p for character o and stores it in the character: its height, facing, kind, sub-kind and number |
| `Coll_GetFloorHeight` | The height of the floor under point p; kind gets the floor's kind |
| `Coll_GetFloorSubKind` | The height of the floor under point p, like Coll_GetFloorHeight, but sub gets the floor's sub-kind instead |
| `Coll_AddObjectTriangle` | Adds a wall triangle for a room object, so characters bump into it |
| `Coll_DoorLockAhead` | Looks ahead of an enemy for a locked door: zombies and leech men use it to decide whether a door in front of them can be opened |
| `is_listed` | Whether wall t is one of the n in list |
| `Coll_SweepSphereContacts` | Tests a moving character, as a ball of radius r going from "from" to "to", against the walls, and works out the push that keeps it out of them |
| `Coll_SweepCrossesPlane` | Tells whether a moving ball goes through the flat of a wall (the plane through point p that faces along n), and where |
| `NormalClipFace` | Whether point p, on the flat of the triangle with corners v (nine numbers) facing n, is inside it: 1 yes, 0 no |
| `Coll_SphereVsTriangle` | Whether moving ball s touches wall t from the wall's front: 1 yes (the touch is noted), 0 no |
| `Coll_PushOutVector` | The push that moves ball s off wall touch number k: out gets it; 1 when there is one, 0 when not |
| `Coll_GrowPushBox` | Takes push v into the push box acc, which keeps the biggest push each way along each axis (the room's three directions: x across, y up, z front to back): ... |
| `Coll_ResolveHits` | Turns all of a move's wall touches into one push that moves ball s back out of the walls, and adds it to push |
| `Coll_PutOnFloor` | Puts a model on the floor under point p, tilted to the floor's slope |

### [collision_f2.c](collision_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `get_collision_header_two_bits` | The lock state (0 to 3) of the door a wall triangle belongs to; enemies use it when they run into a door |

### [get_collision_header_two_bits_f1.c](get_collision_header_two_bits_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_collision_header_two_bits` | The lock state (0 to 3) of the door a wall triangle belongs to; enemies use it when they run into a door |

Made by `tools/signs.py`.
