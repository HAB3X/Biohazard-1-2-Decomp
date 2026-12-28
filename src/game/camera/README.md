# Camera

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **camera**

**This folder:** The camera: the room's fixed cameras, rails and paths, which one is in use, and the cut-scene camera.

## How it works

- **In the game:** the fixed camera angles of each room, and which one shows the player as they walk about; also the closer views when the camera shows an item or a door.
- **Data:** the room's cameras come from section 0 of the room's `.rdt` file: camera types 1 to 9, the camera's and its target's places, the field of view (from caprado's notes, not checked against our code; [FORMATS.md](../../../docs/FORMATS.md)).
- **How:** each frame the game checks which camera covers the player and switches to it. `room_camera_data.c` holds the fixed distances for item and door views, a second set for a player in danger, and the camera shake.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camera_shake_by_keys_f2.c](camera_shake_by_keys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_ShakeCameraByKeys` | Moves the camera and the point it looks at up and down together, so that the picture shakes, by a list of heights that starts over at its end |

### [room_cam_choose_and_update_f2.c](room_cam_choose_and_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomCam_ChooseAndUpdate` | Picks the camera whose box holds the player, or the one that is forced; sets its light, fog and what it shows, and moves it |

### [room_cam_is_player_in_box_f2.c](room_cam_is_player_in_box_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomCam_IsPlayerInBox` | Tells whether the player stands inside the box that a room camera covers: behind all six of its sides |

### [room_camera_data.c](room_camera_data.c)

### [room_camera_update_override_f1.c](room_camera_update_override_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RoomCamera_UpdateOverride` | Every frame of play (Game_UpdateFrame): runs the special view something asked for (gRoomCameras.view), or picks the room's normal camera when there is none or ... |

### [room_camera_update_override_f2.c](room_camera_update_override_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RoomCamera_UpdateOverride` | Every frame of play (Game_UpdateFrame): runs the special view something asked for (gRoomCameras.view), or picks the room's normal camera when there is none or ... |

### [room_cameras.c](room_cameras.c)

| Function | What it does |
|---|---|
| `RoomCam_Load` | Sets up the room's cameras from the room's camera file |
| `RoomCam_BuildZoneEdges` | Works out one end of a camera's zone: two of its corners on the floor, and the direction of each of the two edges there |
| `RoomCam_ChooseAndUpdate` |  |
| `UnitNormalVectorCCW` | Works out which way a triangle faces: a direction of length 1 at right angles to it |
| `Plane_IsInFront` | Returns 1 when point p is on the front side of the flat surface through q that faces direction n; 0 when not |
| `RoomCam_IsPlayerInside` | Tells whether our player's character stands inside a camera's zone |
| `RoomCam_SetFixed` | Points the game's camera for a fixed room camera (type 1) |
| `RoomCam_PlayerRatio` | Returns how far our player is from one end of a camera's zone to the other: 0 at that end, 1 at the far side |
| `RoomCam_PointRatio` | Returns how far a point on the floor is across one end of a camera's zone: its distance in from the first edge, divided by the sum of that and its distance in ... |
| `RoomCam_BlendPoint` | Finds the point between a camera's two points of one pair |
| `RoomCam_SetRail` | Points the game's camera for a rail camera (types 2 to 7 and 9) |
| `RoomCam_PathStep` | Returns the camera n places further along a path |
| `RoomCam_SetPath` | Points the game's camera for a path camera (type 8) |
| `MsgCam_UpdateKeys` | Moves the camera through a message scene, from key frames |
| `MsgCam_UpdateCut` | Moves the camera through a "cut": a camera move stored as twelve curves |

Made by `tools/signs.py`.
