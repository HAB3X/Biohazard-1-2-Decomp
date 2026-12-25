// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > libusbkb.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libusbkb.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   Each function here sends one numbered request to the keyboard driver on the second processor and returns at once;
   sceUsbKbSync (usbkb_5.c) collects the answer. The record, the request numbers and the sizes are in
   include/sdk/libusbkb.h. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

typedef unsigned int u_int;

typedef unsigned char u_char;

extern int WaitSema(int);

extern int scePrintf(const char *, ...);

extern int DeleteSema(int);

extern int RemoveIntcHandler(int, int);

extern int DisableIntc(int);

extern int DIntr(void);

extern int EIntr(void);

void rpccall_end(void *);

const char D_00238D98[] = "libusbkb.a : RemoveIntcHandler() --> error\n";

const char D_00238DC8[] = "libusbkb.a : DeleteSema() --> error\n";

/* Shuts the USB keyboard library down. Nothing in the game calls it. Out: 0 when all went well, -1 when a step
   failed. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbEnd
int sceUsbKbEnd(void)  {
	int err = 0;
	int intr, ret;

	/* Step 1. With interruptions off (the hardware signals that break into the program's work are held back for a
	   moment), stop the key-repeat timer, which runs each time the TV finishes a picture (60 times a second). */
	intr = DIntr();
	ret = RemoveIntcHandler(USBKB_INTC_VBLANK_END, USBKB.intc);
	if (ret == 0)
		DisableIntc(USBKB_INTC_VBLANK_END);
	if (intr)
		EIntr();
	if (ret < 0) {
		err = 1;
		scePrintf(D_00238D98 /* "libusbkb.a : RemoveIntcHandler() --> error\n" */);
	}
	/* Step 2. Delete the library's lock; -1 marks the library as stopped. */
	if (semaid_rpc != -1) {
		if (DeleteSema(semaid_rpc) < 0) {
			err++;
			scePrintf(D_00238DC8 /* "libusbkb.a : DeleteSema() --> error\n" */);
		} else
			semaid_rpc = -1;
	}
	if (err)
		return -1;
	return 0;
}

const char D_00238DF0[] = "sceUsbKbGetInfo: sceSifCallRpc -> %d\n";

