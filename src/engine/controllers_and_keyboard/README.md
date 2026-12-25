# Controllers and keyboard

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **controllers and keyboard**

**This folder:** Controllers, vibration and USB keyboards.

## How it works

- Reads the controllers once a frame (30 a second), and drives their vibration and the USB keyboard.
- For each button it keeps last frame's state, this frame's, the ones just pressed, the ones just let go, and how many frames each of the 24 buttons has been held (up to 255 frames, about 8.5 seconds).
- The sticks send 0 to 255 (128 the middle); the game turns that into -127 to 127, takes off a dead zone near the middle, and works out the stick's angle and how far it is pushed.
- A stick can also act as the d-pad: its direction is turned into the same button codes.
- The menus read player 1's controls through their own copy (gMenuPad), with three frames of history.
- The button names are in docs/VALUES.md, Buttons.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [ctrl.c](ctrl.c)

| Function | What it does |
|---|---|
| `flConvertRtoS` | Turns an angle in radians (the maths unit for angles: a full turn is about 6.28 radians) into the game's angle units (0x10000 a full turn, so 0x4000 is a ... |
| `get_player_dead_zones` | Gives player i's three stick dead zones (how far a stick may move before it counts; flPADConfigSetACRtoXX stored them) |
| `rescale_axis_past_dead_zone` | Answers one stick position with the dead zone taken off: 0 inside it, else the distance past it times scale, so a full push still reaches 127, with its sign ... |
| `apply_stick_dead_zone` | Gives a copy of one player's stick (which: 0 the right stick, 1 the left) with the player's dead zone (the small push near the middle that counts as no push) ... |
| `update_player_ctrls` | Updates every player's controls from the controllers |
| `repeat_menu_directions` | The menus' auto-repeat: holding a direction moves the menu cursor again and again |
| `copy_mapped_input_to_actor` | Copies a character's controls for this frame from its controller into the character's own control record, with the three buttons the button-layout option moves ... |
| `build_menu_input_snapshot` | Builds the menus' controls (gMenuPad) from player 1's: three frames of history, pressed and let go, the sticks, the auto-repeat |

### [flpad01.c](flpad01.c)

| Function | What it does |
|---|---|
| `flPADInitialize` | Switches the controllers on when the game starts, so the game can read the buttons |
| `flPADDestroy` | Switches the controllers off: wipes the controllers' records and closes the link to them (tarPADDestroy) |
| `flPADWorkClear` | flPADWorkClear: wipes the game's record of each controller (flpad_root: the buttons held and pressed, the sticks and the controller's kind), so no old button ... |
| `flPADConfigSet` | flPADConfigSet: keeps a controller's settings and applies its three stick dead zones (how far a stick must move before it counts) |

### [input.c](input.c)

