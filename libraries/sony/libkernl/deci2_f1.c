// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libkernl > deci2_f1.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/sdk/deci2.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

typedef unsigned int u_int;

extern int Deci2Call(int request, u_int *param);

/* Asks the developer's debugging cable for leave to send on a channel; the form used from inside an interruption
   handler (code the processor runs when hardware signals it). No code in the game calls it; it comes with the
   library. In: the channel and who the data is for. Out: the request's result.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: File 1 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/sdk/deci2.c sceDeci2ExReqSend
int sceDeci2ExReqSend(int s, char dest)  {
	u_int arg[2];

	arg[0] = s;
	arg[1] = dest;
	return Deci2Call(-7, arg); /* -7: the debugging cable's "may I send" request (DECI2_EX_REQ_SEND) */
}