/* Starts asking the keyboard driver on the second processor which keyboards are plugged in. sceUsbKbInit and the
   game's keyboard set-up at start-up call it. It returns at once; sceUsbKbSync collects the answer. In: `info`, where
   the answer will go. Out: 0 when sent, -1 when the library is not started, -2 when sending failed.
   Name: from Monster Hunter 2's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbGetInfo
int sceUsbKbGetInfo(UsbKbInfo *info)  {
	int ret;

	if (semaid_rpc == -1)
		return -1;
	/* Take the library's lock; it is freed when the answer arrives. */
	WaitSema(semaid_rpc);
	/* Send request 1 without waiting (mode 1): 16 bytes out, the whole 144-byte answer area back. */
	if ((ret = sceSifCallRpc(&cdUsbKeybd, USBKB_REQ_GET_INFO, SIF_RPCM_NOWAIT, SDATA, USBKB_SDATA_SIZE, RDATA,
	                         USBKB_RDATA_SIZE,
	                         rpccall_end, 0)) != 0) {
		scePrintf(D_00238DF0 /* "sceUsbKbGetInfo: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	/* Remember which question is out and where its answer goes. */
	USBKB.cmd = USBKB_REQ_GET_INFO;
	USBKB.result = info;
	return 0;
}

const char D_00238E18[] = "sceUsbKbRead: sceSifCallRpc -> %d\n";

/* Starts asking for the keys pressed on one keyboard. The game's keyboard reading (UsbKb_Poll) calls it for keyboard
   0 once the keyboard is set up. It returns at once; sceUsbKbSync collects the answer. In: `no`, which keyboard;
   `data`, where the keys will go (a UsbKbData). Out: 0 when sent, -1 not started, -11 no such keyboard, -2 sending
   failed. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbRead
int sceUsbKbRead(u_int no, void *data)  {
	int ret;

	if (semaid_rpc == -1)
		return -1;
	if (no >= USBKB.max)
		return -11;
	SDATA[0] = no;
	/* Take the library's lock; it is freed when the answer arrives. */
	WaitSema(semaid_rpc);
	/* Send request 2 without waiting: byte 0 is the keyboard; an 80-byte report comes back (lights, count, modifier
	   keys, then the key slots from byte 4). */
	if ((ret = sceSifCallRpc(&cdUsbKeybd, USBKB_REQ_READ, SIF_RPCM_NOWAIT, SDATA, USBKB_SDATA_SIZE, RDATA, 80,
	                         rpccall_end, 0)) != 0) {
		scePrintf(D_00238E18 /* "sceUsbKbRead: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	/* Remember which question is out and where its answer goes. */
	USBKB.cmd = USBKB_REQ_READ;
	USBKB.no = no;
	USBKB.result = data;
	return 0;
}

const char D_00238E40[] = "sceUsbKbGetLocation: sceSifCallRpc -> %d\n";

/* Starts asking which USB port a keyboard is plugged into. Nothing in the game calls it. In: `no`, which keyboard;
   `location`, where the 7-byte answer will go (SetResult_GetLocation copies it). Out: 0 when sent, -1 not started,
   -11 no such keyboard, -2 sending failed. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbGetLocation
int sceUsbKbGetLocation(int no, void *location)  {
	int ret;

	if (semaid_rpc == -1)
		return -1;
	if (no >= USBKB.max)
		return -11;
	SDATA[0] = no;
	/* Take the library's lock; it is freed when the answer arrives. */
	WaitSema(semaid_rpc);
	/* Send request 3 without waiting: byte 0 is the keyboard; 16 bytes come back. */
	if ((ret = sceSifCallRpc(&cdUsbKeybd, USBKB_REQ_GET_LOCATION, SIF_RPCM_NOWAIT, SDATA, USBKB_SDATA_SIZE, RDATA, 16,
	                         rpccall_end, 0)) != 0) {
		scePrintf(D_00238E40 /* "sceUsbKbGetLocation: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	/* Remember which question is out and where its answer goes. */
	USBKB.cmd = USBKB_REQ_GET_LOCATION;
	USBKB.no = no;
	USBKB.result = location;
	return 0;
}

const char D_00238E70[] = "sceUsbKbSetLEDStatus: sceSifCallRpc -> %d\n";

/* Starts switching a keyboard's lock lights on or off. Nothing in the game calls it. In: `no`, which keyboard; `led`,
   the lights to have on (1 Num Lock, 2 Caps Lock, added together). Out: 0 when sent, -1 not started, -11 no such
   keyboard, -2 sending failed. Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbSetLEDStatus
int sceUsbKbSetLEDStatus(int no, u_char led)  {
	int ret;

	if (semaid_rpc == -1)
		return -1;
	if (no >= USBKB.max)
		return -11;
	SDATA[0] = no;
	SDATA[1] = led;
	/* Take the library's lock; it is freed when the answer arrives. */
	WaitSema(semaid_rpc);
	/* Send request 4 without waiting: byte 0 the keyboard, byte 1 the lights; 16 bytes come back. */
	if ((ret = sceSifCallRpc(&cdUsbKeybd, USBKB_REQ_SET_LED, SIF_RPCM_NOWAIT, SDATA, USBKB_SDATA_SIZE, RDATA, 16,
	                         rpccall_end, 0)) != 0) {
		scePrintf(D_00238E70 /* "sceUsbKbSetLEDStatus: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	/* Remember which request is out; it has no answer to copy. */
	USBKB.cmd = USBKB_REQ_SET_LED;
	USBKB.no = no;
	USBKB.result = 0;
	return 0;
}

const char D_00238EA0[] = "sceUsbKbSetLEDMode: sceSifCallRpc -> %d\n";

/* Chooses who works a keyboard's lock lights. The game's keyboard set-up at start-up asks for mode 2. In: `no`, which
   keyboard; `mode`, 0, 1 or 2 (sceUsbKbInit sets 1 for every keyboard; what each does is decided in the driver, not
   in this code). Out: 0 when sent, -1 not started, -11 no such keyboard, -12 bad mode, -2 sending failed.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbSetLEDMode
int sceUsbKbSetLEDMode(int no, u_int mode)  {
	int ret;

	if (semaid_rpc == -1)
		return -1;
	if (no >= USBKB.max)
		return -11;
	if (mode >= 3)
		return -12;
	/* Note the choice in the library's record, then tell the driver. */
	USBKB.dev[no].ledmode = mode;
	SDATA[0] = no;
	SDATA[1] = mode;
	/* Take the library's lock and send request 5 without waiting: byte 0 the keyboard, byte 1 the mode. */
	WaitSema(semaid_rpc);
	if ((ret = sceSifCallRpc(&cdUsbKeybd, USBKB_REQ_SET_LED_MODE, SIF_RPCM_NOWAIT, SDATA, USBKB_SDATA_SIZE, RDATA, 16,
	                         rpccall_end, 0)) != 0) {
		scePrintf(D_00238EA0 /* "sceUsbKbSetLEDMode: sceSifCallRpc -> %d\n" */, ret);
		return -2;
	}
	/* Remember which request is out; it has no answer to copy. */
	USBKB.cmd = USBKB_REQ_SET_LED_MODE;
	USBKB.no = no;
	USBKB.result = 0;
	return 0;
}

void rpccall_end(void *p);
