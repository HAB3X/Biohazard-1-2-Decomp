# Drawing

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **drawing**

**This folder:** Setting up the screen and sending things to be drawn, the in-game scene among them.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [display.c](display.c)

| Function | What it does |
|---|---|
| `flPS2VramFullClear` | Wipes all of the graphics chip's memory to black, so nothing left over can flash up |
| `flPS2DmaAddEndTag` | Starts a list of drawing commands by writing its heading (a "DMA tag") |
| `flPS2VSyncCallback` | Declared to give back a number, as the console's code that calls it expects, though it gives back nothing |

### [dma_packets.c](dma_packets.c)

| Function | What it does |
|---|---|
| `flPS2DmaAddRefTag` | flPS2DmaAddRefTag: writes a heading that says "send this many 16-byte units from that address, then carry on with what comes after this heading". In: tag, ... |
| `flPS2DmaAddRefeTag` | flPS2DmaAddRefeTag: the same as flPS2DmaAddRefTag, but the chain ends after this piece |
| `flPS2VIF1MakeEndLoadImage` | Writes the piece that ends a chain which has just loaded pictures into video memory |

### [dmaq.c](dmaq.c)

| Function | What it does |
|---|---|
| `flPS2DmaInitControl` | Sets up queue q: two lists of size entries (from the system memory), the DMA-end handler for its channel and the GS's "finish" handler for read-backs |
| `flPS2DmaAddQueue` | Queues a packet for the frame being built: the entry (a DMA address with its kind in the top 4 bits) goes on the current list of queue q |
| `DmaQueue_AddChain` | Queues a packet, or chains it onto the previous one when that one can be lengthened: its END tag becomes a NEXT to the new packet, or its REFE becomes a REF ... |
| `IntGsStoreImageHandler` | The GS's "finish" interrupt: the drawing before a read-back has ended, so start copying the picture back out |
| `send_entry` | Sends one queued entry down the DMA channel: a packet chain (kinds 0, 1, 3 to 5) goes as it is; a read-back (kind 2) first lets the GS's "finish" interrupt ... |
| `flPS2DmaInterrupt` | The DMA-end interrupt of the queue's channel: once the packet just sent has finished, sends the next queued entry of the frame being drawn, until the list is ... |
| `start_dma_send` | Starts sending the frame just built (the kick), and switches to filling the other list |
| `flPS2DmaWait` | Waits until the frame being drawn has been sent and the channel has stopped |
| `flPS2DmaTerminate` | Finishes everything queued: waits for the frame being drawn, then sends and waits for the one being built |

### [drawlist.c](drawlist.c)

| Function | What it does |
|---|---|
| `select_draw_list` | Chooses the list that text and shapes are added to: 0 the main list, anything else the second one |
| `DrawList_PublishMain` | Closes the main draw list with an end mark, queues it on the VIF1 channel when it holds anything, and flips it to its other buffer |
| `DrawList_BuildSecond` | Builds the second list: GAME.BIN's code (func_6AC010) adds its commands to it, then it is closed with an end mark |
| `DrawList_SendFrame` | Sends the frame's draw lists, once a frame at the end of drawing (draw_frame, Frame_RunSystemFrames) |
| `Text_WidenToDoubleByte` | Copies Shift-JIS text (the Japanese text code: one byte for plain letters, two for kana and kanji) to dst, turning each one-byte letter into its two-byte, ... |

### [effect_draw.c](effect_draw.c)

| Function | What it does |
|---|---|
| `Effect_Draw` | Draws one effect, each frame it is on screen: the right part of its model (for its current animation frame, or a fixed part when flag 0x4000 is set), with its ... |

### [fade.c](fade.c)

