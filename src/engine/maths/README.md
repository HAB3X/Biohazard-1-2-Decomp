# Maths

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **maths**

**This folder:** Angles, vectors and matrices.

## How it works

- The sums the game does on positions and turns: angles, directions (vectors) and turning tables (matrices).
- A full turn is 65,536 (0x10000) of the game's angle units; the maths library works in radians (a full turn is about 6.28) and the game converts between the two.
- A matrix holds a 3 by 3 part (how a thing is turned and sized) and a move (where it is). The functions turn it about the x, y (up-down) and z (front-back) lines, in a set order.
- Many of these run on the PS2's vector unit (VU0) (VU0, the console's maths helper), such as the square root, sine and cosine.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [engine_math.c](engine_math.c)

| Function | What it does |
|---|---|
| `flPS2SinCosFast` | File 2's symbol list starts a second piece at L_poly; the routine runs on into it |
| `flPS2SinCosFastTail` | The second half of File 2's flPS2SinCosFast: the sum of powers and the sine |
| `flSinCos` | Gives the sine (s) and cosine (c) of angle x, through the fast routine above (flPS2SinCosFast) |
| `flmatInit` | Sets matrix m to the identity: the matrix that changes nothing (no turn, size 1, no move) |
| `flmatInit33` | Sets m's 3x3 part to the identity (no turn, size 1) and keeps its move |
| `flmatMakeScale` | Sets m to a matrix that only sizes things: x, y and z times their scale, no turn, no move |
| `flmatMakeScale33` | Sets m's 3x3 part (the turn and size numbers) to a sizing by x, y and z (no turn) and keeps its move |
| `flmatMakeTrans` | Sets m to a matrix that only moves things, by x, y and z |
| `RotateX` | Turns matrix m further by angle (in radians) about the x axis, the left-right line, so a nod up or down: m's 3x3 part (the turn and size numbers) becomes m ... |
| `RotateY` | Turns matrix m further by angle about the y axis (a turn left or right): m's 3x3 part becomes m times the turn |
| `RotateZ` | Turns matrix m further by angle about the z axis (a roll): m's 3x3 part becomes m times the turn |
| `flmatRotX33` | Turns matrix m further by angle about the x axis (3x3 part only) |
| `flmatRotY33` | Turns matrix m further by angle about the y axis, the up-down line (3x3 part only) |
| `flmatRotZ33` | Turns matrix m further by angle about the z axis, the front-back line (3x3 part only) |
| `flmatSetXYZ33` | Sets m's turn to angle x about the x axis, then y about y, then z about z, from no turn |
| `flmatSetXZY33` | Sets m's turn to angle x about the x axis, then z about z, then y about y, from no turn |
| `flmatSetYXZ33` | Sets m's turn to angle y about the y axis, then x about x, then z about z, from no turn |
| `flmatSetZYX33` | Sets m's turn to angle z about the z axis, then y about y, then x about x, from no turn |
| `flmatRotXYZ33` | Turns m further: angle x about the x axis, then y about y, then z about z |
| `flmatRotXZY33` | Turns m further: angle x about the x axis, then z about z, then y about y |
| `flmatRotZYX33` | Turns m further: angle z about the z axis, then y about y, then x about x |
| `flmatRotZXY33` | Turns m further: angle z about the z axis, then x about x, then y about y |
| `flmatMakeLookAt` | Makes the camera's view matrix: a camera at eye looking at target, with up as roughly "up". Drawing puts every point through it to see it from the camera |
| `flmatTranspose33` | Swaps m's 3x3 part (the turn and size numbers) across its diagonal, the line of numbers from top left to bottom right: row 1 becomes column 1 and so on |
| `flmatMul` | Multiplies two matrices: dst = lpsrc1 \* lpsrc2, a matrix that does lpsrc1's change first, then lpsrc2's |
| `flmatMul2` | Multiplies m by other in place: m = m \* other |
| `flmatMul33` | Multiplies the 3x3 parts (the turn and size numbers) only: dst's 3x3 part = lpsrc1's times lpsrc2's; the rest of dst stays |
| `flmatMul33_2` | Multiplies the 3x3 parts in place: m's 3x3 part = m's times other's |
| `flmatInvert` | Makes dst the inverse of src: the matrix that undoes it |
| `flmatCopy` | Copies matrix src to dst, in four 16-byte moves |
| `flmatBlend` | Mixes two matrices: dst = first \* weightFirst + second \* weightSecond, then makes its turn clean again (rows 0 and 1 made one unit long, row 2 and then row 1 ... |
| `flvecApplyMat33` | Turns a point by a matrix: out = vec turned and sized by m's 3x3 part (no move) |
| `flvecApplyMat33_2` | Turns vec in place by m's 3x3 part (no move) |
| `flvecApplyMatTrans` | Puts a point through a whole matrix: out = vec turned and sized by m's 3x3 part, then moved by its row 3 |
| `flvecRotX` | Turns vec by angle about the x axis |
| `flvecRotY` | Turns vec by angle about the y axis |
| `flvecRotZ` | Turns vec by angle about the z axis |
| `flvecCalcLength` | Answers vec's length: the distance from 0 to the point |
| `flvecCalcDistance` | Answers the distance between two points |
| `flvecNormalize` | Makes vec one unit long, keeping its direction |
| `flvecInnerProduct` | Answers the dot product of two vectors (directions or points as three numbers x, y and z): x times x plus y times y plus z times z |
| `flvecOuterProduct` | Makes out the cross product of lpvec1 and lpvec2: a third direction at right angles to both |
| `flSqrt` | Answers the square root of x, worked out on VU0 (the vector unit, the console's maths helper) |
| `flQuatCnv` | Turns a quaternion (four numbers x, y, z, w that hold a turn; animations use them) into a matrix with that turn and no move |
| `flQuatMul` | Multiplies two quaternions (four numbers that hold a turn: see flQuatCnv): out = a \* b, the turn b followed by the turn a |

### [engine_util.c](engine_util.c)

| Function | What it does |
|---|---|
| `plBMPGetPixelAddressFromImage` | Finds where the pixels start in a BMP picture file held in memory (its header's offBits, in bytes from the file's start), when the game makes a texture from a ... |
| `plmatMakeLookDir` | Fills m with a turn that faces along dir, with up as the rough "up": row 0 is dir, row 1 up made square to dir, row 2 the side direction, each of length 1 |
| `plvecCalcLength` | The length of a 3-number vector (a direction or a point given as x, y and z: the square root of x\*x + y\*y + z\*z), in plain C. Used by plvecNormalize, when ... |
| `plvecNormalize` | Scales the vector vec to length 1, keeping its direction; a zero vector stays zero |
| `plvecOuterProduct` | dst = the cross product lhs x rhs: a direction square to both, used to build a turn's side and up directions |

### [geom.c](geom.c)

| Function | What it does |
|---|---|
| `Geom_HeadingTo` | Answers the heading from a to b across the floor (a game angle: 0x10000 is a full turn) |
| `Angle_SinEighthTurns` | Answers the sine of an angle given in eighths of a turn: a is multiplied by an eighth of a turn (the number kept in D_00239CEC) and handed to flSin |
| `Geom_PitchAndHeadingTo` | Gives the angles from one point to another into the four angles at ang: the first is the pitch (up or down), the second the heading (across the floor), the ... |
| `get_angles_between_characters` | Gives the pitch and heading from one character to another |
| `get_angles_between_bones` | Gives the pitch and heading from a bone of one character to a bone of another (their own places while they have no bones) |
| `get_shorter_turn_direction` | Answers which way is the shorter turn from heading a to heading b: 1 or -1 |
| `Angle_TurnToward` | Turns the angle \*cur by step towards to, the short way round, as a character turns to face something a little each frame |
| `get_yaw_between_points` | Answers the heading from a to b, as Geom_HeadingTo does |
| `get_pitch_between_points` | Answers the pitch from a to b: how far up or down b is, against the distance across the floor (a game angle; 0x10000 is a full turn) |
| `Effect_FindModelIndex` | Answers which of the loaded effect models has number id (-1: none) |
| `RoomModel_FindRoot` | Answers which of the room's object models has number id (-1: none) |
| `EffectMovie_Request` | Asks for effect film number id (a short film drawn on a room's surface) and lets go of the one playing |
| `EffectMovie_StartRequested` | Starts the film EffectMovie_Request asked for, once |
| `draw_message_screen` | Draws one frame of the message screen: gets the frame's drawing started, runs the frame's drawing jobs, then draws the black bars at the top and bottom of the ... |
| `MessageScreen_Start` | Starts the message screen: clears the per-frame drawing jobs, sets draw_message_screen to run each frame, and starts the queue of messages to show |
| `MessageScreen_StartForMessage` | Does the same three steps as MessageScreen_Start; the game keeps a second copy with the same code |
| `Vec3_AddScaledDirection` | Gives out: the point p moved s game units along the direction dir |
| `Angle_Sin16` | Answers the sine of a game angle (0x10000 is a full turn) |
| `Angle_Cos16` | Answers the cosine of a game angle (0x10000 is a full turn) |
| `find_nearest_point_on_line_3d` | Gives the point on the straight line through a and b nearest to p |
| `find_nearest_point_on_line` | Gives the point on the straight line through a and b nearest to p, across the floor only (x, z pairs) |
| `Segment_IsNearPoint` | Answers 1 when the stretch of line from a to b passes within r (game units) of p, 0 when not |
| `pull_point_into_positive_xz` | Moves b along the line towards a until neither its x nor its z is below 0, then sets any still below 0 to 0 |
| `Mtx_MakeFacing` | Makes a matrix that turns a model to face from `to` towards `from`: its y axis is `up`, its z axis points from to towards from, and its x axis is at right ... |
| `Math_EaseBetween` | Eases from a to b: answers the value at t (0 to 1) along the curve (0, 0) (1 - h, h) (1, 1), h = (1 + k) / 2 |
| `bezier_point_xyz` | Gives the point at t (0 to 1) on the smooth curve from a to c that bends towards b (a quadratic Bezier curve) |
| `bezier_point_xz` | The same as bezier_point_xyz, with two numbers a point (x, z across the floor) in place of three |
| `PointToPoint` | Gives out = a - b (all three parts) |
| `sub_xz` | Gives out = a - b (x and z only) |
| `Vec3_Add` | Gives out = a + b |
| `Vec3_Sub` | Gives out = a - b |
| `Vec3_Scale` | Gives out = v times s |
| `get_triangle_area_x2` | Answers twice the area of the triangle a, b, c, with a sign for which way round its points go |
| `NormalClipCheckF3` | Answers whether p is in the triangle a, b, c: 1 when it is and the triangle's points go clockwise, 2 when it is and they go the other way, 0 when not (or the ... |
| `Polygon_ContainsPoint` | Answers 1 when p is inside the n-sided polygon poly, 0 when not |
| `get_turn_side` | Answers which side of the line a to b the point c is on: above 0 when it is to the left, below 0 to the right, 0 on the line |
| `test_point_in_triangle` | Answers whether p is in the triangle a, b, c: 1 inside a clockwise one, 2 inside an anticlockwise one, 0 not (or the triangle is flat) |
| `Polygon_ContainsPointInt` | Answers 1 when p is inside the polygon of n points pts (whole x, z numbers: a zone's corners), 0 when not |
| `coord_minus` | Answers the number at place i of the list p, less v |
| `Polygon_IsPointInsideOrNear` | Answers 1 when p is inside the polygon pts or within r (game units) of one of its four sides, 0 when not |
| `Angle_GetTurnStep` | Answers how far to turn each frame to go from heading from to heading to in n frames (30 a second), the short way round (0x10000 is a full turn) |
| `UnitNormalVectorCCW` | Gives the direction straight out of the triangle b, a, p, 1 long, into out; answers 0 when the triangle is flat |
| `get_triangle_normal` | Gives the direction straight out of the triangle a, b, c, 1 long, into out; answers 0 when the triangle is flat |
| `truncate_float` | Answers x with its fraction dropped (towards 0) |
| `get_matrix_yaw` | Answers the heading a matrix turns things to: the angle between the x axis and where the matrix turns it (0x10000 is a full turn) |
| `Geom_UseMovieTexture` | Passes on to Movie_UseTexture, which makes the film's current picture (kept in D_00320A34) the picture the next shapes are drawn with |
| `Camera_IsPointOnScreen` | Answers 1 when the point pos shows on the screen (640 by 448 dots, and not behind the camera or too far), 0 when not |

### [geom_f2.c](geom_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MessageScreen_Open` | Opens the message screen: clears the per-frame drawing jobs (clear_frame_callbacks), adds the message screen's drawing (draw_message_screen) and starts its ... |
| `RoomModel_LoadBlockSet` | Finds the room object id in the table of the room's object models (D_0039B740, filled when the room loads) and copies the object's set of blocks into w, ... |
| `RoomModel_FindRootF2` | Answers which of the room's object models is object id (its place in the list), or -1 when there is none |
| `HasBones` | Answers 1 when o's model has its bones loaded (the skeleton that poses it), else 0 |
| `get_angles_between_bones` | Works out the up-and-down and sideways angles from bone `bone` of character o to bone pbone of character p, and writes them to ang (four 2-byte numbers) |
| `Ground_IntersectLines` | Finds where the line from p along d crosses the line from q along e |

### [mathf.c](mathf.c)

| Function | What it does |
|---|---|
| `flmatScaleVector33` | Scales matrix m (its 3x3 part: turn and size) by scale's x, y and z, one along each axis |
| `flvecCopy` | Copies a three-number vector (x, y, z) from the second place (lpsrc, "long pointer to the source" in Capcom's naming) to the first (lpdst, the destination) |
| `flConvertStoR` | Turns angle (0x10000 to a full turn) into radians, from minus pi to pi (a half turn either way) |
| `flAbs` | Answers x without its sign (the absolute value) |
| `flAbsSqrt` | Answers the square root of x without its sign |
| `flArcCos` | Answers the angle, in radians, whose cosine is x, through the C library's arc cosine (acosf) |
| `flArcSin` | Answers the angle, in radians, whose sine is x, worked out as the arc tangent of x / sqrt(1 - x squared) |
| `flArcTan` | Answers the angle, in radians, whose tangent (slope) is x, through the C library's arc tangent (atanf) |
| `flArcTan2` | Answers the angle, in radians, of the direction (x, y): the arc tangent of y / x, in the right quarter of the circle by the signs of both, through the C ... |
| `flSin` | Answers the sine of x (radians), worked out on VU0 by the fast sine (func_0018EDB0, in fast_sincos_f1.s and _f2.s) |
| `flCos` | Answers the cosine of x (radians), worked out on VU0 by the fast cosine (func_0018EED0, in fast_sincos_f1.s and _f2.s) |
| `flFloor` | Answers x rounded down to a whole number, through the C library's floorf |
| `flFraction` | Answers the part of x after the point (for 2.75, 0.75), with x's sign, through the C library's modff |

Made by `tools/signs.py`.
