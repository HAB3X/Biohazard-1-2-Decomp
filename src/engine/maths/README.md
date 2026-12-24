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
| `Geom_HeadingTo` | Answers the heading from a to b across the floor (a game angle) |
| `Angle_SinEighthTurns` | Answers the sine of an angle given in eighths of a turn (a times pi / 4 radians; pi radians is half a turn) |
| `Geom_PitchAndHeadingTo` | Gives the pitch (ang[0]) and heading (ang[1]) from one point to another, with ang[2] 0; ang[3] is left alone |
| `get_angles_between_characters` | Gives the pitch and heading from one character to another |
| `get_angles_between_bones` | Gives the pitch and heading from a bone of one character to a bone of another (their own places while they have no bones) |
| `get_shorter_turn_direction` | Answers which way is the shorter turn from heading a to heading b: 1 or -1 |
| `Angle_TurnToward` | Turns the angle \*cur by step towards to, the short way round, as a character turns to face something a little each frame |
| `get_yaw_between_points` | Answers the heading from a to b, as Geom_HeadingTo does |
| `get_pitch_between_points` | Answers the pitch from a to b: how far up or down b is, against the distance across the floor |
| `Effect_FindModelIndex` | Answers which of the loaded effect models has number id (-1: none) |
| `RoomModel_FindRoot` | Answers which of the room's object models has number id (-1: none) |
| `EffectMovie_Request` | Asks for effect film id (0x80 instead in scenario 0, room 1) and lets go of the one playing; the new one starts on the next frame |
| `EffectMovie_StartRequested` | Starts the film asked for, once |
| `draw_message_screen` | The work each frame while a message is up (MessageScreen_Start sets it to run) |
| `MessageScreen_Start` | Starts the message screen: clears the effects and sets draw_message_screen to run each frame |
| `MessageScreen_StartForMessage` | The same as MessageScreen_Start, when a message comes up (it compiles to the same code) |
| `Vec3_AddScaledDirection` | Gives out: the point p moved s along the direction dir |
| `Angle_Sin16` | Answers the sine of a game angle |
| `Angle_Cos16` | Answers the cosine of a game angle |
| `find_nearest_point_on_line_3d` | Gives the point on the straight line through a and b nearest to p |
| `find_nearest_point_on_line` | Gives the point on the straight line through a and b nearest to p, across the floor only (x, z pairs) |
| `Segment_IsNearPoint` | Answers 1 when the stretch of line from a to b passes within r of p, 0 when not |
| `pull_point_into_positive_xz` | Moves b along the line towards a until neither its x nor its z is below 0, then sets any still below 0 to 0 |
| `Mtx_MakeFacing` | Makes a matrix that turns a model to face from `to` towards `from`: its y axis is `up`, its z axis points from to towards from, and its x axis is square to both |
| `Math_EaseBetween` | Eases from a to b: answers the value at t (0 to 1) along the curve (0, 0) (1 - h, h) (1, 1), h = (1 + k) / 2 |
| `bezier_point_xyz` | Gives the point at t (0 to 1) on the smooth curve from a to c that bends towards b (a quadratic Bezier curve) |
| `bezier_point_xz` | The same as bezier_point_xyz, across the floor only (x, z) |
| `PointToPoint` | Gives out = a - b (all three parts) |
| `sub_xz` | Gives out = a - b (x and z only) |
| `Vec3_Add` | Gives out = a + b |
| `Vec3_Sub` | Gives out = a - b |
| `Vec3_Scale` | Gives out = v times s |
| `get_triangle_area_x2` | Answers twice the area of the triangle a, b, c, with a sign for which way round its points go |
| `NormalClipCheckF3` | Answers whether p is in the triangle a, b, c: 1 when it is and the triangle's points go clockwise, 2 when it is and they go the other way, 0 when not (or the ... |
| `Polygon_ContainsPoint` | Answers 1 when p is inside the n-sided polygon poly, 0 when not |
| `get_turn_side` | Answers which side of the line a to b the point c is on: above 0 when it is to the left (its cross product) |
| `test_point_in_triangle` | Answers whether p is in the triangle a, b, c: 1 inside a clockwise one, 2 inside an anticlockwise one, 0 not (or the triangle is flat) |
| `Polygon_ContainsPointInt` | Answers 1 when p is inside the polygon of n points pts (whole x, z numbers: a zone's corners), 0 when not |
| `coord_minus` | Answers p[i] - v |
| `Polygon_IsPointInsideOrNear` | Answers 1 when p is inside the polygon pts or within r of one of its four sides, 0 when not |
| `Angle_GetTurnStep` | Answers how far to turn each frame to go from heading from to heading to in n frames, the short way round |
| `UnitNormalVectorCCW` | Gives the direction straight out of the triangle b, a, p, 1 long, into out; answers 0 when the triangle is flat |
| `get_triangle_normal` | Gives the direction straight out of the triangle a, b, c, 1 long, into out; answers 0 when the triangle is flat |
| `truncate_float` | Answers x with its fraction dropped (towards 0) |
| `get_matrix_yaw` | Answers the heading a matrix turns things to: the angle between the x axis and where the matrix turns it |
| `Geom_UseMovieTexture` | Passes on to Movie_UseTexture, which draws with the film's picture (render state 4 from D_00320A34) |
| `Camera_IsPointOnScreen` | Answers 1 when the point pos shows on the screen (640 by 448, and not behind the camera or too far), 0 when not |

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