| Function | What it does |
|---|---|
| `FullFade_Step` | Steps the full-screen fade's level down (the cover fades away) or up (the picture fades to the colour) each frame and updates its alpha |
| `Fade_StepFullAndArea` | Steps the full-screen fade, then the area fade: its alpha moves by step toward the target area's, and it ends when it arrives (mode 1) or goes on holding the ... |
| `FullFade_ClearAndDraw` | Queues the screen-clear rectangle (colour 0, mode 0: it clears the depth buffer), then, unless the feature is off or the full-screen fade is idle, draws a ... |
| `FullFade_IsRunning` | Whether the full-screen fade is in its running state (1) |
| `Brightness_DrawTint` | Applies the brightness option (gOptions.brightness, 0x80 the middle) by laying one see-through rectangle over the whole 640 by 448 screen: above 0x80 it adds ... |
| `Fade_DrawFullAndArea` | The frame's screen effects: the full-screen fade (outside the game only), then the area fade over its rectangle |
| `AreaFade_Start` | Starts area fade `id` (1-based, an index into gFadeAreas): the colour's alpha goes from the area's `from` to its `to` over its `frames` (30 a second), in the ... |
| `Fade_ResetAll` | Resets both fades: the area fade goes idle with no target, then clear_fullscreen_fade empties the full-screen fade (gFullscreenFade) |
| `Letterbox_Update` | Task: each frame moves the black letterbox bars' alpha up (mode 1) or down (mode 2) over their set duration |
| `SetRect` | Sets rectangle r's corners: (x0, y0) top left and (x1, y1) bottom right, in screen dots (pixels) |
| `Letterbox_SetBars` | Sets the size of the two black bars a cutscene puts across the top and the bottom of the picture |
| `Letterbox_Start` | Starts the bars: they fade in over `frames` (out == 0) or fade out (out != 0) |
| `LevelFade_Update` | Task: each frame moves the level fade's level by its step, toward 1.0 (mode 1) or 0.0 (mode 2) |
| `LevelFade_ToColour` | Fades the picture out to the colour: the level rises from 0 to 1 over `frames` (halved at double rate), so the cover grows |
| `LevelFade_FromColour` | Fades the picture in from the colour: the level falls from 1 to 0 over `frames` (halved at double rate), so the cover goes |
| `LevelFade_Stop` | Stops the level fade at once and clears its wait |
| `LevelFade_IsDone` | Whether the level fade has reached its end (its wait is LEVEL_FADE_DONE) |
| `Backdrop_RememberColourKey` | Remembers a message action of kind 2 (a colour key) as the one the backdrop's colour starts from; other kinds are ignored |
| `Backdrop_UpdateColour` | The backdrop's colour: blended toward the next kind-2 action's by the time between them; the key's own colour when the next key has no time (0xFFFF) or does ... |
| `Backdrop_Init` | Clears the backdrop and sets it up as a 640x480 rectangle of this colour with no colour key |
| `Backdrop_DrawBarsAndFade` | Draws, unless the feature is off: the backdrop rectangle (when the game is running, the byte at 0x48BF88 is set and its colour is not transparent), the ... |
| `LevelFade_Draw` | Draws the level fade's cover over the screen in its colour, with the level as the alpha, when it has a wait set and the level is not zero |
| `FullFade_Start` | Starts the full-screen fade over `frames` steps (one a frame, 30 a second) in `color`. toColour == 0: the cover starts fully opaque and fades away, so the ... |

### [flps2_screen_coords.c](flps2_screen_coords.c)

| Function | What it does |
|---|---|
| `flPS2CheckUV` | flPS2CheckUV: keeps a position inside a picture |
| `flPS2ConvScreenY` | flPS2ConvScreenY: turns a height on the screen into the line the graphics chip uses |
| `flPS2ConvScreenFY` | flPS2ConvScreenFY: the same as flPS2ConvScreenY for a height with a decimal point: takes off the screen's offset, and halves the answer when the TV picture is ... |

### [flps2dma.c](flps2dma.c)

| Function | What it does |
|---|---|
| `Dma_BuildLoadImage` | Builds, at buff_ptr, the DMA chain that copies a picture of size bytes from data_ptr into the graphics chip's memory: to block dbp (the memory's row width dbw, ... |

