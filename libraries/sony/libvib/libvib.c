// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libvib > libvib.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/libvib.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef unsigned char u_char;

typedef unsigned long u_long;

typedef struct {
	u_long size : 14;
	u_long type : 2;
	u_long f16 : 8;
	u_long f24 : 8;
} sceDbcCmd;

extern int sceDbcSendData2(int s, sceDbcCmd cmd, int *size, char *buf);

extern void *memcpy(void *d, const void *s, unsigned int n);

/* Sets a controller's rumble motors. The game calls it to shake the controller, for example when the character is hit.
   In: `socket`, the controller's connection; `profile_size`, `profile`, which motors; `data_size`, `data`, how hard
   each one runs. Out: sceDbcSendData2's answer: 1 when the order was sent, 0 when not.
   Name: from Monster Hunter's symbol table.
   Games: Both games.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/libvib.c sceVibSetActParam
int sceVibSetActParam(int socket, int profile_size, u_char *profile, int data_size, u_char *data)  {
	sceDbcCmd cmd;
	int buf[12];
	int size;

	/* Step 1. Describe the command to the controller-port library (libdbc, which libvib sits on): 40 bytes go, and
	   the command word holds 11 in its size part, 1 in its kind part and 3 and 1 in its two top bytes. The function always
	   sends these numbers; what each part stands for is not known yet. */
	size = 40;
	cmd.size = 11;
	cmd.type = 1;
	cmd.f16 = 3;
	cmd.f24 = 1;
	/* Step 2. Pack the two sizes, then the strengths, then the motor list, into one block. */
	buf[1] = data_size;
	memcpy((char *)&buf[2], data, data_size);
	buf[0] = profile_size;
	memcpy((char *)&buf[2] + data_size, profile, profile_size);
	/* Step 3. Send it without waiting. */
	return sceDbcSendData2(socket, cmd, &size, (char *)buf);
}
