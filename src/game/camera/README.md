# Camera

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **camera**

**This folder:** The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camera_shake_by_keys_f2.c](camera_shake_by_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_ShakeCameraByKeys` | Moves the camera and what it looks at up and down by a table of keys, for so many frames or until the table's end |

### [room_camera_data.c](room_camera_data.c)

### [room_cameras.c](room_cameras.c)

| Function | What it does |
|---|---|
| `RoomCam_Load` | Sets up the room's cameras from the room's camera file |
| `RoomCam_BuildZoneEdges` | Works out one end of a camera's zone: two of its corners on the floor, and the direction of each of the two edges there |
| `UnitNormalVectorCCW` | Works out which way a triangle faces: a direction of length 1 at right angles to it |
| `Plane_IsInFront` | Returns 1 when point p is on the front side of the flat surface through q that faces direction n; 0 when not |
| `RoomCam_SetFixed` | Points the game's camera for a fixed room camera (type 1) |
| `RoomCam_PlayerRatio` | Returns how far our player is from one end of a camera's zone to the other: 0 at that end, 1 at the far side |
| `RoomCam_PointRatio` | Returns how far a point on the floor is across one end of a camera's zone: its distance in from the first edge, divided by the sum of that and its distance in ... |
| `RoomCam_BlendPoint` | Finds the point between a camera's two points of one pair, in the proportion t to u |
| `RoomCam_SetRail` | Points the game's camera for a rail camera (types 2 to 7 and 9) |
| `RoomCam_PathStep` | Returns the camera n places further along a path |
| `RoomCam_SetPath` | Points the game's camera for a path camera (type 8) |
| `MsgCam_UpdateKeys` | Moves the camera through a message scene, from key frames |
| `MsgCam_UpdateCut` | Moves the camera through a "cut": a camera move stored as twelve curves |

Drafts that do not match the game yet: `RoomCam_IsPlayerInside`, `RoomCam_ChooseAndUpdate`.

Made by `tools/signs.py`.