### [flps2math.c](flps2math.c)

| Function | What it does |
|---|---|
| `flPS2MakeClipViewport` | Works out the numbers that turn a 3D point into a place on the screen |

### [flps2render_f1.c](flps2render_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Gs_InitRenderState` | Puts the drawing settings (the "render state": how the graphics chip draws, such as how see-through things mix and what hides what) back to their starting ... |

### [flps2render_f2.c](flps2render_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Gs_InitRenderState` | Puts the drawing settings (the "render state": how the graphics chip draws, such as how see-through things mix and what hides what) back to their starting ... |

### [gfxstate.c](gfxstate.c)

| Function | What it does |
|---|---|
| `Render_ApplyState` | Changes one drawing setting: cmd says which, arg is the new value |
| `Render_GetState` | Reads back one drawing setting (the commands of Render_ApplyState) |
| `Render_SetClearColour` | Sets the colour the screen is cleared to each frame (0xAARRGGBB: see-through, red, green, blue) |
| `Render_GetClearColour` | Gives the colour the screen is cleared to |
| `flPS2SendRenderState_SCISSOR` | Clips drawing to a rectangle on the screen (x, y, width, height), kept inside the screen, for context 0, 1 or 2 (both) |
| `flPS2SendRenderState_ZBUF` | Turns depth writing on or off (flag 0x8000) for context 0, 1 or 2 (both): whether what is drawn records how far away it is, so that things behind it are hidden |
| `flPS2SendRenderState_TEST` | Sends the alpha test and the depth test to the chip for context 0, 1 or 2 (both) |
| `flPS2SendRenderState_ALPHA` | Sends how see-through drawing blends with what is already on screen, for context 0, 1 or 2 (both) |
| `flPS2SendRenderState_FOGCOL` | Sends the fog's colour (0xRRGGBB) to the chip: a header, then the FOGCOL register write, queued for the chip |
| `SetFilterMode` | Sets how pictures are smoothed (an index into filter_mode_265), applying it only when it changes |

### [gs_setup.c](gs_setup.c)

