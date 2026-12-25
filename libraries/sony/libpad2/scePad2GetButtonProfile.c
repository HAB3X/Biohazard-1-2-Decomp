// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > scePad2GetButtonProfile.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libpad2.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here. Its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libpad2_port.h"

typedef unsigned char u_char;

extern void *memcpy(void *d, const void *s, unsigned int n);

int scePad2GetState(int port);

int scePad2LinkDriver(int port);

/* Asks which buttons a controller has. The game uses the answer to tell an ordinary controller from one with extra
   buttons. In: `port`, the connection; `profile`, where to put the list of buttons the
   controller reports. Out: the list's size in
   bytes, or -1 when no controller is answering.
   Called by read_pad_socket.
   Name: from Sony's library names (Syphon Filter's decomp).
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libpad2.c scePad2GetButtonProfile
int scePad2GetButtonProfile(int port, u_char *profile)  {
	Pad2Reading *b;

	/* Step 1. Refresh the connection's state, and find out the controller's kind on first use. */
	scePad2GetState(port);
	if (pad2_info[port].linked == 0 && scePad2LinkDriver(port) < 0)
		return -1;
	/* Step 2. Pick the newer stored reading. The list of buttons follows the button data in it: copy the list out and
	   work out where each button sits. */
	b = scePad2GetSide2(port);
	if (b->profileLen && b->data) {
		memcpy(profile, b->data + b->dataLen, b->profileLen);
		scePad2SetButtonOrder(b->data + b->dataLen, pad2_info[port].buttons);
	}
	/* Step 3. A reading not marked good counts as "no controller". */
	if (b->good == 0)
		return -1;
	return b->profileLen;
}

int scePad2GetState(int port);

int scePad2LinkDriver(int port);
