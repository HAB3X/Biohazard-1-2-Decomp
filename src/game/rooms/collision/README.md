# Collision

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [rooms](..) > **collision**

**This folder:** Floor heights, walls and triangles of the room.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [collision.c](collision.c)

| Function | What it does |
|---|---|
| `Coll_IsOverGrid1` | Whether p is over grid 1 (in x/z) |
| `Coll_GetGrid0Triangles` | The triangle list of grid 0's cell under p |
| `Coll_GetGrid1Triangles` | The triangle list of grid 1's cell under p |
| `Coll_IsPointInTriangle` | Whether p (on the triangle's plane) is inside it: the angles it sees the edges under add up to a full turn |
| `convert_collision_header_to_type_bit` | A triangle's flags with its kind as a bit (kinds 0-15) |
| `Coll_FindFloor` | The floor under p (the highest facing up below p + 100, of kind want or, with 0xFF, any without bit 0x80): its height (p's own when none), normal, info, and ... |
| `Char_FindFloor` | The floor under p for character o (its height, normal, kind, sub-kind and id) |
| `Coll_GetFloorHeight` | The height of the floor under p (want: a kind, 0xFF any); kind gets the floor's |
| `find_floor_with_local_scratch` | The same, wanting the floor's sub-kind |
| `Coll_AddObjectTriangle` | A new object triangle a, b, c with normal n (kind 0, flags 0x27), listed in gObjectTriList; 0 when all 31 are taken |
| `probe_rotated_offset_against_grid` | Probes from o's position (at off's height) to off turned by ang; on a hit of a door-like triangle (0x4000) returns its lock state (D_00470928, 2 bits by the ... |
| `NormalClipFace` | Whether p (on its plane) is inside triangle v (normal n) |
| `Coll_SphereVsTriangle` | Whether sweep s touches triangle t (from its front): noted in gWallTouchIsEdge on (the plane at the sphere, or where the move crosses it; then the nearest ... |
| `Coll_GrowPushBox` | Grows the push box acc (the most each way: [0..2] up, [3..5] down) to take in v |
| `Coll_ResolveHits` | Turns this frame's wall touches (gWallTouchIsEdge on) into one push for sweep s, added to push (no longer than gPushLimitShare of the move): faces each push; ... |
| `Coll_PutOnFloor` | Puts out's position (0x30) on the floor under p: p's x and z, the floor's height; out's start becomes the matrix tilting to the floor |

Drafts that do not match the game yet: `filter_collision_record_by_type_masks`, `Coll_SweepSphereContacts`, `classify_segment_plane_crossing`, `Coll_PushOutVector`.

### [collision_f2.c](collision_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `get_collision_header_two_bits` | The lock state (2 bits) of the door a contact's flags name in bits 24 to 27, when flag 0x4000 marks it as a door and the current room has one with that number; ... |

### [get_collision_header_two_bits_f1.c](get_collision_header_two_bits_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_collision_header_two_bits` | The 2-bit state (D_00470928) of the lock a collision header names (flag 0x4000, its number in bits 24 to 27) while the room's counter for it is above 0; else 0 |

Made by `tools/signs.py`.