| Function | What it does |
|---|---|
| `Gs_SetupDisplay` | Sets the TV picture up: resets the GS (the PS2's drawing chip) for a TV mode (NTSC, PAL, or PAL at NTSC's height), a frame mode (whole frames or interlaced ... |
| `Gs_ShowFrame` | Shows frame buffer buf (0 or 1) on the TV: sends its draw environment (with the field's half-line offset when the picture is interlaced) and waits for the ... |

### [gsstate.c](gsstate.c)

| Function | What it does |
|---|---|
| `Gs_QueueTexFilter` | Queues a change to how textures are smoothed in context ctx (0 context 1, else 2): blended between pixels (bilinear), or blocky (point sampling) when the flags ... |
| `Gs_SendTexRegisters` | Makes texture h the one the next things are drawn with: fills the texture packet with its settings (under the current drawing flags, flSystemRenderOperation) ... |
| `Gs_BuildTexRegisters` | Works out the graphics chip's six texture settings for texture h and writes them into the words given: TEXA (how see-through it is), TEX1 (smoothing and ... |

### [ingame.c](ingame.c)

| Function | What it does |
|---|---|
| `clear_shadow_queue` | Empties the list of drop shadows to draw this frame (a drop shadow is the dark shape a character casts on the floor) |
| `Mtx_RotAngles` | Turns the matrix m by three angles in the game's units (0x10000 is a full turn): about the left-right line, then up-down, then front-back |
| `Mtx_SetAngles` | As Mtx_RotAngles, but replaces m's turn instead of adding to it |
| `Mtx_RotAnglesZYX` | As Mtx_RotAngles, but turns about the front-back line first, then up-down, then left-right ("ZYX") |
| `Vec3_ZeroTinyParts` | Copies the direction v to out, setting each of its three numbers to 0 when it is smaller than kEpsilon |
| `Camera_MoveAndAim` | Moves the camera and points it |
| `build_view_matrix` | Makes the view matrix (gViewMatrix): the matrix that turns the world into what the camera sees |
| `Camera_SendToRenderer` | Hands the camera to the drawing library: the lens (field of view, near and far limits, a 4:3 screen) and the view matrix |
| `Camera_SetDefaults` | Puts the camera back to its starting values: 500 units back from the middle of the room, looking at it, upright, with a 27 degree field of view |
| `Ingame_StartDrawing` | Gets the in-game screen ready to draw: clears the last screen's per-frame jobs and shadows, has Ingame_RenderFrame run each frame, starts the message list and ... |
| `Ingame_RenderFrame` | Draws one in-game frame, once a frame while playing |
| `RoomItem_Draw` | Draws one item lying in the room |
| `Model_GetSkinWorkArea` | Answers where glow pass n keeps its 8 KiB of work memory (0xFF: the pass running now) |
| `Camera_SetFixedView` | Sets a fixed view: a lens of its own and a camera at gFixedCameraEye looking at gFixedCameraTarget |
| `Model_DrawParts` | Draws a character's or enemy's model, part by part |
| `Character_QueueHeldItemParts` | Notes each part of what a character holds (a weapon, an item) in the sorted parts' list, placed at the character's hand bone that anim names for it |
| `Actor_DrawByKind` | Draws one thing by its kind: players, NPCs and enemies through their models (lit by the two nearest lights), the room through draw_room_parts, items lying in ... |
| `reset_texture_matrix` | Stops any texture slide: sets the texture matrix to "no change" |
| `apply_part_render_state` | Sets how a part of a model is drawn: its blending, its see-through test, its tint (\*a, or plain white without a), its texture smoothing and whether it hides ... |
| `draw_room_parts` | Draws the room: each shown part, group by group |
| `draw_object_shadow` | Queues a character's drop shadow, unless something says not to: it has no shadow, the camera hides it, or it is too near the camera |
| `draw_enemy_shadow` | Queues an enemy's drop shadow, when it is shown, casts one, the room's camera does not hide enemies (switch 2) and it is not too near the camera for its kind |
| `Points_RotateAboutCenter` | Turns n points about center by three angles (0x10000 is a full turn) |
| `draw_picture_with_texture` | Draws one flat picture (an effect such as a spark or a glow) from the packet p |
| `Effect_QueuePictureDraw` | Queues a picture effect to be drawn later, farthest first (Effect_DrawQueuedPicture draws it) |
| `Effect_DrawQueuedPicture` | Draws one queued picture effect (Effect_QueuePictureDraw queued it) |
| `queue_drop_shadow` | Works out a character's shadow shape, then queues its drop shadow, cast from gSceneShadowLightPos |
| `Shadow_DrawQueued` | Draws this frame's queued drop shadows, once a frame |
| `PutGsReg` | Adds one setting for the graphics chip (a value and the register it goes in) to the end of the shadow packet |
| `open_shadow_packet` | Starts the shadow packet: has the graphics chip draw into the shadow picture (at gOptionsVramBlock) and clears it to mid grey with one screen-sized rectangle |
| `Shadow_LayBufferOverScreen` | Lays the shadow picture over the frame |
| `compute_shadow_normals` | Works out the sides of a character's shadow shape, from its model's 19 shadow parts |
| `draw_drop_shadow` | Draws one character's drop shadow into the shadow packet: the shadow from the light point (gShadowLightPos), flattened onto the floor 200 units below the ... |
| `Shadow_DrawStripVolume` | Draws the shadow of one strip of 13 points (four at the bottom, four at the top, four side directions, the middle) |
| `set_model_render_defaults` | Sets the drawing library's usual settings for models: normal blending, no see-through test, no tint, no texture smoothing, and hiding what is behind |
| `Scene_DrawPlayersAndShadows` | In an event scene, draws the scene's 8 players (D_00360100) with their drop shadows, and the NPCs' and enemies' shadows |
| `draw_character_and_held_item` | Draws a character, then notes what they hold to be drawn later |
| `Ingame_RunEmptyHook` | Runs func_001CF590, which is empty in the release (a leftover of the developers' tools) |
| `Math_SafeSqrt` | The square root of x, or 0 for 0 |
| `sqrt_abs` | The square root of x without its sign (of 3 for -3), or 0 for 0 |
| `Effect_DrawCallback` | Draws an effect when its turn comes in the frame's draw jobs |
| `Character_DrawBlobShadow` | Draws a character's round shadow: a dark disc model laid on the floor under the character, stretched to its size and length and turned its way |
| `Effect_DrawQueuedPart` | Draws one queued part of a 3D effect (fire, smoke, a burst) when its turn comes in the frame's draw jobs: its texture slide, its materials (with the part's own ... |
| `Effect_ReleaseMovie` | Lets go of the movie an effect was showing |
| `build_zyx_rotation_matrix` | A turn matrix from three angles (0x10000 is a full turn), turned front-back first, then up-down, then left-right |
| `set_texture_matrix_translation` | Slides the textures drawn next by pos (a texture slide moves the picture across a surface) |
| `get_env_map_offsets` | Works out how far to slide a shiny surface's reflection (u across, v down), from which way the surface and the camera face, so the reflection moves as you look ... |
| `set_env_map_texture_matrix` | Slides the textures drawn next for a shiny surface facing rot, seen by the camera; the slide is five times as fast as get_env_map_offsets's |
| `set_env_map_texture_matrix_at` | Slides the textures drawn next by the reflection offsets of get_env_map_offsets |
| `draw_sorted_part` | Draws one held-back see-through part when its turn comes, farthest first |
| `draw_sorted_skinned_part` | As draw_sorted_part, for a glowing part: it is drawn with its bones from its glow pass's work memory instead of one matrix |
| `draw_own_model_object` | Draws a thing that carries its own model (kind 10) |
| `draw_object_model` | Draws a thing's own model: each shown part with its materials and bones |
| `draw_object_model_cb` | Draws a thing's own model when its turn comes in the frame's draw jobs |

### [ingame_f2.c](ingame_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Angle_SinEighthTurns` | Answers the sine of an angle given in eighths of a turn (a times pi/4 radians) |
| `Angle_Sin16F2` | Answers the sine of an angle in the game's units (0x10000 a full turn) |
| `Angle_Cos16F2` | Answers the cosine of an angle in the game's units |
| `Mtx_RotAnglesZYX` | Turns matrix m by three angles in the game's units (around z, then y, then x) |
| `Mtx_SetAnglesF2` | Makes m a rotation matrix from three angles in the game's units |
| `Ingame_RenderFrameF2` | Draws one frame of play, every frame during a game: the shadows of the players, partners and enemies (only of those more than 0x30 of 0xFF opaque, and not ... |
| `Actor_DrawByKindF2` | Draws one thing by its type: a player (with its lights, between func_0068FD80 and publish_base_lighting_block), a computer character or an enemy through their ... |
| `RoomItem_DrawF2` | Draws an item lying in the room: each of its bones into place (from the room's object model's poses), then its model, with the materials of its picture set ... |
| `Effect_DrawCallbackF2` | Render callback that draws the effect it was given (Effect_Draw) |

### [logo.c](logo.c)

| Function | What it does |
|---|---|
| `Logo_Draw` | Logo_Draw: draws one of the three start-up pictures over the whole screen (the notices shown when the console is switched on) |
| `Loading_DrawPictureThrice` | Loading_DrawPictureThrice: shows the small "Now Loading" picture in the bottom right corner (256 by 128 dots at 368, 320) and keeps it there for three frames, ... |
| `Loading_DrawPicture` | Loading_DrawPicture: draws the "Now Loading" picture once, into the picture the game is drawing for the next frame, the same way and in the same place as ... |

### [ordering_table.c](ordering_table.c)

| Function | What it does |
|---|---|
| `plplInit` | plplInit: makes an empty row of buckets, each pointing to the next; the last points to nothing (0) |
| `plplAdd` | plplAdd: puts a thing to draw into a bucket, in front of what is already there |
| `plplNext` | plplNext: steps along the chain to the next thing to draw, passing over empty buckets |

### [pool.c](pool.c)

| Function | What it does |
|---|---|
| `DrawCb_Init` | Empties the draw list: sets up the 0xA0 buckets (plplInit) and puts all 256 entry numbers back on the free stack (255 on the bottom, 0 on top) |
| `DrawCb_ResetAndRun` | Runs every frame (30 a second) from run_frame_tasks: empties the draw list (DrawCb_Init), then runs every function on the frame callback list (gFrameCallbacks, ... |
| `DrawCb_Reset` | Puts all 256 entry numbers back on the free stack, as DrawCb_Init does, and is meant to clear the entries |
| `DrawCb_AddByDepth` | Queues fn(arg) to be drawn at depth depth (0 to 0x9F; a bigger depth is drawn earlier, further back), in bucket 0x9F minus depth |
| `DrawCb_AddByDistance` | Queues fn(arg) at distance dist from the camera (0 to 50,000 game units; below 0 counts as 0), sorted among the entries of its bucket |
| `DrawCb_RunFrame` | Draws the frame: walks the draw list from the far end to the near and runs each entry's function |
| `DrawCb_Take` | Takes a free entry from the pool (its number off the top of the free stack), cleared; NULL when none is left |
| `DrawCb_Return` | Gives back the entry just taken, by stepping the free stack back one (only the latest take can be returned) |
| `DrawCb_InsertByDistance` | Links entry e into the list at head, in front of the first entry that is as near as it or nearer, so the list stays far to near |
| `DrawCb_AddByCameraDistance` | Queues fn(arg) by how far pos is from the camera (gCamera.pos), as DrawCb_AddByDistance does with that distance |

### [projection.c](projection.c)

| Function | What it does |
|---|---|
| `flmatMakeProjection` | Builds a perspective matrix: fov is the field of view in radians, aspect the screen's width over its height, and a and b the near and far distances (in game ... |
| `flPS2MakeClipProjection` | Makes the clip copy of a projection (flPS2CLIPPROJ), scaled to the screen's area, which the drawing uses to cut away what lies off screen |
| `flmatrMakeProjection` | Builds the projection for matrix slot slot (with its clip copy), then the two combined matrices the renderer uses (view times projection, and projection times ... |
| `flmatMakeViewport` | Builds the viewport matrix m that puts the picture in the screen area x, y, w, h (pixels) with depths zn to zf, and sets the viewport globals, the clip ... |
| `flmatrMakeViewport` | Builds the viewport for matrix slot slot, the combined matrices, and the GS scissor (the box outside which nothing is drawn) for the area, halved in height ... |
| `Mat_InvertRigid` | Undoes a matrix that only turns and moves (no scale), in place: the turn backwards, then the move backwards |
| `add_matrix_translation_xyz` | Moves a matrix by (x, y, z) game units |
| `flmatAddTrans2` | Moves a matrix by the vector v (x, y, z) |
| `flmatSetTrans` | Sets a matrix's move part (its translation row) to (x, y, z) |
| `flmatGetTrans` | Gives a matrix's move part (its translation row) |
| `flmatCopy33` | Copies a matrix's 3 by 3 turn-and-scale part |
| `Mat_MakeBasisXAxisXY` | Builds a matrix whose axes are at right angles and of length 1 (an orthonormal basis), from two directions: row 0 (x) is a, made length 1; row 2 (z) is at ... |
| `Mat_BuildBasisXZ` | As Mat_MakeBasisXAxisXY, but row 0 is a and row 1 is at right angles to b and a; row 2 completes it |
| `Mat_MakeBasisYAxisYZ` | As Mat_MakeBasisXAxisXY, but row 1 (y) is a and row 0 is at right angles to a and b; row 2 completes it |
| `Mat_MakeBasisZAxisZY` | As Mat_MakeBasisXAxisXY, but row 2 (z) is dir and row 0 is at right angles to up and dir; row 1 completes it (a matrix that looks along dir with up kept up) |
| `Mat_ScaleAll` | Multiplies every number of the 4 by 4 matrix m by s, with the VU0 vector unit |
| `flmatScale33` | Multiplies the 3 by 3 part of m by s, with the VU0 vector unit |
| `flmatScaleFactor33` | Scales a matrix by (x, y, z) |
| `flvecrRotTransPers` | Works out where the point v appears on screen: through the world-to-view matrix (slot 0x3700), the view-to-screen one (0x3F40) and the projection-viewport ... |
| `Mat_CopySlot` | Copies scratchpad matrix slot n to dst |

### [sprite2d.c](sprite2d.c)

| Function | What it does |
|---|---|
| `flPS2psAddQueue` | Sends a packet built in the scratchpad to the GS: closes it (a flush and a header), copies it to the frame's temporary memory and queues it for the DMA copy ... |
| `test_offset_xy_in_gs_range` | Answers 1 when a point (x, y, z), after the screen's offset, is inside the GS's 4096 by 4096 drawing area and its depth range, else 0 (the point would wrap ... |
| `Sprite2D_DrawRectGame` | Draws a flat rectangle between two corners (x0,y0) and (x1,y1) in game pixels |
| `Sprite2D_DrawTexRectGame` | Draws a textured rectangle in game pixels from a sprite descriptor: texture corners (u0,v0) and (u1,v1) over the box at x, y of size w by h |
| `emit_flat_screen_triangle` | Draws a single-colour triangle from three points in game pixels |
| `Sprite2D_DrawTexTriGame` | Draws a triangle of the current texture from three points in game pixels, each with its texture coordinates clamped to the texture (flPS2CheckUV) |
| `emit_float_screen_sprite` | Draws a flat sprite between two corners given as floats in game pixels, with a depth each |
| `emit_float_textured_sprite` | Draws a textured sprite between two corners given as floats in game pixels, with a depth each, moved to GS coordinates here instead of by the convert helpers |
| `project_and_emit_gouraud_line` | Draws a line between two points of the 3D world, its colour blending from one end's to the other's |
| `project_and_emit_flat_sprite` | Draws a sprite of one colour at a point of the 3D world (through the matrices) |
| `project_and_emit_textured_sprite` | Draws a textured sprite at a point of the 3D world (through the matrices) |
| `project_textured_triangle_packet` | Draws a textured triangle of the 3D world, its colours blending between its corners (Gouraud shading) |
| `convert_color_to_half_intensity` | Turns a colour (0xAARRGGBB, each part 0 to 255) into the GS's 0 to 128: 255 becomes 128, others are halved and a part that is not 0 stays at least 1 |
| `Sprite2D_DrawRectScreen` | Draws a flat rectangle given in 640x448 screen units, its x scaled to the display's width |
| `Sprite2D_FillScreenRect` | Fills the whole screen with a rectangle of colour c, with its own depth test setting (TEST), then puts back the one saved |
| `Sprite2D_DrawTexRectScreen` | Draws a rectangle of the current texture in 640x448 screen units; the texture coordinates are not clamped |
| `Sprite2D_DrawTexTriScreen` | Draws a triangle of the current texture in 640x448 screen units; the texture coordinates are not clamped |
| `Sprite2D_DrawGradientRect` | Draws a screen rectangle shaded between four corner colours |

Made by `tools/signs.py`.
