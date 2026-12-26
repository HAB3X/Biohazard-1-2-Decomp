# Hit shapes

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [combat](..) > **hit shapes**

**This folder:** The shapes used to test hits: whether two of them overlap, and pushing them apart.

## How it works

- **In the game:** characters and enemies bump into each other and cannot walk through each other; a hit lands only where it touches the body.
- **How:** each character has a sphere or a capsule round it, built every frame from its shadow definition (`hit_shape_building.c`). Once a frame the game tests the shapes that can be hit against each other: sphere against sphere, capsule against sphere, capsule against capsule; where two overlap, it pushes them apart (`overlap_tests.c`, `actor_pushing.c`).
- **Also here:** the blob shadow under each character, and the wall that keeps the players behind the Queen Leech (`push_walls.c`).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actor_pushing.c](actor_pushing.c)

| Function | What it does |
|---|---|
| `Actors_UpdatePushing` | Runs once a frame, after every actor has registered itself: gives each registered actor its hit shape and shadow, pushes the actors that overlap apart, keeps ... |
| `push_actor_pair_apart` | Pushes registered actors ki and kj apart by `push` (the move that takes ki out of kj), and adds what they moved to gHitPushes |
| `Actor_GetPushWeight` | Gives how heavy an actor is: of two overlapping actors the lighter is pushed away |

Drafts that do not match the game yet: `resolve_body_overlap`.

### [ball_in_cone.c](ball_in_cone.c)

| Function | What it does |
|---|---|
| `Hit_FindBallInCone` | Finds where a cone touches a ball |

### [hit_shape_building.c](hit_shape_building.c)

| Function | What it does |
|---|---|
| `get_shape_point` | Gives a point of actor o's shape in the room: `offset1` taken from bone `bone1`, `offset2` from bone `bone2`, or halfway between the two when both bones are ... |
| `build_hit_shape` | Builds actor o's hit shape from its shadow definition (a sphere, or a capsule between two points), moved by how far registered actor i was pushed this frame |
| `set_shadow_from_hit_shape` | Puts actor o's blob shadow under its hit shape: centred on the shape's middle, as long as the shape and turned the way it points (in the floor plane) |
| `set_shadow_from_shadow_def` | Puts actor o's blob shadow where its shadow definition says, without building the hit shape: under the point for a sphere (no length, no turn), or as ... |

### [hit_shapes.c](hit_shapes.c)

| Function | What it does |
|---|---|
| `Hit_RecordActorPair` | Records the attacker and target actor identities on a hit, increments the attacker's hit serial, and mirrors the log to a projectile's owner when present |

### [hit_sphere_contacts.c](hit_sphere_contacts.c)

| Function | What it does |
|---|---|
| `Hit_TestSegmentSphere` | Finds the entry contact point of segment (a, b) against the sphere at center of given radius; returns 1 on hit |

### [overlap_tests.c](overlap_tests.c)

| Function | What it does |
|---|---|
| `test_sphere_overlap` | Tests two spheres; when they overlap, writes in `push` the move that takes sphere A out of sphere B (nothing when the centres coincide) and returns 1 |
| `test_capsule_sphere_overlap` |  |
| `test_capsule_capsule_overlap` | Tests capsule A against capsule B (their radii added): returns 1 when they overlap, and writes in `push` the move that takes B out of A. It looks at where the ... |
| `scale_push_to_depth` | Makes `push` the vector `direction` (which is `distance` long) stretched to the depth of the overlap, `reach` - `distance`. Leaves `push` alone when `distance` ... |
| `find_closest_point_on_segment` | Gives the point of the segment from `start` to `end` (along `dir`, `length` long) that lies closest to `point` |
| `Vec3_PushPastSphere` | Vec3_PushPastSphere: collision, push out of sphere along |

### [push_players_behind_wall_f2.c](push_players_behind_wall_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `push_players_behind_wall` | Keeps the players behind the moving wall: who stands too far ahead in its room is put back |

### [push_walls.c](push_walls.c)

| Function | What it does |
|---|---|
| `set_push_wall` | Turns on a wall of the given kind where actor \*obj stands |
| `clear_push_wall` | Turns the wall off when it is of the given kind |
| `clear_push_walls` | File 1's copy of the same call: turns every wall off |
| `run_push_wall` | Runs the wall once a frame: keeps the players behind it while it is on |

Drafts that do not match the game yet: `push_players_behind_wall`.

### [resolve_body_overlap_f2.c](resolve_body_overlap_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `resolve_body_overlap` | Finds the body that is deepest inside this one, and pushes the two apart, or puts this one back where it was |

### [segment_and_ball.c](segment_and_ball.c)

| Function | What it does |
|---|---|
| `Hit_FindPointOnBall` | Finds the point at which a ball of radius `r` around `mid` is met by the segment from `from` to `to`, when they are no more than `more` apart |

Made by `tools/signs.py`.
