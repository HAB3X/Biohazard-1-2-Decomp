# Maths

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **maths**

**This folder:** Angles, vectors and matrices.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [engine_math.c](engine_math.c)

| Function | What it does |
|---|---|
| `flPS2SinCosFast` | File 2's symbol list starts a second piece at L_poly; the routine runs on into it |
| `flPS2SinCosFastTail` | The second half of File 2's flPS2SinCosFast: the sum of powers and the sine |
| `flSinCos` | Gives the sine (s) and cosine (c) of angle x, through the fast VU0 routine |
| `flmatInit` | Sets matrix m to the identity: the matrix that changes nothing (no turn, size 1, no move) |
| `flmatInit33` | Sets m's 3x3 part to the identity (no turn, size 1) and keeps its move |
| `flmatMakeScale` | Sets m to a matrix that only sizes things: x, y and z times their scale, no turn, no move |
| `flmatMakeScale33` | Sets m's 3x3 part to a sizing by x, y and z (no turn) and keeps its move |
| `flmatMakeTrans` | Sets m to a matrix that only moves things, by x, y and z |
| `RotateX` | Turns matrix m further by angle about the x axis (a nod up or down): m's 3x3 part becomes m times the turn |
| `RotateY` | Turns matrix m further by angle about the y axis (a turn left or right): m's 3x3 part becomes m times the turn |
| `RotateZ` | Turns matrix m further by angle about the z axis (a roll): m's 3x3 part becomes m times the turn |
| `flmatRotX33` | Turns matrix m further by angle about the x axis (3x3 part only) |
| `flmatRotY33` | Turns matrix m further by angle about the y axis (3x3 part only) |
| `flmatRotZ33` | Turns matrix m further by angle about the z axis (3x3 part only) |
| `flmatSetXYZ33` | Sets m's turn to angle x about the x axis, then y about y, then z about z, from no turn |
| `flmatSetXZY33` | Sets m's turn to angle x about the x axis, then z about z, then y about y, from no turn |
| `flmatSetYXZ33` | Sets m's turn to angle y about the y axis, then x about x, then z about z, from no turn |
| `flmatSetZYX33` | Sets m's turn to angle z about the z axis, then y about y, then x about x, from no turn |
| `flmatRotXYZ33` | Turns m further: angle x about the x axis, then y about y, then z about z |
| `flmatRotXZY33` | Turns m further: angle x about the x axis, then z about z, then y about y |
| `flmatRotZYX33` | Turns m further: angle z about the z axis, then y about y, then x about x |
| `flmatRotZXY33` | Turns m further: angle z about the z axis, then x about x, then y about y |
| `flmatMakeLookAt` | Makes the camera's view matrix: a camera at eye looking at target, with up as roughly "up". Drawing puts every point through it to see it from the camera |
| `flmatTranspose33` | Swaps m's 3x3 part across its diagonal (row 1 becomes column 1 and so on) |
| `flmatMul` | Multiplies two matrices: dst = lhs \* rhs (lhs's change first, then rhs's) |
| `flmatMul2` | Multiplies m by other in place: m = m \* other |
| `flmatMul33` | Multiplies the 3x3 parts only: dst's 3x3 part = lhs's times rhs's; the rest of dst stays |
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
| `flvecInnerProduct` | Answers the dot product of two vectors (x times x plus y times y plus z times z): for two one-unit directions it is the cosine of the angle between them (1 the ... |
| `flvecOuterProduct` | Makes out the cross product of lhs and rhs: a direction at right angles to both |
| `flSqrt` | Answers the square root of x, worked out on VU0 |
| `flQuatCnv` | Turns a quaternion (four numbers x, y, z, w that hold a turn; animations use them) into a matrix with that turn and no move |
| `flQuatMul` | Multiplies two quaternions: out = a \* b, the turn b followed by the turn a |

### [engine_util.c](engine_util.c)

| Function | What it does |
|---|---|
| `plBMPGetPixelAddressFromImage` | The pixels of the BMP file bmp (its header's offBits on from its start), or NULL with a debug message when bmp does not start with BMP_SIGNATURE |
| `plmatMakeLookDir` | m = a rotation matrix whose row 0 is dir, row 1 the up direction made square to it, and row 2 the side direction (dir x up), all of unit length; the w column ... |
| `plvecCalcLength` | The length of a 3-vector, in plain C |
| `plvecNormalize` | Scales the 3-vector vec to unit length; a zero vector stays zero |
| `plvecOuterProduct` | dst = the cross product lhs x rhs |

### [geom.c](geom.c)

| Function | What it does |
|---|---|
| `Geom_HeadingTo` | The heading (0x10000 a turn) from a to b, in the x-z plane |
| `Angle_SinEighthTurns` | sin of an angle in eighths of a turn (a \* pi / 4 radians) |
| `get_angles_between_characters` | The angles from one character to another |
| `get_angles_between_bones` | The angles from one character's bone to another's (their positions while they have no bones) |
| `get_shorter_turn_direction` | Which way is shorter from heading a to heading b: 1 or -1 |
| `Angle_TurnToward` | Turns \*cur by step towards to: 1 once it is there |
| `get_yaw_between_points` | The heading from a to b, atan2(dx, dz), as Geom_HeadingTo gives it |
| `get_pitch_between_points` | The pitch from a to b: atan2(dy, the flat distance) |
| `Effect_FindModelIndex` | Which loaded effect model id is (-1: none) |
| `RoomModel_FindRoot` | Which of the room's object models is id (-1: none) |
| `EffectMovie_Request` | Asks for effect movie id (0x80 instead in scenario 0, room 1) and lets go of the one playing; it starts on the next frame |
| `EffectMovie_StartRequested` | Starts the movie asked for, once |
| `draw_message_screen` | The per-frame work while a message is up (installed by MessageScreen_Start/MessageScreen_StartForMessage) |
| `MessageScreen_Start` | Starts the message screen: clears the effects and installs draw_message_screen as its per-frame render callback |
| `MessageScreen_StartForMessage` | The same, when a message comes up (compiles to the same code as MessageScreen_Start) |
| `Vec3_AddScaledDirection` | out = p + s \* the direction of dir |
| `Angle_Sin16` | The sine of a game angle (0x10000 a turn) |
| `Angle_Cos16` | The cosine of a 16-bit angle |
| `find_nearest_point_on_line_3d` | The point on the line through a and b nearest p |
| `find_nearest_point_on_line` | The point on the line through a and b nearest p (x, z pairs) |
| `Segment_IsNearPoint` | Whether the segment a-b passes within r of p |
| `pull_point_into_positive_xz` | Moves b towards a until neither its x nor its z is below 0 (then clamps them) |
| `Mtx_MakeFacing` | A matrix whose y axis is up and z axis points from to towards from (x = z across y) |
| `Math_EaseBetween` | Eases from a to b: y at t along the curve (0, 0) (1 - h, h) (1, 1), h = (1 + k) / 2 |
| `bezier_point_xyz` | The point at t on the quadratic Bezier curve a b c (out) |
| `bezier_point_xz` | The same in two dimensions |
| `get_triangle_area_x2` | Twice the signed area of the triangle a, b, c |
| `NormalClipCheckF3` | Whether p is in the triangle a, b, c: 1 when it is and the triangle turns clockwise, 2 when it is and it turns the other way, 0 when not (or it is flat) |
| `Polygon_ContainsPoint` | Whether p is inside the n-sided polygon poly: fans it into triangles from the first point and counts the ones p is in, by their winding against the polygon's |
| `get_turn_side` | The cross product of b - a and c - a: > 0 when c is to the left of a to b |
| `test_point_in_triangle` | Whether p is in the triangle a b c: 1 inside a clockwise one, 2 an anticlockwise one, 0 not (or a degenerate one) |
| `Polygon_ContainsPointInt` | Whether p is in the polygon of n points pts (x, z pairs): fans it into triangles from the first point and counts the ones p is in, by their winding against the ... |
| `Polygon_IsPointInsideOrNear` | Whether p is in the 4-point polygon pts or within r of one of its edges |
| `Angle_GetTurnStep` | The per-frame turn from heading from to heading to over n frames (the short way round) |
| `UnitNormalVectorCCW` | The unit normal of triangle b a p (p - b across a - b) into out; 0 when it is flat |
| `get_triangle_normal` | The unit normal of triangle a b c ((b - c) across (a - c)) into out; 0 when it is flat |
| `truncate_float` | x with its fraction dropped (towards 0) |
| `get_matrix_yaw` | The angle between the x axis and where the matrix m turns it |
| `Geom_UseMovieTexture` | Passes on to Movie_UseTexture, which sets render state 4 from D_00320A34 |
| `Camera_IsPointOnScreen` | Whether pos is on the screen (640 x 448, depth 0-1) |

### [geom_f2.c](geom_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MessageScreen_Open` | Opens the message screen: clears the effect work, then starts its drawing and the interface's |
| `RoomModel_LoadBlockSet` | Copies object id's set of blocks from the room object model into w; the set (-1: no such object) |
| `RoomModel_FindRootF2` | As SUBMAIN's RoomModel_FindRoot: which of the room's object models is id (-1: none) |
| `HasBones` | Tells whether the actor's model has a bone set loaded (1) or not (0) |
| `get_angles_between_bones` | As SUBMAIN's get_angles_between_bones (the angles from one character's bone to another's, their positions while they have no bones), for two active characters ... |
| `Ground_IntersectLines` | Where the line from p along d crosses the one from q along e, on the ground plane: 1 with it in out (z 0), 0 when either direction is zero or they are parallel |

### [mathf.c](mathf.c)

| Function | What it does |
|---|---|
| `flmatScaleVector33` | m = m \* (a scale by the vector scale's x, y and z), in the 3x3 part only |
| `flvecCopy` | Copies a three-float vector |
| `flConvertStoR` | A 16-bit angle (0x10000 to a full turn) in radians, from -pi to pi |
| `flAbs` | The absolute value of x |
| `flAbsSqrt` | The square root of the absolute value of x |
| `flArcCos` | The arc cosine of x |
| `flArcSin` | The arc sine of x, worked out from the arc tangent of x / sqrt(1 - x^2) |
| `flArcTan` | The arc tangent of x |
| `flArcTan2` | The arc tangent of y / x, in the right quarter of the circle |
| `flSin` | The sine of x, on VU0 |
| `flCos` | The cosine of x, on VU0 |
| `flFloor` | x rounded down |
| `flFraction` | The part of x after the decimal point |

Made by `tools/signs.py`.
