/* BOTH GAMES | include > engine_controllers_and_keyboard_decls.h */
#ifndef ENGINE_CONTROLLERS_AND_KEYBOARD_DECLS_H
#define ENGINE_CONTROLLERS_AND_KEYBOARD_DECLS_H

#include "common.h"
#include "ctrl.h"
#include "pad.h"
#include "task.h"

/* A pad's analog configuration: a, b and c are its three dead-zone values (flPADConfigSet). */
typedef struct {
    s16 a, b, c, d;
} PadCfg;

extern PadCfg gDefaultPadConfig[]; /* default analog setting */
extern PadCfg gPadConfigs[1];
s32 tarPADInit(void);
s32 flPADInitialize(void);
void flPADWorkClear(void);
void flPADConfigSet(PadCfg *cfg, s32 i);
void flPADConfigSetACRtoXX(s32 i, s16 a, s16 b, s16 c);
void flpad_ram_clear(void *dst, s32 size);
extern u8 gPort0FixedAnalog;
s32 PADDeviceInit(void);
void PADPortOpen(s32 port, s32 slot, PadPort *pp);
s32 UsbKb_RunSetupStep(void);
void build_menu_input_snapshot(void);
extern u8 gFixedAnalogSwitch;
u8 is_known_pad_in_port0(void);
s32 is_pad_connected(s32 n);
u8 lever_analog_to_digital(PadStick *s);
s32 poll_pad_identify(void);
void poll_port0_pad(void);
void ps2PADWorkClear(void);
u8 * read_usb_keyboard(void);
void repeat_menu_directions(Ctrl *c);
void run_vibration_task(Task *t);
void start_vibration_pattern_ungated(s32 port, s32 n);
void tarPADFixedAnalogSelectSwitch(u8 v);
void update_player_ctrls(void);
extern u8 D_00292B80[]; /* socket buffer */
extern s32 gPadOpenMode; /* which controllers to open: -1 port 1 only, 0 every port of a multitap... */
extern PadVec D_00239F10;
extern s32 gPadSlotsPerPort; /* slots per port */
extern Input flpad_root[1];
extern u8 gPadKnownInPort0; /* a controller of a known type is in */
extern u32 gPadButtonBits[]; /* the game's button bits, in libpad2 order */
extern f32 D_00239CAC; /* stick scale */
extern f32 D_00239CB0; /* 2 pi */
extern u8 gStickDirectionBits[]; /* direction bits for 16 angles */
extern u8 gDpadCancelTable[]; /* d-pad: opposite directions cancel */
s32 scePad2GetButtonProfile(s32 socket, u8 *profile);
s32 sceVibGetProfile(s32 socket, u8 *info); /* libdbc: actuator info */
extern PadMap gDigitalPadMap[16]; /* map for a digital pad */
extern PadMap gAnalogPadMap[16]; /* map for an analog pad */
void tarPADDestroy(void);
s32 sceUsbKbSync(s32 a, s32 *st);
s32 sceUsbKbInit(s32 *max);

#endif