| Function | What it does |
|---|---|
| `PADDeviceInit` | Starts Sony's two controller libraries (sceDbcInit, then scePad2Init) |
| `PADPortOpen` | Opens a socket (Sony's name for an open line to one controller, which the game then reads it through) for the controller in one port (the socket on the ... |
| `pad_copy` | Answers a copy of the controller data it is given (a helper for tarPADInit) |
| `vec_copy` | Answers a copy of the dead-zone values it is given (a helper for tarPADInit) |
| `tarPADInit` | Starts the controllers when the game starts (flPADInitialize): Sony's controller libraries, every controller's data set to "nothing pressed", and the sockets ... |
| `is_pad_connected` | Answers 1 when controller n is plugged in, else 0 (no status, or a type of 0 or 0x8000, which is none) |

### [pad_memory.c](pad_memory.c)

| Function | What it does |
|---|---|
| `flpad_ram_clear` | flpad_ram_clear: fills a block of memory with zeros, for the controller code: flPADWorkClear and ps2PADWorkClear use it to wipe the controllers' records when ... |

### [pad_port.c](pad_port.c)

| Function | What it does |
|---|---|
| `Pad_EndLibs` | Pad_EndLibs: stops listening to the controller |

### [padread.c](padread.c)

| Function | What it does |
|---|---|
| `flupdate_pad_button_data` | Updates a pad's buttons for the frame: last frame's, this frame's, the ones pressed just now, released just now, and either |
| `count_button_hold_frames` | Counts how many frames each of the 24 buttons has been held (up to 255 frames, about 8.5 seconds at 30 a second), and puts a released one back to 0 |
| `poll_port0_pad` | Reads the first controller (port 0) into the game's input record (the first of gPadInputPorts): whether a known controller is plugged in, its sticks, its ... |
| `scale_stick_axis` | Turns a stick axis as the controller sends it (0 to 255, 128 the middle) into -127 to 127 |
| `compute_stick_angle_and_magnitude` | Works out a stick's angle (in radians, the maths unit where a full turn is about 6.28, and in degrees 0 to 360) and how far it is pushed (0 to 127) |
| `lever_analog_to_digital` | Answers which directions a stick is pushed in, as the same button codes the d-pad uses (gStickDirectionBits gives the code for each of the 16 slices of the ... |
| `read_pad_port0` | Reads port 0 into gPadStates: drops opposite directions pressed together (gDpadCancelTable), works out both sticks' angles and adds the directions each stick ... |
| `read_pad_socket` | Reads one controller socket (Sony's open line to one controller), once a frame for the first controller (decode_controller_packet) |
| `decode_controller_packet` | Reads a port's controller for this frame: flips the buttons (the controller sends 0 for pressed), turns each of the 16 buttons on the controller into the ... |
| `tarPADFixedAnalogSelectSwitch` | Keeps the switch that locks the controllers to analog mode (v: 1 locks it, 0 frees it) |
| `flPADFixedAnalogSelectSwitch` | Sets the analog lock, as tarPADFixedAnalogSelectSwitch does |
| `is_known_pad_in_port0` | Answers 1 when a controller of a known type is in port 0, else 0 |
| `poll_pad_identify` | The boot's controller check, once a frame: answers -1 while the first pad is still being identified; then turns the analog lock on and answers 1 when a known ... |

### [ps2PAD.c](ps2PAD.c)

| Function | What it does |
|---|---|
| `flPADShockSet` | Makes the controller shake, or stops it |

### [tarpad01.c](tarpad01.c)

| Function | What it does |
|---|---|
| `tarPADDestroy` | tarPADDestroy: shuts the controllers down: wipes the record of each controller (ps2PADWorkClear) and closes the link to them that Sony's ready-made controller ... |
| `flPADConfigSetACRtoXX` | flPADConfigSetACRtoXX: sets a controller's "dead zones": how far a stick must be pushed before the game counts it as moved, so a worn stick that does not rest ... |
| `ps2PADWorkClear` | ps2PADWorkClear: wipes the record of each controller: its state, what was read this frame and last frame, and the "nothing pressed" pattern (a copy of how a ... |

### [usb_kbd.c](usb_kbd.c)

| Function | What it does |
|---|---|
| `UsbKb_IsConnected` | Asks whether a USB keyboard (used for typing chat online) is still plugged in |

### [usbkb.c](usbkb.c)

| Function | What it does |
|---|---|
| `UsbKb_StartLibrary` | UsbKb_StartLibrary: set-up step 1, starts Sony's keyboard library |
| `UsbKb_WaitForKeyboard` | Set-up step 2, asks whether a keyboard is plugged in |
| `UsbKb_Configure` | UsbKb_Configure: set-up step 3, tells the first keyboard how the game wants its keys |
| `UsbKb_SetLeds` | UsbKb_SetLeds: set-up step 4, chooses who works the keyboard's lights (Num Lock, Caps Lock, Scroll Lock) |
| `UsbKb_FinishSetup` | UsbKb_FinishSetup: set-up step 5, the last: marks the keyboard as ready, so read_usb_keyboard starts reading keys (UsbKb: USB keyboard) |
| `read_usb_keyboard` | read_usb_keyboard: reads the keys held on the USB keyboard this frame |
| `UsbKb_RunSetupStep` | UsbKb_RunSetupStep: runs the current step of the keyboard set-up, once a frame while the game starts (UsbKb: USB keyboard) |
| `UsbKb_SkipStep` | UsbKb_SkipStep: set-up step 0, does nothing but go on to the next step (UsbKb: USB keyboard) |

### [vibe.c](vibe.c)

| Function | What it does |
|---|---|
| `clear_vibration_state` | Clears the vibration's state (gVibration): no pattern, no controller noted |
| `refresh_vibration_connection` | Notes that the controller in this port can vibrate while it is connected (state 1); when it is not, it notes it cannot and forgets the running pattern |
| `submit_vibration_bytes` | Sends the two motor settings to the controller, when it is connected and has motors: motor[0] the small motor (its first on-off digit: 1 on, 0 off), motor[1] ... |
| `stop_vibration_pattern` | Turns both motors off and ends the running pattern |
| `advance_vibration_pattern` | Plays the running pattern on: counts the step's time down and, when it runs out, sends the next step's motor settings |
| `run_vibration_task` | The vibration task, every frame: step 0 clears the state once and runs on into step 1, which checks the controller is still connected and plays the running ... |
| `start_vibration_pattern` | Starts vibration pattern n (0 to 8) from its first step, when the player's Vibration option is on and the controller can vibrate; port is not used |
| `start_vibration_pattern_ungated` | Starts vibration pattern n (0 to 8) from its first step even when the player has turned vibration off, so the controller settings screen can show what it feels ... |
| `start_pad0_vibration` | Starts vibration pattern n on the first controller, when the player's Vibration option is on |
| `stop_pad0_vibration` | Stops the vibration on the first controller |

Made by `tools/signs.py`.
