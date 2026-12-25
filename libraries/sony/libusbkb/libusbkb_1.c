// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libusbkb > libusbkb_1.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libusbkb.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libusbkb.h"

typedef unsigned int u_int;

extern int scePrintf(const char *, ...);

struct SemaParam {
	int currentCount;
	int maxCount;
	int initCount;
	int numWaitThreads;
	u_int attr;
	u_int option;
};

extern int CreateSema(struct SemaParam *);

extern int DeleteSema(int);

extern int AddIntcHandler(int, int (*)(int), int);

extern int EnableIntc(int);

extern int sceUsbKbSync(int mode, int *result);

int vblank_e_handler(int);

extern char D_00238D60[];

extern char D_00238D78[];

/* Starts the USB keyboard library. The game's keyboard set-up calls it once at start-up (UsbKb_RunInitStep). In:
   `max`, where to put how many keyboards can be plugged in. Out: 0 when started, -1 on any failure.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libusbkb.c sceUsbKbInit
int sceUsbKbInit(int *max)  {
	UsbKbInfo info;
	struct SemaParam sema;
	int result;
	u_int i;

	/* Step 1. Connect to the keyboard driver on the second processor (service USBKB_SERVICE), asking again until it is
	   up. Between tries the processor counts down from 0x10000 (65,536) to pass a moment. */
	sceSifInitRpc(0);
	while (1) {
		if (sceSifBindRpc(&cdUsbKeybd, USBKB_SERVICE, 0) < 0) {
			scePrintf(D_00238D60 /* "libusbkb : bind errr\n" */);
			return -1;
		}
		if (cdUsbKeybd.serve != 0)
			break;
		i = 0x10000;
		while (i--)
			;
	}
	/* Step 2. Make the library's lock. */
	sema.initCount = 1;
	sema.maxCount = 1;
	if ((semaid_rpc = CreateSema(&sema)) == -1) {
		scePrintf(D_00238D78 /* "libusbkb : CreateSema Error\n" */);
		return -1;
	}
	/* Step 3. Ask the driver how many keyboards it can handle, and wait for the answer (sceUsbKbSync mode 0 waits). The
	   number must be from 1 to 127. Any failure deletes the lock. */
	if (sceUsbKbGetInfo(&info) != 0) {
		DeleteSema(semaid_rpc);
		semaid_rpc = -1;
		return -1;
	}
	sceUsbKbSync(0, &result);
	if (result != 0) {
		DeleteSema(semaid_rpc);
		semaid_rpc = -1;
		return -1;
	}
	if (info.max_connect <= 0) {
		DeleteSema(semaid_rpc);
		semaid_rpc = -1;
		return -1;
	}
	if (info.max_connect >= 128) {
		DeleteSema(semaid_rpc);
		semaid_rpc = -1;
		return -1;
	}
	/* Step 4. Remember the number and set every keyboard's record (KeybdAtrb) to its defaults: light mode 1, keys come
	   back as characters, layout 1 (the Japanese 106-key table), read with key repeat (read mode 0) but no repeat set
	   yet (delay and interval 0), nothing queued. The last report is emptied too. */
	USBKB.max = info.max_connect;
	*max = info.max_connect;
	USBKB.dev = KeybdAtrb;
	if (USBKB.dev == 0) {
		DeleteSema(semaid_rpc);
		semaid_rpc = -1;
		return -1;
	}
	for (i = 0; i < info.max_connect; i++) {
		USBKB.dev[i].ledmode = 1;
		USBKB.dev[i].codetype = 1;
		USBKB.dev[i].arrange = 1;
		USBKB.dev[i].rmode = 0;
		USBKB.dev[i].repeat.state = 0;
		USBKB.dev[i].repeat.timer = 0;
		USBKB.dev[i].repeat.delay = 0;
		USBKB.dev[i].repeat.interval = 0;
		USBKB.dev[i].repeat.last = 0;
		USBKB.dev[i].repeat.queueIn = 0;
		USBKB.dev[i].repeat.queueOut = 0;
		USBKB.dev[i].repeat.queued = 0;
	}
	USBKB.old.len = 0;
	/* Step 5. Start the key-repeat timer: vblank_e_handler runs each time the TV finishes a picture. */
	if ((USBKB.intc = AddIntcHandler(USBKB_INTC_VBLANK_END, vblank_e_handler, -1)) < 0) {
		DeleteSema(semaid_rpc);
		semaid_rpc = -1;
		return -1;
	}
	EnableIntc(USBKB_INTC_VBLANK_END);
	return 0;
}

int sceUsbKbGetInfo(UsbKbInfo *info);

int sceUsbKbSync(int mode, int *result);

int vblank_e_handler(int ca);
