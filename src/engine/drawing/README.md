# Drawing

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **drawing**

**This folder:** Setting up the screen and sending things to be drawn, the in-game scene among them.

## How it works

- Sets up the 640 by 448 screen and sends everything that is drawn to the graphics chip (the GS).
- Each frame the game fills one list of drawing commands while the chip draws the other; at the end of the frame the two lists swap and the new one is sent.
- The TV signals 60 times a second when it has finished a picture.
- It also draws the full-screen fades (the picture fading to a colour and back) and the brightness option, one see-through rectangle over the whole screen.
- Words such as DMA, GS and VIF are explained in libraries/README.md.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [display.c](display.c)

| Function | What it does |
|---|---|
| `flPS2VramFullClear` | Wipes all of the graphics chip's memory to black, so nothing left over can flash up |
| `flPS2DmaAddEndTag` | Starts a list of drawing commands by writing its heading (a "DMA tag") |
| `flPS2VSyncCallback` | flPS2VSyncCallback: runs 60 times a second, each time the TV finishes drawing a picture |

### [dma_packets.c](dma_packets.c)

| Function | What it does |
|---|---|
| `flPS2DmaAddRefTag` | flPS2DmaAddRefTag: writes a heading that says "send this many 16-byte units from that address, then carry on with what comes after this heading". In: tag, ... |
| `flPS2DmaAddRefeTag` | flPS2DmaAddRefeTag: the same as flPS2DmaAddRefTag, but the chain (the list of drawing commands the copier follows, one piece after another) ends after this ... |
| `flPS2VIF1MakeEndLoadImage` | flPS2VIF1MakeEndLoadImage: Capcom's PS2 hardware code (VIF1 is the gate the copier sends drawing data through to the graphics chip; "make end load image" is ... |

### [dmaq.c](dmaq.c)

