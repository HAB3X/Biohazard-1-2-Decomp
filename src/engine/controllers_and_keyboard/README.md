# Controllers and keyboard

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **controllers and keyboard**

**This folder:** Controllers, vibration and USB keyboards.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [ctrl.c](ctrl.c)

| Function | What it does |
|---|---|
| `flConvertRtoS` | Turns an angle in radians into the game's angle units (0x10000 a full turn, so 0x4000 is a quarter turn), always 0 or more |
| `get_player_dead_zones` | Gives player i's three stick dead zones (how far a stick may move before it counts; flPADConfigSetACRtoXX stored them) |
| `rescale_axis_past_dead_zone` | Answers one stick position with the dead zone taken off: 0 inside it, else the distance past it times scale, so a full push still reaches 127, with its sign ... |
| `apply_stick_dead_zone` | Gives a copy of player's stick which (0 the right, 1 the left) with the player's dead zone taken off its push and its x and y |
| `update_player_ctrls` | Updates every player's controls from the pads, every frame (charload.c, misc2.c) |
| `repeat_menu_directions` | The menus' auto-repeat for the directions (pad bits 0xF000F: the d-pad and the stick's directions): a press counts at once, then a held direction counts again ... |
| `copy_mapped_input_to_actor` | Copies a character's controls for this frame from its pad into the character's Ctrl, with confirm, cancel and the other mapped buttons (pad bits 0x100, 0x10 ... |
| `build_menu_input_snapshot` | Builds the menus' controls (gMenuPad) from player 1's: three frames of history, pressed and let go, the sticks, the auto-repeat; then folds the stick's ... |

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
| `PADDeviceInit` | Starts the controller libraries; returns 0 when either fails |
| `PADPortOpen` | Opens a pad socket on the given port and slot |
| `pad_copy` | Returns a copy of the pad data |
| `vec_copy` | Returns a copy of the dead-zone values |
| `tarPADInit` | Starts the pad system and sets every pad's data to the neutral state; returns 0 on failure |
| `is_pad_connected` | Pad n is connected (type 0x8000: none) |

### [pad_memory.c](pad_memory.c)

| Function | What it does |
|---|---|
| `flpad_ram_clear` | flpad_ram_clear: fills a block of memory with zeros, for the controller code |

### [pad_port.c](pad_port.c)

| Function | What it does |
|---|---|
| `Pad_EndLibs` | Pad_EndLibs: stops listening to the controller |

### [padread.c](padread.c)

| Function | What it does |
|---|---|
| `flupdate_pad_button_data` | Updates a pad's buttons for the frame: last frame's, this frame's, the ones pressed just now, released just now, and either |
| `count_button_hold_frames` | Counts how many frames each of the 24 buttons has been held (up to 255), and puts a released one back to 0 |
| `poll_port0_pad` | Reads the first controller (port 0) into the game's input record (the first of gPadInputPorts), once a frame after the frame is sent: whether a known pad is ... |
| `scale_stick_axis` | Turns a stick axis (0 to 255) into -127 to 127, scaled by D_00239CAC: values 88 to 167 give 0 (the dead zone, so a stick resting near the middle does not move ... |
| `compute_stick_angle_and_magnitude` | Works out a stick's angle (in radians, and in degrees 0 to 360) and how far it is pushed (0 to 127) |
| `lever_analog_to_digital` | Answers the direction bits of a stick pushed past 37 (of 127), from the 16 slices of its angle (22.5 degrees each), so the stick can act as the direction ... |
| `read_pad_port0` | Reads port 0 into gPadStates: drops opposite directions pressed together (gDpadCancelTable), works out both sticks' angles and adds their direction bits (the ... |
| `read_pad_socket` | Reads one controller socket, once a frame: the first frame after a pad is found it reads the pad's button profile (which parts it has) and picks its kind and ... |
| `decode_controller_packet` | Reads a port's controller for this frame: flips the buttons (the pad sends 0 for pressed), maps each of the 16 hardware buttons to the game's bit through the ... |
| `tarPADFixedAnalogSelectSwitch` | Keeps the switch that locks the pads to analog mode (v 1 locked) |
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
| `clear_vibration_state` | Clears the vibration state |
| `refresh_vibration_connection` | Turns vibration on when the pad in this port is connected and off, stopping any pattern, when it is not |
| `submit_vibration_bytes` | Sends the two motor bytes to the pad's vibration actuators, when it has them |
| `stop_vibration_pattern` | Switches both motors off and ends the running pattern |
| `advance_vibration_pattern` | Counts the current step down and sends the next step's motor bytes when it ends; stops the pattern after its last step |
| `run_vibration_task` | Task: keeps the vibration state current each frame and advances the pattern that is playing |
| `start_vibration_pattern` | Starts vibration pattern n when the player's Vibration option is on and the pad has a motor; `port` is not used |
| `start_vibration_pattern_ungated` | Starts vibration pattern n (0 to 8) from its first step even when the player has turned vibration off (it skips the option the other function checks); `port` ... |
| `start_pad0_vibration` | Starts vibration pattern n on pad port 0, respecting the player's Vibration option |
| `stop_pad0_vibration` | Stops the vibration on pad port 0 |

Made by `tools/signs.py`.