| Function | What it does |
|---|---|
| `flPS2DmaInitControl` | Sets up queue q, the list of drawing data the copier (DMA: the console's copier, which moves data to the graphics chip, the GS, while the processor gets on ... |
| `flPS2DmaAddQueue` | Queues a packet (a block of drawing data with its heading) for the frame being built: the entry (the place in memory the copier reads it from, with its kind, 0 ... |
| `DmaQueue_AddChain` | Queues a packet, or chains it onto the previous one when that one can be lengthened, so both go in one send |
| `IntGsStoreImageHandler` | The graphics chip's (the GS's) "finish" signal handler: the drawing before a read-back (a picture copied from the graphics chip back into main memory) has ... |
| `send_entry` | Sends one queued entry down the copier's lane (its DMA channel): a packet chain (kinds 0, 1, 3 to 5) goes as it is; a read-back (kind 2) first lets the ... |
| `flPS2DmaInterrupt` | The copier's "send finished" task (an interrupt: the hardware stops the game for a moment to run it): once the packet just sent has finished, sends the next ... |
| `start_dma_send` | Starts sending the frame just built, and switches to filling the other list |
| `flPS2DmaWait` | Waits until the frame being drawn has been sent and the channel has stopped |
| `flPS2DmaTerminate` | Finishes everything queued: waits for the frame being drawn, then sends and waits for the one being built |

### [drawlist.c](drawlist.c)

| Function | What it does |
|---|---|
| `select_draw_list` | Chooses the list that text and shapes are added to: 0 the main list, anything else the second one |
| `DrawList_PublishMain` | Closes the main draw list (the frame's text and flat shapes, as drawing commands) with an end mark, queues it for the copier's lane to the graphics chip (the ... |
| `DrawList_BuildSecond` | Builds the second list: a function of the game program GAME.BIN (func_6AC010, not named yet) adds its commands to it, then it is closed with an end mark |
| `DrawList_SendFrame` | Sends the frame's draw lists, once a frame at the end of drawing (draw_frame, Frame_RunSystemFrames) |
| `Text_WidenToDoubleByte` | Copies Shift-JIS text (the Japanese text code: one byte for plain letters, two for kana and kanji) to dst, turning each one-byte letter into its two-byte, ... |

### [effect_draw.c](effect_draw.c)

| Function | What it does |
|---|---|
| `Effect_Draw` | Draws one effect, each frame it is on screen: the right part of its model (for its current animation frame, or a fixed part when flag 0x4000 is set), with its ... |

### [fade.c](fade.c)

| Function | What it does |
|---|---|
| `FullFade_Step` | Steps the full-screen fade's level down (the cover fades away) or up (the picture fades to the colour) each frame and updates its alpha (the see-through level, ... |
| `Fade_StepFullAndArea` | Steps the full-screen fade, then the area fade: its alpha (the see-through level, 0 clear to 255 solid) moves by step toward the target area's, and it ends ... |
| `FullFade_ClearAndDraw` | Queues the screen-clear rectangle (colour 0, mode 0: it clears the depth buffer, the distance the graphics chip keeps per screen dot to hide what is behind), ... |
| `FullFade_IsRunning` | Whether the full-screen fade is in its running state (1) |
| `Brightness_DrawTint` | Applies the brightness option (gOptions.brightness, 0x80 the middle) by laying one see-through rectangle over the whole 640 by 448 screen: above 0x80 it adds ... |
| `Fade_DrawFullAndArea` | The frame's screen effects: the full-screen fade (outside the game only), then asks for the loading picture (Loading_Request), then the area fade over its ... |
| `AreaFade_Start` | Starts area fade number id from the list gFadeAreas (1 is the list's first): the colour's see-through level (alpha, 0 clear to 255 solid) goes from the area's ... |
| `Fade_ResetAll` | Resets both fades: the area fade goes idle with no target, then clear_fullscreen_fade empties the full-screen fade (gFullscreenFade) |
| `Letterbox_Update` | A task (a job the game's task loop runs once a frame): each frame moves the black letterbox bars' see-through level up (mode 1) or down (mode 2) over their set ... |
| `SetRect` | Sets rectangle r's corners: (x0, y0) top left and (x1, y1) bottom right, in screen dots (pixels) |
| `Letterbox_SetBars` | Sets the size of the two black bars a cutscene puts across the top and the bottom of the picture |
| `Letterbox_Start` | Starts the bars: with out 0 they fade in over `frames` (30 a second); with any other out they fade out |
| `LevelFade_Update` | Task: each frame moves the level fade's level by its step, toward 1.0 (mode 1) or 0.0 (mode 2) |
| `LevelFade_ToColour` | Fades the picture out to the colour: the level rises from 0 to 1 over `frames`, so the cover grows |
| `LevelFade_FromColour` | Fades the picture in from the colour: the level falls from 1 to 0 over `frames`, so the cover goes |
| `LevelFade_Stop` | Stops the level fade at once and clears its wait |
| `LevelFade_IsDone` | Whether the level fade has reached its end (its wait is LEVEL_FADE_DONE) |
| `Backdrop_RememberColourKey` | Remembers a message action of kind 2 (a colour key) as the one the backdrop's colour starts from; other kinds are ignored |
| `Backdrop_UpdateColour` | The backdrop's colour |
| `Backdrop_Init` | Clears the backdrop and sets it up as a 640 by 480 screen-dot rectangle of this colour with no colour key |
| `Backdrop_DrawBarsAndFade` | Draws the backdrop rectangle (when the game is running, a message scene is playing, so the byte D_0048BF88 is set, and its colour is not fully clear), the ... |
| `LevelFade_Draw` | Draws the level fade's cover over the screen in its colour, with the level as the alpha (see-through level: 0 clear, 1.0 solid, times 255), while the fade is ... |
| `FullFade_Start` | Starts the full-screen fade over `frames` steps (one a frame, 30 a second) in `color`. With toColour 0 the cover starts solid and fades away, so the picture ... |

### [flps2_screen_coords.c](flps2_screen_coords.c)

| Function | What it does |
|---|---|
| `flPS2CheckUV` | flPS2CheckUV: keeps a position inside a picture |
| `flPS2ConvScreenY` | flPS2ConvScreenY: turns a height on the screen into the line the graphics chip uses |
| `flPS2ConvScreenFY` | flPS2ConvScreenFY: the same as flPS2ConvScreenY for a height with a decimal point: takes off the screen's offset (flPs2State.unk3B0, not named yet), and halves ... |

### [flps2dma.c](flps2dma.c)

| Function | What it does |
|---|---|
| `Dma_BuildLoadImage` | Builds, at buff_ptr, the list of commands (a DMA chain: headings the copier follows one after another) that copies a picture of size bytes from data_ptr into ... |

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
| `flPS2SendRenderState_SCISSOR` | Clips drawing to a rectangle on the screen (x, y, width, height, in screen dots), kept inside the screen |
| `flPS2SendRenderState_ZBUF` | Turns depth writing on or off for context 0, 1 or 2 (both; a context is one of the graphics chip's two sets of drawing settings): whether what is drawn records ... |
| `flPS2SendRenderState_TEST` | Sends the alpha test and the depth test to the chip for context 0, 1 or 2 (both; a context is one of the graphics chip's two sets of drawing settings) |
| `flPS2SendRenderState_ALPHA` | Sends how see-through drawing blends with what is already on screen, for context 0, 1 or 2 (both; a context is one of the graphics chip's two sets of drawing ... |
| `flPS2SendRenderState_FOGCOL` | Sends the fog's colour (0xRRGGBB: red, green and blue, 0 to 255 each) to the chip, queued for the chip |
| `SetFilterMode` | Sets how pictures are smoothed: mode picks an entry of the list filter_mode_265 (smooth or sharp), applied only when it changes |

### [gs_setup.c](gs_setup.c)

| Function | What it does |
|---|---|
| `Gs_SetupDisplay` | Sets the TV picture up |
| `Gs_ShowFrame` | Shows frame buffer buf (0 or 1: one of the two pictures the game draws into in turn) on the TV: sends its draw settings block (with the field's half-line ... |

### [gsstate.c](gsstate.c)

| Function | What it does |
|---|---|
| `Gs_QueueTexFilter` | Queues a change to how textures (pictures laid over models) are smoothed, in one of the graphics chip's two sets of drawing settings (contexts; ctx 0 picks the ... |
| `Gs_SendTexRegisters` | Makes texture h the one the next things are drawn with: fills the texture's block of commands with its settings (under the current drawing flags, ... |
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
| `Ingame_RenderFrame` | Draws one in-game frame, once a frame while playing: everything the player sees in a room |
| `RoomItem_Draw` | Draws one item lying in the room |
| `Model_GetSkinWorkArea` | Answers where glow pass n keeps its 8 KiB of work memory (0xFF: the pass running now); 0 for pass 8 or more |
| `Camera_SetFixedView` | Sets a fixed view: a lens of its own (D_00239CEC the field of view and D_00239D38 the screen's shape, both from the game's data; seeing from 1 to 50,000 units, ... |
| `Model_DrawParts` | Draws a character's or enemy's model, part by part |
| `Character_QueueHeldItemParts` | Notes each part of what a character holds (a weapon, an item) in the sorted parts' list, placed at the character's hand bone that anim names for it |
| `Actor_DrawByKind` | Draws one thing by its kind: players, NPCs and enemies through their models (lit by the two nearest lights), the room through draw_room_parts, items lying in ... |
| `reset_texture_matrix` | Stops any texture slide: sets the texture matrix to "no change". A texture matrix slides or turns the pictures on a model; this one leaves them where they are |
| `apply_part_render_state` | Sets how a part of a model is drawn, from the part's own settings (unk89 to unk8F, not named yet): unk89 and unk8A the blend's two factors, unk8B the blend's ... |
| `draw_room_parts` | Draws the room: each shown part, group by group |
| `draw_object_shadow` | Queues a character's drop shadow, unless something says not to: it has no shadow, the camera hides it, or it is too near the camera |
| `draw_enemy_shadow` | Queues an enemy's drop shadow, when it is shown, casts one, the room's camera does not hide enemies (switch 2) and it is not too near the camera for its kind ... |
| `Points_RotateAboutCenter` | Turns n points about center by three angles (0x10000 is a full turn) |
| `draw_picture_with_texture` | Draws one flat picture (an effect such as a spark or a glow) from the packet p |
| `Effect_QueuePictureDraw` | Queues a picture effect to be drawn later, farthest first (Effect_DrawQueuedPicture draws it) |
| `Effect_DrawQueuedPicture` | Draws one queued picture effect (Effect_QueuePictureDraw queued it) |
| `queue_drop_shadow` | Works out a character's shadow shape, then queues its drop shadow, cast from gSceneShadowLightPos |
| `Shadow_DrawQueued` | Draws this frame's queued drop shadows, once a frame |
| `PutGsReg` | Adds one setting for the graphics chip (a value and the number of the setting it goes in: the chip's "register") to the end of the shadow packet |
| `open_shadow_packet` | Starts the shadow packet: has the graphics chip draw into the shadow picture (at gOptionsVramBlock) and clears it to mid grey with one screen-sized rectangle |
| `Shadow_LayBufferOverScreen` | Lays the shadow picture over the frame |
| `compute_shadow_normals` | Works out the sides of a character's shadow shape, from its model's 19 shadow parts |
| `draw_drop_shadow` | Draws one character's drop shadow into the shadow packet: the shadow from the light point (gShadowLightPos), flattened onto the floor 200 units below the ... |
| `Shadow_DrawStripVolume` | Draws the shadow of one strip of 13 points (four at the bottom, four at the top, four side directions, the middle) |
| `set_model_render_defaults` | Sets the drawing library's usual settings for models: normal blending (RS_BLEND 0x32: by the dots' see-through level), the see-through test 5 with level 0 ... |
| `Scene_DrawPlayersAndShadows` | In an event scene (D_0048BF88 set), draws the scene's 8 players with their drop shadows, and the NPCs' and enemies' shadows |
| `draw_character_and_held_item` | Draws a character, then notes what they hold to be drawn later |
| `Ingame_RunEmptyHook` | Runs func_001CF590, which is empty in the release (a leftover of the developers' tools) |
| `Math_SafeSqrt` | The square root of x, or 0 for 0 |
| `sqrt_abs` | The square root of x's size, sign dropped: -3 and 3 both give the square root of 3; 0 gives 0 |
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
| `Angle_SinEighthTurns` | Answers the sine of an angle given in eighths of a turn: D_00249150 is pi/4, an eighth of a turn in radians (a full turn is about 6.28 radians) |
| `Angle_Sin16F2` | Answers the sine (how far an angle points to the side, -1 to 1) of an angle in the game's units (0x10000 a full turn) |
| `Angle_Cos16F2` | Answers the cosine (how far an angle points forward, -1 to 1) of an angle in the game's units |
| `Mtx_RotAnglesZYX` | Turns matrix m by three angles in the game's units (0x10000 a full turn): about the front-back line (z) first, then up-down (y), then left-right (x) |
| `Mtx_SetAnglesF2` | Sets m's turn (the matrix's table of numbers that holds which way a thing faces) from three angles in the game's units |
| `Ingame_RenderFrameF2` | Draws one frame of play, every frame during a game: the room first, then the shadows of the players, partners and enemies (only of those more than 0x30 of 0xFF ... |
| `Actor_DrawByKindF2` | Draws one thing by its type: a player (with its lights: Char_SetPulseLight, a game function not named yet, sets them up and publish_base_lighting_block puts ... |
| `RoomItem_DrawF2` | Draws an item lying in the room: each of its bones into place (from the room's object model's poses, D_39B740), then its model |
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
| `DrawCb_Init` | Empties the draw list (the frame's list of things to draw, each a function to call with its value) |
| `DrawCb_ResetAndRun` | Runs every frame (30 a second) from run_frame_tasks: empties the draw list (DrawCb_Init), then runs every function on the frame callback list (gFrameCallbacks, ... |
| `DrawCb_Reset` | Puts all 256 entry numbers back on the free stack, as DrawCb_Init does, and is meant to clear the entries |
| `DrawCb_AddByDepth` | Queues a drawing: the function fn will be called with arg when the frame's list is drawn, at depth depth (0 to 0x9F; a bigger depth is drawn earlier, further ... |
| `DrawCb_AddByDistance` | Queues a drawing (the function fn, called with arg) at distance dist from the camera (0 to 50,000 game units; below 0 counts as 0), sorted among the entries of ... |
| `DrawCb_RunFrame` | Draws the frame: walks the draw list from the far end to the near and runs each entry's function |
| `DrawCb_Take` | Takes a free entry from the pool (its number off the top of the free stack), cleared; NULL when none is left |
| `DrawCb_Return` | Gives back the entry just taken, by stepping the free stack back one (only the latest take can be returned) |
| `DrawCb_InsertByDistance` | Links entry e into the list at head, in front of the first entry that is as near as it or nearer, so the list stays far to near |
| `DrawCb_AddByCameraDistance` | Queues a drawing (the function fn, called with arg) by how far pos is from the camera (gCamera.pos), as DrawCb_AddByDistance does with that distance |

### [projection.c](projection.c)

| Function | What it does |
|---|---|
| `flmatMakeProjection` | Builds a perspective matrix (the table of numbers that makes far things look smaller, as a camera lens does): fov is the field of view, how wide the camera ... |
| `flPS2MakeClipProjection` | Makes the clip copy of a projection (flPS2CLIPPROJ): the same lens matrix scaled to the screen's area, which the drawing uses to cut away what lies off screen |
| `flmatrMakeProjection` | Builds the projection (the lens matrix) in one of the matrix slots kept in the scratchpad (the console's small fast memory: 32 slots start at 0x70003700, and ... |
| `flmatMakeViewport` | Builds the viewport matrix m: the table of numbers that turns the lens's -1 to 1 range into places on the screen |
| `flmatrMakeViewport` | Builds the viewport in one of the scratchpad's matrix slots (32 slots from 0x70003700; slot 0x20 at 0x70003F00 is the projection, 0x22 at 0x70003F80 the ... |
| `Mat_InvertRigid` | Undoes a matrix that only turns and moves (no scale), in place: the turn backwards, then the move backwards |
| `add_matrix_translation_xyz` | Moves a matrix by (x, y, z) game units |
| `flmatAddTrans2` | Moves a matrix by the vector v (x, y, z) |
| `flmatSetTrans` | Sets a matrix's move part (its translation row) to (x, y, z) |
| `flmatGetTrans` | Gives a matrix's move part (its translation row) |
| `flmatCopy33` | Copies a matrix's 3 by 3 turn-and-scale part |
| `Mat_MakeBasisXAxisXY` | Builds a matrix whose axes are at right angles and of length 1 (an orthonormal basis), from two directions: row 0 (x) is a, made length 1; row 2 (z) is at ... |
| `Mat_BuildBasisXZ` | As Mat_MakeBasisXAxisXY, but row 0 (the matrix's first line of four numbers, its x direction) is a and row 1 (y) is at right angles to b and a; row 2 (z) ... |
| `Mat_MakeBasisYAxisYZ` | As Mat_MakeBasisXAxisXY, but row 1 (y) is a and row 0 is at right angles to a and b; row 2 completes it |
| `Mat_MakeBasisZAxisZY` | As Mat_MakeBasisXAxisXY, but row 2 (z) is dir and row 0 is at right angles to up and dir; row 1 completes it (a matrix that looks along dir with up kept up) |
| `Mat_ScaleAll` | Multiplies every number of the 4 by 4 matrix m by s, with the VU0 vector unit |
| `flmatScale33` | Multiplies the 3 by 3 part of m by s, with the VU0 vector unit |
| `flmatScaleFactor33` | Scales a matrix by (x, y, z) |
| `flvecrRotTransPers` | Works out where the point v appears on screen: through the thing's own place (matrix slot 0 in the scratchpad, at 0x70003700: the matrix that puts the thing's ... |
| `Mat_CopySlot` | Copies scratchpad matrix slot n to dst |

### [sprite2d.c](sprite2d.c)

| Function | What it does |
|---|---|
| `flPS2psAddQueue` | Sends a packet (a short list of drawing commands) built in the scratchpad (the console's small fast memory) to the graphics chip (the GS) |
| `test_offset_xy_in_gs_range` | Answers 1 when a point (x, y, z), after the screen's offset, is inside the graphics chip's 4096 by 4096 drawing area and its depth range (0 to gSysZMax, the ... |
| `Sprite2D_DrawRectGame` | Draws a flat rectangle of one colour between two corners (x0, y0) and (x1, y1) in game pixels (the dots of the game's own screen, before flPS2ConvScreenX and Y ... |
| `Sprite2D_DrawTexRectGame` | Draws a rectangle filled with part of the current picture, in game pixels, from a sprite record: the picture's corners (u0, v0) top left and (u1, v1) bottom ... |
| `emit_flat_screen_triangle` | Draws a single-colour triangle from three points in game pixels |
| `Sprite2D_DrawTexTriGame` | Draws a triangle filled with the current picture from three points in game pixels, each with its place in the picture (u across, v down) kept inside the ... |
| `emit_float_screen_sprite` | Draws a flat sprite (a rectangle of one colour that faces the screen) between two corners given as numbers with a decimal point (floats) in game pixels, with a ... |
| `emit_float_textured_sprite` | Draws a sprite filled with a picture between two corners given as numbers with a decimal point (floats) in game pixels, with a depth each |
| `project_and_emit_gouraud_line` | Draws a line between two points of the 3D world, its colour blending from one end's to the other's |
| `project_and_emit_flat_sprite` | Draws a sprite of one colour in the 3D world, between two corner points (v0 and v1), put on the screen through the matrices |
| `project_and_emit_textured_sprite` | Draws a sprite filled with a picture in the 3D world, between two corner points (v0 and v1), put on the screen through the matrices |
| `project_textured_triangle_packet` | Draws a triangle filled with a picture in the 3D world, its colours blending between its corners (Gouraud shading) |
| `convert_color_to_half_intensity` | Turns a colour (0xAARRGGBB, each part 0 to 255) into the graphics chip's 0 to 128 (the chip counts 128 as full strength, and above 128 brightens): 255 becomes ... |
| `Sprite2D_DrawRectScreen` | Draws a flat rectangle of one colour given in 640 by 448 screen units, its x scaled to the display's width |
| `Sprite2D_FillScreenRect` | Fills the whole screen with a rectangle of colour c, with its own test setting for the graphics chip (TEST), then puts back the one saved |
| `Sprite2D_DrawTexRectScreen` | Draws a rectangle filled with the current picture in 640 by 448 screen units; the picture's corners (u, v) are not kept inside the picture |
| `Sprite2D_DrawTexTriScreen` | Draws a triangle filled with the current picture in 640 by 448 screen units; the picture's corners (u, v) are not kept inside the picture |
| `Sprite2D_DrawGradientRect` | Draws a screen rectangle (640 by 448 screen units) shaded between four corner colours |

Made by `tools/signs.py`.
